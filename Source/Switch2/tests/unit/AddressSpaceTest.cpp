// SPDX-License-Identifier: MIT
#include "CheckedGuestMemory.h"
#include "GuestFutex.h"

#include <cassert>
#include <elf.h>
#include <sys/mman.h>

using Switch2Guest::ArenaBackend;
using Switch2Guest::CheckedGuestMemory;
using Switch2Guest::GuestAddressSpace;
using Switch2Guest::GuestArena;
using Switch2Guest::MakeSharedFutexKey;
using Switch2Guest::PageSize;

// Uncommitted arena memory is PROT_NONE on the host, so any stray access to
// it kills the test the way it would end the app on the console.
struct HostBackend : ArenaBackend {
  bool Commit(uint64_t Address, size_t Size) override {
    return mprotect(reinterpret_cast<void*>(Address), Size, PROT_READ | PROT_WRITE) == 0;
  }
  bool Decommit(uint64_t Address, size_t Size) override {
    // The kernel returns the pages and they read zero on the next commit.
    return madvise(reinterpret_cast<void*>(Address), Size, MADV_DONTNEED) == 0 &&
           mprotect(reinterpret_cast<void*>(Address), Size, PROT_NONE) == 0;
  }
};

static constexpr size_t G = GuestArena::Granule;
static constexpr size_t ArenaBytes = 128 * G;

static void CheckStringAcrossBacking(GuestArena& Arena) {
  GuestAddressSpace Storage {Arena};
  const auto Host = Storage.Allocate(3 * PageSize, PF_R | PF_W);
  assert(Host);
  const auto Owner = Storage.StorageAt(Host);
  GuestAddressSpace ChildView {Arena};
  constexpr uint64_t Guest = 0x400000;
  assert(ChildView.RegisterImageBacking(Guest, PageSize, PF_R, Owner));
  auto* Second = Storage.Borrow(Host + 2 * PageSize, PageSize, PF_W);
  assert(ChildView.RegisterImageBacking(Guest + PageSize, PageSize, PF_R, {Owner, Second}));
  auto* Tail = Storage.Borrow(Host + PageSize - 2, 2, PF_W);
  std::memcpy(Tail, "ab", 2);
  std::memcpy(Second, "cd", 3);
  std::string Text;
  using Status = GuestAddressSpace::StringStatus;
  assert(!ChildView.Borrow(Guest + PageSize - 2, 5, PF_R));
  assert(ChildView.ReadString(Guest + PageSize - 2, PageSize, Text) == Status::Complete && Text == "abcd");
  assert(ChildView.ReadString(Guest + PageSize - 2, 4, Text) == Status::TooLong);
  Tail[1] = 0;
  assert(ChildView.ReadString(Guest + PageSize - 2, PageSize, Text) == Status::Complete && Text == "a");
  const auto Last = Guest + 2 * PageSize - 1;
  Second[PageSize - 1] = 'x';
  assert(ChildView.ReadString(Last, 2, Text) == Status::Fault);
}

static void CheckIndependentFork(GuestArena& Arena) {
  GuestAddressSpace Parent {Arena};
  const auto Base = Parent.Allocate(5 * PageSize, PF_R | PF_W);
  assert(Base);
  const auto Shared = Base + PageSize;
  const auto Wiped = Base + 2 * PageSize;
  const auto Dropped = Base + 3 * PageSize;
  const auto Lazy = Base + 4 * PageSize;
  Parent.ReplaceSharing(Shared, PageSize, true);
  Parent.ChangeAttribute(Wiped, PageSize, Parent.WipeOnFork, true);
  Parent.ChangeAttribute(Dropped, PageSize, Parent.DontFork, true);
  Parent.Discard(Lazy, PageSize);
  assert(Parent.Set(Lazy, PageSize, 0));
  *Parent.Borrow(Base, 1, PF_W) = 11;
  *Parent.Borrow(Shared, 1, PF_W) = 22;
  *Parent.Borrow(Wiped, 1, PF_W) = 33;
  auto Child = Parent.ForkIndependent();
  assert(Child);
  assert(*Child->Borrow(Base, 1, PF_R) == 11 && Child->Borrow(Base, 1, PF_R) != Parent.Borrow(Base, 1, PF_R));
  assert(Child->Borrow(Shared, 1, PF_R) == Parent.Borrow(Shared, 1, PF_R));
  const auto ParentKey = Parent.SharedAt(Shared + 4);
  const auto ChildKey = Child->SharedAt(Shared + 4);
  assert(ParentKey && ChildKey && ParentKey->Offset == ChildKey->Offset);
  assert(!ParentKey->Storage.owner_before(ChildKey->Storage) && !ChildKey->Storage.owner_before(ParentKey->Storage));
  assert(*Child->Borrow(Wiped, 1, PF_R) == 0 && !Child->IsMapped(Dropped, PageSize));
  assert(Child->IsMapped(Lazy, PageSize) && !Child->PageCommitted(Lazy));
  assert(Child->Set(Lazy, PageSize, PF_R) && *Child->Borrow(Lazy, 1, PF_R) == 0);
  *Child->Borrow(Base, 1, PF_W) = 44;
  *Child->Borrow(Shared, 1, PF_W) = 55;
  assert(*Parent.Borrow(Base, 1, PF_R) == 11 && *Parent.Borrow(Shared, 1, PF_R) == 55);

  GuestAddressSpace Aliases {Arena};
  const auto Storage = Parent.StorageAt(Shared);
  constexpr uint64_t FirstAlias = 0x40000000;
  constexpr uint64_t SecondAlias = FirstAlias + PageSize;
  assert(Aliases.RegisterSharedFile(FirstAlias, PageSize, PF_R | PF_W, Storage, true, {}, Shared));
  assert(Aliases.RegisterSharedFile(SecondAlias, PageSize, PF_R | PF_W, Storage, true, {}, Shared));
  *Aliases.Borrow(FirstAlias, 1, PF_W) = 66;
  assert(*Aliases.Borrow(SecondAlias, 1, PF_R) == 66);
  assert(Aliases.SharedAt(FirstAlias)->Offset == PageSize);
  assert(Aliases.SharedAt(SecondAlias)->Offset == PageSize);
  assert(Aliases.Set(FirstAlias, PageSize, Aliases.Unmapped, true));
  assert(*Aliases.Borrow(SecondAlias, 1, PF_R) == 66);
}

