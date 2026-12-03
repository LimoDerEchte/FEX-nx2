// SPDX-License-Identifier: MIT
// M8 Perf 0: guest x86-64 performance probes, the counterpart of the native probe
// (probes/PerfProbe.cpp). Groups: cpu, memory, jit, syscalls, threads, libc, fs, namespace, strings, risky, avx. Each group runs
// in a child process, so a guest fault ends only that group. Every result is one line "PERF {json}" on stdout, which
// the launcher writes to its log (at Standard logging only with the .log-output sidecar); tools/PerfReport.py collects
// them. docs/perf/README.md describes the runs.
//
// Usage: perf-suite [-d DIR] [-g group,group,...] [--big]
//   -d DIR   folder for the scratch files and the progress file (default $HOME)
//   -g LIST  run only these groups
//   --big    namespace datasets of 30,000 and 100,000 names as well
// The progress file DIR/.fex-perf-progress lets a run continue after the launcher itself ended (a host crash): a
// group started but not finished is recorded as crashed and skipped. A run that finished starts over.
#define _GNU_SOURCE
#include <cpuid.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <linux/futex.h>
#include <poll.h>
#include <pthread.h>
#include <sched.h>
#include <setjmp.h>
#include <signal.h>
#include <spawn.h>
#include <stdarg.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/time.h>
#include <sys/uio.h>
#include <sys/utsname.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <x86intrin.h>

#ifndef PERF_COMMIT
#define PERF_COMMIT "unknown"
#endif

extern char** environ;
int PerfRecurse(int N);

static char RunId[64];
static const char* GroupName = "";
static char Location[PATH_MAX];
static char Scratch[PATH_MAX + 32];
static int Big;
static long Cpus = 1;

// ---- Output --------------------------------------------------------------------------------------------------------

typedef struct {
  char Text[8192];
  size_t Length;
  int First;
} Json;

static void JAppend(Json* J, const char* Format, ...) __attribute__((format(printf, 2, 3)));
static void JAppend(Json* J, const char* Format, ...) {
  va_list Args;
  va_start(Args, Format);
  if (J->Length < sizeof(J->Text)) {
    const int Wrote = vsnprintf(J->Text + J->Length, sizeof(J->Text) - J->Length, Format, Args);
    if (Wrote > 0) J->Length += (size_t)Wrote;
  }
  va_end(Args);
}

static void JKey(Json* J, const char* Key) {
  JAppend(J, "%s\"%s\":", J->First ? "" : ",", Key);
  J->First = 0;
}

static void JStr(Json* J, const char* Key, const char* Value) {
  JKey(J, Key);
  JAppend(J, "\"");
  for (const unsigned char* P = (const unsigned char*)Value; *P; ++P) {
    if (*P == '"' || *P == '\\') JAppend(J, "\\%c", *P);
    else if (*P < 0x20) JAppend(J, "\\u%04x", *P);
    else JAppend(J, "%c", *P);
  }
  JAppend(J, "\"");
}

static void JNum(Json* J, const char* Key, double Value) {
  JKey(J, Key);
  if (Value != Value || Value > 1e300 || Value < -1e300) JAppend(J, "null");
  else JAppend(J, "%.6g", Value);
}

static void JInt(Json* J, const char* Key, long long Value) {
  JKey(J, Key);
  JAppend(J, "%lld", Value);
}

static void JRaw(Json* J, const char* Key, const char* Value) {
  JKey(J, Key);
  JAppend(J, "%s", Value);
}

static void JBool(Json* J, const char* Key, int Value) {
  JRaw(J, Key, Value ? "true" : "false");
}

static void JBegin(Json* J, const char* Probe) {
  J->Length = 0;
  J->First = 1;
  JAppend(J, "{");
  JStr(J, "kind", "guest");
  JStr(J, "run", RunId);
  JStr(J, "commit", PERF_COMMIT);
  JStr(J, "group", GroupName);
  JStr(J, "probe", Probe);
}

static void JEnd(Json* J) {
  JAppend(J, "}");
  printf("PERF %s\n", J->Text);
  fflush(stdout);
}

// ---- Timing --------------------------------------------------------------------------------------------------------

static double NowNs(void) {
  struct timespec T;
  clock_gettime(CLOCK_MONOTONIC, &T);
  return (double)T.tv_sec * 1e9 + (double)T.tv_nsec;
}

typedef struct {
  int Samples;
  double Median, P95, P99, Min, Max;
} Stats;

static int CompareDouble(const void* A, const void* B) {
  const double X = *(const double*)A, Y = *(const double*)B;
  return X < Y ? -1 : X > Y;
}

static Stats Summarize(double* Values, int Count) {
  Stats S = {0};
  if (Count <= 0) return S;
  qsort(Values, (size_t)Count, sizeof(double), CompareDouble);
#define AT(Q) Values[(int)((Q) * (Count - 1) + 0.5)]
  S.Samples = Count;
  S.Median = AT(0.5);
  S.P95 = AT(0.95);
  S.P99 = AT(0.99);
  S.Min = Values[0];
  S.Max = Values[Count - 1];
#undef AT
  return S;
}

static void JStats(Json* J, Stats S) {
  JInt(J, "samples", S.Samples);
  JNum(J, "median_ns", S.Median);
  JNum(J, "p95_ns", S.P95);
  JNum(J, "p99_ns", S.P99);
  JNum(J, "min_ns", S.Min);
  JNum(J, "max_ns", S.Max);
}

#define MAX_SAMPLES 1024

// Runs the body once to warm up, then Count times; each sample is ns per operation (the body does Ops of them).
#define MEASURE(Result, Count, Ops, ...)                                  \
  do {                                                                    \
    static double Values_[MAX_SAMPLES];                                   \
    const int Count_ = (Count) < MAX_SAMPLES ? (Count) : MAX_SAMPLES;     \
    { __VA_ARGS__; }                                                      \
    for (int Sample_ = 0; Sample_ < Count_; ++Sample_) {                  \
      const double Start_ = NowNs();                                      \
      { __VA_ARGS__; }                                                    \
      Values_[Sample_] = (NowNs() - Start_) / (double)(Ops);              \
    }                                                                     \
    (Result) = Summarize(Values_, Count_);                                \
  } while (0)

static void Emit(const char* Probe, const char* Config, Stats S, const char* Notes) {
  Json J;
  JBegin(&J, Probe);
  if (Config) JRaw(&J, "config", Config);
  JStats(&J, S);
  if (Notes) JStr(&J, "notes", Notes);
  JEnd(&J);
}

static void EmitRate(const char* Probe, const char* Config, Stats S, const char* RateName, double Rate, const char* Notes) {
  Json J;
  JBegin(&J, Probe);
  if (Config) JRaw(&J, "config", Config);
  JStats(&J, S);
  JNum(&J, RateName, Rate);
  if (Notes) JStr(&J, "notes", Notes);
  JEnd(&J);
}

#define KEEP(Value) __asm__ volatile("" : : "r"(Value) : "memory")
#define CLOBBER() __asm__ volatile("" : : : "memory")

static uint64_t Seed = 0x9e3779b97f4a7c15ULL;
static uint64_t Random64(void) {
  Seed ^= Seed << 13;
  Seed ^= Seed >> 7;
  Seed ^= Seed << 17;
  return Seed;
}

