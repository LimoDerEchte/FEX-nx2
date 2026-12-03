// SPDX-License-Identifier: MIT
#include "GuestMemoryView.h"
#include "GuestAddressSpace.h"

#include <bit>
#include <cstring>

namespace Switch2Guest {
namespace {
constexpr uint8_t Protection = PF_R | PF_W | PF_X;
}

GuestMemoryView::Backing GuestMemoryView::Backing::Reserve(GuestArena& Arena, size_t Size, size_t Alignment) {
  if (!Size || Size % PageSize || !std::has_single_bit(Alignment) || Alignment > Arena.VirtualSize()) return {};
  const auto Base = Arena.Reserve(Size, Alignment);
  if (!Base) return {};
  return {{reinterpret_cast<void*>(Base), [&Arena, Base, Size](void*) { Arena.Release(Base, Size); }}, Size, &Arena};
}

bool GuestMemoryView::ValidRange(uint64_t Start, size_t Size) {
  return Start >= PageSize && Start < UserLimit && Size && Size <= UserLimit - Start;
}

bool GuestMemoryView::ValidPages(uint64_t Start, size_t Size) {
  return ValidRange(Start, Size) && Start % PageSize == 0 && Size % PageSize == 0;
}

GuestMemoryView::Table::const_iterator GuestMemoryView::Find(uint64_t Address) const {
  auto It = Mappings.upper_bound(Address);
  if (It == Mappings.begin()) return Mappings.end();
  --It;
  return Address < It->second.End ? It : Mappings.end();
}

GuestMemoryView::Table::iterator GuestMemoryView::Split(uint64_t Address) {
  auto After = Mappings.lower_bound(Address);
  if (After == Mappings.begin() || (After != Mappings.end() && After->first == Address)) return After;
  auto Before = std::prev(After);
  if (Before->second.End <= Address) return After;
  auto Right = Before->second;
  Right.Offset += Address - Before->first;
  Before->second.End = Address;
  return Mappings.emplace_hint(After, Address, std::move(Right));
}

bool GuestMemoryView::CanMap(uint64_t Start, size_t Size, uint8_t Flags) const {
  if (!ValidPages(Start, Size) || (Flags & ~Protection)) return false;
  const auto Next = Mappings.lower_bound(Start);
  return (Next == Mappings.end() || Next->first >= Start + Size) &&
         (Next == Mappings.begin() || std::prev(Next)->second.End <= Start);
}

bool GuestMemoryView::Map(uint64_t Start, size_t Size, uint8_t Flags, const Backing& Object, size_t Offset, Kind Type,
                          ForkPolicy Policy) {
  if (!CanMap(Start, Size, Flags) || !Object.Storage || Object.Base() % PageSize || Offset % PageSize ||
      Size > Object.Size || Offset > Object.Size - Size || Object.Size > UINT64_MAX - Object.Base()) return false;
  Mappings.emplace(Start, Mapping {Start + Size, Object, Offset, Flags, Type, Policy});
  return true;
}

bool GuestMemoryView::ReserveWindow() {
  if (!Window.Storage) Window = Backing::Reserve(Arena, WindowEnd, GuestArena::Granule);
  return bool(Window.Storage);
}

bool GuestMemoryView::MapPrivate(uint64_t Start, size_t Size, uint8_t Flags, ForkPolicy Policy) {
  if (!CanMap(Start, Size, Flags)) return false;
  if (Start < WindowEnd) {
    return Size <= WindowEnd - Start && ReserveWindow() && Map(Start, Size, Flags, Window, Start, Kind::Private, Policy);
  }
  return Map(Start, Size, Flags, Backing::Reserve(Arena, Size), 0, Kind::Private, Policy);
}

bool GuestMemoryView::MapShared(uint64_t Start, size_t Size, uint8_t Flags, const Backing& Object, size_t Offset, ForkPolicy Policy) {
  return Policy != ForkPolicy::Wipe && Map(Start, Size, Flags, Object, Offset, Kind::Shared, Policy);
}

bool GuestMemoryView::MapIdentity(const Backing& Object, size_t Offset, size_t Size, uint8_t Flags, ForkPolicy Policy) {
  return Offset <= UINT64_MAX - Object.Base() && Object.Base() + Offset >= WindowEnd &&
         Map(Object.Base() + Offset, Size, Flags, Object, Offset, Kind::Identity, Policy);
}

bool GuestMemoryView::Commit(uint64_t Start, size_t Size) {
  if (!ValidRange(Start, Size)) return false;
  const auto It = Find(Start);
  if (It == Mappings.end() || Size > It->second.End - Start) return false;
  const auto& Range = It->second;
  return !Range.Object.Arena || Range.Object.Arena->Commit(Range.Host(Start, It->first), Size);
}

bool GuestMemoryView::Protect(uint64_t Start, size_t Size, uint8_t Flags) {
  if (!ValidPages(Start, Size) || (Flags & ~Protection)) return false;
  const auto End = Start + Size;
  // Validate the whole operation before changing permissions.
  for (auto At = Start; At < End;) {
    const auto It = Find(At);
    if (It == Mappings.end()) return false;
    At = It->second.End;
  }
  const auto Stop = Split(End);
  for (auto It = Split(Start); It != Stop; ++It) It->second.Flags = Flags;
  return true;
}

bool GuestMemoryView::Unmap(uint64_t Start, size_t Size) {
  if (!ValidPages(Start, Size)) return false;
  const auto Stop = Split(Start + Size);
  for (auto It = Split(Start); It != Stop;) {
    const auto& Range = It->second;
    if (Range.Type == Kind::Private) Arena.Decommit(Range.Host(It->first, It->first), Range.End - It->first);
    It = Mappings.erase(It);
  }
  return true;
}

std::optional<GuestMemoryView::Range> GuestMemoryView::Lookup(uint64_t Address) const {
  const auto It = Find(Address);
  if (It == Mappings.end()) return std::nullopt;
  return Range {It->first, It->second.End, It->second.Flags};
}

uint64_t GuestMemoryView::FindFreeBelow(size_t Size, uint64_t Ceiling, uint64_t Floor) const {
  Size = (Size + PageSize - 1) & ~(PageSize - 1);
  Ceiling &= ~(PageSize - 1);
  if (!Size || Size > Ceiling || Ceiling - Size < Floor) return 0;
  uint64_t Start = Ceiling - Size;
  while (Start >= Floor) {
    // The last mapping that starts below the end of the candidate blocks it when it reaches past Start.
    auto Blocker = Mappings.lower_bound(Start + Size);
    if (Blocker == Mappings.begin()) return Start;
    --Blocker;
    if (Blocker->second.End <= Start) return Start;
    if (Blocker->first < Size || Blocker->first - Size < Floor) return 0;
    Start = (Blocker->first - Size) & ~(PageSize - 1);
  }
  return 0;
}

uint8_t* GuestMemoryView::Translate(uint64_t Start, size_t Size, uint8_t Need) const {
  if (!ValidRange(Start, Size) || !Need || (Need & ~Protection)) return nullptr;
  auto It = Find(Start);
  if (It == Mappings.end()) return nullptr;
  const auto Host = It->second.Host(Start, It->first);
  const auto& Storage = It->second.Object.Storage;
  const auto End = Start + Size;
  for (auto At = Start; At < End; ++It) {
    if (It == Mappings.end() || It->first > At) return nullptr;
    const auto& Range = It->second;
    const auto Stop = std::min(End, Range.End);
    const auto Here = Range.Host(At, It->first);
    if ((Range.Flags & Need) != Need || Here != Host + (At - Start) || Range.Object.Storage != Storage ||
        !Range.Resident(Here, Stop - At)) return nullptr;
    At = Stop;
  }
  return reinterpret_cast<uint8_t*>(Host);
}

GuestMemoryView::CodeResult GuestMemoryView::ReadCode(uint64_t Address, std::span<uint8_t> Bytes) {
  size_t Read = 0;
  while (!Bytes.empty()) {
    const auto Range = Lookup(Address);
    if (!Range) return {Read, Fault::Unmapped};
    if (!(Range->Flags & PF_X)) return {Read, Fault::Protection};
    // A commitment failure on the next page must preserve this page's readable prefix.
    const auto Count = std::min(Bytes.size(), PageSize - size_t(Address % PageSize));
    if (!Commit(Address, Count)) return {Read, Fault::Backing};
    auto* Host = Translate(Address, Count, PF_X);
    if (!Host) return {Read, Fault::Backing};
    std::memcpy(Bytes.data(), Host, Count);
    Bytes = Bytes.subspan(Count);
    Address += Count;
    Read += Count;
  }
  return {Read, Fault::None};
}

GuestMemoryView::AccessResult GuestMemoryView::PrepareAccess(uint64_t Start, size_t Size, uint8_t Need) {
  if (!ValidRange(Start, Size)) return {Fault::Unmapped, Start};
  const auto End = Start + Size;
  for (auto At = Start; At < End;) {
    const auto Range = Lookup(At);
    if (!Range) return {Fault::Unmapped, At};
    if ((Range->Flags & Need) != Need) return {Fault::Protection, At};
    const auto Stop = std::min(End, Range->End);
    if (!Commit(At, Stop - At)) return {Fault::Backing, At};
    At = Stop;
  }
  return {Fault::None, 0};
}

GuestMemoryView::AccessResult GuestMemoryView::AccessData(uint64_t Address, std::span<uint8_t> Bytes, bool Write) {
  const uint8_t Need = Write ? PF_W : PF_R;
  auto Prepared = PrepareAccess(Address, Bytes.size(), Need);
  if (Prepared.Status != Fault::None) return Prepared;
  while (!Bytes.empty()) {
    const auto Count = std::min(Bytes.size(), size_t(Lookup(Address)->End - Address));
    auto* Host = Translate(Address, Count, Need);
    if (Write) {
      std::memcpy(Host, Bytes.data(), Count);
    } else {
      std::memcpy(Bytes.data(), Host, Count);
    }
    Bytes = Bytes.subspan(Count);
    Address += Count;
  }
  return Prepared;
}

GuestMemoryView::AtomicResult GuestMemoryView::ResolveAtomic(uint64_t Address, size_t Size) {
  auto Prepared = PrepareAccess(Address, Size, PF_R | PF_W);
  if (Prepared.Status != Fault::None) return {nullptr, Prepared};
  auto* Host = Translate(Address, Size, PF_R | PF_W);
  return {Host, Host ? Prepared : AccessResult {Fault::Unsupported, Address}};
}

std::optional<uint64_t> GuestMemoryView::Reverse(uint64_t Host) const {
  std::optional<uint64_t> Guest;
  for (const auto& [Start, Range] : Mappings) {
    const auto Base = Range.Host(Start, Start);
    if (Host < Base || Host - Base >= Range.End - Start || !Range.Resident(Host, 1)) continue;
    if (Guest) return std::nullopt;
    Guest = Start + (Host - Base);
  }
  return Guest;
}

std::optional<GuestMemoryView::SharedLocation> GuestMemoryView::SharedAt(uint64_t Address) const {
  const auto It = Find(Address);
  if (It == Mappings.end() || It->second.Type != Kind::Shared) return std::nullopt;
  return SharedLocation {It->second.Object.Storage, It->second.Offset + (Address - It->first)};
}

bool GuestMemoryView::InstallImage(GuestAddressSpace& Destination) {
  if (Mappings.empty() || Destination.GetArena() != &Arena) return false;
  for (const auto& [Start, Range] : Mappings) {
    if (Range.Type == Kind::Shared || Destination.AnyMapped(Start, Range.End - Start)) return false;
  }

  auto Candidate = Destination;
  for (const auto& [Start, Range] : Mappings) {
    const auto Cap = Range.End - Start;
    if (!Commit(Start, Cap)) return false;
    const std::shared_ptr<void> Backing {Range.Object.Storage, reinterpret_cast<void*>(Range.Host(Start, Start))};
    if (!Candidate.RegisterImageBacking(Start, Cap, Range.Flags, Backing)) return false;
  }
  Destination = std::move(Candidate);
  Mappings.clear();
  Window = {};
  return true;
}

std::unique_ptr<GuestMemoryView> GuestMemoryView::ForkChild() const {
  auto Child = std::make_unique<GuestMemoryView>(Arena);
  if (Window.Storage && !Child->ReserveWindow()) return nullptr;
  for (const auto& [Start, Range] : Mappings) {
    if (Range.Policy == ForkPolicy::DontFork) continue;
    const auto Size = Range.End - Start;
    if (Range.Type == Kind::Shared) {
      if (!Child->MapShared(Start, Size, Range.Flags, Range.Object, Range.Offset, Range.Policy)) return nullptr;
      continue;
    }
    if (!Child->MapPrivate(Start, Size, Range.Flags, Range.Policy)) return nullptr;
    if (Range.Policy == ForkPolicy::Wipe) continue;
    const auto& Copy = Child->Mappings.find(Start)->second;
    for (auto At = Start; At < Range.End;) {
      if (!Range.Resident(Range.Host(At, Start), PageSize)) {
        At += PageSize;
        continue;
      }
      const auto First = At;
      do {
        At += PageSize;
      } while (At < Range.End && Range.Resident(Range.Host(At, Start), PageSize));
      if (!Child->Commit(First, At - First)) return nullptr;
      std::memcpy(reinterpret_cast<void*>(Copy.Host(First, Start)), reinterpret_cast<const void*>(Range.Host(First, Start)), At - First);
    }
  }
  return Child;
}
} // namespace Switch2Guest
