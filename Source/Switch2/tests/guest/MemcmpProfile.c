// SPDX-License-Identifier: MIT
#define _POSIX_C_SOURCE 200809L
#include <emmintrin.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

static uint64_t NowNs(void) {
  struct timespec Time;
  clock_gettime(CLOCK_MONOTONIC, &Time);
  return (uint64_t) Time.tv_sec * 1000000000 + Time.tv_nsec;
}

// Same call and sign-check loop with one byte load from each operand.
static __attribute__((noinline)) int CompareFirstByte(const unsigned char *A, const unsigned char *B) {
  return (int) *A - (int) *B;
}

enum { Iterations = 500000, Warmup = 4096 };

static int Measure(size_t Length, size_t Offset, const char *Label, size_t Difference) {
  _Alignas(64) unsigned char Left[576], Right[576];
  memset(Left, 0x38, sizeof(Left));
  memset(Right, 0x38, sizeof(Right));
  unsigned char *A = Left, *B = Right + Offset;
  if (Difference < Length) B[Difference] = 0x39;
  const int Expected = Difference < Length ? -(int) Iterations : 0;
  int Total = 0;
  uint64_t Start = 0;
  for (int Index = 0; Index < Warmup + Iterations; ++Index) {
    if (Index == Warmup) {
      Total = 0;
      Start = NowNs();
    }
    // Keep real libc calls inside the loop even though inputs repeat.
    __asm__ volatile("" ::: "memory");
    const int Result = Length ? memcmp(A, B, Length) : CompareFirstByte(A, B);
    Total += (Result > 0) - (Result < 0);
  }
  const uint64_t Elapsed = NowNs() - Start;
  printf("memcmp %-12s bytes=%3zu offset=%zu calls=%d ns/call=%.1f checksum=%d\n",
         Label, Length, Offset, Iterations, (double) Elapsed / Iterations, Total);
  fflush(stdout);
  return Total == Expected;
}

// Inline the same SSE2 compare and mask sequence used by a bulk memcmp.
// Keep the operands in registers in the control to remove guest memory loads.
static int MeasureSSE2(size_t Length, int LoadMemory) {
  _Alignas(64) unsigned char Left[512], Right[512];
  memset(Left, 0x38, sizeof(Left));
  memset(Right, 0x38, sizeof(Right));
  __m128i RegisterA = _mm_set1_epi8(0x38), RegisterB = RegisterA;
  unsigned Checksum = 0;
  uint64_t Start = 0;
  for (int Index = 0; Index < Warmup + Iterations; ++Index) {
    if (Index == Warmup) {
      Checksum = 0;
      Start = NowNs();
    }
    unsigned Mask = 0xffff;
    for (size_t Byte = 0; Byte < Length; Byte += 16) {
      __m128i A, B;
      if (LoadMemory) {
        __asm__ volatile("" ::: "memory");
        A = _mm_loadu_si128((const __m128i_u *) (Left + Byte));
        B = _mm_loadu_si128((const __m128i_u *) (Right + Byte));
      } else {
        A = RegisterA;
        B = RegisterB;
        __asm__ volatile("" : "+x"(A), "+x"(B));
      }
      Mask &= (unsigned) _mm_movemask_epi8(_mm_cmpeq_epi8(A, B));
    }
    Checksum += Mask != 0xffff;
  }
  const uint64_t Elapsed = NowNs() - Start;
  printf("SSE2 %-9s bytes=%3zu scans=%d ns/scan=%.1f checksum=%u\n",
         LoadMemory ? "loads" : "registers", Length, Iterations, (double) Elapsed / Iterations, Checksum);
  fflush(stdout);
  return Checksum == 0;
}

int main(void) {
  int Passed = Measure(0, 0, "call control", 0);
  const size_t Lengths[] = {8, 32, 128, 512, 32};
  for (size_t Index = 0; Index < sizeof(Lengths) / sizeof(Lengths[0]); ++Index) {
    const size_t Length = Lengths[Index];
    const size_t Offset = Index == 4 ? 1 : 0;
    Passed &= Measure(Length, Offset, "equal", Length);
    Passed &= Measure(Length, Offset, "first byte", 0);
    Passed &= Measure(Length, Offset, "last byte", Length - 1);
  }
  Passed &= MeasureSSE2(32, 0);
  Passed &= MeasureSSE2(32, 1);
  Passed &= MeasureSSE2(512, 0);
  Passed &= MeasureSSE2(512, 1);
  puts(Passed ? "memcmp profile passed" : "memcmp profile failed");
  return Passed ? 42 : 1;
}