static void* AllocPages(size_t Bytes) {
  void* P = mmap(NULL, Bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  return P == MAP_FAILED ? NULL : P;
}

// ---- cpu -----------------------------------------------------------------------------------------------------------

typedef struct {
  int Sse42, Aes, Pclmul, Sha, Avx, Avx2, Popcnt, Bmi1, Bmi2, Lzcnt, Fma, F16c, Rdrand, Erms, Fsrm, Cx16, Movbe;
} CpuFeatures;
static CpuFeatures Features;

static void ReadCpuid(void) {
  unsigned A, B, C, D;
  __cpuid(1, A, B, C, D);
  Features.Sse42 = (C >> 20) & 1;
  Features.Aes = (C >> 25) & 1;
  Features.Pclmul = (C >> 1) & 1;
  Features.Avx = (C >> 28) & 1;
  Features.Popcnt = (C >> 23) & 1;
  Features.Fma = (C >> 12) & 1;
  Features.F16c = (C >> 29) & 1;
  Features.Rdrand = (C >> 30) & 1;
  Features.Cx16 = (C >> 13) & 1;
  Features.Movbe = (C >> 22) & 1;
  __cpuid_count(7, 0, A, B, C, D);
  Features.Avx2 = (B >> 5) & 1;
  Features.Bmi1 = (B >> 3) & 1;
  Features.Bmi2 = (B >> 8) & 1;
  Features.Sha = (B >> 29) & 1;
  Features.Erms = (B >> 9) & 1;
  Features.Fsrm = (D >> 4) & 1;
  __cpuid(0x80000001, A, B, C, D);
  Features.Lzcnt = (C >> 5) & 1;
}

static void CpuInfo(void) {
  unsigned A, B, C, D;
  char Vendor[13] = {0}, Brand[49] = {0};
  __cpuid(0, A, B, C, D);
  memcpy(Vendor, &B, 4);
  memcpy(Vendor + 4, &D, 4);
  memcpy(Vendor + 8, &C, 4);
  for (unsigned Leaf = 0; Leaf < 3; ++Leaf) {
    __cpuid(0x80000002 + Leaf, A, B, C, D);
    memcpy(Brand + Leaf * 16, &A, 4);
    memcpy(Brand + Leaf * 16 + 4, &B, 4);
    memcpy(Brand + Leaf * 16 + 8, &C, 4);
    memcpy(Brand + Leaf * 16 + 12, &D, 4);
  }
  struct utsname U;
  uname(&U);
  Json J;
  JBegin(&J, "cpuid");
  JStr(&J, "vendor", Vendor);
  JStr(&J, "brand", Brand);
  JStr(&J, "uname_release", U.release);
  JStr(&J, "uname_machine", U.machine);
  JInt(&J, "online_cpus", Cpus);
#define F(Name) JBool(&J, #Name, Features.Name)
  F(Sse42);
  F(Aes);
  F(Pclmul);
  F(Sha);
  F(Avx);
  F(Avx2);
  F(Popcnt);
  F(Bmi1);
  F(Bmi2);
  F(Lzcnt);
  F(Fma);
  F(F16c);
  F(Rdrand);
  F(Erms);
  F(Fsrm);
  F(Cx16);
  F(Movbe);
#undef F
  JEnd(&J);
}

#define ADD10 "add $1, %0\n add $1, %0\n add $1, %0\n add $1, %0\n add $1, %0\n add $1, %0\n add $1, %0\n add $1, %0\n add $1, %0\n add $1, %0\n"

__attribute__((target("sse4.2"))) static uint32_t Crc32Hw(const uint8_t* P, size_t N) {
  uint64_t C = 0xffffffff;
  for (size_t I = 0; I < N; I += 8) {
    uint64_t V;
    memcpy(&V, P + I, 8);
    C = _mm_crc32_u64(C, V);
  }
  return (uint32_t)C;
}

__attribute__((target("aes"))) static __m128i AesRounds(uint64_t N) {
  __m128i S = _mm_set1_epi32(1);
  const __m128i K = _mm_set1_epi32(2);
  // The empty asm hides the value from the compiler, which otherwise folds the whole constant chain.
  for (uint64_t I = 0; I < N; ++I) {
    S = _mm_aesenc_si128(S, K);
    __asm__ volatile("" : "+x"(S));
  }
  return S;
}

__attribute__((target("pclmul"))) static __m128i Clmul(uint64_t N) {
  __m128i S = _mm_set_epi64x(3, 5);
  for (uint64_t I = 0; I < N; ++I) {
    S = _mm_xor_si128(S, _mm_clmulepi64_si128(S, S, 0x00));
    __asm__ volatile("" : "+x"(S));
  }
  return S;
}

__attribute__((target("sha"))) static __m128i Sha256Rounds(uint64_t N) {
  __m128i A = _mm_set1_epi32(1), B = _mm_set1_epi32(2);
  const __m128i K = _mm_set1_epi32(3);
  for (uint64_t I = 0; I < N; ++I) {
    B = _mm_sha256rnds2_epu32(B, A, K);
    __asm__ volatile("" : "+x"(B));
    A = _mm_sha256rnds2_epu32(A, B, K);
    __asm__ volatile("" : "+x"(A));
  }
  return _mm_xor_si128(A, B);
}

__attribute__((target("avx"))) static float AvxAdds(uint64_t N) {
  __m256 A0 = _mm256_set1_ps(1), A1 = A0, A2 = A0, A3 = A0;
  const __m256 D = _mm256_set1_ps(1e-7f);
  for (uint64_t I = 0; I < N; ++I) {
    A0 = _mm256_add_ps(A0, D);
    A1 = _mm256_add_ps(A1, D);
    A2 = _mm256_add_ps(A2, D);
    A3 = _mm256_add_ps(A3, D);
  }
  float Out[8];
  _mm256_storeu_ps(Out, _mm256_add_ps(_mm256_add_ps(A0, A1), _mm256_add_ps(A2, A3)));
  return Out[0];
}

__attribute__((target("popcnt"))) static uint64_t Popcounts(const uint64_t* P, size_t N) {
  uint64_t S = 0;
  for (size_t I = 0; I < N; ++I) S += (uint64_t)__builtin_popcountll(P[I]);
  return S;
}

static void GroupCpu(void) {
  CpuInfo();
  Stats S;
  const uint64_t Adds = 10000000;
  MEASURE(S, 11, Adds, {
    uint64_t X = 0;
    for (uint64_t I = 0; I < Adds / 10; ++I) __asm__ volatile(ADD10 : "+r"(X));
    KEEP(X);
  });
  EmitRate("dependent_add", NULL, S, "adds_per_ns", 1.0 / S.Median, "ns per dependent add; native A78C does one per cycle");

  const uint64_t Muls = 5000000;
  MEASURE(S, 11, Muls, {
    uint64_t X = 3;
    for (uint64_t I = 0; I < Muls; ++I) __asm__ volatile("imul %0, %0" : "+r"(X));
    KEEP(X);
  });
  Emit("dependent_imul64", NULL, S, "ns per imul");

  const uint64_t Divs = 1000000;
  MEASURE(S, 11, Divs, {
    uint64_t Q = 0;
    for (uint64_t I = 1; I <= Divs; ++I) {
      uint64_t Hi = 0, Lo = 0xfedcba9876543210ULL ^ Q;
      __asm__ volatile("div %2" : "+a"(Lo), "+d"(Hi) : "r"(I | 1));
      Q += Lo;
    }
    KEEP(Q);
  });
  Emit("div64", NULL, S, "ns per 64-bit div");

  // Flags: adc chains and pushf/popf.
  MEASURE(S, 11, Muls, {
    uint64_t A = 1, B = 2;
    for (uint64_t I = 0; I < Muls; ++I) __asm__ volatile("add %1, %0\n adc $0, %1" : "+r"(A), "+r"(B));
    KEEP(A + B);
  });
  Emit("add_adc_chain", NULL, S, "ns per add+adc pair");
  MEASURE(S, 11, 200000, {
    for (int I = 0; I < 200000; ++I) __asm__ volatile("pushf\n popf" : : : "cc", "memory");
  });
  Emit("pushf_popf", NULL, S, "ns per pushf+popf");

  // Branches: predictable and random.
  uint8_t* Bits = malloc(1 << 20);
  for (int I = 0; I < (1 << 20); ++I) Bits[I] = (uint8_t)(Random64() & 1);
  MEASURE(S, 11, 1 << 20, {
    uint64_t Sum = 0;
    for (int I = 0; I < (1 << 20); ++I) {
      if (Bits[I]) Sum += (uint64_t)I;
      else Sum ^= (uint64_t)I;
      CLOBBER();
    }
    KEEP(Sum);
  });
  Emit("branch_random", NULL, S, "ns per data-dependent branch");

  // Hardware-mapped instructions, when the guest CPUID offers them.
  if (Features.Sse42) {
    MEASURE(S, 11, 1 << 20, KEEP(Crc32Hw(Bits, 1 << 20)));
    EmitRate("crc32_sse42", NULL, S, "gb_per_s", 1.0 / S.Median, "ns per byte, _mm_crc32_u64");
  }
  if (Features.Aes) {
    MEASURE(S, 11, 1000000, {
      const __m128i R = AesRounds(1000000);
      KEEP(_mm_cvtsi128_si64(R));
    });
    Emit("aesenc_latency", NULL, S, "ns per dependent aesenc");
  }
  if (Features.Pclmul) {
    MEASURE(S, 11, 1000000, {
      const __m128i R = Clmul(1000000);
      KEEP(_mm_cvtsi128_si64(R));
    });
    Emit("pclmulqdq_latency", NULL, S, "ns per dependent pclmulqdq + pxor");
  }
  if (Features.Sha) {
    MEASURE(S, 11, 1000000, {
      const __m128i R = Sha256Rounds(500000);
      KEEP(_mm_cvtsi128_si64(R));
    });
    Emit("sha256rnds2_latency", NULL, S, "ns per dependent sha256rnds2");
  }
  if (Features.Avx) {
    MEASURE(S, 11, 1000000 * 32, {
      volatile float R = AvxAdds(1000000);
      (void)R;
    });
    Emit("avx_vaddps_throughput", NULL, S, "ns per float lane (4 independent 256-bit chains)");
  }
  if (Features.Popcnt) {
    MEASURE(S, 11, (1 << 17), KEEP(Popcounts((const uint64_t*)Bits, 1 << 17)));
    Emit("popcnt", NULL, S, "ns per 64-bit popcnt");
  }
  free(Bits);

  // SSE2 floating point: 8 independent mulps chains.
  MEASURE(S, 11, 1000000 * 32, {
    __m128 A0 = _mm_set1_ps(1), A1 = A0, A2 = A0, A3 = A0, A4 = A0, A5 = A0, A6 = A0, A7 = A0;
    const __m128 M = _mm_set1_ps(0.9999999f);
    for (int I = 0; I < 1000000; ++I) {
      A0 = _mm_mul_ps(A0, M);
      A1 = _mm_mul_ps(A1, M);
      A2 = _mm_mul_ps(A2, M);
      A3 = _mm_mul_ps(A3, M);
      A4 = _mm_mul_ps(A4, M);
      A5 = _mm_mul_ps(A5, M);
      A6 = _mm_mul_ps(A6, M);
      A7 = _mm_mul_ps(A7, M);
    }
    volatile float R = _mm_cvtss_f32(_mm_add_ps(_mm_add_ps(_mm_add_ps(A0, A1), _mm_add_ps(A2, A3)),
                                                _mm_add_ps(_mm_add_ps(A4, A5), _mm_add_ps(A6, A7))));
    (void)R;
  });
  Emit("sse_mulps_throughput", NULL, S, "ns per float lane");

  // x87: FEX emulates its 80-bit format in software unless reduced precision is allowed.
  MEASURE(S, 11, 1000000, {
    double X = 1.0;
    const double Y = 1.0000001;
    for (int I = 0; I < 1000000; ++I) __asm__ volatile("fldl %1\n fmull %2\n fstpl %0" : "=m"(X) : "m"(X), "m"(Y));
    KEEP(X);
  });
  Emit("x87_fmul_roundtrip", NULL, S, "ns per fld + fmul + fstp");
  MEASURE(S, 11, 100000, {
    double X = 0.5;
    for (int I = 0; I < 100000; ++I) __asm__ volatile("fldl %1\n fsqrt\n fstpl %0" : "=m"(X) : "m"(X));
    KEEP(X);
  });
  Emit("x87_fsqrt", NULL, S, "ns per fld + fsqrt + fstp");
  MEASURE(S, 11, 20000, {
    double X = 0.5;
    for (int I = 0; I < 20000; ++I) __asm__ volatile("fldl %1\n fsin\n fstpl %0" : "=m"(X) : "m"(X));
    KEEP(X);
  });
  Emit("x87_fsin", NULL, S, "ns per fld + fsin + fstp");

  MEASURE(S, 11, 20000, {
    for (int I = 0; I < 20000; ++I) {
      unsigned A, B, C, D;
      __cpuid(0, A, B, C, D);
      KEEP(A + B + C + D);
    }
  });
  Emit("cpuid_leaf0", NULL, S, "ns per cpuid");
  MEASURE(S, 11, 100000, {
    for (int I = 0; I < 100000; ++I) KEEP(__rdtsc());
  });
  Emit("rdtsc", NULL, S, "ns per rdtsc");
  MEASURE(S, 11, 1000000, {
    uint64_t V = 0;
    for (int I = 0; I < 1000000; ++I) __asm__ volatile("lock addq $1, %0" : "+m"(V));
    KEEP(V);
  });
  Emit("lock_add", NULL, S, "ns per lock add, one thread");
  MEASURE(S, 11, 1000000, {
    for (int I = 0; I < 1000000; ++I) __asm__ volatile("mfence" ::: "memory");
  });
  Emit("mfence", NULL, S, "ns per mfence");
}

// ---- memory --------------------------------------------------------------------------------------------------------

static const size_t WorkingSets[] = {16 << 10, 256 << 10, 1 << 20, 4 << 20, 16 << 20, 64 << 20};
#define COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

static void GroupMemory(void) {
  const size_t Largest = 64 << 20;
  uint8_t* Source = AllocPages(Largest + 8192);
  uint8_t* Destination = AllocPages(Largest + 8192);
  if (!Source || !Destination) {
    Json J;
    JBegin(&J, "allocation");
    JStr(&J, "status", "mmap of 2 x 64 MiB failed");
    JEnd(&J);
    return;
  }
  memset(Source, 1, Largest + 8192);
  memset(Destination, 2, Largest + 8192);
  Stats S;
  char Config[128];
  for (size_t W = 0; W < COUNT(WorkingSets); ++W) {
    const size_t Size = WorkingSets[W];
    const size_t Repeat = (16 << 20) / Size > 0 ? (16 << 20) / Size : 1;
    snprintf(Config, sizeof(Config), "{\"bytes\":%zu}", Size);
    MEASURE(S, 5, (double)(Size * Repeat), {
      uint64_t Sum = 0;
      for (size_t R = 0; R < Repeat; ++R)
        for (size_t I = 0; I < Size; I += 32) {
          const uint64_t* P = (const uint64_t*)(Source + I);
          Sum += P[0] + P[1] + P[2] + P[3];
        }
      KEEP(Sum);
    });
    EmitRate("read_scalar", Config, S, "gb_per_s", 1.0 / S.Median, "ns per byte, 64-bit loads");
    MEASURE(S, 5, (double)(Size * Repeat), {
      __m128i Sum = _mm_setzero_si128();
      for (size_t R = 0; R < Repeat; ++R)
        for (size_t I = 0; I < Size; I += 64) {
          const __m128i* P = (const __m128i*)(Source + I);
          Sum = _mm_add_epi64(Sum, _mm_add_epi64(_mm_add_epi64(_mm_loadu_si128(P), _mm_loadu_si128(P + 1)),
                                                 _mm_add_epi64(_mm_loadu_si128(P + 2), _mm_loadu_si128(P + 3))));
        }
      KEEP(_mm_cvtsi128_si64(Sum));
    });
    EmitRate("read_sse", Config, S, "gb_per_s", 1.0 / S.Median, "ns per byte, movdqu");
    MEASURE(S, 5, (double)(Size * Repeat), {
      for (size_t R = 0; R < Repeat; ++R)
        for (size_t I = 0; I < Size; I += 32) {
          uint64_t* P = (uint64_t*)(Destination + I);
          P[0] = R;
          P[1] = R;
          P[2] = R;
          P[3] = R;
        }
      CLOBBER();
    });
    EmitRate("write_scalar", Config, S, "gb_per_s", 1.0 / S.Median, "ns per byte, 64-bit stores");
    MEASURE(S, 5, (double)(Size * Repeat), {
      for (size_t R = 0; R < Repeat; ++R) {
        void* D = Destination;
        const void* Src = Source;
        size_t N = Size;
        __asm__ volatile("rep movsb" : "+D"(D), "+S"(Src), "+c"(N) : : "memory");
      }
    });
    EmitRate("rep_movsb", Config, S, "gb_per_s", 1.0 / S.Median, "ns per byte");
    MEASURE(S, 5, (double)(Size * Repeat), {
      for (size_t R = 0; R < Repeat; ++R) {
        void* D = Destination;
        size_t N = Size;
        __asm__ volatile("rep stosb" : "+D"(D), "+c"(N) : "a"(0) : "memory");
      }
    });
    EmitRate("rep_stosb", Config, S, "gb_per_s", 1.0 / S.Median, "ns per byte");
  }

  // Latency: a random cycle through 64-byte nodes.
  for (size_t W = 0; W < COUNT(WorkingSets); ++W) {
    const size_t Size = WorkingSets[W], Count = Size / 64;
    uint32_t* Order = malloc(Count * sizeof(uint32_t));
    for (size_t I = 0; I < Count; ++I) Order[I] = (uint32_t)I;
    for (size_t I = Count - 1; I > 0; --I) {
      const size_t J = Random64() % (I + 1);
      const uint32_t T = Order[I];
      Order[I] = Order[J];
      Order[J] = T;
    }
    uint64_t* Nodes = (uint64_t*)Source;
    for (size_t I = 0; I < Count; ++I) Nodes[(size_t)Order[I] * 8] = (uint64_t)(uintptr_t)&Nodes[(size_t)Order[(I + 1) % Count] * 8];
    const uint64_t Hops = 1000000;
    MEASURE(S, 5, Hops, {
      uint64_t* P = (uint64_t*)(uintptr_t)Nodes[(size_t)Order[0] * 8];
      for (uint64_t I = 0; I < Hops; ++I) P = (uint64_t*)(uintptr_t)*P;
      KEEP(P);
    });
    snprintf(Config, sizeof(Config), "{\"bytes\":%zu}", Size);
    Emit("pointer_chase", Config, S, "ns per dependent load");
    free(Order);
  }

  // Loads that cross a page boundary against aligned ones; 16-byte loads across a cache line.
  MEASURE(S, 11, 16384, {
    uint64_t Sum = 0;
    for (int R = 0; R < 16; ++R)
      for (size_t Page = 0; Page < 1024; ++Page) Sum += *(volatile uint64_t*)(Source + Page * 4096 + 4093);
    KEEP(Sum);
  });
  Emit("load_crossing_page", NULL, S, "ns per 8-byte load at page offset 4093");
  MEASURE(S, 11, 16384, {
    uint64_t Sum = 0;
    for (int R = 0; R < 16; ++R)
      for (size_t Page = 0; Page < 1024; ++Page) Sum += *(volatile uint64_t*)(Source + Page * 4096 + 64);
    KEEP(Sum);
  });
  Emit("load_aligned_strided", NULL, S, "ns per aligned 8-byte load, same 1024 pages");
  MEASURE(S, 11, 1 << 18, {
    __m128i Sum = _mm_setzero_si128();
    for (size_t I = 0; I < (1 << 18); ++I) Sum = _mm_add_epi64(Sum, _mm_loadu_si128((const __m128i*)(Source + (I % 16384) * 64 + 56)));
    KEEP(_mm_cvtsi128_si64(Sum));
  });
  Emit("load16_crossing_line", NULL, S, "ns per movdqu at line offset 56");

  // Stack traffic: push/pop pairs and calls.
  MEASURE(S, 11, 1000000, {
    uint64_t X = 5;
    for (int I = 0; I < 1000000; ++I) __asm__ volatile("push %0\n push %0\n pop %0\n pop %0" : "+r"(X) : : "memory");
    KEEP(X);
  });
  Emit("push_pop_pair2", NULL, S, "ns per two pushes and two pops");

  // Mappings.
  MEASURE(S, 101, 1, {
    void* P = mmap(NULL, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    munmap(P, 65536);
  });
  Emit("mmap_munmap_64k", NULL, S, "ns per pair, untouched");
  MEASURE(S, 101, 2, {
    mprotect(Destination, 65536, PROT_READ);
    mprotect(Destination, 65536, PROT_READ | PROT_WRITE);
  });
  Emit("mprotect_64k", NULL, S, "ns per mprotect");
  {
    double Values[16];
    for (int I = 0; I < 16; ++I) {
      uint8_t* P = AllocPages(16 << 20);
      const double Start = NowNs();
      for (size_t Offset = 0; P && Offset < (16 << 20); Offset += 4096) P[Offset] = 1;
      Values[I] = (NowNs() - Start) / 4096.0;
      if (P) munmap(P, 16 << 20);
    }
    Emit("first_touch_page", "{\"bytes\":16777216}", Summarize(Values, 16), "ns per first write to a fresh 4 KiB page");
    for (int I = 0; I < 16; ++I) {
      madvise(Destination, 16 << 20, MADV_DONTNEED);
      const double Start = NowNs();
      for (size_t Offset = 0; Offset < (16 << 20); Offset += 4096) Destination[Offset] = 1;
      Values[I] = (NowNs() - Start) / 4096.0;
    }
    Emit("touch_after_madv_dontneed", "{\"bytes\":16777216}", Summarize(Values, 16), "ns per page");
  }

  // Shared anonymous memory against private.
  uint8_t* Shared = mmap(NULL, 16 << 20, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  if (Shared != MAP_FAILED) {
    memset(Shared, 1, 16 << 20);
    MEASURE(S, 5, (double)(16 << 20) * 4, {
      for (int R = 0; R < 4; ++R) memcpy(Destination, Shared, 16 << 20);
      CLOBBER();
    });
    EmitRate("memcpy_from_shared", "{\"bytes\":16777216}", S, "gb_per_s", 1.0 / S.Median, "ns per byte");
    munmap(Shared, 16 << 20);
  }

  // Atomics on aligned memory.
  MEASURE(S, 11, 1000000, {
    uint64_t V = 0, Add = 1;
    for (int I = 0; I < 1000000; ++I) __asm__ volatile("lock xaddq %1, %0" : "+m"(V), "+r"(Add));
    KEEP(V);
  });
  Emit("lock_xadd", NULL, S, "ns per lock xadd");
  MEASURE(S, 11, 1000000, {
    uint64_t V = 0;
    for (int I = 0; I < 1000000; ++I) {
      uint64_t Expected = V, Desired = V + 1;
      __asm__ volatile("lock cmpxchgq %2, %0" : "+m"(V), "+a"(Expected) : "r"(Desired) : "cc");
    }
    KEEP(V);
  });
  Emit("lock_cmpxchg", NULL, S, "ns per lock cmpxchg");
  MEASURE(S, 11, 1000000, {
    uint64_t V = 0, X = 1;
    for (int I = 0; I < 1000000; ++I) __asm__ volatile("xchgq %1, %0" : "+m"(V), "+r"(X));
    KEEP(V);
  });
  Emit("xchg_mem", NULL, S, "ns per xchg with memory (implicitly locked)");
  munmap(Source, Largest + 8192);
  munmap(Destination, Largest + 8192);
}

// ---- jit -----------------------------------------------------------------------------------------------------------

typedef int (*Function)(void);

// Function I: mov eax, I; ten "add eax, J+1"; ret. Returns I + 55.
static void WriteFunction(uint8_t* At, int I) {
  At[0] = 0xb8;
  memcpy(At + 1, &I, 4);
  for (int J = 0; J < 10; ++J) {
    const int Add = J + 1;
    At[5 + J * 5] = 0x05;
    memcpy(At + 6 + J * 5, &Add, 4);
  }
  At[55] = 0xc3;
}

static void GroupJit(void) {
  const int Count = 4096;
  const size_t Bytes = (size_t)Count * 64;
  uint8_t* Code = mmap(NULL, Bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (Code == MAP_FAILED) return;
  for (int I = 0; I < Count; ++I) WriteFunction(Code + I * 64, I);
  mprotect(Code, Bytes, PROT_READ | PROT_EXEC);
  int Wrong = 0;
  double Cold[MAX_SAMPLES], Warm[MAX_SAMPLES];
  int Samples = 0;
  // Cold: the first call of each function translates it. 32 functions per sample.
  for (int Base = 0; Base + 32 <= Count && Samples < MAX_SAMPLES; Base += 32, ++Samples) {
    double Start = NowNs();
    for (int I = Base; I < Base + 32; ++I) Wrong += ((Function)(uintptr_t)(Code + I * 64))() != I + 55;
    Cold[Samples] = (NowNs() - Start) / 32;
    Start = NowNs();
    for (int I = Base; I < Base + 32; ++I) Wrong += ((Function)(uintptr_t)(Code + I * 64))() != I + 55;
    Warm[Samples] = (NowNs() - Start) / 32;
  }
  Json J;
  JBegin(&J, "first_call");
  JStats(&J, Summarize(Cold, Samples));
  JInt(&J, "wrong_results", Wrong);
  JStr(&J, "notes", "ns per first call of a new 12-instruction function (translation + run)");
  JEnd(&J);
  Emit("second_call", NULL, Summarize(Warm, Samples), "ns per call of a function already translated");

  // Indirect calls through a table of 256 translated functions in random order.
  Function Table[256];
  for (int I = 0; I < 256; ++I) Table[I] = (Function)(uintptr_t)(Code + I * 64);
  uint8_t* Picks = malloc(1 << 16);
  for (int I = 0; I < (1 << 16); ++I) Picks[I] = (uint8_t)Random64();
  Stats S;
  MEASURE(S, 11, 1 << 16, {
    int Sum = 0;
    for (int I = 0; I < (1 << 16); ++I) Sum += Table[Picks[I]]();
    KEEP(Sum);
  });
  Emit("indirect_call_256", NULL, S, "ns per indirect call + return, random target among 256");
  MEASURE(S, 11, 1 << 16, {
    int Sum = 0;
    for (int I = 0; I < (1 << 16); ++I) Sum += Table[7]();
    KEEP(Sum);
  });
  Emit("indirect_call_same", NULL, S, "ns per indirect call + return, one target");
  free(Picks);
  munmap(Code, Bytes);

  // One large function: 4000 adds. The first call measures translation per guest instruction.
  {
    const int Adds = 4000;
    double Values[8];
    for (int Round = 0; Round < 8; ++Round) {
      uint8_t* Big = mmap(NULL, 32768, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
      if (Big == MAP_FAILED) return;
      Big[0] = 0x31;
      Big[1] = 0xc0; // xor eax, eax
      for (int I = 0; I < Adds; ++I) {
        const int Add = Round + 1;
        Big[2 + I * 5] = 0x05;
        memcpy(Big + 3 + I * 5, &Add, 4);
      }
      Big[2 + Adds * 5] = 0xc3;
      mprotect(Big, 32768, PROT_READ | PROT_EXEC);
      const double Start = NowNs();
      const int Result = ((Function)(uintptr_t)Big)();
      Values[Round] = (NowNs() - Start) / Adds;
      Wrong += Result != Adds * (Round + 1);
      munmap(Big, 32768);
    }
    Json B;
    JBegin(&B, "first_call_4000_instructions");
    JStats(&B, Summarize(Values, 8));
    JInt(&B, "wrong_results", Wrong);
    JStr(&B, "notes", "ns per guest instruction of a new straight-line function");
    JEnd(&B);
  }

  // Self-modifying code: patch the immediate of a function in a RWX page and call it.
  uint8_t* Smc = mmap(NULL, 8192, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (Smc != MAP_FAILED) {
    WriteFunction(Smc, 0);
    int SmcWrong = 0;
    MEASURE(S, 11, 200, {
      for (int I = 0; I < 200; ++I) {
        memcpy(Smc + 1, &I, 4);
        SmcWrong += ((Function)(uintptr_t)Smc)() != I + 55;
      }
    });
    Json M;
    JBegin(&M, "smc_patch_and_call");
    JStats(&M, S);
    JInt(&M, "wrong_results", SmcWrong);
    JStr(&M, "notes", "ns per patch of a translated function + call (RWX page)");
    JEnd(&M);
    // Data written next to hot code on the same page.
    volatile uint8_t* Data = Smc + 4000;
    MEASURE(S, 11, 200, {
      for (int I = 0; I < 200; ++I) {
        Data[0] = (uint8_t)I;
        SmcWrong += ((Function)(uintptr_t)Smc)() < 0;
      }
    });
    Emit("data_write_on_code_page_and_call", NULL, S, "ns per data store on the code's page + call");
    munmap(Smc, 8192);
  }
  // mprotect cycle on translated code: RX -> RW, patch, RX, call.
  uint8_t* Cycle = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (Cycle != MAP_FAILED) {
    WriteFunction(Cycle, 0);
    mprotect(Cycle, 4096, PROT_READ | PROT_EXEC);
    int CycleWrong = 0;
    MEASURE(S, 11, 100, {
      for (int I = 0; I < 100; ++I) {
        mprotect(Cycle, 4096, PROT_READ | PROT_WRITE);
        memcpy(Cycle + 1, &I, 4);
        mprotect(Cycle, 4096, PROT_READ | PROT_EXEC);
        CycleWrong += ((Function)(uintptr_t)Cycle)() != I + 55;
      }
    });
    Json C;
    JBegin(&C, "mprotect_patch_cycle");
    JStats(&C, S);
    JInt(&C, "wrong_results", CycleWrong);
    JStr(&C, "notes", "ns per mprotect RW + patch + mprotect RX + call");
    JEnd(&C);
    munmap(Cycle, 4096);
  }

  // Deep call chains: the return-address stack.
  MEASURE(S, 11, 1000, KEEP(PerfRecurse(1000)));
  Emit("recursion_depth_1000", NULL, S, "ns per call + return");
}

__attribute__((noinline)) int PerfRecurse(int N) {
  if (N <= 0) return 0;
  const int R = PerfRecurse(N - 1) + 1;
  CLOBBER();
  return R;
}

// ---- syscalls ------------------------------------------------------------------------------------------------------

static void* PipeEcho(void* Arg) {
  int* Fds = Arg;
  char C;
  while (read(Fds[0], &C, 1) == 1)
    if (write(Fds[1], &C, 1) != 1) break;
  return NULL;
}

static void* EventfdEcho(void* Arg) {
  int* Fds = Arg;
  uint64_t V;
  while (read(Fds[0], &V, 8) == 8)
    if (write(Fds[1], &V, 8) != 8) break;
  return NULL;
}

static atomic_int FutexWord;
static void* FutexEcho(void* Arg) {
  const int Rounds = *(int*)Arg;
  for (int R = 0; R < Rounds; ++R) {
    while (atomic_load(&FutexWord) != 1) syscall(SYS_futex, &FutexWord, FUTEX_WAIT_PRIVATE, 0, NULL, NULL, 0);
    atomic_store(&FutexWord, 0);
    syscall(SYS_futex, &FutexWord, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0);
  }
  return NULL;
}

static volatile sig_atomic_t Signals;
static void OnSignal(int Number) {
  (void)Number;
  ++Signals;
}

static void RoundTrip(const char* Probe, int Out, int In, size_t Size, int Rounds, const char* Notes) {
  char Buffer[8] = {1}; // an eventfd counter must not be written with 0
  double Values[MAX_SAMPLES];
  int Count = 0;
  for (int Sample = 0; Sample < 11; ++Sample) {
    const double Start = NowNs();
    for (int R = 0; R < Rounds; ++R) {
      if (write(Out, Buffer, Size) != (ssize_t)Size || read(In, Buffer, Size) != (ssize_t)Size) {
        Rounds = 0;
        break;
      }
    }
    if (Rounds) Values[Count++] = (NowNs() - Start) / Rounds;
  }
  Emit(Probe, NULL, Summarize(Values, Count), Notes);
}

static void* Noop(void* Arg) {
  return Arg;
}

static void GroupSyscalls(void) {
  Stats S;
  // Calls per sample. A failing call is logged to the SD card by the launcher, so the failing probes use fewer.
  int Calls = 20000;
#define SYSCALL_PROBE(Name, Expression)  \
  MEASURE(S, 11, Calls, {                \
    for (int I = 0; I < Calls; ++I) {    \
      long R_ = (long)(Expression);      \
      KEEP(R_);                          \
    }                                    \
  });                                    \
  Emit(Name, NULL, S, "ns per call")
  SYSCALL_PROBE("getpid", syscall(SYS_getpid));
  SYSCALL_PROBE("gettid", syscall(SYS_gettid));
  SYSCALL_PROBE("getuid", syscall(SYS_getuid));
  SYSCALL_PROBE("clock_gettime_monotonic", ({
                  struct timespec T;
                  clock_gettime(CLOCK_MONOTONIC, &T);
                  T.tv_nsec;
                }));
  SYSCALL_PROBE("clock_gettime_realtime", ({
                  struct timespec T;
                  clock_gettime(CLOCK_REALTIME, &T);
                  T.tv_nsec;
                }));
  SYSCALL_PROBE("clock_gettime_raw_syscall", ({
                  struct timespec T;
                  syscall(SYS_clock_gettime, CLOCK_MONOTONIC, &T);
                  T.tv_nsec;
                }));
  SYSCALL_PROBE("gettimeofday", ({
                  struct timeval T;
                  gettimeofday(&T, NULL);
                  T.tv_usec;
                }));
  SYSCALL_PROBE("sched_yield", sched_yield());
  SYSCALL_PROBE("sigprocmask", ({
                  sigset_t Set;
                  sigprocmask(SIG_BLOCK, NULL, &Set);
                  0;
                }));
  SYSCALL_PROBE("futex_wake_nobody", syscall(SYS_futex, &FutexWord, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0));
  Calls = 200;
  SYSCALL_PROBE("futex_wait_value_mismatch", syscall(SYS_futex, &FutexWord, FUTEX_WAIT_PRIVATE, 12345, NULL, NULL, 0));
  Calls = 20000;

  const int Null = open("/dev/null", O_WRONLY | O_CLOEXEC), Zero = open("/dev/zero", O_RDONLY | O_CLOEXEC);
  static char Page[65536];
  SYSCALL_PROBE("write_dev_null_1", write(Null, Page, 1));
  SYSCALL_PROBE("write_dev_null_64k", write(Null, Page, sizeof(Page)));
  SYSCALL_PROBE("read_dev_zero_1", read(Zero, Page, 1));
  SYSCALL_PROBE("read_dev_zero_64k", read(Zero, Page, sizeof(Page)));
  SYSCALL_PROBE("fstat", ({
                  struct stat St;
                  fstat(Null, &St);
                }));
  SYSCALL_PROBE("stat_etc_passwd", ({
                  struct stat St;
                  stat("/etc/passwd", &St);
                }));
  Calls = 200;
  SYSCALL_PROBE("stat_missing", ({
                  struct stat St;
                  stat("/etc/no-such-file-here", &St);
                }));
  Calls = 20000;
  SYSCALL_PROBE("open_close_dev_null", close(open("/dev/null", O_RDONLY | O_CLOEXEC)));
  SYSCALL_PROBE("open_close_etc_passwd", close(open("/etc/passwd", O_RDONLY | O_CLOEXEC)));
  SYSCALL_PROBE("getcwd", ({
                  char Cwd[PATH_MAX];
                  getcwd(Cwd, sizeof(Cwd)) != NULL;
                }));
  close(Null);
  close(Zero);

  int Ready[2];
  if (pipe2(Ready, O_CLOEXEC) == 0) {
    if (write(Ready[1], "x", 1) != 1) return;
    SYSCALL_PROBE("poll_ready", ({
                    struct pollfd P = {Ready[0], POLLIN, 0};
                    poll(&P, 1, 0);
                  }));
    SYSCALL_PROBE("select_ready", ({
                    fd_set Set;
                    FD_ZERO(&Set);
                    FD_SET(Ready[0], &Set);
                    struct timeval T = {0, 0};
                    select(Ready[0] + 1, &Set, NULL, NULL, &T);
                  }));
    const int Epoll = epoll_create1(EPOLL_CLOEXEC);
    struct epoll_event Event = {.events = EPOLLIN, .data.fd = Ready[0]};
    epoll_ctl(Epoll, EPOLL_CTL_ADD, Ready[0], &Event);
    SYSCALL_PROBE("epoll_wait_ready", ({
                    struct epoll_event Out;
                    epoll_wait(Epoll, &Out, 1, 0);
                  }));
    close(Epoll);
    close(Ready[0]);
    close(Ready[1]);
  }

  // Memory system calls.
  SYSCALL_PROBE("mmap_munmap_4k", ({
                  void* P = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
                  munmap(P, 4096);
                }));
  SYSCALL_PROBE("brk_query", syscall(SYS_brk, 0));
#undef SYSCALL_PROBE

  // Round trips: thread to thread through pipes, eventfd and futex; process to process through pipes and a
  // socketpair.
  {
    int A[2], B[2];
    if (pipe2(A, O_CLOEXEC) == 0 && pipe2(B, O_CLOEXEC) == 0) {
      int Fds[2] = {A[0], B[1]};
      pthread_t T;
      pthread_create(&T, NULL, PipeEcho, Fds);
      RoundTrip("pipe_round_trip_threads", A[1], B[0], 1, 2000, "ns per 1-byte round trip between two threads");
      close(A[1]);
      pthread_join(T, NULL);
      close(A[0]);
      close(B[0]);
      close(B[1]);
    }
    const int E1 = eventfd(0, EFD_CLOEXEC), E2 = eventfd(0, EFD_CLOEXEC);
    if (E1 >= 0 && E2 >= 0) {
      int Fds[2] = {E1, E2};
      pthread_t T;
      pthread_create(&T, NULL, EventfdEcho, Fds);
      RoundTrip("eventfd_round_trip_threads", E1, E2, 8, 2000, "ns per round trip between two threads");
      pthread_cancel(T);
      pthread_join(T, NULL);
      close(E1);
      close(E2);
    }
    int Rounds = 2000 * 12;
    atomic_store(&FutexWord, 0);
    pthread_t T;
    pthread_create(&T, NULL, FutexEcho, &Rounds);
    double Values[12];
    for (int Sample = 0; Sample < 12; ++Sample) {
      const double Start = NowNs();
      for (int R = 0; R < 2000; ++R) {
        atomic_store(&FutexWord, 1);
        syscall(SYS_futex, &FutexWord, FUTEX_WAKE_PRIVATE, 1, NULL, NULL, 0);
        while (atomic_load(&FutexWord) != 0) syscall(SYS_futex, &FutexWord, FUTEX_WAIT_PRIVATE, 1, NULL, NULL, 0);
      }
      Values[Sample] = (NowNs() - Start) / 2000;
    }
    pthread_join(T, NULL);
    Emit("futex_round_trip_threads", NULL, Summarize(Values + 1, 11), "ns per wake-and-wait round trip");
  }
  {
    int A[2], B[2];
    if (pipe2(A, O_CLOEXEC) == 0 && pipe2(B, O_CLOEXEC) == 0) {
      const pid_t Child = fork();
      if (Child == 0) {
        int Fds[2] = {A[0], B[1]};
        close(A[1]);
        close(B[0]);
        PipeEcho(Fds);
        _exit(0);
      }
      close(A[0]);
      close(B[1]);
      RoundTrip("pipe_round_trip_processes", A[1], B[0], 1, 2000, "ns per 1-byte round trip between two processes");
      close(A[1]);
      close(B[0]);
      waitpid(Child, NULL, 0);
    }
    int Pair[2];
    if (socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, Pair) == 0) {
      const pid_t Child = fork();
      if (Child == 0) {
        int Fds[2] = {Pair[1], Pair[1]};
        close(Pair[0]);
        PipeEcho(Fds);
        _exit(0);
      }
      close(Pair[1]);
      RoundTrip("unix_socket_round_trip_processes", Pair[0], Pair[0], 1, 2000, "ns per 1-byte round trip");
      close(Pair[0]);
      waitpid(Child, NULL, 0);
    }
  }

  // Signals delivered to the process itself.
  struct sigaction Action = {0};
  Action.sa_handler = OnSignal;
  sigaction(SIGUSR1, &Action, NULL);
  MEASURE(S, 11, 2000, {
    for (int I = 0; I < 2000; ++I) kill(getpid(), SIGUSR1);
  });
  Emit("signal_self_round_trip", NULL, S, "ns per kill(self) + handler + return");

  // Sleep accuracy.
  const long Requests[] = {0, 50000, 1000000, 10000000};
  for (size_t R = 0; R < COUNT(Requests); ++R) {
    double Values[100];
    const int Count = Requests[R] >= 10000000 ? 30 : 100;
    for (int I = 0; I < Count; ++I) {
      struct timespec T = {0, Requests[R]};
      const double Start = NowNs();
      nanosleep(&T, NULL);
      Values[I] = NowNs() - Start;
    }
    char Config[64];
    snprintf(Config, sizeof(Config), "{\"requested_ns\":%ld}", Requests[R]);
    Emit("nanosleep_accuracy", Config, Summarize(Values, Count), "ns slept");
  }

  // Thread and process creation.
  double Values[100];
  for (int I = 0; I < 50; ++I) {
    pthread_t T;
    const double Start = NowNs();
    pthread_create(&T, NULL, Noop, NULL);
    pthread_join(T, NULL);
    Values[I] = NowNs() - Start;
  }
  Emit("pthread_create_join", NULL, Summarize(Values, 50), "ns per create + join");
  for (int I = 0; I < 30; ++I) {
    const double Start = NowNs();
    const pid_t Child = fork();
    if (Child == 0) _exit(0);
    waitpid(Child, NULL, 0);
    Values[I] = NowNs() - Start;
  }
  Emit("fork_exit_wait", NULL, Summarize(Values, 30), "ns per fork + _exit + waitpid");
  for (int I = 0; I < 20; ++I) {
    const double Start = NowNs();
    const pid_t Child = vfork();
    if (Child == 0) {
      execl("/bin/true", "true", (char*)NULL);
      _exit(127);
    }
    waitpid(Child, NULL, 0);
    Values[I] = NowNs() - Start;
  }
  Emit("vfork_exec_true_wait", NULL, Summarize(Values, 20), "ns per vfork + execve /bin/true + waitpid");
  for (int I = 0; I < 20; ++I) {
    char* Argv[] = {"true", NULL};
    pid_t Child;
    const double Start = NowNs();
    if (posix_spawn(&Child, "/bin/true", NULL, NULL, Argv, environ) == 0) waitpid(Child, NULL, 0);
    Values[I] = NowNs() - Start;
  }
  Emit("posix_spawn_true_wait", NULL, Summarize(Values, 20), "ns per posix_spawn /bin/true + waitpid");
}

// ---- threads -------------------------------------------------------------------------------------------------------

typedef struct {
  int Index;
  atomic_int* Arrived;
  int Count;
  double Ns;
  uint64_t Iterations;
} WorkArgs;

static void* SpinWork(void* Raw) {
  WorkArgs* A = Raw;
  atomic_fetch_add(A->Arrived, 1);
  while (atomic_load(A->Arrived) < A->Count) {}
  const double Start = NowNs();
  uint64_t X = (uint64_t)A->Index;
  for (uint64_t I = 0; I < A->Iterations; ++I) __asm__ volatile("add $3, %0\n mov %0, %%rdx\n shr $7, %%rdx\n xor %%rdx, %0" : "+r"(X) : : "rdx");
  KEEP(X);
  A->Ns = NowNs() - Start;
  return NULL;
}

static uint64_t* TsoArray;
static void TsoLoop(Stats* S) {
  MEASURE(*S, 7, 1 << 22, {
    uint64_t Sum = 0;
    for (int R = 0; R < 4; ++R)
      for (size_t I = 0; I < (1 << 20); ++I) {
        TsoArray[I] += I;
        Sum += TsoArray[(I * 7) & ((1 << 20) - 1)];
      }
    KEEP(Sum);
  });
}

static int SleeperPipe[2];
static void* Sleeper(void* Arg) {
  (void)Arg;
  char C;
  if (read(SleeperPipe[0], &C, 1) < 0) return NULL;
  return NULL;
}

typedef struct {
  atomic_int Flag;
  int Data;
  atomic_int Go;
  int Rounds;
  int Violations;
} MessagePassing;

static void* MpWriter(void* Raw) {
  MessagePassing* M = Raw;
  for (int R = 1; R <= M->Rounds; ++R) {
    while (atomic_load_explicit(&M->Go, memory_order_relaxed) != R) {}
    // x86 stores are seen in order: data first, then the flag. Relaxed C atomics compile to plain moves on x86.
    __atomic_store_n(&M->Data, R, __ATOMIC_RELAXED);
    atomic_store_explicit(&M->Flag, R, memory_order_relaxed);
  }
  return NULL;
}

static pthread_mutex_t MutexLock = PTHREAD_MUTEX_INITIALIZER;
static uint64_t MutexShared;
static void* MutexWorker(void* Arg) {
  for (int I = 0; I < 100000; ++I) {
    pthread_mutex_lock(&MutexLock);
    ++MutexShared;
    pthread_mutex_unlock(&MutexLock);
  }
  return Arg;
}

static atomic_int Ball;
static void* BallWorker(void* Arg) {
  const int N = *(const int*)Arg;
  for (int R = 0; R < N; ++R) {
    while (atomic_load(&Ball) % 2 != 1) {}
    atomic_fetch_add(&Ball, 1);
  }
  return NULL;
}

static void GroupThreads(void) {
  // TSO cost: one memory-heavy loop with this thread alone, then with a second (sleeping) thread alive.
  TsoArray = AllocPages(8 << 20);
  if (TsoArray) {
    Stats Alone, WithThread;
    TsoLoop(&Alone);
    if (pipe2(SleeperPipe, O_CLOEXEC) == 0) {
      pthread_t T;
      pthread_create(&T, NULL, Sleeper, NULL);
      TsoLoop(&WithThread);
      if (write(SleeperPipe[1], "x", 1) != 1) {}
      pthread_join(T, NULL);
      Json J;
      JBegin(&J, "tso_cost");
      JNum(&J, "alone_ns_per_iteration", Alone.Median);
      JNum(&J, "with_second_thread_ns_per_iteration", WithThread.Median);
      JNum(&J, "ratio", WithThread.Median / Alone.Median);
      JStr(&J, "notes", "the launcher turns x86 memory ordering (TSO) on when a process gets a second thread");
      JEnd(&J);
    }
    munmap(TsoArray, 8 << 20);
  }

  // Core scaling: the same fixed work on 1, 2, 4 and 6 threads at once.
  const int Counts[] = {1, 2, 4, 6, 8};
  for (size_t C = 0; C < COUNT(Counts); ++C) {
    const int N = Counts[C];
    if (N > Cpus + 2) break;
    atomic_int Arrived = 0;
    WorkArgs Args[8];
    pthread_t Threads[8];
    for (int I = 0; I < N; ++I) {
      Args[I] = (WorkArgs) {.Index = I, .Arrived = &Arrived, .Count = N, .Iterations = 20000000};
      pthread_create(&Threads[I], NULL, SpinWork, &Args[I]);
    }
    double Values[8];
    for (int I = 0; I < N; ++I) {
      pthread_join(Threads[I], NULL);
      Values[I] = Args[I].Ns;
    }
    char Config[64];
    snprintf(Config, sizeof(Config), "{\"threads\":%d,\"online_cpus\":%ld}", N, Cpus);
    Emit("core_scaling", Config, Summarize(Values, N), "ns per thread for fixed work; equal to 1 thread = perfect scaling");
  }

  // Message passing litmus: a reader that sees the flag must see the data. Any violation breaks x86 semantics.
  {
    MessagePassing M = {.Rounds = 200000};
    pthread_t T;
    pthread_create(&T, NULL, MpWriter, &M);
    const double Start = NowNs();
    for (int R = 1; R <= M.Rounds; ++R) {
      atomic_store_explicit(&M.Go, R, memory_order_relaxed);
      while (atomic_load_explicit(&M.Flag, memory_order_relaxed) != R) {}
      if (__atomic_load_n(&M.Data, __ATOMIC_RELAXED) != R) ++M.Violations;
    }
    const double Ns = (NowNs() - Start) / M.Rounds;
    pthread_join(T, NULL);
    Json J;
    JBegin(&J, "litmus_message_passing");
    JInt(&J, "rounds", M.Rounds);
    JInt(&J, "violations", M.Violations);
    JNum(&J, "ns_per_round", Ns);
    JStr(&J, "notes", "violations must be 0");
    JEnd(&J);
  }

  // Mutex under contention: 4 threads.
  {
    const int N = Cpus >= 4 ? 4 : 2;
    pthread_t Threads[4];
    const double Start = NowNs();
    for (int I = 0; I < N; ++I) pthread_create(&Threads[I], NULL, MutexWorker, NULL);
    for (int I = 0; I < N; ++I) pthread_join(Threads[I], NULL);
    Json J;
    JBegin(&J, "mutex_contended");
    char Config[48];
    snprintf(Config, sizeof(Config), "{\"threads\":%d}", N);
    JRaw(&J, "config", Config);
    JNum(&J, "ns_per_lock", (NowNs() - Start) / (N * 100000.0));
    JBool(&J, "correct", MutexShared == (uint64_t)N * 100000);
    JEnd(&J);
  }

  // Atomic ping-pong between two threads (cache-line transfer, no system calls).
  {
    atomic_store(&Ball, 0);
    pthread_t T;
    const int Rounds = 200000;
    int Arg = Rounds;
    pthread_create(&T, NULL, BallWorker, &Arg);
    const double Start = NowNs();
    for (int R = 0; R < Rounds; ++R) {
      while (atomic_load(&Ball) % 2 != 0) {}
      atomic_fetch_add(&Ball, 1);
    }
    const double Ns = (NowNs() - Start) / Rounds;
    pthread_join(T, NULL);
    Json J;
    JBegin(&J, "atomic_ping_pong");
    JNum(&J, "ns_per_round_trip", Ns);
    JEnd(&J);
  }
}

// ---- libc ----------------------------------------------------------------------------------------------------------

static const size_t LibcSizes[] = {8, 16, 32, 64, 128, 256, 1 << 10, 4 << 10, 16 << 10, 64 << 10, 256 << 10, 1 << 20, 4 << 20, 16 << 20, 64 << 20};

static void GroupLibc(void) {
  const size_t Largest = 64 << 20;
  uint8_t* A = AllocPages(Largest + 4096);
  uint8_t* B = AllocPages(Largest + 4096);
  if (!A || !B) return;
  memset(A, 'a', Largest + 4096);
  memset(B, 'a', Largest + 4096);
  Stats S;
  char Config[96];
  for (size_t Align = 0; Align <= 1; ++Align) {
    for (size_t Z = 0; Z < COUNT(LibcSizes); ++Z) {
      const size_t Size = LibcSizes[Z];
      // About 16 MiB of work per sample, at least two calls (same as the native probe).
      const uint64_t Calls = (16 << 20) / Size > 2 ? (16 << 20) / Size : 2;
      uint8_t* Src = A + Align;
      uint8_t* Dst = B + (Align ? 3 : 0);
      snprintf(Config, sizeof(Config), "{\"bytes\":%zu,\"misalign\":%zu}", Size, Align);
#define LIBC(Name, ...)                                                                  \
  MEASURE(S, 5, Calls, {                                                                 \
    for (uint64_t I = 0; I < Calls; ++I) {                                               \
      __VA_ARGS__;                                                                       \
      CLOBBER();                                                                         \
    }                                                                                    \
  });                                                                                    \
  EmitRate(Name, Config, S, "gb_per_s", (double)Size / S.Median, "ns per call, glibc")
      LIBC("memcpy", memcpy(Dst, Src, Size));
      LIBC("memmove_overlap", memmove(Dst + 1, Dst, Size - 1));
      LIBC("memset", memset(Dst, (int)I, Size));
      memcpy(Dst, Src, Size);
      LIBC("memcmp_equal", KEEP(memcmp(Dst, Src, Size)));
      Src[Size - 1] = 0;
      LIBC("strlen", KEEP(strlen((const char*)Src)));
      Src[Size - 1] = 'a';
#undef LIBC
    }
  }
  munmap(A, Largest + 4096);
  munmap(B, Largest + 4096);
}

// ---- AVX -----------------------------------------------------------------------------------------------------------

static __attribute__((target("avx2"), noinline)) void AvxArithmetic(uint64_t Calls) {
  __m256i Value = _mm256_setzero_si256();
  const __m256i Step = _mm256_set1_epi32(1);
  for (uint64_t I = 0; I < Calls; ++I) {
    __asm__ volatile("vpaddd %1, %0, %0" : "+x"(Value) : "x"(Step));
  }
}

static void GroupAvx(void) {
  const size_t Size = 1 << 20;
  const uint64_t Calls = 16;
  char* Src = AllocPages(Size);
  char* Dst = AllocPages(Size);
  if (!Src || !Dst) {
    if (Src) munmap(Src, Size);
    if (Dst) munmap(Dst, Size);
    return;
  }
  memset(Src, 'a', Size - 1);
  Src[Size - 1] = 0;
  void* (*volatile Copy)(void*, const void*, size_t) = memcpy;
  size_t (*volatile Length)(const char*) = strlen;
  Stats S;
  MEASURE(S, 5, Calls, {
    for (uint64_t I = 0; I < Calls; ++I) Copy(Dst, Src, Size);
  });
  EmitRate("memcpy", "{\"bytes\":1048576}", S, "gb_per_s", (double)Size / S.Median, "ns per call, glibc");
  MEASURE(S, 5, Calls, {
    for (uint64_t I = 0; I < Calls; ++I) KEEP(Length(Src));
  });
  EmitRate("strlen", "{\"bytes\":1048576}", S, "gb_per_s", (double)Size / S.Median, "ns per call, glibc");
  munmap(Src, Size);
  munmap(Dst, Size);

  unsigned A, B, C, D;
  __cpuid(1, A, B, C, D);
  if (Features.Avx2 && (C & (1u << 27))) {
    unsigned XCR0, High;
    __asm__ volatile("xgetbv" : "=a"(XCR0), "=d"(High) : "c"(0));
    if ((XCR0 & 6) == 6) {
      const uint64_t Iterations = 1 << 20;
      MEASURE(S, 5, Iterations, { AvxArithmetic(Iterations); });
      EmitRate("vpaddd_ymm", "{}", S, "gops", 1.0 / S.Median, "ns per dependent 256-bit add");
    }
  }
}

// ---- fs ------------------------------------------------------------------------------------------------------------

static void RemoveTree(const char* Path) {
  pid_t Child;
  char* Argv[] = {"rm", "-rf", (char*)Path, NULL};
  if (posix_spawn(&Child, "/bin/rm", NULL, NULL, Argv, environ) == 0) waitpid(Child, NULL, 0);
}

static const size_t TransferSizes[] = {4 << 10, 16 << 10, 64 << 10, 128 << 10, 256 << 10, 512 << 10, 1 << 20, 2 << 20, 4 << 20, 8 << 20};

static void GroupFs(void) {
  char Dir[PATH_MAX + 64], File[PATH_MAX + 96], Config[160];
  snprintf(Dir, sizeof(Dir), "%s/fs", Scratch);
  mkdir(Dir, 0755);
  snprintf(File, sizeof(File), "%s/seq.bin", Dir);
  uint8_t* Buffer = AllocPages(8 << 20);
  for (size_t I = 0; I < (8 << 20); ++I) Buffer[I] = (uint8_t)(I * 7);
  double* Calls = malloc(sizeof(double) * 8192);
  for (size_t T = 0; T < COUNT(TransferSizes); ++T) {
    const size_t Transfer = TransferSizes[T], Total = Transfer < (64 << 10) ? 8 << 20 : 32 << 20;
    const int Fd = open(File, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
    int Count = 0, Errors = 0;
    const double Start = NowNs();
    for (size_t Offset = 0; Fd >= 0 && Offset < Total; Offset += Transfer) {
      const double T0 = NowNs();
      Errors += write(Fd, Buffer, Transfer) != (ssize_t)Transfer;
      if (Count < 8192) Calls[Count++] = NowNs() - T0;
    }
    const double SyncStart = NowNs();
    if (Fd >= 0) fsync(Fd);
    const double End = NowNs();
    if (Fd >= 0) close(Fd);
    snprintf(Config, sizeof(Config), "{\"transfer_bytes\":%zu,\"total_bytes\":%zu}", Transfer, Total);
    Json J;
    JBegin(&J, "sequential_write");
    JRaw(&J, "config", Config);
    JStats(&J, Summarize(Calls, Count));
    JNum(&J, "mb_per_s", (double)Total / (End - Start) * 1e3);
    JNum(&J, "fsync_ms", (End - SyncStart) / 1e6);
    JInt(&J, "errors", Errors);
    JStr(&J, "notes", "per-call ns; throughput includes the final fsync");
    JEnd(&J);
  }
  for (size_t T = 0; T < COUNT(TransferSizes); ++T) {
    const size_t Transfer = TransferSizes[T], Total = Transfer < (64 << 10) ? 8 << 20 : 32 << 20;
    for (int Pass = 1; Pass <= (Transfer == (1 << 20) ? 2 : 1); ++Pass) {
      const int Fd = open(File, O_RDONLY | O_CLOEXEC);
      int Count = 0, Errors = 0;
      const double Start = NowNs();
      for (size_t Offset = 0; Fd >= 0 && Offset < Total; Offset += Transfer) {
        const double T0 = NowNs();
        Errors += pread(Fd, Buffer, Transfer, (off_t)Offset) != (ssize_t)Transfer;
        if (Count < 8192) Calls[Count++] = NowNs() - T0;
      }
      const double End = NowNs();
      if (Fd >= 0) close(Fd);
      snprintf(Config, sizeof(Config), "{\"transfer_bytes\":%zu,\"total_bytes\":%zu,\"pass\":%d}", Transfer, Total, Pass);
      Json J;
      JBegin(&J, "sequential_read");
      JRaw(&J, "config", Config);
      JStats(&J, Summarize(Calls, Count));
      JNum(&J, "mb_per_s", (double)Total / (End - Start) * 1e3);
      JInt(&J, "errors", Errors);
      JEnd(&J);
    }
  }
  {
    const int Fd = open(File, O_RDONLY | O_CLOEXEC);
    for (size_t Misalign = 0; Misalign <= 123; Misalign += 123) {
      int Count = 0;
      for (int I = 0; I < 500 && Fd >= 0; ++I) {
        const off_t Offset = (off_t)((Random64() % ((32 << 20) / 4096 - 1)) * 4096 + Misalign);
        const double T0 = NowNs();
        if (pread(Fd, Buffer, 4096, Offset) != 4096) break;
        Calls[Count++] = NowNs() - T0;
      }
      snprintf(Config, sizeof(Config), "{\"misalign\":%zu}", Misalign);
      Emit("random_read_4k", Config, Summarize(Calls, Count), "ns per pread");
    }
    // A private file mapping read through.
    void* Map = Fd >= 0 ? mmap(NULL, 32 << 20, PROT_READ, MAP_PRIVATE, Fd, 0) : MAP_FAILED;
    if (Map != MAP_FAILED) {
      const double Start = NowNs();
      uint64_t Sum = 0;
      for (size_t I = 0; I < (32 << 20); I += 4096) Sum += ((volatile uint8_t*)Map)[I];
      KEEP(Sum);
      Json J;
      JBegin(&J, "mmap_file_first_touch");
      JNum(&J, "ns_per_page", (NowNs() - Start) / ((32 << 20) / 4096));
      JNum(&J, "mb_per_s", (double)(32 << 20) / (NowNs() - Start) * 1e3);
      JEnd(&J);
      munmap(Map, 32 << 20);
    }
    if (Fd >= 0) close(Fd);
  }
  unlink(File);

  // Small files and metadata.
  const int Count = 200;
  double Create[200], Hit[200], Miss[200], OpenRead[200], Unlink[200], Rename[100], Mkdir[100], Symlink[100], Chmod[100],
    Link[100], Fsync[50];
  char Name[PATH_MAX + 160], Other[PATH_MAX + 160];
  for (int I = 0; I < Count; ++I) {
    snprintf(Name, sizeof(Name), "%s/small%04d", Dir, I);
    const double T0 = NowNs();
    const int Fd = open(Name, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0644);
    if (Fd >= 0) {
      if (write(Fd, Buffer, 4096) != 4096) {}
      close(Fd);
    }
    Create[I] = NowNs() - T0;
  }
  for (int I = 0; I < Count; ++I) {
    struct stat St;
    snprintf(Name, sizeof(Name), "%s/small%04d", Dir, I);
    snprintf(Other, sizeof(Other), "%s/missing%04d", Dir, I);
    double T0 = NowNs();
    stat(Name, &St);
    Hit[I] = NowNs() - T0;
    T0 = NowNs();
    stat(Other, &St);
    Miss[I] = NowNs() - T0;
    T0 = NowNs();
    const int Fd = open(Name, O_RDONLY | O_CLOEXEC);
    if (Fd >= 0) {
      if (read(Fd, Buffer, 4096) < 0) {}
      close(Fd);
    }
    OpenRead[I] = NowNs() - T0;
  }
  double List[5];
  int Listed = 0;
  for (int Pass = 0; Pass < 5; ++Pass) {
    const double T0 = NowNs();
    DIR* D = opendir(Dir);
    Listed = 0;
    while (D && readdir(D)) ++Listed;
    if (D) closedir(D);
    List[Pass] = NowNs() - T0;
  }
  snprintf(Name, sizeof(Name), "%s/small0000", Dir);
  snprintf(Other, sizeof(Other), "%s/renamed", Dir);
  for (int I = 0; I < 100; ++I) {
    double T0 = NowNs();
    rename(I % 2 ? Other : Name, I % 2 ? Name : Other);
    Rename[I] = NowNs() - T0;
    char Sub[PATH_MAX + 200];
    snprintf(Sub, sizeof(Sub), "%s/dir%03d", Dir, I);
    T0 = NowNs();
    mkdir(Sub, 0755);
    rmdir(Sub);
    Mkdir[I] = NowNs() - T0;
    snprintf(Sub, sizeof(Sub), "%s/link%03d", Dir, I);
    T0 = NowNs();
    if (symlink("small0001", Sub) == 0) {
      char Target[64];
      if (readlink(Sub, Target, sizeof(Target)) < 0) {}
      unlink(Sub);
    }
    Symlink[I] = NowNs() - T0;
    T0 = NowNs();
    chmod(Name, I % 2 ? 0600 : 0644);
    Chmod[I] = NowNs() - T0;
    snprintf(Sub, sizeof(Sub), "%s/hard%03d", Dir, I);
    T0 = NowNs();
    if (link(Name, Sub) == 0) unlink(Sub);
    Link[I] = NowNs() - T0;
  }
  {
    const int Fd = open(Name, O_WRONLY | O_CLOEXEC);
    for (int I = 0; I < 50 && Fd >= 0; ++I) {
      const double T0 = NowNs();
      if (pwrite(Fd, Buffer, 4096, 0) != 4096) {}
      fsync(Fd);
      Fsync[I] = NowNs() - T0;
    }
    if (Fd >= 0) close(Fd);
  }
  for (int I = 0; I < Count; ++I) {
    snprintf(Name, sizeof(Name), "%s/small%04d", Dir, I);
    const double T0 = NowNs();
    unlink(Name);
    Unlink[I] = NowNs() - T0;
  }
  Emit("create_write_4k_close", NULL, Summarize(Create, Count), NULL);
  Emit("stat_hit", NULL, Summarize(Hit, Count), NULL);
  Emit("stat_miss", NULL, Summarize(Miss, Count), NULL);
  Emit("open_read_4k_close", NULL, Summarize(OpenRead, Count), NULL);
  Emit("rename", NULL, Summarize(Rename, 100), NULL);
  Emit("mkdir_rmdir", NULL, Summarize(Mkdir, 100), NULL);
  Emit("symlink_readlink_unlink", NULL, Summarize(Symlink, 100), NULL);
  Emit("chmod", NULL, Summarize(Chmod, 100), NULL);
  Emit("link_unlink", NULL, Summarize(Link, 100), NULL);
  Emit("pwrite_4k_fsync", NULL, Summarize(Fsync, 50), NULL);
  Emit("unlink", NULL, Summarize(Unlink, Count), NULL);
  {
    Json J;
    JBegin(&J, "readdir");
    JStats(&J, Summarize(List, 5));
    JInt(&J, "entries", Listed);
    JEnd(&J);
  }
  free(Calls);
  munmap(Buffer, 8 << 20);
  RemoveTree(Dir);
}

// ---- namespace -----------------------------------------------------------------------------------------------------

// Names the SD card's exFAT cannot hold (here: a colon) go to the launcher's managed store; the rest are native files.
static void DatasetName(char* Out, size_t Size, const char* Root, int I, int Managed) {
  snprintf(Out, Size, "%s/d%04d/%s%06d", Root, I / 100, Managed ? "m:" : "n_", I);
}

static void Lookups(const char* Probe, const char* Config, const char* Root, int Names, int Managed, int Present) {
  double Values[400];
  int Count = 0;
  char Path[PATH_MAX + 128];
  for (int K = 0; K < 400; ++K) {
    struct stat St;
    int I = Names ? (int)(Random64() % (uint64_t)Names) : 0;
    if (Managed) I -= I % 10;      // every tenth name is managed
    else if (I % 10 == 0) I += 1;  // the others are native
    if (Present && I >= Names) continue;
    if (Present) DatasetName(Path, sizeof(Path), Root, I, Managed);
    else snprintf(Path, sizeof(Path), "%s/d%04d/%s%06d-missing", Root, I / 100, Managed ? "m:" : "n_", I);
    const double T0 = NowNs();
    const int R = stat(Path, &St);
    Values[Count++] = NowNs() - T0;
    (void)R;
  }
  Emit(Probe, Config, Summarize(Values, Count), "ns per stat");
}

static void GroupNamespace(void) {
  const int Sizes[] = {0, 1000, 10000, 30000, 100000};
  char Root[PATH_MAX + 64], Config[96], Path[PATH_MAX + 160], Control[PATH_MAX + 64];
  // A small control folder outside the dataset: its lookups must not get slower as the dataset grows.
  snprintf(Control, sizeof(Control), "%s/control", Scratch);
  mkdir(Control, 0755);
  for (int I = 0; I < 10; ++I) {
    snprintf(Path, sizeof(Path), "%s/c%d", Control, I);
    close(open(Path, O_WRONLY | O_CREAT | O_CLOEXEC, 0644));
  }
  for (size_t Z = 0; Z < COUNT(Sizes); ++Z) {
    const int Names = Sizes[Z];
    if (Names > 10000 && !Big) break;
    snprintf(Root, sizeof(Root), "%s/ns%d", Scratch, Names);
    mkdir(Root, 0755);
    const double Start = NowNs();
    int Failed = 0;
    for (int I = 0; I < Names; ++I) {
      if (I % 100 == 0) {
        snprintf(Path, sizeof(Path), "%s/d%04d", Root, I / 100);
        mkdir(Path, 0755);
      }
      DatasetName(Path, sizeof(Path), Root, I, I % 10 == 0);
      const int Fd = open(Path, O_WRONLY | O_CREAT | O_CLOEXEC, 0644);
      if (Fd < 0) ++Failed;
      else close(Fd);
    }
    const double Built = NowNs() - Start;
    snprintf(Config, sizeof(Config), "{\"names\":%d,\"managed_every\":10,\"per_directory\":100}", Names);
    Json J;
    JBegin(&J, "build");
    JRaw(&J, "config", Config);
    JNum(&J, "ns_per_name", Names ? Built / Names : 0);
    JInt(&J, "failed", Failed);
    JEnd(&J);
    if (Names) {
      Lookups("stat_native_hit", Config, Root, Names, 0, 1);
      Lookups("stat_native_miss", Config, Root, Names, 0, 0);
      Lookups("stat_managed_hit", Config, Root, Names, 1, 1);
      Lookups("stat_managed_miss", Config, Root, Names, 1, 0);
      double Values[20];
      for (int K = 0; K < 20; ++K) {
        snprintf(Path, sizeof(Path), "%s/d%04d", Root, (int)(Random64() % (uint64_t)((Names + 99) / 100)));
        const double T0 = NowNs();
        DIR* D = opendir(Path);
        while (D && readdir(D)) {}
        if (D) closedir(D);
        Values[K] = NowNs() - T0;
      }
      Emit("readdir_100", Config, Summarize(Values, 20), "ns per opendir + readdir of a 100-name folder");
      // Rename a whole dataset folder of 100 names back and forth.
      char From[PATH_MAX + 128], To[PATH_MAX + 128];
      snprintf(From, sizeof(From), "%s/d0000", Root);
      snprintf(To, sizeof(To), "%s/moved", Root);
      for (int K = 0; K < 20; ++K) {
        const double T0 = NowNs();
        rename(K % 2 ? To : From, K % 2 ? From : To);
        Values[K] = NowNs() - T0;
      }
      Emit("rename_folder_100", Config, Summarize(Values, 20), "ns per rename of a folder of 100 names");
    }
    {
      double Values[200];
      for (int K = 0; K < 200; ++K) {
        struct stat St;
        snprintf(Path, sizeof(Path), "%s/c%d", Control, K % 10);
        const double T0 = NowNs();
        stat(Path, &St);
        Values[K] = NowNs() - T0;
      }
      Emit("stat_unrelated_control", Config, Summarize(Values, 200), "must not grow with the dataset");
    }
    const double RemoveStart = NowNs();
    RemoveTree(Root);
    Json R;
    JBegin(&R, "remove");
    JRaw(&R, "config", Config);
    JNum(&R, "ns_per_name", Names ? (NowNs() - RemoveStart) / Names : 0);
    JEnd(&R);
  }
  RemoveTree(Control);
}

// ---- strings: REP MOVS/STOS results against an element-by-element model -------------------------------------------

// Element-by-element REP MOVS/STOS, as the x86 manual describes it.
static void ModelString(uint8_t* Dst, const uint8_t* Src, size_t Count, int Size, int Backward, uint64_t Value, int Copy) {
  for (size_t I = 0; I < Count; ++I) {
    uint8_t Element[8];
    if (Copy) memcpy(Element, Src, Size);
    else memcpy(Element, &Value, Size);
    memcpy(Dst, Element, Size);
    Dst += Backward ? -Size : Size;
    Src += Backward ? -Size : Size;
  }
}

// One REP instruction; returns the registers after it.
static void RunString(uint8_t** Dst, const uint8_t** Src, size_t* Count, int Size, int Backward, uint64_t Value, int Copy) {
  void* D = *Dst;
  const void* S = *Src;
  size_t C = *Count;
  if (Backward) __asm__ volatile("std" ::: "memory");
#define STRING_CASE(Instruction)                                                                       \
  __asm__ volatile(Instruction : "+D"(D), "+S"(S), "+c"(C) : "a"(Value) : "memory")
  if (Copy) {
    if (Size == 1) STRING_CASE("rep movsb");
    else if (Size == 2) STRING_CASE("rep movsw");
    else if (Size == 4) STRING_CASE("rep movsl");
    else STRING_CASE("rep movsq");
  } else {
    if (Size == 1) STRING_CASE("rep stosb");
    else if (Size == 2) STRING_CASE("rep stosw");
    else if (Size == 4) STRING_CASE("rep stosl");
    else STRING_CASE("rep stosq");
  }
#undef STRING_CASE
  __asm__ volatile("cld" ::: "memory");
  *Dst = D;
  *Src = S;
  *Count = C;
}

static sigjmp_buf StringFaultJump;
static volatile uint64_t StringFault[4]; // RCX, RSI, RDI, fault address
static void StringFaultHandler(int Signal, siginfo_t* Info, void* Context) {
  (void)Signal;
  const ucontext_t* Uc = Context;
  StringFault[0] = Uc->uc_mcontext.gregs[REG_RCX];
  StringFault[1] = Uc->uc_mcontext.gregs[REG_RSI];
  StringFault[2] = Uc->uc_mcontext.gregs[REG_RDI];
  StringFault[3] = (uint64_t)Info->si_addr;
  siglongjmp(StringFaultJump, 1);
}

static void GroupStrings(void) {
  const size_t Page = 4096, Bytes = 4 * Page;
  uint8_t* Got = AllocPages(Bytes);
  uint8_t* Want = AllocPages(Bytes);
  if (!Got || !Want) return;
  // Copies and fills: element sizes, both directions, page-crossing runs, and overlaps where element order shows.
  struct {
    const char* Name;
    int Copy, Size, Backward;
    size_t Dst, Src, Count;
  } Cases[] = {
    {"movsb_forward_pages", 1, 1, 0, 100, 3 * Page / 2 + 7, Page + 900},
    {"movsq_forward_pages", 1, 8, 0, 8, Page + 16, Page / 4},
    {"movsb_forward_overlap_1", 1, 1, 0, 101, 100, 3000},
    {"movsl_forward_overlap_6", 1, 4, 0, 206, 200, 1500},
    {"movsb_backward_pages", 1, 1, 1, 3 * Page - 5, 2 * Page + 9, Page + 300},
    {"movsq_backward_overlap_8", 1, 8, 1, 2 * Page, 2 * Page + 8, 600},
    {"movsw_backward_overlap_down_1", 1, 2, 1, 2 * Page + 1, 2 * Page + 2, 900},
    {"movsb_forward_overlap_up_reverse", 1, 1, 0, 100, 140, 2000},
    {"stosb_forward_pages", 0, 1, 0, 50, 0, 2 * Page},
    {"stosw_backward_pages", 0, 2, 1, 3 * Page + 1, 0, Page + 3},
    {"stosq_forward_misaligned", 0, 8, 0, 3, 0, 1000},
  };
  for (size_t K = 0; K < COUNT(Cases); ++K) {
    for (size_t I = 0; I < Bytes; ++I) Got[I] = Want[I] = (uint8_t)(I * 7 + K);
    const uint64_t Value = 0x8877665544332211ull;
    ModelString(Want + Cases[K].Dst, Want + Cases[K].Src, Cases[K].Count, Cases[K].Size, Cases[K].Backward, Value, Cases[K].Copy);
    uint8_t* D = Got + Cases[K].Dst;
    const uint8_t* S = Got + Cases[K].Src;
    size_t C = Cases[K].Count;
    RunString(&D, &S, &C, Cases[K].Size, Cases[K].Backward, Value, Cases[K].Copy);
    const ptrdiff_t Step = (ptrdiff_t)Cases[K].Count * Cases[K].Size * (Cases[K].Backward ? -1 : 1);
    const int Registers = C == 0 && D == Got + Cases[K].Dst + Step && (!Cases[K].Copy || S == Got + Cases[K].Src + Step);
    Json J;
    JBegin(&J, Cases[K].Name);
    JBool(&J, "correct", Registers && memcmp(Got, Want, Bytes) == 0);
    JEnd(&J);
  }
  // A fault in the middle: RCX, RSI and RDI name the first element not done, and everything before it is copied.
  if (mprotect(Got + 2 * Page, Page, PROT_NONE) == 0) {
    struct sigaction Action = {0}, Old;
    Action.sa_sigaction = StringFaultHandler;
    Action.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &Action, &Old);
    memset(Got, 1, 2 * Page);
    memset(Want, 2, 2 * Page);
    int Correct = 0;
    if (sigsetjmp(StringFaultJump, 1) == 0) {
      uint8_t* D = Got + Page + 100;
      const uint8_t* S = Want;
      size_t C = 2 * Page;
      RunString(&D, &S, &C, 1, 0, 0, 1);
    } else {
      const uint64_t Done = Page - 100;
      Correct = StringFault[0] == 2 * Page - Done && StringFault[1] == (uint64_t)(Want + Done) &&
                StringFault[2] == (uint64_t)(Got + 2 * Page) && StringFault[3] == (uint64_t)(Got + 2 * Page) &&
                memcmp(Got + Page + 100, Want, Done) == 0 && Got[Page + 99] == 1;
    }
    __asm__ volatile("cld" ::: "memory");
    sigaction(SIGSEGV, &Old, NULL);
    mprotect(Got + 2 * Page, Page, PROT_READ | PROT_WRITE);
    Json J;
    JBegin(&J, "movsb_fault_precise");
    JBool(&J, "correct", Correct);
    JNum(&J, "rcx", (double)StringFault[0]);
    JEnd(&J);
  }
  munmap(Got, Bytes);
  munmap(Want, Bytes);
}

// ---- risky ---------------------------------------------------------------------------------------------------------

// Locked operations on misaligned memory. FEX needs the host's unaligned atomics (LSE2) or a fault handler for
// these; the launcher may end here, which the progress file records.
enum { SplitAdds = 100000 };
static void* SplitWorker(void* Argument) {
  volatile uint32_t* P = Argument;
  for (int I = 0; I < SplitAdds; ++I) __asm__ volatile("lock addl $1, %0" : "+m"(*P));
  return NULL;
}

static void GroupRisky(void) {
  uint8_t* Memory = AllocPages(8192);
  if (!Memory) return;
  const size_t Offsets[] = {4, 1, 62};
  const char* Names[] = {"lock_add_aligned32", "lock_add_misaligned_within_16", "lock_add_split_cache_line"};
  for (size_t K = 0; K < COUNT(Offsets); ++K) {
    printf("# perf-suite risky: %s\n", Names[K]);
    fflush(stdout);
    volatile uint32_t* P = (volatile uint32_t*)(Memory + Offsets[K]);
    *P = 0;
    Stats S;
    MEASURE(S, 5, 10000, {
      for (int I = 0; I < 10000; ++I) __asm__ volatile("lock addl $1, %0" : "+m"(*P));
    });
    Json J;
    JBegin(&J, Names[K]);
    JStats(&J, S);
    JBool(&J, "correct", *P == 10000u * 6);
    JEnd(&J);
  }
  {
    // A split lock is atomic against the other threads: two threads add to the same line-crossing word.
    printf("# perf-suite risky: lock_add_split_two_threads\n");
    fflush(stdout);
    volatile uint32_t* P = (volatile uint32_t*)(Memory + 62);
    *P = 0;
    pthread_t Thread;
    const double Start = NowNs();
    const int Created = pthread_create(&Thread, NULL, SplitWorker, (void*)P);
    if (Created == 0) {
      SplitWorker((void*)P);
      pthread_join(Thread, NULL);
    }
    Json J;
    JBegin(&J, "lock_add_split_two_threads");
    JNum(&J, "ns_per_lock", (NowNs() - Start) / (2.0 * SplitAdds));
    JBool(&J, "correct", Created == 0 && *P == 2u * SplitAdds);
    JEnd(&J);
  }
  if (Features.Cx16) {
    __int128* Wide = (__int128*)(Memory + 4096);
    *Wide = 0;
    Stats S;
    MEASURE(S, 5, 10000, {
      for (int I = 0; I < 10000; ++I) {
        uint64_t Low = (uint64_t)*Wide, High = (uint64_t)(*Wide >> 64);
        const uint64_t NewLow = Low + 1, NewHigh = High;
        __asm__ volatile("lock cmpxchg16b %0" : "+m"(*Wide), "+a"(Low), "+d"(High) : "b"(NewLow), "c"(NewHigh) : "cc");
      }
    });
    Emit("cmpxchg16b", NULL, S, "ns per lock cmpxchg16b");
  }
  munmap(Memory, 8192);
}

// ---- driver --------------------------------------------------------------------------------------------------------

typedef struct {
  const char* Name;
  void (*Run)(void);
} Group;

static const Group Groups[] = {
  {"cpu", GroupCpu},           {"memory", GroupMemory},       {"jit", GroupJit},     {"syscalls", GroupSyscalls},
  {"threads", GroupThreads},   {"libc", GroupLibc},           {"fs", GroupFs},       {"namespace", GroupNamespace},
  {"strings", GroupStrings}, {"risky", GroupRisky}, {"avx", GroupAvx},
};

static char ProgressPath[PATH_MAX + 32];

static void Progress(const char* Word, const char* Name) {
  FILE* F = fopen(ProgressPath, "a");
  if (!F) return;
  fprintf(F, "%s %s\n", Word, Name);
  fflush(F);
  fsync(fileno(F));
  fclose(F);
}

int main(int Argc, char** Argv) {
  const char* Home = getenv("HOME");
  snprintf(Location, sizeof(Location), "%s", Home && *Home ? Home : "/tmp");
  const char* Only = NULL;
  for (int I = 1; I < Argc; ++I) {
    if (!strcmp(Argv[I], "-d") && I + 1 < Argc) snprintf(Location, sizeof(Location), "%s", Argv[++I]);
    else if (!strcmp(Argv[I], "-g") && I + 1 < Argc) Only = Argv[++I];
    else if (!strcmp(Argv[I], "--big")) Big = 1;
    else {
      fprintf(stderr, "usage: %s [-d DIR] [-g group,...] [--big]\n", Argv[0]);
      return 2;
    }
  }
  Cpus = sysconf(_SC_NPROCESSORS_ONLN);
  ReadCpuid();
  snprintf(ProgressPath, sizeof(ProgressPath), "%s/.fex-perf-progress", Location);
  snprintf(Scratch, sizeof(Scratch), "%s/fex-perf-scratch", Location);

  // Resume or start a run.
  char Started[COUNT(Groups)] = {0}, Finished[COUNT(Groups)] = {0};
  int Resume = 0;
  FILE* F = Only ? NULL : fopen(ProgressPath, "r");
  if (F) {
    char Line[128];
    Resume = 1;
    while (fgets(Line, sizeof(Line), F)) {
      // "<word> <name>"; sscanf is avoided because the host's glibc headers bind it to a C23 symbol that the
      // Debian glibc lacks.
      Line[strcspn(Line, "\r\n")] = 0;
      if (!strncmp(Line, "finished", 8)) Resume = 0;
      char* Name = strchr(Line, ' ');
      if (!Name) continue;
      *Name++ = 0;
      const char* Word = Line;
      if (!strcmp(Word, "run")) snprintf(RunId, sizeof(RunId), "%s", Name);
      for (size_t G = 0; G < COUNT(Groups); ++G)
        if (!strcmp(Name, Groups[G].Name)) {
          if (!strcmp(Word, "start")) Started[G] = 1;
          else Finished[G] = 1;
        }
    }
    fclose(F);
  }
  if (!Resume || !RunId[0]) {
    memset(Started, 0, sizeof(Started));
    memset(Finished, 0, sizeof(Finished));
    struct timespec T;
    clock_gettime(CLOCK_REALTIME, &T);
    snprintf(RunId, sizeof(RunId), "g%lx", (unsigned long)T.tv_sec);
    if (!Only) {
      unlink(ProgressPath);
      Progress("run", RunId);
    }
    RemoveTree(Scratch);
  }
  mkdir(Scratch, 0755);
  printf("# perf-suite run %s%s, %ld CPUs, scratch %s\n", RunId, Resume ? " (resumed)" : "", Cpus, Scratch);
  fflush(stdout);

  for (size_t G = 0; G < COUNT(Groups); ++G) {
    GroupName = Groups[G].Name;
    if (Only) {
      char List[256];
      snprintf(List, sizeof(List), ",%s,", Only);
      char Key[64];
      snprintf(Key, sizeof(Key), ",%s,", GroupName);
      if (!strstr(List, Key)) continue;
    } else if (Finished[G]) {
      continue;
    } else if (Started[G]) {
      Json J;
      JBegin(&J, "crash");
      JStr(&J, "status", "crashed");
      JStr(&J, "notes", "the launcher ended during this group on an earlier launch");
      JEnd(&J);
      Progress("crashed", GroupName);
      continue;
    }
    if (!Only) Progress("start", GroupName);
    printf("# perf-suite group %s\n", GroupName);
    fflush(stdout);
    const double Start = NowNs();
    const pid_t Child = fork();
    if (Child == 0) {
      Groups[G].Run();
      fflush(stdout);
      _exit(0);
    }
    int Status = 0;
    waitpid(Child, &Status, 0);
    if (!WIFEXITED(Status) || WEXITSTATUS(Status) != 0) {
      Json J;
      JBegin(&J, "group_failed");
      JInt(&J, "signal", WIFSIGNALED(Status) ? WTERMSIG(Status) : 0);
      JInt(&J, "exit", WIFEXITED(Status) ? WEXITSTATUS(Status) : -1);
      JEnd(&J);
    }
    if (!Only) Progress("done", GroupName);
    printf("# perf-suite group %s: %.1f s\n", GroupName, (NowNs() - Start) / 1e9);
    fflush(stdout);
  }
  RemoveTree(Scratch);
  if (!Only) Progress("finished", "-");
  printf("# perf-suite finished\n");
  return 0;
}
