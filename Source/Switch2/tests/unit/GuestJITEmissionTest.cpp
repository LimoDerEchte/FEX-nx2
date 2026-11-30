// SPDX-License-Identifier: MIT
// This host test compiles x86 instructions to AArch64 without entering the generated code.
#include "Interface/Context/Context.h"
#include "Interface/Core/CPUBackend.h"
#include "Interface/Core/Dispatcher/Dispatcher.h"
#include "Interface/Core/Frontend.h"
#include "Interface/Core/OpcodeDispatcher.h"
#include "Tools/CommonTools/DummyHandlers.h"
#include "Utils/variable_length_integer.h"

#include <FEXCore/Config/Config.h>
#include <FEXCore/Core/GuestMemory.h>
#include <FEXCore/Core/HostFeatures.h>
#include <FEXCore/Debug/InternalThreadState.h>
#include <FEXCore/Utils/LogManager.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {
constexpr uint64_t GuestBase = 0x400000;
constexpr size_t CodeOffset = 4094;

constexpr uint8_t Corpus[] {
  0x48, 0x8b, 0x05, 0x20, 0x00, 0x00, 0x00, // mov    rax,QWORD PTR [rip+0x20]
  0x48, 0x89, 0x03, // mov    QWORD PTR [rbx],rax
  0xf0, 0x48, 0x0f, 0xc1, 0x03, // lock xadd QWORD PTR [rbx],rax
  0xf0, 0x48, 0x0f, 0xc7, 0x0b, // lock cmpxchg16b OWORD PTR [rbx]
  0x50, // push   rax
  0x5a, // pop    rdx
  0xfc, // cld
  0xf3, 0xa4, // rep movs BYTE PTR [rdi],BYTE PTR [rsi]
  0xfd, // std
  0xf3, 0x48, 0xa5, // rep movs QWORD PTR [rdi],QWORD PTR [rsi]
  0x67, 0xf3, 0xaa, // rep stos BYTE PTR [edi],al
  0x0f, 0x28, 0x00, // movaps xmm0,XMMWORD PTR [rax]
  0x0f, 0x16, 0x08, // movhps xmm1,QWORD PTR [rax]
  0xc4, 0xe2, 0x71, 0x2c, 0x00, // vmaskmovps xmm0,xmm1,XMMWORD PTR [rax]
  0xc4, 0xe2, 0x71, 0x2e, 0x00, // vmaskmovps XMMWORD PTR [rax],xmm1,xmm0
  0xc4, 0xe2, 0x59, 0x92, 0x14, 0x98, // vgatherdps xmm2,DWORD PTR [rax+xmm3*4],xmm4
  0xc4, 0xe2, 0xdd, 0x90, 0x14, 0x98, // vpgatherdq ymm2,QWORD PTR [rax+xmm3*4],ymm4
  0xc4, 0xe2, 0x7d, 0x18, 0x00, // vbroadcastss ymm0,DWORD PTR [rax]
  0x66, 0x0f, 0xe7, 0x00, // movntdq XMMWORD PTR [rax],xmm0
  0xdb, 0x28, // fld    TBYTE PTR [rax]
  0xdb, 0x38, // fstp   TBYTE PTR [rax]
  0x0f, 0xae, 0x38, // clflush BYTE PTR [rax]
  0xff, 0x13, // call   QWORD PTR [rbx]
  0xc3, // ret
};

constexpr size_t Offsets[] {0, 7, 10, 15, 20, 21, 22, 23, 25, 26, 29, 32, 35, 38, 43, 48, 54, 60, 65, 69, 71, 73, 76, 78, sizeof(Corpus)};

class CodeBacking final : public FEXCore::Core::GuestMemory {
public:
  std::array<uint8_t, 8192> Bytes {};
  size_t Reads {};
  size_t ExecutableSize {Bytes.size()};
  Fault FetchFault {Fault::Unmapped};
  bool MutableCode {true};

  bool ReturnSynchronousFaults() const override { return true; }
  bool CacheDataPages() const override { return true; }
  bool RequiresCodeValidation(uint64_t, size_t) const override { return MutableCode; }

  CodeResult ReadCode(uint64_t Address, std::span<uint8_t> Dest) override {
    if (Address < GuestBase || Address - GuestBase >= ExecutableSize) {
      return {0, FetchFault};
    }
    const auto Offset = Address - GuestBase;
    const auto Count = std::min(Dest.size(), ExecutableSize - Offset);
    std::memcpy(Dest.data(), Bytes.data() + Offset, Count);
    ++Reads;
    return {Count, Count == Dest.size() ? Fault::None : FetchFault};
  }

