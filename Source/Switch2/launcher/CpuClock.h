// SPDX-License-Identifier: MIT
#pragma once

#include <cstdint>

namespace Switch2Guest {
// M8 Perf 6: the CPU clock while guests run (Settings > Performance > CPU clock). With a target set, Begin opens a
// clkrst session for the CPU, remembers the current rate and sets the highest possible rate up to the target; Tick
// puts it back when the system changed it (docked/handheld switches, the HOME menu); End restores the remembered
// rate. With the target 0 (system default) none of them touches clkrst.
class CpuClock {
public:
  // Hz; 0 = leave the clock to the system.
  void SetTarget(uint32_t Hz);
  void Begin();
  void End();
  // Called once per frame; checks the rate every two seconds while a session is open.
  void Tick();
  ~CpuClock() { End(); }

private:
  uint32_t Target {};
  bool Open {};
  uint32_t Original {};
  uint32_t Applied {};
  uint64_t NextCheck {};
  uint32_t Reapplied {};
  struct Session;
  Session* State {};
};
} // namespace Switch2Guest