static void CheckForkAddressReuse(GuestArena& Arena) {
  GuestAddressSpace Parent {Arena};
  const auto Address = Parent.Allocate(PageSize, PF_R | PF_W);
  assert(Address);
  *Parent.Borrow(Address, 1, PF_W) = 42;
  auto Child = Parent.ForkIndependent();
  assert(Child);
  Parent = GuestAddressSpace {Arena};
  assert(!Child->AllocateAt(Address, PageSize, PF_R | PF_W));
  const auto NewAddress = Child->Allocate(PageSize, PF_R | PF_W);
  assert(NewAddress && NewAddress != Address);
  assert(*Child->Borrow(Address, 1, PF_R) == 42);
}

// Locked operations at every alignment: LSE2 hosts run the ones inside a 16-byte block in place, everything else
// (block or page crossing, CMPXCHG8B) uses the frame's bounce copy between ResolveAtomic and FinishAtomic.
struct CountingSplit final : Switch2Guest::SplitAtomicLock {
  int Begun {}, Ended {};
  void BeginSplitAtomic() override { ++Begun; }
  void EndSplitAtomic() override { ++Ended; }
};

static void CheckLockedOperations(const std::shared_ptr<GuestAddressSpace>& Mm, uint64_t Base, uint64_t End) {
  using Fault = CheckedGuestMemory::Fault;
  CountingSplit Split;
  CheckedGuestMemory Memory {Mm, true, &Split};
  auto Frame = std::make_unique<FEXCore::Core::CpuStateFrame>();
  // Inside one 16-byte block: the guest bytes themselves.
  auto Inside = Memory.ResolveAtomic(Frame.get(), Base + 1, 4, false);
  assert(Inside.Result.Status == Fault::None && reinterpret_cast<uint64_t>(Inside.Host) == Base + 1 && !Split.Begun);
  assert(Memory.ResolveAtomic(Base + 8, 8).Host); // aligned
  assert(Memory.ResolveAtomic(Base + 9, 4).Host); // LSE2, in place without a frame too
  // Crossing a 16-byte block: the bounce copy, under the split lock.
  std::array<uint8_t, 4> Bytes {1, 2, 3, 4};
  assert(Memory.AccessData(Base + 14, Bytes, true).Status == Fault::None);
  auto Crossing = Memory.ResolveAtomic(Frame.get(), Base + 14, 4, false);
  assert(Crossing.Host == Frame->AtomicBounce && Split.Begun == 1 && !Split.Ended);
  assert(Frame->AtomicBounceAddress == Base + 14 && Crossing.Host[0] == 1 && Crossing.Host[3] == 4);
  uint32_t Value;
  std::memcpy(&Value, Crossing.Host, 4);
  Value += 0x01010101;
  std::memcpy(Crossing.Host, &Value, 4);
  Memory.FinishAtomic(Frame.get());
  assert(Split.Ended == 1 && !Frame->AtomicBounceAddress);
  assert(Memory.AccessData(Base + 14, Bytes, false).Status == Fault::None && Bytes[0] == 2 && Bytes[3] == 5);
  // CMPXCHG8B off its alignment: CASP needs natural alignment, so a bounce copy even inside a block.
  assert(Memory.ResolveAtomic(Frame.get(), Base + 4, 8, true).Host == Frame->AtomicBounce);
  Memory.FinishAtomic(Frame.get());
  assert(Memory.ResolveAtomic(Frame.get(), Base + 8, 8, true).Host != Frame->AtomicBounce);
  // CMPXCHG16B off 16: #GP; aligned: in place.
  assert(Memory.ResolveAtomic(Frame.get(), Base + 8, 16, true).Result.Status == Fault::GeneralProtection);
  assert(Memory.ResolveAtomic(Frame.get(), Base + 16, 16, true).Host == reinterpret_cast<uint8_t*>(Base + 16));
  // Across a page: the bounce copy; a fault on the second page is reported for that page, before any stop.
  // (The caller left the second page read-only.)
  assert(Mm->Set(End, PageSize, PF_R | PF_W | PF_X));
  const auto Begun = Split.Begun;
  assert(Memory.ResolveAtomic(Frame.get(), End - 2, 4, false).Host == Frame->AtomicBounce);
  Memory.FinishAtomic(Frame.get());
  assert(Mm->Set(End, PageSize, PF_R));
  const auto Denied = Memory.ResolveAtomic(Frame.get(), End - 2, 4, false);
  assert(Denied.Result.Status == Fault::Protection && Denied.Result.Address == End && Split.Begun == Begun + 1);
  assert(Split.Begun == Split.Ended);
  // Without LSE2 a misaligned operation is never done in place.
  CheckedGuestMemory Strict {Mm};
  assert(Strict.ResolveAtomic(Frame.get(), Base + 1, 4, false).Host == Frame->AtomicBounce);
  Strict.FinishAtomic(Frame.get());
}

