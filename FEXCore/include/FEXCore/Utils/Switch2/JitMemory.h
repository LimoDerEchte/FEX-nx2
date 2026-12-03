// SPDX-License-Identifier: MIT
#pragma once

// The umbrella SDK header defines a global Event type that conflicts with FEX.
extern "C" {
#include <switch/kernel/jit.h>
#include <switch/result.h>
#include <kaihen/protocol.h>
#include <switch/kernel/virtmem.h>
#include <switch/runtime/env.h>
Result kaihenJitPublishRanges(Jit* Code, const KaihenJitRange* Ranges, size_t Count);
// kaihen's Jit backend (kaihen-jit.o), as libounce's jitCreate and jitClose call it.
Result __nx_jit_map_code(void* Executable, void* Source, size_t Size);
Result __nx_jit_unmap_code(void* Executable, void* Source, size_t Size);
Result __nx_jit_map_alias(void* Executable, size_t Size);
}

#include <atomic>
#include <cstdint>
#include <cstdlib>

namespace FEXCore::Switch2 {
class JitMemory {
public:
  JitMemory() = default;
  JitMemory(const JitMemory&) = delete;
  JitMemory& operator=(const JitMemory&) = delete;

  ~JitMemory() {
    if (Open) {
      Close();
    }
  }

  Result Create(size_t Size) {
    const Result Status = jitCreate(&Code, Size);
    Open = R_SUCCEEDED(Status);
    if (Open) {
      HeapBytes = HasStaging() ? 2 * Code.size : Code.size;
      LiveHeapBytes += HeapBytes;
    }
    return Status;
  }

  // A buffer that is only published by range (PublishFrom), without the writable staging copy libounce's jitCreate
  // keeps beside the code (kaihen: RO maps Source as the code and keeps its own writable alias). Half the heap of
  // Create. Falls back to Create where the kernel's CodeMemory SVCs are available, as jitCreate itself would.
  Result CreatePublishOnly(size_t Size) {
    constexpr Result OutOfMemory = MAKERESULT(Module_Libnx, LibnxError_OutOfMemory);
    if (envIsSyscallHinted(0x4b) && envIsSyscallHinted(0x4c)) {
      return Create(Size);
    }
    Size = (Size + 0xfff) & ~size_t {0xfff};
    void* Source = std::aligned_alloc(0x1000, Size);
    if (!Source) {
      return OutOfMemory;
    }
    virtmemLock();
    void* Executable = virtmemFindCodeMemory(Size, 0x1000);
    VirtmemReservation* Reservation = Executable ? virtmemAddReservation(Executable, Size) : nullptr;
    virtmemUnlock();
    if (!Reservation) {
      std::free(Source);
      return OutOfMemory;
    }
    Result Status = __nx_jit_map_code(Executable, Source, Size);
    if (R_SUCCEEDED(Status)) {
      Status = __nx_jit_map_alias(Executable, Size);
      if (R_FAILED(Status)) {
        __nx_jit_unmap_code(Executable, Source, Size);
      }
    }
    if (R_FAILED(Status)) {
      virtmemLock();
      virtmemRemoveReservation(Reservation);
      virtmemUnlock();
      std::free(Source);
      return Status;
    }
    Code = {};
    Code.type = JitType_SetProcessMemoryPermission;
    Code.size = Size;
    Code.src_addr = Source;
    Code.rx_addr = Executable;
    Code.rv = Reservation;
    Open = PublishOnly = true;
    HeapBytes = Size;
    LiveHeapBytes += HeapBytes;
    return 0;
  }

  bool IsPublishOnly() const {
    return PublishOnly;
  }

  // Publishes Length bytes at Bytes as the code at Offset (kaihen copies them from rw_addr + Offset).
  Result PublishFrom(size_t Offset, const void* Bytes, size_t Length) {
    Jit View = Code;
    View.rw_addr = const_cast<uint8_t*>(static_cast<const uint8_t*>(Bytes)) - Offset;
    const KaihenJitRange Range {Offset, Length};
    return kaihenJitPublishRanges(&View, &Range, 1);
  }

  // Heap held by all JitMemory buffers (code, plus staging where there is one).
  static size_t LiveHeap() {
    return LiveHeapBytes.load(std::memory_order_relaxed);
  }

  Result BeginWrite() {
    return jitTransitionToWritable(&Code);
  }

  Result Publish() {
    return jitTransitionToExecutable(&Code);
  }

  Result PublishRange(size_t Offset, size_t Length) {
    const KaihenJitRange Range {Offset, Length};
    return kaihenJitPublishRanges(&Code, &Range, 1);
  }

  Result Close() {
    Open = false;
    Result Status;
    if (PublishOnly) {
      // jitClose's kaihen path without the staging copy.
      Status = __nx_jit_unmap_code(Code.rx_addr, Code.src_addr, Code.size);
      if (R_SUCCEEDED(Status)) {
        virtmemLock();
        virtmemRemoveReservation(Code.rv);
        virtmemUnlock();
        std::free(Code.src_addr);
      }
      PublishOnly = false;
    } else {
      Status = jitClose(&Code);
    }
    if (R_SUCCEEDED(Status)) {
      LiveHeapBytes -= HeapBytes;
    }
    return Status;
  }

  uint8_t* Writable() {
    return static_cast<uint8_t*>(jitGetRwAddr(&Code));
  }

  uint8_t* Executable() {
    return static_cast<uint8_t*>(jitGetRxAddr(&Code));
  }

  size_t Size() const {
    return Code.size;
  }

private:
  bool HasStaging() const {
    return Code.type == JitType_SetProcessMemoryPermission && Code.rw_addr && Code.rw_addr != Code.src_addr;
  }

  Jit Code {};
  bool Open {};
  bool PublishOnly {};
  size_t HeapBytes {};
  static inline std::atomic<size_t> LiveHeapBytes {};
};
} // namespace FEXCore::Switch2
