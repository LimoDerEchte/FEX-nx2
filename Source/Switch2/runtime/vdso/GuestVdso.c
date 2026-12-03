// SPDX-License-Identifier: MIT
// The guest's x86-64 and i386 vDSOs: clock_gettime, gettimeofday and time without a system call, as Linux's vDSO
// does. It is built with the build machine's x86-64 compiler (tools/MakeVdso.py) and embedded in the launcher, which
// maps it into every guest process ([vdso]) next to a data page it keeps current ([vvar], VdsoData in
// GuestVdsoData.h). Guest rdtsc reads the host counter (CNTPCT_EL0, FEXCore CycleCounter), the same one the runtime's
// clocks use, so the results equal the system calls'. Anything else goes to the system call.
#include "GuestVdsoData.h"

#include <stdint.h>

struct timespec64 {
  int64_t tv_sec;
  int64_t tv_nsec;
};
struct timeval64 {
  int64_t tv_sec;
  int64_t tv_usec;
};

// The address of the runtime's data page, written into the image before it is mapped.
__attribute__((used, section(".text.vvar"))) volatile const uint64_t fex_vvar_address = 0;

static inline const volatile struct VdsoData* Data(void) {
#ifdef __i386__
  // Use a local PC-relative reference so the image needs no relocations or GOT.
  uintptr_t Slot;
  __asm__ volatile("call 1f; 1: pop %0; addl $(fex_vvar_address-1b), %0" : "=r"(Slot) : : "memory");
  return (const volatile struct VdsoData*)(uintptr_t)*(const volatile uint64_t*)Slot;
#else
  return (const volatile struct VdsoData*)(uintptr_t)fex_vvar_address;
#endif
}

static inline uint64_t Ticks(void) {
  uint32_t Low, High;
  __asm__ volatile("rdtsc" : "=a"(Low), "=d"(High));
  return ((uint64_t)High << 32) | Low;
}

static inline long Syscall2(long Number, long A, long B) {
  long Result;
#ifdef __i386__
  __asm__ volatile("int $0x80" : "=a"(Result) : "a"(Number), "b"(A), "c"(B) : "memory");
#else
  __asm__ volatile("syscall" : "=a"(Result) : "a"(Number), "D"(A), "S"(B) : "rcx", "r11", "memory");
#endif
  return Result;
}

static inline long Syscall1(long Number, long A) {
  return Syscall2(Number, A, 0);
}

// Monotonic and realtime nanoseconds from one consistent snapshot of the data page.
static int Read(uint64_t* Mono, int64_t* Real, int64_t* Tai) {
  const volatile struct VdsoData* D = Data();
  if (!D || D->Version != VDSO_DATA_VERSION) return 0;
  for (;;) {
    const uint32_t Sequence = D->Sequence;
    if (Sequence & 1) continue;
    __asm__ volatile("" ::: "memory");
#ifdef __i386__
    // (Tick * Multiplier) >> 32 from 32-bit halves (no 128-bit type here). The multiplier can reach 2^32 (a counter
    // that TSCScale brings to exactly 1 GHz); before M9 0.22.18 this path then fell back to the system call, about
    // 24000 a second from 32-bit Steam (console 0.22.17, CLOCK_BOOTTIME).
    if (D->TickShift != 32) return 0;
    const uint64_t Tick = Ticks();
    const uint64_t Multiplier = D->TickMultiplier;
    const uint32_t TickLow = (uint32_t)Tick, TickHigh = (uint32_t)(Tick >> 32);
    const uint32_t MulLow = (uint32_t)Multiplier, MulHigh = (uint32_t)(Multiplier >> 32);
    const uint64_t Now = ((uint64_t)TickHigh * MulHigh << 32) + (uint64_t)TickHigh * MulLow + (uint64_t)TickLow * MulHigh +
                         ((uint64_t)TickLow * MulLow >> 32);
#else
    const unsigned __int128 Product = (unsigned __int128)Ticks() * D->TickMultiplier;
    const uint64_t Now = (uint64_t)(Product >> D->TickShift);
#endif
    const int64_t Base = D->RealtimeBaseNs;
    const uint64_t MonoAtBase = D->MonoAtBase;
    const int64_t Offset = D->TaiOffsetNs;
    __asm__ volatile("" ::: "memory");
    if (D->Sequence != Sequence) continue;
    *Mono = Now;
    *Real = Base + (int64_t)(Now - MonoAtBase);
    *Tai = *Real + Offset;
    return 1;
  }
}