static void CheckGuestMemory(GuestArena& Arena) {
  using Fault = CheckedGuestMemory::Fault;
  GuestAddressSpace Other {Arena};
  const auto Hidden = Other.Allocate(PageSize, PF_R | PF_W | PF_X);
  auto Mm = std::make_shared<GuestAddressSpace>(Arena);
  CheckedGuestMemory Memory {Mm};
  const auto Base = Mm->Allocate(2 * PageSize, PF_R | PF_W | PF_X);
  assert(Hidden && Base);
  const auto End = Base + PageSize;
  std::array<uint8_t, 2> Bytes {12, 34};
  assert(Memory.AccessData(End - 1, Bytes, true).Status == Fault::None);
  Bytes = {};
  assert(Memory.ReadCode(End - 1, Bytes).Read == 2 && Bytes[0] == 12 && Bytes[1] == 34);

  // Every change moves the mapping generation (threads clear their JIT page cache on it); reads do not.
  const auto Before = GuestAddressSpace::MappingGeneration();
  assert(Memory.AccessData(End - 1, Bytes, false).Status == Fault::None);
  assert(GuestAddressSpace::MappingGeneration() == Before);
  assert(Mm->Set(End, PageSize, PF_R));
  assert(GuestAddressSpace::MappingGeneration() > Before);
  const auto FetchFault = Memory.ReadCode(End - 1, Bytes);
  assert(FetchFault.Read == 1 && FetchFault.Status == Fault::Protection);
  Bytes = {56, 78};
  const auto Write = Memory.AccessData(End - 1, Bytes, true);
  assert(Write.Status == Fault::Protection && Write.Address == End);
  assert(Memory.AccessData(End - 1, Bytes, false).Status == Fault::None && Bytes[0] == 12 && Bytes[1] == 34);
  assert(Memory.ResolveAtomic(End, 4).Result.Status == Fault::Protection);
  assert(Memory.ResolveAtomic(End - 1, 2).Result.Address == End);
  assert(Memory.ResolveAtomic(Base + 1, 2).Result.Status == Fault::Unsupported);

  const auto Atomic = Memory.ResolveAtomic(Base, 4);
  assert(Atomic.Result.Status == Fault::None && reinterpret_cast<uint64_t>(Atomic.Host) == Base);
  std::memcpy(Atomic.Host, Bytes.data(), Bytes.size());
  Bytes = {};
  assert(Memory.AccessData(Base, Bytes, false).Status == Fault::None && Bytes[0] == 12 && Bytes[1] == 34);
  CheckLockedOperations(Mm, Base, End);

  assert(Memory.AccessData(Hidden, Bytes, false).Status == Fault::Unmapped);
  assert(Memory.AccessData(Hidden, Bytes, true).Status == Fault::Unmapped);
  const auto MissingCode = Memory.ReadCode(Hidden, Bytes);
  assert(MissingCode.Read == 0 && MissingCode.Status == Fault::Unmapped);
  assert(Memory.ResolveAtomic(Hidden, 4).Result.Status == Fault::Unmapped);
  assert(Memory.AccessData(UINT64_MAX, Bytes, false).Status == Fault::Unmapped);

  constexpr uint64_t Linked = 0x400000;
  auto Backing = Other.StorageAt(Hidden);
  assert(Mm->RegisterImageBacking(Linked, PageSize, PF_R | PF_W | PF_X, Backing));
  assert(!Mm->RegisterImageBacking(Linked, PageSize, PF_R, Backing));
  assert(Memory.AccessData(Hidden, Bytes, false).Status == Fault::Unmapped);
  Bytes = {91, 92};
  assert(Memory.AccessData(Linked, Bytes, true).Status == Fault::None);
  assert(reinterpret_cast<const uint8_t*>(Hidden)[0] == 91);
  assert(Memory.ResolveAtomic(Linked, 4).Host == reinterpret_cast<uint8_t*>(Hidden));
  assert(Memory.ResolveCacheLine(Linked).Host == reinterpret_cast<uint8_t*>(Hidden));
  assert(Mm->Borrow(Linked, PageSize, PF_R) == reinterpret_cast<uint8_t*>(Hidden));
  assert(!Mm->Borrow(Linked, PageSize + 1, PF_R));
  const auto Low = Mm->Allocate32(PageSize, PF_R | PF_W, false);
  assert(Low >= 0x40000000 && Low < 0x80000000);
  assert(Mm->Borrow(Low, PageSize, PF_R) != reinterpret_cast<uint8_t*>(Low));
  Bytes = {43, 44};
  assert(Memory.AccessData(Low, Bytes, true).Status == Fault::None);
  assert(Mm->Set(Low, PageSize, Mm->Unmapped, true));
  assert(Memory.AccessData(Low, Bytes, false).Status == Fault::Unmapped);
  // An i386 process maps top-down below the mmap base (M9 Task 1): the highest free interval, below what is mapped.
  constexpr uint64_t Top = 0xf7ffe000;
  const auto First32 = Mm->AllocateBelow(3 * PageSize, PF_R | PF_W, false, Top);
  assert(First32 == Top - 3 * PageSize);
  const auto Second32 = Mm->AllocateBelow(PageSize, PF_R | PF_W, false, Top);
  assert(Second32 == First32 - PageSize && Mm->FindFreeBelow(PageSize, Top) == Second32 - PageSize);
  assert(Mm->Borrow(First32, 3 * PageSize, PF_W) && Mm->Borrow(First32, 3 * PageSize, PF_W) != reinterpret_cast<uint8_t*>(First32));
  Bytes = {7, 8};
  assert(Memory.AccessData(First32 + PageSize, Bytes, true).Status == Fault::None);
  assert(Mm->Set(First32, 3 * PageSize, Mm->Unmapped, true));
  assert(Mm->FindFreeBelow(3 * PageSize, Top) == Top - 3 * PageSize); // freed: the same place again
  assert(!Mm->FindFreeBelow(PageSize, Top, Top - PageSize + 1)); // the floor is above the only candidate
  assert(!Mm->FindFreeBelow(Top, Top, 0x10000)); // larger than the space above the floor
  assert(Mm->Set(Second32, PageSize, Mm->Unmapped, true));
  assert(Mm->SavePrivatePages());
  Bytes = {};
  assert(Memory.AccessData(Linked, Bytes, true).Status == Fault::None);
  Mm->RestorePrivatePages();
  assert(Memory.ReadCode(Linked, Bytes).Read == Bytes.size() && Bytes[0] == 91 && Bytes[1] == 92);
  assert(Mm->Set(End, PageSize, Mm->Unmapped, true));
  const auto Read = Memory.AccessData(End - 1, Bytes, false);
  assert(Read.Status == Fault::Unmapped && Read.Address == End);

  // The context may hold the last reference. The pointer is borrowed until
  // dispatch is quiesced, and must be re-resolved after an unmap.
  Mm.reset();
  assert(Arena.IsCommitted(Base, PageSize));
  assert(Memory.ResolveAtomic(Base, 4).Host == Atomic.Host);
}