  AccessResult AccessData(uint64_t Address, std::span<uint8_t>, bool) override {
    return {Fault::Unmapped, Address};
  }

  AtomicResult ResolveAtomic(uint64_t Address, size_t) override {
    return {nullptr, {Fault::Unmapped, Address}};
  }
};

void Require(bool Condition, const char* Message) {
  if (!Condition) {
    std::fprintf(stderr, "%s\n", Message);
    std::abort();
  }
}

void CompileCorpus(const FEXCore::HostFeatures& Features, std::shared_ptr<CodeBacking> Backing, uint64_t Base) {
  auto Signal = FEX::DummyHandlers::CreateSignalDelegator();
  auto Syscall = FEX::DummyHandlers::CreateSyscallHandler();
  FEXCore::Context::ContextImpl Context {Features, Backing};
  Context.SetSignalDelegator(Signal.get());
  Context.SetSyscallHandler(Syscall.get());
  Require(Context.InitCore(), "Core initialization failed");

  FEXCore::Core::CPUState State {};
  FEXCore::Core::CPUState::gdt_segment GDT[32] {};
  State.segment_arrays[FEXCore::Core::CPUState::SEGMENT_ARRAY_INDEX_GDT] = GDT;
  State.cs_idx = FEXCore::Core::CPUState::DEFAULT_USER_CS << 3;
  FEXCore::Core::CPUState::GetSegmentFromIndex(State, State.cs_idx)->L = 1;
  auto* Thread = Context.CreateThread(&State);

  using Backend = FEXCore::CPU::CPUBackend;
  auto Inspect = [&](uint64_t RIP, size_t Bytes) {
    const auto Entry = Context.CompileBlock(Thread->CurrentFrame, RIP, 1);
    Require(Entry != 0, "Missing JIT entry");
    const auto* Header = reinterpret_cast<const Backend::JITCodeHeader*>(Entry - sizeof(Backend::JITCodeHeader));
    const auto* Tail = reinterpret_cast<const Backend::JITCodeTail*>(reinterpret_cast<const uint8_t*>(Header) + Header->OffsetToBlockTail);
    Require(Tail->RIP == RIP && Tail->GuestSize == Bytes, "Incorrect guest PC or instruction length");
    return Header->OffsetToBlockTail;
  };

  for (size_t I = 0; I + 1 < std::size(Offsets); ++I) {
    if (!Backing && Offsets[I] == 29) {
      // The identity frontend rejects addr32 STOS.
      continue;
    }
    const auto RIP = Base + CodeOffset + Offsets[I];
    const auto Size = Inspect(RIP, Offsets[I + 1] - Offsets[I]);
    std::printf("%s +%02zu %u\n", Backing ? "translated" : "identity", Offsets[I], Size);
  }

  if (Backing) {
    const auto RIP = Base + CodeOffset;
    const auto WithValidation = Inspect(RIP, Offsets[1]);
    Context.ClearCodeCache(Thread);
    Backing->MutableCode = false;
    Require(Inspect(RIP, Offsets[1]) < WithValidation, "Immutable code still emits validation");
    // A dense block of checked stores emits a full slow path per operation.
    constexpr uint8_t Store[] {0xf3, 0x0f, 0x7f, 0x00}; // movdqu [rax], xmm0
    constexpr size_t StoreOffset = 1024;
    constexpr size_t StoreCount = 64;
    for (size_t I = 0; I < StoreCount; ++I) {
      std::memcpy(Backing->Bytes.data() + StoreOffset + I * sizeof(Store), Store, sizeof(Store));
    }
    const auto StoreRIP = Base + StoreOffset;
    Require(Context.CompileBlock(Thread->CurrentFrame, StoreRIP, StoreCount) != 0, "Missing dense checked store block");
    Backing->MutableCode = true;

    using namespace FEXCore;
    using namespace FEXCore::IR;
    constexpr size_t X87Offset = 512;
    Backing->Bytes[X87Offset] = 0xd9;
    Backing->Bytes[X87Offset + 1] = 0xc0; // fld st(0)
    const auto X87RIP = Base + X87Offset;
    Thread->FrontendDecoder->SetupDecodeInstructionsAtEntry(Thread, X87RIP, 1);
    const auto X87 = Context.GenerateIR(Thread, X87RIP, true, 1);
    Require(X87.IRView.has_value(), "Missing x87 IR");
    bool IndexedLoad = false, IndexedStore = false;
    for (const auto [Node, Header] : X87.IRView->GetAllCode()) {
      if (Header->Op == OP_LOADCONTEXTINDEXED) IndexedLoad = true;
      if (Header->Op == OP_STORECONTEXTINDEXED) IndexedStore = true;
      Require(Header->Op != OP_LOADMEM && Header->Op != OP_STOREMEM, "Register-only x87 used guest memory");
    }
    Require(IndexedLoad && IndexedStore, "Missing indexed x87 CPU-state access");
    Thread->OpDispatcher->DelayedDisownBuffer();
    Require(Context.CompileBlock(Thread->CurrentFrame, X87RIP, 1) != 0, "Missing emitted x87 block");
    auto CheckFetchFault = [&](uint64_t RIP, uint8_t FaultOffset, uint8_t Code, uint16_t Error) {
      Thread->FrontendDecoder->SetupDecodeInstructionsAtEntry(Thread, RIP, 1);
      const auto Result = Context.GenerateIR(Thread, RIP, true, 1);
      Require(Result.IRView.has_value(), "Missing IR for inaccessible instruction");
      const auto& View = *Result.IRView;
      std::array<std::optional<int64_t>, 256> OffsetsByRegister;
      auto EntryOffset = [&](OrderedNodeWrapper Value) {
        Require(Value.IsImmediate(), "Expected a physical register for the guest PC");
        return OffsetsByRegister.at(Value.GetImmediate());
      };
      bool SavedRIP = false;
      bool RaisedFault = false;
      for (const auto [Node, Header] : View.GetAllCode()) {
        if (Header->Op == OP_ENTRYPOINTOFFSET) {
          OffsetsByRegister[Node->Reg] = Header->C<IROp_EntrypointOffset>()->Offset;
        } else if (Header->Op == OP_STORECONTEXT) {
          const auto* Store = Header->C<IROp_StoreContext>();
          if (Store->Offset == offsetof(Core::CPUState, rip)) {
            SavedRIP = EntryOffset(Store->Value) == 0;
          }
        } else if (Header->Op == OP_BREAK) {
          const auto* Break = Header->C<IROp_Break>();
          RaisedFault = Break->Reason.Signal == Core::FAULT_SIGSEGV && Break->Reason.TrapNumber == X86State::X86_TRAPNO_PF &&
            Break->Reason.si_code == Code && Break->Reason.ErrorRegister == Error && EntryOffset(Break->FaultAddress) == FaultOffset;
        }
      }
      Require(SavedRIP && RaisedFault, "Incorrect faulting RIP, fetch address, or x86 page-fault metadata");
      Thread->OpDispatcher->DelayedDisownBuffer();
      Context.ClearCodeCache(Thread);
      Require(Context.CompileBlock(Thread->CurrentFrame, RIP, 1) != 0, "Missing emitted fetch-fault block");
    };
    constexpr auto FetchError = X86State::X86_PF_USER | X86State::X86_PF_INSTR;
    Backing->ExecutableSize = 4096;
    Backing->FetchFault = CodeBacking::Fault::Protection;
    CheckFetchFault(Base + CodeOffset, 2, 2, FetchError | X86State::X86_PF_PROT);
    // A displacement read can consume a prefix before reaching the inaccessible page.
    std::copy_n(Corpus, 3, Backing->Bytes.begin() + 4091);
    CheckFetchFault(Base + 4091, 5, 2, FetchError | X86State::X86_PF_PROT);
    Backing->FetchFault = CodeBacking::Fault::Unmapped;
    CheckFetchFault(Base + CodeOffset, 2, 1, FetchError);
    CheckFetchFault(Base + 4096, 0, 1, FetchError);
    Backing->ExecutableSize = Backing->Bytes.size();
    std::puts("translated fetch faults preserve RIP, first inaccessible byte, si_code and x86 error code");

    // A preemption poll resumes at a branch target's host address. A guest
    // instruction that emits no code (mov folded into the shr) shares that
    // address with the next one; resuming there must not skip the mov.
    constexpr uint8_t Loop[] {
      0x31, 0xc0, // xor eax, eax: the loop head is a branch target inside the block
      0x89, 0xd6, // mov esi, edx
      0xc1, 0xee, 0x07, // shr esi, 7
      0x83, 0xea, 0x01, // sub edx, 1
      0x72, 0xf6, // jb back to the mov
      0xc3, // ret
    };
    constexpr size_t LoopOffset = 1536;
    std::copy_n(Loop, sizeof(Loop), Backing->Bytes.begin() + LoopOffset);
    const auto LoopRIP = Base + LoopOffset + 2;
    Context.SetPollPendingInterrupt(true);
    Backing->MutableCode = false; // validated code keeps every instruction separate, as no library does
    Context.ClearCodeCache(Thread);
    const auto LoopEntry = Context.CompileBlock(Thread->CurrentFrame, LoopRIP - 2, 0);
    Require(LoopEntry != 0, "Missing polled loop block");
    {
      const auto* Header = reinterpret_cast<const Backend::JITCodeHeader*>(LoopEntry - sizeof(Backend::JITCodeHeader));
      const auto* Tail = reinterpret_cast<const Backend::JITCodeTail*>(reinterpret_cast<const uint8_t*>(Header) + Header->OffsetToBlockTail);
      const auto* Entries = reinterpret_cast<const uint8_t*>(Tail) + Tail->OffsetToRIPEntries;
      uint64_t Host = reinterpret_cast<uint64_t>(Header), Guest = Tail->RIP, MovHost = 0, ShrHost = 1;
      for (uint32_t I = 0; I < Tail->NumberOfRIPEntries; ++I) {
        const auto Entry = FEXCore::Utils::vl64pair::Decode(Entries);
        Entries += Entry.Size;
        Host += Entry.IntegerARMPC;
        Guest += Entry.IntegerX86RIP;
        if (Guest == LoopRIP) MovHost = Host;
        if (Guest == LoopRIP + 2) ShrHost = Host;
      }
      Require(MovHost == ShrHost, "Expected the folded mov to share the shr's host address");
      Thread->CurrentFrame->State.InlineJITBlockHeader = reinterpret_cast<uint64_t>(Header);
      Require(Context.RestoreRIPFromHostPC(Thread, MovHost, true) == LoopRIP, "Preemption resume skipped a folded instruction");
      Thread->CurrentFrame->State.InlineJITBlockHeader = 0;
    }
    Context.SetPollPendingInterrupt(false);
    Backing->MutableCode = true;
    std::puts("preemption resume keeps instructions folded into the next one");

    const auto Before = Backing->Reads;
    Backing->Bytes[CodeOffset] = 0x90; // Replace the first instruction with a one-byte NOP.
    Context.ClearCodeCache(Thread);
    Inspect(Base + CodeOffset, 1);
    Require(Backing->Reads > Before, "Invalidation must re-read modified guest code");
  }

  Context.DestroyThread(Thread);
}
} // namespace