static void Split(uint64_t Ns, struct timespec64* Out) {
  Out->tv_sec = (int64_t)(Ns / 1000000000u);
  Out->tv_nsec = (int64_t)(Ns % 1000000000u);
}

#ifdef __i386__
#define CLOCK_GETTIME64 __vdso_clock_gettime64
#define CLOCK_GETTIME_NR 403
#define GETTIMEOFDAY_NR 78
#define TIME_NR 13
typedef struct { long tv_sec, tv_usec; } VdsoTimeval;
#else
#define CLOCK_GETTIME64 __vdso_clock_gettime
#define CLOCK_GETTIME_NR 228
#define GETTIMEOFDAY_NR 96
#define TIME_NR 201
typedef struct timeval64 VdsoTimeval;
#endif

int CLOCK_GETTIME64(int Clock, struct timespec64* Out) {
  uint64_t Mono;
  int64_t Real, Tai;
  // REALTIME 0, MONOTONIC 1, MONOTONIC_RAW 4, REALTIME_COARSE 5, MONOTONIC_COARSE 6, BOOTTIME 7, TAI 11.
  const int Handled = Clock == 0 || Clock == 1 || Clock == 4 || Clock == 5 || Clock == 6 || Clock == 7 || Clock == 11;
  if (!Handled || !Read(&Mono, &Real, &Tai)) return (int)Syscall2(CLOCK_GETTIME_NR, Clock, (long)Out);
  uint64_t Ns;
  switch (Clock) {
  case 0: Ns = Real > 0 ? (uint64_t)Real : 0; break;
  case 5: Ns = Real > 0 ? (uint64_t)Real / VDSO_COARSE_NS * VDSO_COARSE_NS : 0; break;
  case 6: Ns = Mono / VDSO_COARSE_NS * VDSO_COARSE_NS; break;
  case 11: Ns = Tai > 0 ? (uint64_t)Tai : 0; break;
  default: Ns = Mono; break;
  }
  Split(Ns, Out);
  return 0;
}

int __vdso_gettimeofday(VdsoTimeval* Value, void* Zone) {
  uint64_t Mono;
  int64_t Real, Tai;
  if (Zone || !Read(&Mono, &Real, &Tai)) return (int)Syscall2(GETTIMEOFDAY_NR, (long)Value, (long)Zone);
  if (Value) {
    const uint64_t Ns = Real > 0 ? (uint64_t)Real : 0;
    Value->tv_sec = (int64_t)(Ns / 1000000000u);
    Value->tv_usec = (int64_t)(Ns % 1000000000u / 1000u);
  }
  return 0;
}

long __vdso_time(long* Out) {
  uint64_t Mono;
  int64_t Real, Tai;
  if (!Read(&Mono, &Real, &Tai)) return Syscall1(TIME_NR, (long)Out);
  const long Seconds = Real > 0 ? (long)(Real / 1000000000) : 0;
  if (Out) *Out = Seconds;
  return Seconds;
}

#ifdef __i386__
struct timespec32 {
  long tv_sec, tv_nsec;
};

int __vdso_clock_gettime(int Clock, struct timespec32* Out) {
  struct timespec64 Wide;
  if (__vdso_clock_gettime64(Clock, &Wide) || Wide.tv_sec > INT32_MAX || Wide.tv_sec < INT32_MIN)
    return (int)Syscall2(265, Clock, (long)Out);
  Out->tv_sec = (long)Wide.tv_sec;
  Out->tv_nsec = (long)Wide.tv_nsec;
  return 0;
}

int __vdso_clock_getres(int Clock, struct timespec32* Out) {
  switch (Clock) {
  case 0: case 1: case 4: case 5: case 6: case 7: case 11:
    if (Out) {
      Out->tv_sec = 0;
      Out->tv_nsec = Clock == 5 || Clock == 6 ? VDSO_COARSE_NS : 1;
    }
    return 0;
  default: return (int)Syscall2(266, Clock, (long)Out);
  }
}
#else
int clock_gettime(int, struct timespec64*) __attribute__((weak, alias("__vdso_clock_gettime")));
int gettimeofday(struct timeval64*, void*) __attribute__((weak, alias("__vdso_gettimeofday")));
long time(long*) __attribute__((weak, alias("__vdso_time")));
#endif