int main() {
  void* Map = mmap(nullptr, ArenaBytes + G, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
  assert(Map != MAP_FAILED);
  const uint64_t ArenaBase = (reinterpret_cast<uint64_t>(Map) + G - 1) & ~(G - 1);
  HostBackend Backend;
  GuestArena Arena {Backend, ArenaBase, ArenaBytes, 16 * G};
  GuestArena::Current() = &Arena;
  CheckGuestMemory(Arena);
  CheckIndependentFork(Arena);
  CheckForkAddressReuse(Arena);
  CheckStringAcrossBacking(Arena);
  assert(Arena.Committed() == 0);
  {
    GuestAddressSpace Memory {Arena};
    const auto Shared = Memory.Allocate(2 * PageSize, PF_R | PF_W, true);
    assert(Shared);
    const auto KeyAt = [](const GuestAddressSpace& Mm, uint64_t Address) {
      const auto Location = Mm.SharedAt(Address);
      assert(Location);
      return MakeSharedFutexKey(Location->Storage, Location->Offset);
    };
    const auto First = KeyAt(Memory, Shared + 4);
    const auto Second = KeyAt(Memory, Shared + PageSize + 4);
    assert(First != Second);
    {
      const auto Child = Memory.ForkChild();
      assert(First == KeyAt(Child, Shared + 4));
      assert(Second == KeyAt(Child, Shared + PageSize + 4));
    }
    assert(Memory.CanReplace(Shared, PageSize, true));
    Memory.ReplaceSharing(Shared, PageSize, true);
    const auto Replacement = KeyAt(Memory, Shared + 4);
    assert(First != Replacement && Second == KeyAt(Memory, Shared + PageSize + 4));
    assert(Memory.Set(Shared + PageSize, PageSize, Memory.Unmapped, true));
    assert(!Memory.SharedAt(Shared + PageSize + 4));
    uint64_t NewAddress {};
    assert(Memory.Remap(Shared, PageSize, 2 * PageSize, false, false, std::nullopt, NewAddress) ==
           GuestAddressSpace::RemapStatus::Ok);
    assert(NewAddress == Shared && Second != KeyAt(Memory, Shared + PageSize + 4));
    assert(Memory.Set(Shared, 2 * PageSize, Memory.Unmapped, true));
    assert(First.Backing.expired() && Replacement.Backing.expired());
    assert(Memory.AllocateAt(Shared, 2 * PageSize, PF_R | PF_W, true));
    assert(First != KeyAt(Memory, Shared + 4));
  }
  GuestAddressSpace Space {Arena};
  const auto Start = Space.Allocate(5 * PageSize, PF_R | PF_W);
  assert(Start && Start % PageSize == 0);
  assert(Space.Owns(Start, 5 * PageSize));
  assert(!Space.Owns(Start - PageSize, 2 * PageSize));
  assert(!Space.Owns(Start + 4 * PageSize, 2 * PageSize));
  assert(!Space.Set(Start + 1, PageSize, PF_X, true));
  assert(Space.Set(Start + PageSize, 2 * PageSize, PF_R | PF_X, true));
  assert(Space.Query(Start).Size == PageSize);
  assert(Space.Query(Start + PageSize + 1).Flags == (PF_R | PF_X));
  assert(Space.Query(Start + PageSize + 1).Size == 2 * PageSize);
  assert(Space.Set(Start + 2 * PageSize, PageSize, Space.Unmapped, true));
  assert(!Space.Query(Start + 2 * PageSize).Size);
  assert(!Space.IsMapped(Start, 5 * PageSize));
  assert(!Space.Set(Start, 5 * PageSize, PF_R));
  assert(Space.Set(Start + 2 * PageSize, PageSize, PF_W, true));
  assert(Space.IsMapped(Start, 5 * PageSize));
  assert(Space.Set(Start, 5 * PageSize, Space.Unmapped, true));
  assert(!Space.Owns(Start, PageSize));

  const auto Mixed = Space.Allocate(3 * PageSize, 0);
  const auto Middle = Mixed + PageSize;
  assert(Mixed && Space.CanReplace(Middle, PageSize, true));
  assert(Space.Set(Middle, PageSize, PF_R | PF_W, true));
  Space.ChangeAttribute(Middle, PageSize, Space.SharedPage, true);
  assert(!Space.IsShared(Mixed, PageSize) && Space.IsShared(Middle, PageSize));
  assert(Space.IsShared(Middle + 4, sizeof(uint32_t)) && !Space.IsShared(Mixed + 4, sizeof(uint32_t)));
  assert(!Space.IsShared(Middle + PageSize, PageSize));
  assert(Space.Set(Mixed, PageSize, PF_R | PF_W));
  auto* Private = reinterpret_cast<uint8_t*>(Mixed);
  auto* Shared = reinterpret_cast<uint8_t*>(Middle);
  assert(*Shared == 0);
  *Private = 12;
  *Shared = 34;
  assert(Space.SavePrivatePages());
  {
    auto Child = Space.ForkChild();
    assert(!Child.CanReplace(Mixed, PageSize, true) && !Child.CanReplace(Middle, PageSize, false));
    *Private = 56;
    *Shared = 78;
    Child.RestorePrivatePages();
    assert(*Private == 12 && *Shared == 78);
  }
  assert(Space.CanReplace(Middle, PageSize, false));
  assert(Space.Set(Mixed, 3 * PageSize, Space.Unmapped, true));

  alignas(PageSize) static char Image[3 * PageSize];
  const auto Base = reinterpret_cast<uint64_t>(Image);
  Space.Register(Base, 3 * PageSize, PF_R);
  Space.Register(Base + PageSize + 64, 32, PF_R | PF_X);
  assert(!Space.Owns(Base, PageSize));
  assert(Space.Query(Base).Size == PageSize);
  assert(Space.Query(Base + PageSize).Flags == (PF_R | PF_X));
  assert(Space.Query(Base + 2 * PageSize).Start == Base + 2 * PageSize);
  assert(Space.Set(Base + PageSize, PageSize, PF_R));
  assert(Space.Query(Base + PageSize).Flags == PF_R);

  GuestAddressSpace Sender {Arena}, Receiver {Arena};
  auto Backing = std::shared_ptr<void> {std::aligned_alloc(PageSize, PageSize), &std::free};
  assert(Backing);
  const auto SharedFile = reinterpret_cast<uint64_t>(Backing.get());
  assert(Sender.RegisterSharedFile(SharedFile, PageSize, PF_R | PF_W, Backing));
  assert(Sender.HasWritableFileMapping(Backing));
  assert(Sender.AllowsFileMappingWrite(SharedFile, PageSize));
  assert(!Sender.RegisterSharedFile(SharedFile, PageSize, PF_R, Backing));
  assert(Sender.Owns(SharedFile, PageSize) && !Sender.Owns(SharedFile, PageSize, true));
  assert(Receiver.RegisterSharedFile(SharedFile, PageSize, PF_R, Backing, false));
  const auto FileWord = Sender.SharedAt(SharedFile + 4);
  const auto FileAlias = Receiver.SharedAt(SharedFile + 4);
  assert(FileWord && FileAlias && FileWord->Offset == 4);
  assert(MakeSharedFutexKey(FileWord->Storage, FileWord->Offset) == MakeSharedFutexKey(FileAlias->Storage, FileAlias->Offset));
  assert(!Receiver.HasWritableFileMapping(Backing));
  assert(!Receiver.AllowsFileMappingWrite(SharedFile, PageSize));
  assert(Receiver.AllowsFileMappingWrite(SharedFile + PageSize, PageSize));
  auto& SharedFileByte = *reinterpret_cast<char*>(SharedFile);
  SharedFileByte = 'a';
  assert(Sender.SavePrivatePages());
  SharedFileByte = 'b';
  Sender.RestorePrivatePages();
  assert(SharedFileByte == 'b');
  Backing.reset();
  assert(Sender.Set(SharedFile, PageSize, Sender.Unmapped, true));
  assert(Receiver.Query(SharedFile).Size == PageSize && SharedFileByte == 'b');
  assert(Receiver.Set(SharedFile, PageSize, Receiver.Unmapped, true));

  GuestAddressSpace Parent {Arena};
  const auto PrivateVA = Parent.Allocate(PageSize, PF_R | PF_W);
  const auto SharedVA = Parent.Allocate(PageSize, PF_R | PF_W, true);
  assert(PrivateVA && SharedVA);
  auto& PrivateByte = *reinterpret_cast<char*>(PrivateVA);
  auto& SharedByte = *reinterpret_cast<char*>(SharedVA);
  PrivateByte = 'p';
  SharedByte = 's';
  assert(Parent.SavePrivatePages());
  auto Child = Parent;
  PrivateByte = 'c';
  SharedByte = 'X';
  assert(Child.SavePrivatePages());
  Parent.RestorePrivatePages();
  assert(PrivateByte == 'p' && SharedByte == 'X');
  Child.RestorePrivatePages();
  assert(PrivateByte == 'c' && SharedByte == 'X');
  assert(Child.Set(PrivateVA, PageSize, Child.Unmapped, true));
  Parent.RestorePrivatePages();
  assert(PrivateByte == 'p' && !Child.Owns(PrivateVA, PageSize));

  // The arena is committed lazily: PROT_NONE mappings cost nothing.
  {
    GuestAddressSpace Memory {Arena};
    const auto Before = Arena.Committed();
    const auto Reserve = Memory.Allocate(64 * PageSize, 0, false, G);
    assert(Reserve && Arena.Committed() == Before);
    assert(!Memory.IsCommitted(Reserve, PageSize) && !Memory.PageCommitted(Reserve));
    assert(Memory.Available(Reserve, 0) > 0 && Memory.Available(Reserve, PF_R) == 0);
    assert(Memory.IsMapped(Reserve, 64 * PageSize));
    // Never touches the uncommitted pages.
    assert(Memory.SavePrivatePages());
    assert(Memory.SetPages(Reserve + PageSize, 2 * PageSize, PF_R | PF_W, true) == GuestAddressSpace::SetStatus::Ok);
    assert(Arena.Committed() == Before + G);
    assert(Memory.IsCommitted(Reserve + PageSize, 2 * PageSize) && !Memory.PageCommitted(Reserve));
    assert(Memory.Available(Reserve + PageSize, PF_R | PF_W) == 2 * PageSize);
    assert(Memory.Available(Reserve + PageSize + 100, PF_R) == 2 * PageSize - 100);
    assert(Memory.Available(Reserve, PF_R) == 0 && Memory.Available(Reserve + 3 * PageSize, PF_R) == 0);
    *reinterpret_cast<char*>(Reserve + PageSize) = 'q';
    // Discarding returns the page; the next commit reads zero.
    Memory.Discard(Reserve + PageSize, PageSize);
    assert(!Memory.PageCommitted(Reserve + PageSize));
    assert(Memory.SetPages(Reserve + PageSize, PageSize, PF_R | PF_W, true) == GuestAddressSpace::SetStatus::Ok);
    assert(*reinterpret_cast<char*>(Reserve + PageSize) == 0);
    // Unmapping the whole range gives the granule back.
    assert(Memory.SetPages(Reserve, 64 * PageSize, Memory.Unmapped, true) == GuestAddressSpace::SetStatus::Ok);
    assert(Arena.Committed() == Before && !Memory.IsMapped(Reserve, PageSize));
  }

  // A failed commit changes nothing and Available stays zero.
  {
    HostBackend Small;
    GuestArena Tiny {Small, ArenaBase + 100 * G, 20 * G, G};
    GuestAddressSpace Memory {Tiny};
    assert(!Memory.Allocate(2 * G, PF_R | PF_W));
    const auto Reserve = Memory.Allocate(4 * G, 0, false, G);
    assert(Reserve);
    assert(Memory.SetPages(Reserve, 2 * G, PF_R | PF_W, true) == GuestAddressSpace::SetStatus::NoMemory);
    assert(Memory.Query(Reserve).Flags == 0 && Memory.Available(Reserve, PF_R) == 0 && Tiny.Committed() == 0);
    assert(Memory.SetPages(Reserve, PageSize, PF_R, true) == GuestAddressSpace::SetStatus::Ok);
    assert(Memory.Available(Reserve, PF_R) == PageSize);
    assert(Memory.MaxMapping() == G);
  }

  // Adjacent mappings with equal protection read as one run.
  {
    GuestAddressSpace Memory {Arena};
    const auto A = Memory.Allocate(2 * PageSize, PF_R | PF_W);
    assert(Memory.Allocate(2 * PageSize, PF_R | PF_W) == A + 2 * PageSize);
    assert(Memory.Query(A).Size == 4 * PageSize && Memory.Available(A + PageSize, PF_R) == 3 * PageSize);
    assert(Memory.Query(A + 3 * PageSize).Start == A);
    assert(Memory.Set(A + 2 * PageSize, PageSize, PF_R, true));
    assert(Memory.Query(A).Size == 2 * PageSize && Memory.Query(A + 3 * PageSize).Start == A + 3 * PageSize && Memory.Query(A + 2 * PageSize).Size == PageSize);
  }

  // Fork views: private pages save only when committed; the saved copy is
  // independent; DONTFORK pages vanish and WIPEONFORK pages read zero.
  {
    GuestAddressSpace Parent2 {Arena};
    const auto A = Parent2.Allocate(6 * PageSize, PF_R | PF_W);
    std::memset(reinterpret_cast<void*>(A), 'a', 6 * PageSize);
    assert(Parent2.ChangeAttribute(A + PageSize, PageSize, GuestAddressSpace::DontFork, true) == 1);
    assert(Parent2.ChangeAttribute(A + 2 * PageSize, PageSize, GuestAddressSpace::WipeOnFork, true) == 1);
    assert(Parent2.ChangeAttribute(A + 2 * PageSize, PageSize, GuestAddressSpace::WipeOnFork, true) == 0);
    assert(Parent2.AllHave(A + 2 * PageSize, PageSize, GuestAddressSpace::WipeOnFork));
    assert(!Parent2.AllHave(A, 3 * PageSize, GuestAddressSpace::WipeOnFork) && Parent2.AnyHave(A, 3 * PageSize, GuestAddressSpace::DontFork));
    Parent2.ChangeAttribute(A, 4 * PageSize, GuestAddressSpace::Locked, true);
    assert(Parent2.LockedBytes() == 4 * PageSize);
    assert(Parent2.SavePrivatePages());
    auto Kid = Parent2.ForkChild();
    assert(Kid.LockedBytes() == 0 && Parent2.LockedBytes() == 4 * PageSize);
    assert(!Kid.IsMapped(A + PageSize, PageSize) && Kid.IsMapped(A, PageSize) && Kid.IsMapped(A + 2 * PageSize, PageSize));
    // The child cannot give back pages the parent still holds.
    const auto Held = Arena.Committed();
    assert(Kid.Set(A, 6 * PageSize, Kid.Unmapped, true) && Arena.IsCommitted(A, 6 * PageSize) && Arena.Committed() == Held);
    std::memset(reinterpret_cast<void*>(A), 'b', 6 * PageSize);
    Parent2.RestorePrivatePages();
    assert(*reinterpret_cast<char*>(A) == 'a');
    // process_vm access to a non-resident view reads and writes its saved copy.
    GuestAddressSpace Sleeper {Arena};
    const auto S = Sleeper.Allocate(3 * PageSize, PF_R | PF_W);
    std::memset(reinterpret_cast<void*>(S), 's', 3 * PageSize);
    assert(Sleeper.SavePrivatePages());
    auto Twin = Sleeper.ForkChild();
    std::memset(reinterpret_cast<void*>(S), 'x', 3 * PageSize);
    char Buffer[16] {};
    assert(Sleeper.CopyFromProcess(S + 5, Buffer, 4, false) == 4 && Buffer[0] == 's');
    assert(Sleeper.CopyFromProcess(S + 5, Buffer, 4, true) == 4 && Buffer[0] == 'x');
    assert(Twin.CopyToProcess(S + 3 * PageSize - 2, "wxyz", 4, false) == 2);
    assert(Twin.CopyFromProcess(S + 3 * PageSize - 4, Buffer, 4, false) == 4 && Buffer[2] == 'w');
    // The write went to the twin's private copy only.
    assert(Sleeper.CopyFromProcess(S + 3 * PageSize - 2, Buffer, 2, false) == 2 && Buffer[0] == 's');
    assert(Sleeper.CopyFromProcess(S + 3 * PageSize, Buffer, 2, true) == 0);
  }

  // A compat mapping moves to another guest address backed by the high arena.
  {
    GuestAddressSpace Memory {Arena};
    constexpr uint64_t Ceiling = 0xF7FFE000;
    const auto Old = Memory.AllocateBelow(PageSize, PF_R | PF_W, false, Ceiling);
    assert(Old == Ceiling - PageSize);
    *Memory.Borrow(Old, 1, PF_W) = 42;
    uint64_t Moved {};
    using Status = GuestAddressSpace::RemapStatus;
    assert(Memory.Remap(Old, PageSize, 2 * PageSize, false, false, std::nullopt, Moved, Ceiling) == Status::NoMemory);
    assert(Memory.Remap(Old, PageSize, 2 * PageSize, true, false, std::nullopt, Moved, Ceiling) == Status::Ok);
    assert(Moved != Old && Moved + 2 * PageSize <= Ceiling && *Memory.Borrow(Moved, 1, PF_R) == 42);
    constexpr uint64_t Fixed = 0x60000000;
    uint64_t Result {};
    assert(Memory.Remap(Moved, 2 * PageSize, PageSize, true, false, Fixed, Result, Ceiling) == Status::Ok);
    assert(Result == Fixed && *Memory.Borrow(Fixed, 1, PF_R) == 42);
    assert(Memory.Remap(Fixed, PageSize, 2 * PageSize, false, false, std::nullopt, Result, Ceiling) == Status::Ok);
    assert(Result == Fixed && Memory.IsMapped(Fixed + PageSize, PageSize));
  }

  // mremap.
  {
    GuestAddressSpace Memory {Arena};
    uint64_t New {};
    const auto A = Memory.Allocate(4 * PageSize, PF_R | PF_W);
    for (size_t Page = 0; Page < 4; ++Page) std::memset(reinterpret_cast<void*>(A + Page * PageSize), '1' + Page, PageSize);
    using Status = GuestAddressSpace::RemapStatus;
    assert(Memory.Remap(A + PageSize, 8 * PageSize, 8 * PageSize, true, false, std::nullopt, New) == Status::Fault);
    assert(Memory.Remap(A, 4 * PageSize, 2 * PageSize, false, false, std::nullopt, New) == Status::Ok && New == A);
    assert(!Memory.IsMapped(A + 2 * PageSize, PageSize));
    // Grow back in place: the reservation still holds the pages.
    assert(Memory.Remap(A, 2 * PageSize, 4 * PageSize, false, false, std::nullopt, New) == Status::Ok && New == A);
    assert(*reinterpret_cast<char*>(A + 3 * PageSize) == 0 && *reinterpret_cast<char*>(A) == '1');
    // Grow beyond the reservation: extend into free address space.
    assert(Memory.Remap(A, 4 * PageSize, 6 * PageSize, false, false, std::nullopt, New) == Status::Ok && New == A);
    assert(Memory.Query(A).Size == 6 * PageSize);
    // Blocked growth moves with MAYMOVE only.
    assert(Arena.ReserveAt(A + 6 * PageSize, PageSize));
    assert(Memory.Remap(A, 6 * PageSize, 8 * PageSize, false, false, std::nullopt, New) == Status::NoMemory);
    assert(Memory.Remap(A, 6 * PageSize, 8 * PageSize, true, false, std::nullopt, New) == Status::Ok && New != A);
    assert(*reinterpret_cast<char*>(New) == '1' && *reinterpret_cast<char*>(New + PageSize) == '2' && Memory.Available(New, PF_R) == 8 * PageSize);
    assert(!Memory.IsMapped(A, PageSize));
    // DONTUNMAP leaves a zero-filled mapping behind.
    const auto B = Memory.Allocate(2 * PageSize, PF_R | PF_W);
    std::memset(reinterpret_cast<void*>(B), 'm', 2 * PageSize);
    assert(Memory.Remap(B, 2 * PageSize, 2 * PageSize, true, true, std::nullopt, New) == Status::Ok && New != B);
    assert(*reinterpret_cast<char*>(New) == 'm' && *reinterpret_cast<char*>(B) == 0 && Memory.IsMapped(B, 2 * PageSize));
    // Shared mappings shrink in place but never move.
    const auto Shared = Memory.Allocate(2 * PageSize, PF_R | PF_W, true, G);
    assert(Arena.ReserveAt(Shared + 2 * PageSize, PageSize));
    assert(Memory.Remap(Shared, 2 * PageSize, 4 * PageSize, true, false, std::nullopt, New) == Status::NoMemory);
    assert(Memory.Remap(Shared, 2 * PageSize, PageSize, true, false, std::nullopt, New) == Status::Ok && New == Shared);
    // MREMAP_FIXED moves onto owned address space.
    const auto Dest = Memory.Allocate(2 * PageSize, 0);
    assert(Memory.Remap(B, 2 * PageSize, 2 * PageSize, true, false, Dest, New) == Status::Ok && New == Dest);
    assert(*reinterpret_cast<char*>(Dest) == 0 && Memory.Available(Dest, PF_W) == 2 * PageSize);
    // MREMAP_FIXED onto free arena address space claims it.
    const auto Free = Arena.Reserve(4 * PageSize, G);
    assert(Free && Arena.Release(Free, 4 * PageSize));
    std::memset(reinterpret_cast<void*>(Dest), 'f', PageSize);
    assert(Memory.Remap(Dest, 2 * PageSize, 2 * PageSize, true, false, Free, New) == Status::Ok && New == Free);
    assert(*reinterpret_cast<char*>(Free) == 'f' && Memory.Available(Free, PF_W) == 2 * PageSize && !Memory.IsMapped(Dest, PageSize));
    // An overlapping FIXED target is EINVAL before anything else.
    assert(Memory.Remap(Free, 2 * PageSize, 2 * PageSize, true, false, Free + PageSize, New) == Status::Invalid);
    // MREMAP_DONTUNMAP of a shared mapping is EINVAL (Linux 7.3).
    assert(Memory.Remap(Shared, PageSize, PageSize, true, true, std::nullopt, New) == Status::Invalid);
  }

  // brk-style reservation: pages start unmapped, the region survives being
  // emptied, and pages inside it can be mapped and unmapped again.
  {
    GuestAddressSpace Memory {Arena};
    const auto Heap = Memory.ReserveUnmapped(64 * PageSize);
    assert(Heap && Memory.Owns(Heap, 64 * PageSize) && !Memory.AnyMapped(Heap, 64 * PageSize));
    assert(Memory.MappedBytes() == 0 && Memory.Available(Heap, PF_R) == 0);
    assert(Memory.SetPages(Heap, 2 * PageSize, PF_R | PF_W, true) == GuestAddressSpace::SetStatus::Ok);
    assert(Memory.MappedBytes() == 2 * PageSize && Memory.Available(Heap, PF_W) == 2 * PageSize);
    std::memset(reinterpret_cast<void*>(Heap), 'h', 2 * PageSize);
    assert(Memory.Set(Heap, 2 * PageSize, GuestAddressSpace::Unmapped, true));
    assert(Memory.Owns(Heap, 64 * PageSize) && Memory.MappedBytes() == 0);
    assert(Memory.SetPages(Heap, PageSize, PF_R | PF_W, true) == GuestAddressSpace::SetStatus::Ok);
    assert(*reinterpret_cast<char*>(Heap) == 0);
    // MappedRuns skips holes.
    assert(Memory.SetPages(Heap + 3 * PageSize, 2 * PageSize, PF_R, true) == GuestAddressSpace::SetStatus::Ok);
    const auto Runs = Memory.MappedRuns(Heap, 64 * PageSize);
    assert(Runs.size() == 2 && Runs[0].first == Heap && Runs[0].second == PageSize);
    assert(Runs[1].first == Heap + 3 * PageSize && Runs[1].second == 2 * PageSize);
    assert(Memory.MappedRuns(Heap + PageSize, 2 * PageSize).empty());
  }

  {
    GuestAddressSpace Memory {Arena};
    const auto Before = Arena.Committed();
    const auto Reservation = Memory.Allocate(3 * G, 0, true);
    assert(Reservation && Arena.Committed() == Before);
    Memory.MarkDeferredSharedFile(Reservation, true);
    const auto Target = Reservation + G;
    GuestAddressSpace Backing {Arena};
    const auto Host = Backing.Allocate(2 * PageSize, PF_R | PF_W);
    const auto Storage = Backing.StorageAt(Host);
    assert(Storage && Host != Target);
    assert(Memory.ReplaceWithSharedFile(Target, PageSize, PF_R | PF_W, Storage, true, Host));
    assert(Memory.Borrow(Target, PageSize, PF_W) == reinterpret_cast<uint8_t*>(Host));
    assert(Memory.ReplaceWithSharedFile(Target, 2 * PageSize, PF_R | PF_W, Storage, true, Host));
    *Memory.Borrow(Target + PageSize, 1, PF_W) = 42;
    assert(*Backing.Borrow(Host + PageSize, 1, PF_R) == 42);
    assert(Memory.IsMapped(Reservation, 3 * G) && !Memory.PageCommitted(Reservation));
    assert(!Memory.PageCommitted(Target + 2 * PageSize));
    assert(Memory.Set(Reservation, 3 * G, GuestAddressSpace::Unmapped, true));
    assert(!Memory.AnyMapped(Reservation, 3 * G));
  }
}
