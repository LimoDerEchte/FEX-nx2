// SPDX-License-Identifier: MIT
#pragma once

#include <cstddef>
#include <cstdint>

namespace FEXCore::Switch2 {
size_t LiveCodeBufferBytes();
// Heap held by executable memory (JIT code buffers and dispatchers, with any staging copies).
size_t LiveCodeHeapBytes();
// Heap held by all guest lookup caches (L2 page tables, page backing, L1).
size_t LiveLookupCacheBytes();

using GuestTraceHandler = void (*)(const char* Stage, uint64_t GuestRIP, uint64_t Detail);
inline GuestTraceHandler TraceHandler {};

inline void TraceGuest(const char* Stage, uint64_t GuestRIP, uint64_t Detail = 0) {
  if (TraceHandler) {
    TraceHandler(Stage, GuestRIP, Detail);
  }
}
} // namespace FEXCore::Switch2
