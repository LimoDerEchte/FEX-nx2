// SPDX-License-Identifier: MIT
// The [vvar] page the guest vDSO reads (GuestVdso.c) and the runtime writes (GuestRuntime.cpp). Shared by both
// compilers, so only fixed-size types. The runtime makes Sequence odd while it changes the page.
#pragma once
#include <stdint.h>

#define VDSO_DATA_VERSION 1u
#define VDSO_COARSE_NS 4000000u // CLOCK_*_COARSE resolution, as Switch2Guest::CoarseResolutionNs

struct VdsoData {
  uint32_t Version;
  uint32_t Sequence;
  uint64_t TickMultiplier;  // ns = (ticks * TickMultiplier) >> TickShift, as armTicksToNs
  uint64_t TickShift;
  int64_t RealtimeBaseNs;   // Switch2Guest::RealtimeBase
  uint64_t MonoAtBase;
  int64_t TaiOffsetNs;
};
