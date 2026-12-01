// SPDX-License-Identifier: MIT
#pragma once

#include <cstddef>
#include <cstdint>
#include <span>

namespace FEXCore::Core {
struct CpuStateFrame;

// The context retains this interface for its lifetime. The owner must prevent
// guest execution from racing mapping changes or backing reclamation.
class GuestMemory {
public:
  enum class Fault : uint8_t { None, Unmapped, Protection, Backing, Unsupported, GeneralProtection };
  struct AccessResult {
    Fault Status;
    uint64_t Address;
  };
  struct CodeResult {
    size_t Read;
    Fault Status;
  };
  struct AtomicResult {
    uint8_t* Host;
    AccessResult Result;
  };

  virtual ~GuestMemory() = default;

  // Return to ExecuteThread's caller after spilling the faulting guest state.
  virtual bool ReturnSynchronousFaults() const { return false; }

  // Opt-in: the runtime must clear the thread cache before resuming execution
  // after any change to this view or its backing.
  virtual bool CacheDataPages() const { return false; }
  struct DataPage {
    const uint8_t* Host {};
    bool Readable {};
    bool Writable {};
  };
  virtual DataPage LookupDataPage(uint64_t) { return {}; }

  // Return false only for code that cannot change without invalidating its translation.
  virtual bool RequiresCodeValidation(uint64_t, size_t) const { return true; }

  // Read an executable prefix and report why the first unread byte was inaccessible.
  virtual CodeResult ReadCode(uint64_t Address, std::span<uint8_t> Bytes) = 0;
  // A contiguous executable span that stays readable until its translations
  // are invalidated. The owner must stop their execution before freeing it.
  virtual const uint8_t* DirectCode(uint64_t, size_t) { return nullptr; }
  // On a write, validate the whole range before changing any guest byte.
  virtual AccessResult AccessData(uint64_t Address, std::span<uint8_t> Bytes, bool Write) = 0;
  // Locked operations need the actual shared host bytes.
  virtual AtomicResult ResolveAtomic(uint64_t Address, size_t Size) = 0;
  // The JIT's entry for a locked operation (Pair: CMPXCHG8B/16B). An owner whose host cannot do the operation in place
  // may return Frame->AtomicBounce holding a copy of the guest bytes and set Frame->AtomicBounceAddress; the JIT then
  // calls FinishAtomic right after the operation, which writes the copy back.
  virtual AtomicResult ResolveAtomic(CpuStateFrame*, uint64_t Address, size_t Size, bool) {
    return ResolveAtomic(Address, Size);
  }
  virtual void FinishAtomic(CpuStateFrame*) {}
  // The host runs single (not pair) atomics in place on any address inside one 16-byte block (FEAT_LSE2). With
  // CacheDataPages, the JIT then resolves such operations from the page cache without calling ResolveAtomic.
  virtual bool UnalignedAtomics() const { return false; }
  // Resolve a readable, aligned guest cache line only on hosts with cache maintenance.
  virtual AtomicResult ResolveCacheLine(uint64_t Address) {
    return {nullptr, {Fault::Unsupported, Address}};
  }
};
} // namespace FEXCore::Core