int main() {
  LogMan::Throw::InstallHandler([](const char* Message) { std::fprintf(stderr, "%s\n", Message); });
  LogMan::Msg::InstallHandler([](LogMan::DebugLevels, const char* Message) { std::fprintf(stderr, "%s\n", Message); });
  FEXCore::Config::Initialize();
  FEXCore::Config::Load();
  FEXCore::Config::Set(FEXCore::Config::CONFIG_IS64BIT_MODE, "1");
  FEXCore::Config::Set(FEXCore::Config::CONFIG_MULTIBLOCK, "1"); // as the Switch 2 runtime

  FEXCore::HostFeatures Features {};
  Features.ProcessFeatures.Is64BitMode = true;
  Features.ProcessFeatures.SupportsAVX = true;
  Features.DCacheLineLog2 = 6;

  auto First = std::make_shared<CodeBacking>();
  auto Second = std::make_shared<CodeBacking>();
  std::memcpy(First->Bytes.data() + CodeOffset, Corpus, sizeof(Corpus));
  Second->Bytes = First->Bytes;
  ++Second->Bytes[CodeOffset + 3]; // Change the RIP-relative load displacement in the second view.

  std::printf("guest PC %#lx has backings %p and %p\n", static_cast<unsigned long>(GuestBase + CodeOffset),
              static_cast<void*>(First->Bytes.data() + CodeOffset), static_cast<void*>(Second->Bytes.data() + CodeOffset));
  CompileCorpus(Features, {}, reinterpret_cast<uint64_t>(First->Bytes.data()));
  CompileCorpus(Features, First, GuestBase);
  size_t FirstReads = First->Reads;
  CompileCorpus(Features, Second, GuestBase);
  Require(FirstReads > 0 && First->Reads == FirstReads && Second->Reads > 0, "The contexts must use separate executable backings");
}
