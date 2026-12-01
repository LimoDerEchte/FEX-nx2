// SPDX-License-Identifier: MIT
#include "CpuClock.h"

#include "GuestRuntime.h"
#include "GuestSysfs.h"

#include <switch.h>

#include <algorithm>
#include <cstdio>

namespace Switch2Guest {

struct CpuClock::Session {
  ClkrstSession Cpu {};
};

namespace {
void Log(const char* Format, unsigned A, unsigned B = 0, unsigned C = 0, unsigned D = 0) {
  char Line[256];
  std::snprintf(Line, sizeof(Line), Format, A, B, C, D);
  WriteLog(Line);
}
} // namespace

void CpuClock::SetTarget(uint32_t Hz) {
  if (Hz == Target) return;
  const bool WasOpen = Open;
  End();
  Target = Hz;
  if (WasOpen) Begin();
}

void CpuClock::Begin() {
  if (!Target || Open) return;
  // clkrst is the 8.0.0+ clock service (pcv's commands were removed then; pcv is not registered on this firmware).
  Result Rc = clkrstInitialize();
  if (R_FAILED(Rc)) {
    Log("CPU clock: clkrst unavailable (rc %#x); the system clock stays", Rc);
    return;
  }
  State = new Session;
  Rc = clkrstOpenSession(&State->Cpu, PcvModuleId_CpuBus, 3);
  if (R_FAILED(Rc)) {
    Log("CPU clock: CPU session refused (rc %#x); the system clock stays", Rc);
    delete State;
    State = nullptr;
    clkrstExit();
    return;
  }
  Open = true;
  Original = 0;
  if (const Result ReadRc = clkrstGetClockRate(&State->Cpu, &Original); R_FAILED(ReadRc) || !Original) {
    // Without the current rate there is nothing to restore later, so the clock is not raised.
    Log("CPU clock: current rate unreadable (rc %#x); the system clock stays", ReadRc);
    return;
  }

  // The clock driver answers with a list of steps (Discrete: take the highest one up to the target) or with
  // [minimum, maximum] (Range: the target, clamped). 0.20.73 read a range as steps and set its minimum, 115 MHz.
  u32 Rates[64] {};
  PcvClockRatesListType Type {};
  s32 Count {};
  const Result ListRc = clkrstGetPossibleClockRates(&State->Cpu, Rates, 64, &Type, &Count);
  uint32_t Rate = 0;
  if (R_SUCCEEDED(ListRc) && Type == PcvClockRatesListType_Range && Count >= 2) {
    Rate = std::clamp<uint32_t>(Target, Rates[0], Rates[1]);
  } else if (R_SUCCEEDED(ListRc) && Type == PcvClockRatesListType_Discrete && Count > 0) {
    for (s32 I = 0; I < std::min<s32>(Count, 64); ++I)
      if (Rates[I] <= Target) Rate = std::max<uint32_t>(Rate, Rates[I]);
  }
  Log("CPU clock: rate list rc %#x, type %u, %u entries, first %u MHz", ListRc, unsigned(Type), unsigned(Count), Rates[0] / 1000000);
  if (Count > 1) Log("CPU clock: second entry %u MHz, last %u MHz", Rates[1] / 1000000, Rates[std::min<s32>(Count, 64) - 1] / 1000000);
  // Only ever raise the clock: a rate at or below the current one, or no usable list, leaves the system's rate.
  if (Rate <= Original) {
    Log("CPU clock: no rate above the current %u MHz up to %u MHz; the system clock stays", Original / 1000000, Target / 1000000);
    return;
  }
  Rc = clkrstSetClockRate(&State->Cpu, Rate);
  u32 Now {};
  clkrstGetClockRate(&State->Cpu, &Now);
  // The hardware rounds to its own steps (0.20.74: 1700 MHz requested, 1689 MHz read back), so Tick compares with the
  // rate read back, not the one requested.
  Applied = R_SUCCEEDED(Rc) ? (Now ? Now : Rate) : 0;
  Reapplied = 0;
  NextCheck = armTicksToNs(armGetSystemTick()) + 2'000'000'000ull;
  if (Now) CpuClockKHz = Now / 1000;
  Log("CPU clock: %u MHz requested (was %u MHz): rc %#x, reads %u MHz", Rate / 1000000, Original / 1000000, Rc, Now / 1000000);
}

void CpuClock::Tick() {
  if (!Open || !Applied) return;
  const uint64_t Now = armTicksToNs(armGetSystemTick());
  if (Now < NextCheck) return;
  NextCheck = Now + 2'000'000'000ull;
  u32 Rate {};
  if (R_FAILED(clkrstGetClockRate(&State->Cpu, &Rate)) || Rate >= Applied) return;
  const Result Rc = clkrstSetClockRate(&State->Cpu, Applied);
  // The first time and then every 100th, so a system that keeps resetting the clock shows in the log without flooding it.
  if (Reapplied++ % 100 == 0) Log("CPU clock: the system set %u MHz; %u MHz set again (rc %#x, %u times)", Rate / 1000000, Applied / 1000000, Rc, Reapplied);
}

void CpuClock::End() {
  if (!Open) return;
  Result Rc = 0;
  if (Original) Rc = clkrstSetClockRate(&State->Cpu, Original);
  u32 Now {};
  clkrstGetClockRate(&State->Cpu, &Now);
  Log("CPU clock: restored %u MHz (rc %#x), reads %u MHz", Original / 1000000, Rc, Now / 1000000);
  clkrstCloseSession(&State->Cpu);
  clkrstExit();
  delete State;
  State = nullptr;
  Open = false;
  Applied = 0;
  CpuClockKHz = Sysfs::CpuFreqKHz;
}
} // namespace Switch2Guest
