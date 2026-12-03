// SPDX-License-Identifier: MIT
/*
$info$
tags: glue|block-database
desc: Stores information about blocks, and provides C++ implementations to lookup the blocks
$end_info$
*/

#include <FEXCore/Utils/Allocator.h>
#include <FEXCore/Utils/LogManager.h>
#include <FEXCore/HLE/SyscallHandler.h>

#include "Interface/Context/Context.h"
#include "Interface/Core/LookupCache.h"
#ifdef __SWITCH2__
#include <FEXCore/Utils/Switch2/GuestTrace.h>
#endif

namespace FEXCore {
GuestToHostMap::GuestToHostMap()
  : BlockLinks_mbr {"FEXMem_BlockLinks"} {
  BlockLinks_pma = fextl::make_unique<std::pmr::polymorphic_allocator<std::byte>>(&BlockLinks_mbr);
  // Setup our PMR map.
  BlockLinks = BlockLinks_pma->new_object<BlockLinksMapType>();
}

LookupCache::LookupCache(FEXCore::Context::ContextImpl* CTX)
  : ctx {CTX} {

#ifdef __SWITCH2__
  // Only the L2 page table is allocated here. Page backing comes in chunks as code pages are first used, and the L1
  // is a separate allocation of the entries in use (Horizon commits every allocated byte; reserving CODE_SIZE and
  // MAX_L1_SIZE up front cost 5 MiB per guest thread before M9 0.22.15).
  TotalCacheSize = ctx->Config.VirtualMemSize / FEXCore::Utils::FEX_PAGE_SIZE * 8;
#else
  TotalCacheSize = ctx->Config.VirtualMemSize / FEXCore::Utils::FEX_PAGE_SIZE * 8 + CODE_SIZE + MAX_L1_SIZE;
#endif

  // Block cache ends up looking like this
  // PageMemoryMap[VirtualMemoryRegion >> 12]
  //       |
  //       v
  // PageMemory[Memory & (VIRTUAL_PAGE_SIZE - 1)]
  //       |
  //       v
  // Pointer to Code
  //
  // Allocate a region of memory that we can use to back our block pointers
  // We need one pointer per page of virtual memory
  // At 64GB of virtual memory this will allocate 128MB of virtual memory space
  PagePointer = reinterpret_cast<uintptr_t>(FEXCore::Allocator::VirtualAlloc(TotalCacheSize, false, false));
#ifdef __SWITCH2__
  if (!PagePointer) {
    ERROR_AND_DIE_FMT("Failed to allocate Switch 2 guest lookup cache ({} bytes)", TotalCacheSize);
  }
#else
  LOGMAN_THROW_A_FMT(PagePointer != -1ULL, "Failed to allocate PagePointer");
#endif

  // Disable THP on the Lookup cache.
  FEXCore::Allocator::VirtualTHPControl(reinterpret_cast<const void*>(PagePointer), TotalCacheSize, FEXCore::Allocator::THPControl::Disable);

  FEXCore::Allocator::VirtualName("FEXMem_Lookup", reinterpret_cast<void*>(PagePointer),
                                  ctx->Config.VirtualMemSize / FEXCore::Utils::FEX_PAGE_SIZE * 8 + CODE_SIZE);
  CTX->SyscallHandler->MarkOvercommitRange(PagePointer, TotalCacheSize);

  // Allocate our memory backing our pages
  // We need 32KB per guest page (One pointer per byte)
  // XXX: We can drop down to 16KB if we store 4byte offsets from the code base
  // We currently limit to 128MB of real memory for caching for the total cache size.
  // Can end up being inefficient if we compile a small number of blocks per page
#ifdef __SWITCH2__
  PageMemory = 0;
  L1Pointer = 0;
  LiveLookupBytes.fetch_add(TotalCacheSize, std::memory_order_relaxed);
#else
  PageMemory = PagePointer + ctx->Config.VirtualMemSize / FEXCore::Utils::FEX_PAGE_SIZE * 8;

  // L1 Cache
  L1Pointer = PageMemory + CODE_SIZE;
  FEXCore::Allocator::VirtualName("FEXMem_Lookup_L1", reinterpret_cast<void*>(L1Pointer), MAX_L1_SIZE);
#endif

  VirtualMemSize = ctx->Config.VirtualMemSize;

  if (DynamicL1Cache()) {
    // Start at minimum size when dynamic.
    L1PointerMask = MIN_L1_ENTRIES - 1;
  } else {
    // Start at maximum instead.
    L1PointerMask = MAX_L1_ENTRIES - 1;
  }
#ifdef __SWITCH2__
  CurrentL1Entries = L1PointerMask + 1;
  L1Pointer = reinterpret_cast<uintptr_t>(FEXCore::Allocator::VirtualAlloc(CurrentL1Entries * sizeof(LookupCacheEntry), false, false));
  if (!L1Pointer) {
    ERROR_AND_DIE_FMT("Failed to allocate Switch 2 guest L1 lookup cache ({} entries)", CurrentL1Entries);
  }
  L1Bytes = CurrentL1Entries * sizeof(LookupCacheEntry);
  LiveLookupBytes.fetch_add(L1Bytes, std::memory_order_relaxed);
  // The allocation is not zeroed on Horizon (no lazily zeroed pages): zero the page table and the L1.
  // Page backing is zeroed as it is handed out (AllocateBackingForPage).
  ZeroLookupTables();
#endif
}

#ifdef __SWITCH2__
void LookupCache::ZeroLookupTables() {
  memset(reinterpret_cast<void*>(PagePointer), 0, VirtualMemSize / FEXCore::Utils::FEX_PAGE_SIZE * 8);
  memset(reinterpret_cast<void*>(L1Pointer), 0, CurrentL1Entries * sizeof(LookupCacheEntry));
}

void LookupCache::ResizeL1(FEXCore::Core::InternalThreadState* Thread) {
  const size_t Bytes = CurrentL1Entries * sizeof(LookupCacheEntry);
  auto* New = FEXCore::Allocator::VirtualAlloc(Bytes, false, true); // zeroed
  if (!New) {
    ERROR_AND_DIE_FMT("Failed to resize Switch 2 guest L1 lookup cache to {} entries", CurrentL1Entries);
  }
  const auto OldBytes = L1Bytes;
  FEXCore::Allocator::VirtualFree(reinterpret_cast<void*>(L1Pointer), OldBytes);
  LiveLookupBytes.fetch_add(Bytes, std::memory_order_relaxed);
  LiveLookupBytes.fetch_sub(OldBytes, std::memory_order_relaxed);
  L1Bytes = Bytes;
  L1Pointer = reinterpret_cast<uintptr_t>(New);
  Thread->CurrentFrame->State.L1Pointer = L1Pointer;
}

// Keeps the first Keep page backing chunks (already handed out pages are reached only through the page table, which
// the caller clears) and frees the rest.
void LookupCache::FreePageChunks(size_t Keep) {
  while (PageChunks.size() > Keep) {
    FEXCore::Allocator::VirtualFree(reinterpret_cast<void*>(PageChunks.back()), PAGE_CHUNK_SIZE);
    PageChunks.pop_back();
    LiveLookupBytes.fetch_sub(PAGE_CHUNK_SIZE, std::memory_order_relaxed);
  }
}
#endif

LookupCache::~LookupCache() {
#ifdef __SWITCH2__
  FreePageChunks(0);
  FEXCore::Allocator::VirtualFree(reinterpret_cast<void*>(L1Pointer), L1Bytes);
  LiveLookupBytes.fetch_sub(TotalCacheSize + L1Bytes, std::memory_order_relaxed);
#endif
  FEXCore::Allocator::VirtualFree(reinterpret_cast<void*>(PagePointer), TotalCacheSize);
  ctx->SyscallHandler->UnmarkOvercommitRange(PagePointer, TotalCacheSize);

  // No need to free BlockLinks map.
  // These will get freed when their memory allocators are deallocated.
}

void LookupCache::ClearL2Cache(const FEXCore::LookupCacheBaseLockToken& lk) {
#ifdef __SWITCH2__
  // Only the page table: page backing is zeroed when it is handed out again. Chunks past the first go back to the heap.
  memset(reinterpret_cast<void*>(PagePointer), 0, VirtualMemSize / FEXCore::Utils::FEX_PAGE_SIZE * 8);
  FreePageChunks(1);
#else
  // Clear out the page memory
  // PagePointer and PageMemory are sequential with each other. Clear both at once.
  FEXCore::Allocator::VirtualDontNeed(reinterpret_cast<void*>(PagePointer),
                                      ctx->Config.VirtualMemSize / FEXCore::Utils::FEX_PAGE_SIZE * 8 + CODE_SIZE, false);
#endif
  AllocateOffset = 0;
}

void LookupCache::ClearThreadLocalCaches(const LookupCacheWriteLockToken&) {
  // TODO: Preserve code cache entries?
#ifdef __SWITCH2__
  // The page table and the L1 entries in use; page backing is only reachable through the page table.
  ZeroLookupTables();
  FreePageChunks(1);
  AllocateOffset = 0;
#else
  // Clear L1 and L2 by clearing the full cache.
  FEXCore::Allocator::VirtualDontNeed(reinterpret_cast<void*>(PagePointer), TotalCacheSize, false);
#endif

  // TODO: Rename this member to avoid confusion with code caching
  CachedCodePages.clear();
}

void LookupCache::ClearCache(const LookupCacheWriteLockToken& lk) {
  // Clear L1 and L2 by clearing the full cache.
  ClearThreadLocalCaches(lk);
  Shared->ClearCache(lk);
}

void GuestToHostMap::ClearCache(const LookupCacheWriteLockToken&) {
  // Allocate a new pointer from the BlockLinks pma again.
  BlockLinks = BlockLinks_pma->new_object<BlockLinksMapType>();
  // All code is gone, clear the block list
  BlockList.clear();
}

} // namespace FEXCore

#ifdef __SWITCH2__
size_t FEXCore::Switch2::LiveLookupCacheBytes() {
  return FEXCore::LookupCache::LiveLookupBytes.load(std::memory_order_relaxed);
}
#endif
