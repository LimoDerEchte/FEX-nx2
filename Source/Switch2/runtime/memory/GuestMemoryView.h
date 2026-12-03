// SPDX-License-Identifier: MIT
#pragma once

#include "GuestArena.h"

#include <FEXCore/Core/GuestMemory.h>

#include <elf.h>
#include <optional>

namespace Switch2Guest {
class GuestAddressSpace;
// One guest mm. Callers serialize access to arena metadata and quiesce users before
// moving or freeing backing. Guest ranges and host storage have separate lifetimes.
class GuestMemoryView final : public FEXCore::Core::GuestMemory {
public:
  static constexpr uint64_t WindowEnd = 128ULL << 20;
  static constexpr uint64_t UserLimit = 1ULL << 47;

  enum class ForkPolicy { Copy, DontFork, Wipe };
  struct Backing {
    std::shared_ptr<void> Storage;
    size_t Size {};
    GuestArena* Arena {}; // null for resident storage owned outside the arena

    uint64_t Base() const { return reinterpret_cast<uint64_t>(Storage.get()); }
    static Backing Reserve(GuestArena& Arena, size_t Size, size_t Alignment = PageSize);
  };
  struct Range {
    uint64_t Start;
    uint64_t End;
    uint8_t Flags;
  };
  struct SharedLocation {
    std::shared_ptr<void> Storage;
    size_t Offset;
  };

  explicit GuestMemoryView(GuestArena& Arena) : Arena {Arena} {}
  GuestMemoryView(const GuestMemoryView&) = delete;
  GuestMemoryView& operator=(const GuestMemoryView&) = delete;

  // MapPrivate reserves the low-window backing on the first low mapping.
  // New private and shared arena pages can remain uncommitted until explicitly used.
  bool MapPrivate(uint64_t Start, size_t Size, uint8_t Flags, ForkPolicy Policy = ForkPolicy::Copy);
  bool MapShared(uint64_t Start, size_t Size, uint8_t Flags, const Backing& Object, size_t Offset = 0,
                 ForkPolicy Policy = ForkPolicy::Copy);
  // Only pass storage already owned by this mm. No guest-supplied address can register identity backing.
  bool MapIdentity(const Backing& Object, size_t Offset, size_t Size, uint8_t Flags, ForkPolicy Policy = ForkPolicy::Copy);
  bool Commit(uint64_t Start, size_t Size);
  bool Protect(uint64_t Start, size_t Size, uint8_t Flags);
  bool Unmap(uint64_t Start, size_t Size);

  std::optional<Range> Lookup(uint64_t Address) const;
  // The highest page-aligned free guest range of Size bytes that ends at or below Ceiling and starts at or above Floor
  // (how Linux places a mapping without a hint: top-down); 0 when none fits.
  uint64_t FindFreeBelow(size_t Size, uint64_t Ceiling, uint64_t Floor) const;
  // A direct access needs all bytes resident, correctly protected and contiguous
  // within one backing object. Returned pointers are valid while the mapping stays stable.
  uint8_t* Translate(uint64_t Start, size_t Size, uint8_t Need) const;
  CodeResult ReadCode(uint64_t Address, std::span<uint8_t> Bytes) override;
  AccessResult AccessData(uint64_t Address, std::span<uint8_t> Bytes, bool Write) override;
  AtomicResult ResolveAtomic(uint64_t Address, size_t Size) override;
  // Reports a guest fault address only when this view has a unique resident alias.
  std::optional<uint64_t> Reverse(uint64_t Host) const;
  std::optional<SharedLocation> SharedAt(uint64_t Address) const;

  // Threads of an mm use this same view. A fork from a quiesced parent builds
  // a separate view before publication. Exec can discard a candidate without
  // disturbing the current view. Exit releases its private and shared references.
  std::unique_ptr<GuestMemoryView> ForkChild() const;

  // Transfer an unpublished ELF view into the runtime's region table.
  bool InstallImage(GuestAddressSpace& Destination);

private:
  enum class Kind { Private, Shared, Identity };
  struct Mapping {
    uint64_t End;
    Backing Object;
    size_t Offset;
    uint8_t Flags;
    Kind Type;
    ForkPolicy Policy;

    uint64_t Host(uint64_t Guest, uint64_t Start) const { return Object.Base() + Offset + (Guest - Start); }
    bool Resident(uint64_t Host, size_t Size) const { return !Object.Arena || Object.Arena->IsCommitted(Host, Size); }
  };
  using Table = std::map<uint64_t, Mapping>;

  static bool ValidRange(uint64_t Start, size_t Size);
  static bool ValidPages(uint64_t Start, size_t Size);
  Table::const_iterator Find(uint64_t Address) const;
  Table::iterator Split(uint64_t Address);
  bool CanMap(uint64_t Start, size_t Size, uint8_t Flags) const;
  bool Map(uint64_t Start, size_t Size, uint8_t Flags, const Backing& Object, size_t Offset, Kind Type, ForkPolicy Policy);
  bool ReserveWindow();
  AccessResult PrepareAccess(uint64_t Start, size_t Size, uint8_t Need);

  GuestArena& Arena;
  Backing Window;
  Table Mappings;
};
} // namespace Switch2Guest
