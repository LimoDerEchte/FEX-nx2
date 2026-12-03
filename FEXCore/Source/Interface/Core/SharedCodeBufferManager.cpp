// SPDX-License-Identifier: MIT
#include "Interface/Core/LookupCache.h"
#include "Interface/Core/SharedCodeBufferManager.h"

#include <FEXCore/fextl/memory.h>
#include <FEXCore/Utils/AllocatorHooks.h>
#include <FEXCore/Utils/LogManager.h>
#include <FEXCore/Utils/MathUtils.h>

#if defined(__SWITCH2__)
#include <FEXCore/Utils/Switch2/GuestTrace.h>
#include <atomic>
#elif !defined(_WIN32)
#include <FEXCore/Utils/PrctlUtils.h>
#endif

#include <CodeEmitter/Buffer.h>

#include <cstdlib>
#include <cstring>

namespace FEXCore::CPU {
#ifdef __SWITCH2__
// The JIT staging and executable views use separate physical memory.
static constexpr size_t INITIAL_CODE_SIZE = 1024 * 1024;
static std::atomic<size_t> LiveCodeBufferBytes {};
static std::atomic<size_t> CodeBuffersCreated {};
static std::atomic<size_t> CodeBuffersClosed {};
// Limit rollover allocations while multiple desktop processes are compiling.
static constexpr size_t MAX_CODE_SIZE = 32 * 1024 * 1024;

#else
static constexpr size_t INITIAL_CODE_SIZE = 1024 * 1024 * 16;
// We don't want to move above 128MB atm because that means we will have to encode longer jumps
static constexpr size_t MAX_CODE_SIZE = 1024 * 1024 * 128;
#endif

CodeBuffer::CodeBuffer(size_t Size, bool ShouldBeNamed)
  : AllocatedSize(Size) {
#ifdef __SWITCH2__
  constexpr Result OutOfMemory = MAKERESULT(Module_Libnx, LibnxError_OutOfMemory);
  // No staging copy: blocks are published by range from PublishScratch (StoreCode), which halves the heap a code
  // buffer costs (M9 0.22.16; before, every buffer held its size twice).
  Result Status = ExecutableMemory.CreatePublishOnly(AllocatedSize);
  // The current code buffer must stay mapped during rollover. If the
  // allocator cannot fit the new buffer, keep a smaller translation cache.
  while (Status == OutOfMemory && AllocatedSize > INITIAL_CODE_SIZE) {
    AllocatedSize /= 2;
    Status = ExecutableMemory.CreatePublishOnly(AllocatedSize);
  }
  if (R_FAILED(Status)) {
    LogMan::Msg::EFmt("Failed to allocate Switch 2 code cache: {:#x}, requested {} bytes, last attempt {} bytes, live {} bytes, created {}, closed {}",
                      Status, Size, AllocatedSize, LiveCodeBufferBytes.load(), CodeBuffersCreated.load(), CodeBuffersClosed.load());
    std::abort();
  }
  if (AllocatedSize != Size) {
    LogMan::Msg::EFmt("Switch 2 code cache recovered from allocation pressure: requested {} bytes, allocated {} bytes, live before allocation {} bytes",
                      Size, AllocatedSize, LiveCodeBufferBytes.load());
  }
  LiveCodeBufferBytes += AllocatedSize;
  ++CodeBuffersCreated;
  Ptr = ExecutableMemory.Executable();
#else
  Ptr = static_cast<uint8_t*>(FEXCore::Allocator::VirtualAlloc(Size, true));
  LOGMAN_THROW_A_FMT(!!Ptr, "Couldn't allocate code buffer");

  // Protect the last page of the allocated buffer to trigger SIGSEGV on write access
  uintptr_t LastPageAddr = AlignDown(reinterpret_cast<uintptr_t>(Ptr) + Size - 1, FEXCore::Utils::FEX_PAGE_SIZE);
  if (!FEXCore::Allocator::VirtualProtect(reinterpret_cast<void*>(LastPageAddr), FEXCore::Utils::FEX_PAGE_SIZE,
                                          FEXCore::Allocator::ProtectOptions::None)) {
    LogMan::Msg::EFmt("Failed to mprotect last page of code buffer.");
  }

  if (ShouldBeNamed) {
    FEXCore::Allocator::VirtualName("FEXMemJIT", Ptr, Size);
  }

  // Huge-pages reduce the amount of iTLB misses dramatically when it works.
  FEXCore::Allocator::VirtualTHPControl(Ptr, Size, FEXCore::Allocator::THPControl::Enable);
#endif

  LookupCache = fextl::make_unique<GuestToHostMap>();

  CodeBufferEnd = Ptr + UsableSize();
  CodeBufferOffset = Ptr;
}

CodeBuffer::~CodeBuffer() {
#ifdef __SWITCH2__
  const auto Status = ExecutableMemory.Close();
  if (R_FAILED(Status)) {
    LogMan::Msg::EFmt("Failed to close Switch 2 code cache: {:#x}", Status);
  } else {
    LiveCodeBufferBytes -= AllocatedSize;
    ++CodeBuffersClosed;
  }
#else
  FEXCore::Allocator::VirtualFree(Ptr, AllocatedSize);
#endif
}

void CodeBuffer::StoreCode(uint8_t* Destination, const void* Source, size_t Size, size_t InstructionSize
#ifdef __SWITCH2__
                          , std::span<const size_t> LinkSlotOffsets
#endif
) {
#ifdef __SWITCH2__
  const size_t Offset = Destination - Ptr;
  std::lock_guard Lock {PublicationMutex};
  const bool PublishOnly = ExecutableMemory.IsPublishOnly();
  if (PublishOnly) {
    PublishScratch.resize(Size);
  }
  auto* Writable = PublishOnly ? PublishScratch.data() : ExecutableMemory.Writable() + Offset;
  std::memcpy(Writable, Source, Size);
  // An exit slot is reachable for exactly as long as its published block.
  constexpr size_t SlotsPerChunk = 1024;
  for (const auto SlotOffset : LinkSlotOffsets) {
    LOGMAN_THROW_A_FMT(SlotOffset <= Size && Size - SlotOffset >= sizeof(uint64_t), "Link slot lies outside generated code");
    if (!LinkSlotsLeft) {
      LinkSlotChunks.emplace_back(std::make_unique<uint64_t[]>(SlotsPerChunk));
      LinkSlotsLeft = SlotsPerChunk;
    }
    const auto Slot = reinterpret_cast<uint64_t>(&LinkSlotChunks.back()[--LinkSlotsLeft]);
    std::memcpy(Writable + SlotOffset, &Slot, sizeof(Slot));
  }
  const Result Status = PublishOnly ? ExecutableMemory.PublishFrom(Offset, Writable, Size) : ExecutableMemory.PublishRange(Offset, Size);
  if (R_FAILED(Status)) {
    LogMan::Msg::EFmt("Failed to publish Switch 2 code cache range: {:#x}", Status);
    std::abort();
  }
#else
  std::memcpy(Destination, Source, Size);
  ARMEmitter::Buffer::ClearICache(Destination, InstructionSize);
#endif
}

SharedCodeBufferManager::SharedCodeBufferManager() {
  FEX_CONFIG_OPT(GlobalJITNaming, GLOBALJITNAMING);
  FEX_CONFIG_OPT(LibraryJITNaming, LIBRARYJITNAMING);
  FEX_CONFIG_OPT(BlockJITNaming, BLOCKJITNAMING);

  // Only name the JIT buffers if perf JIT naming is disabled.
  // `perf top` prefers VMA names over the JIT symbols file for some reason.
  // Breaks memory tracking when naming is enabled, but it's a debug feature so it isn't expected to be enabled by default.
  NameJITBuffers = !(GlobalJITNaming || LibraryJITNaming || BlockJITNaming);
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::AllocateNew(size_t Size) {
#if !defined(_WIN32) && !defined(__SWITCH2__)
  // MDWE (Memory-Deny-Write-Execute) is a new Linux 6.3 feature.
  // It's equivalent to systemd's `MemoryDenyWriteExecute` but implemented entirely in the kernel.
  //
  // MDWE prevents applications from creating RWX memory mappings.
  // This prevents FEX from doing anything JIT related, as FEX uses RWX for JIT memory mappings.
  //
  // A potential workaround to make FEX work with MDWE is to call mprotect every time we need to write or modify code.
  // Alternatively, FEX could use a memory mirror where one half is mapped as RW and the other is RX.
  //
  // Once MDWE is enabled with the prctl, the feature is sealed and it can /NOT/ be turned off.
  //
  // Status of MDWE is queried through prctl using `PR_GET_MDWE`:
  // -1: The kernel doesn't support MDWE
  // 0: MDWE is supported but disabled
  // >0: MDWE is enabled, hence prohibiting RWX mappings
  int MDWE = ::prctl(PR_GET_MDWE, 0, 0, 0, 0);
  if (MDWE != -1 && MDWE != 0) {
    LogMan::Msg::EFmt("MDWE was set to 0x{:x} which means FEX can't allocate executable memory", MDWE);
  }
#endif

  auto Buffer = fextl::make_shared<CodeBuffer>(Size, NameJITBuffers);

  Latest = Buffer;

  OnCodeBufferAllocated(Buffer);

  return Buffer;
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::GetLatest() {
  std::lock_guard Lock {LatestMutex};
  if (!Latest) {
    AllocateNew(INITIAL_CODE_SIZE);
  }
  return Latest;
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::StartLargerCodeBuffer(const CodeBuffer* Current) {
  std::lock_guard Lock {LatestMutex};
  if (!Latest) {
    // Allocate initial CodeBuffer and return it
    return AllocateNew(INITIAL_CODE_SIZE);
  }
  if (Latest.get() != Current) {
    // Another thread already replaced the full buffer.
    return Latest;
  }

  auto NewCodeBufferSize = Latest->TotalAllocationSize();
  NewCodeBufferSize = std::min<size_t>(NewCodeBufferSize * 2, MAX_CODE_SIZE);
  return AllocateNew(NewCodeBufferSize);
}

fextl::shared_ptr<CodeBuffer> SharedCodeBufferManager::StartMaximalCodeBuffer() {
  std::lock_guard Lock {LatestMutex};
  return AllocateNew(MAX_CODE_SIZE);
}
} // namespace FEXCore::CPU

#ifdef __SWITCH2__
size_t FEXCore::Switch2::LiveCodeHeapBytes() {
  return FEXCore::Switch2::JitMemory::LiveHeap();
}

size_t FEXCore::Switch2::LiveCodeBufferBytes() {
  return CPU::LiveCodeBufferBytes.load();
}
#endif
