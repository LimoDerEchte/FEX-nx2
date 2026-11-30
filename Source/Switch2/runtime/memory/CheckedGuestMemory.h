// SPDX-License-Identifier: MIT
#pragma once

#include "GuestAddressSpace.h"

#include <FEXCore/Core/CoreState.h>
#include <FEXCore/Core/GuestMemory.h>

#include <bit>

namespace Switch2Guest {
// The context retains the mm. Its runtime must keep the view resident and stop
// JIT users before changing mappings or releasing backing, including while an
// atomic instruction uses a pointer returned here.
class CheckedGuestMemory final : public FEXCore::Core::GuestMemory {
public:
  explicit CheckedGuestMemory(std::shared_ptr<const GuestAddressSpace> Memory)
    : Memory {std::move(Memory)} {}

  bool ReturnSynchronousFaults() const override { return true; }
  bool CacheDataPages() const override { return true; }

  DataPage LookupDataPage(uint64_t Address) override {
    static_assert(PageSize == (1U << FEXCore::Core::CpuStateFrame::GuestPageShift));
    if (Address < PageSize || Address >= UserLimit) return {};
    const auto Top = Memory->TopIndex(Address);
    if (Top == GuestAddressSpace::NoRegion) return {};
    const auto& Region = Memory->Regions[Top];
    const auto Flags = Region.Pages[(Address - Region.Base) / PageSize];
    if ((Flags & GuestAddressSpace::Unmapped) || !GuestAddressSpace::Resident_(Region, Flags)) return {};
    return {reinterpret_cast<const uint8_t*>(Region.Host(Address)), bool(Flags & PF_R), bool(Flags & PF_W)};
  }

  bool RequiresCodeValidation(uint64_t Address, size_t Size) const override {
    const auto End = Address + Size;
    for (auto Here = Address; Here < End; Here = (Here | (PageSize - 1)) + 1) {
      const auto Top = Memory->TopIndex(Here);
      if (Top == GuestAddressSpace::NoRegion) return true;
      const auto& Region = Memory->Regions[Top];
      const auto Flags = Region.Pages[(Here - Region.Base) / PageSize];
      if (!(Flags & PF_X) || Flags & (PF_W | GuestAddressSpace::Unmapped | GuestAddressSpace::SharedPage) ||
          !GuestAddressSpace::Resident_(Region, Flags)) return true;
    }
    return false;
  }

  const uint8_t* DirectCode(uint64_t Address, size_t Size) override {
    if (Size > PageSize - Address % PageSize || CheckPage(Address, PF_X) != Fault::None ||
        Memory->IsShared(Address, Size)) return nullptr;
    return Memory->Access(Address, Size, PF_X, true);
  }

  CodeResult ReadCode(uint64_t Address, std::span<uint8_t> Bytes) override {
    size_t Done {};
    while (Done < Bytes.size()) {
      const auto Here = Address + Done;
      if (const auto Status = CheckPage(Here, PF_X); Status != Fault::None) return {Done, Status};
      const auto Count = std::min(Bytes.size() - Done, PageSize - Here % PageSize);
      std::memcpy(Bytes.data() + Done, Memory->Access(Here, Count, PF_X, true), Count);
      Done += Count;
    }
    return {Done, Fault::None};
  }

  AccessResult AccessData(uint64_t Address, std::span<uint8_t> Bytes, bool Write) override {
    const auto Result = CheckRange(Address, Bytes.size(), Write ? PF_W : PF_R);
    if (Result.Status != Fault::None) return Result;
    const auto Need = Write ? PF_W : PF_R;
    if (Bytes.size() && Bytes.size() <= sizeof(uint64_t) && std::has_single_bit(Bytes.size()) &&
        Address % Bytes.size() == 0) {
      auto* Host = const_cast<uint8_t*>(Memory->Access(Address, Bytes.size(), Need, true));
      switch (Bytes.size()) {
      case 1: Scalar<uint8_t>(Host, Bytes.data(), Write); break;
      case 2: Scalar<uint16_t>(Host, Bytes.data(), Write); break;
      case 4: Scalar<uint32_t>(Host, Bytes.data(), Write); break;
      case 8: Scalar<uint64_t>(Host, Bytes.data(), Write); break;
      }
      return Result;
    }
    for (size_t Done = 0; Done < Bytes.size();) {
      const auto Here = Address + Done;
      const auto Count = std::min(Bytes.size() - Done, PageSize - Here % PageSize);
      auto* Host = const_cast<uint8_t*>(Memory->Access(Here, Count, Need, true));
      if (Write) std::memcpy(Host, Bytes.data() + Done, Count);
      else std::memcpy(Bytes.data() + Done, Host, Count);
      Done += Count;
    }
    return Result;
  }

  AtomicResult ResolveAtomic(uint64_t Address, size_t Size) override {
    const auto Result = CheckRange(Address, Size, PF_R | PF_W);
    if (Result.Status != Fault::None) return {nullptr, Result};
    // shortcut: host atomics require natural alignment, add split-lock emulation before general checked execution
    if (!std::has_single_bit(Size) || Size > 16 || Address % Size) return {nullptr, {Fault::Unsupported, Address}};
    return {const_cast<uint8_t*>(Memory->Access(Address, Size, PF_R | PF_W, true)), Result};
  }

  AtomicResult ResolveCacheLine(uint64_t Address) override {
    constexpr size_t Line = 64;
    if (Address % Line) return {nullptr, {Fault::Unsupported, Address}};
    const auto Result = CheckRange(Address, Line, PF_R);
    if (Result.Status != Fault::None) return {nullptr, Result};
    return {const_cast<uint8_t*>(Memory->Access(Address, Line, PF_R, true)), Result};
  }

private:
  template<typename T>
  static void Scalar(uint8_t* Host, uint8_t* Data, bool Write) {
    auto* Pointer = reinterpret_cast<T*>(Host);
    if (Write) {
      T Value;
      std::memcpy(&Value, Data, sizeof(Value));
      __atomic_store_n(Pointer, Value, __ATOMIC_SEQ_CST);
    } else {
      const auto Value = __atomic_load_n(Pointer, __ATOMIC_SEQ_CST);
      std::memcpy(Data, &Value, sizeof(Value));
    }
  }

  Fault CheckPage(uint64_t Address, uint8_t Need) const {
    if (Address < PageSize || Address >= UserLimit) return Fault::Unmapped;
    const auto Top = Memory->TopIndex(Address);
    if (Top == GuestAddressSpace::NoRegion) return Fault::Unmapped;
    const auto& Region = Memory->Regions[Top];
    const auto Flags = Region.Pages[(Address - Region.Base) / PageSize];
    if (Flags & GuestAddressSpace::Unmapped) return Fault::Unmapped;
    if ((Flags & Need) != Need) return Fault::Protection;
    if (!GuestAddressSpace::Resident_(Region, Flags)) return Fault::Backing;
    return Fault::None;
  }

  AccessResult CheckRange(uint64_t Address, size_t Size, uint8_t Need) const {
    for (size_t Done = 0; Done < Size;) {
      const auto Here = Address + Done;
      if (const auto Status = CheckPage(Here, Need); Status != Fault::None) return {Status, Here};
      Done += std::min(Size - Done, PageSize - Here % PageSize);
    }
    return {Fault::None, Address};
  }

  static constexpr uint64_t UserLimit = 1ULL << 47;
  std::shared_ptr<const GuestAddressSpace> Memory;
};
} // namespace Switch2Guest
