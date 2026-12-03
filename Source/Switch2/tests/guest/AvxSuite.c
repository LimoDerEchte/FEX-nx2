// SPDX-License-Identifier: MIT
#define _GNU_SOURCE
#include <cpuid.h>
#include <fcntl.h>
#include <immintrin.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/auxv.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>

#define BASELINE __attribute__((target("no-avx,no-avx2,no-fma")))
#define BIT(n) (1u << (n))

#ifdef __i386__
#define SUITE "avx-suite32"
#define FX_OFFSET 112
#else
#define SUITE "avx-suite"
#define FX_OFFSET 0
#endif

static unsigned passed, failed, skipped;
static unsigned xsave_features;

static BASELINE void result(const char *name, int ok) {
  printf("%s %u - %s%s\n", ok ? "ok" : "not ok", passed + failed + skipped + 1,
         name, ok < 0 ? " # SKIP CPU feature unavailable" : "");
  if (ok < 0) ++skipped;
  else if (ok) ++passed;
  else {
    ++failed;
    printf("# failed: %s\n", name);
  }
}

static BASELINE uint64_t xgetbv(void) {
  unsigned lo, hi;
  __asm__ volatile("xgetbv" : "=a"(lo), "=d"(hi) : "c"(0));
  return ((uint64_t)hi << 32) | lo;
}

static int arithmetic(void) {
  int a[8], b[8], out[8];
  float x[8], y[8], floats[8];
  volatile int seed = 4;
  for (int i = 0; i < 8; ++i) {
    a[i] = seed + i;
    b[i] = 2 * i - seed;
    x[i] = a[i] * 0.5f;
    y[i] = b[i] * 0.25f;
  }
  __m256i va = _mm256_loadu_si256((const __m256i *)a);
  __m256i vb = _mm256_loadu_si256((const __m256i *)b);
  _mm256_storeu_si256((__m256i *)out, _mm256_add_epi32(_mm256_mullo_epi32(va, vb), va));
  __m256 vx = _mm256_loadu_ps(x), vy = _mm256_loadu_ps(y);
  _mm256_storeu_ps(floats, _mm256_add_ps(_mm256_mul_ps(vx, vy), vy));
  for (int i = 0; i < 8; ++i) {
    if (out[i] != a[i] * b[i] + a[i] || floats[i] != x[i] * y[i] + y[i]) return 0;
  }
  return 1;
}

static __attribute__((target("avx2,fma"), noinline)) int arithmetic_fma(void) {
  volatile float seed = 1.5f;
  float x[8], out[8];
  for (int i = 0; i < 8; ++i) x[i] = seed + i;
  const __m256 a = _mm256_loadu_ps(x), b = _mm256_set1_ps(3.0f), c = _mm256_set1_ps(0.25f);
  _mm256_storeu_ps(out, _mm256_fmadd_ps(a, b, c));
  for (int i = 0; i < 8; ++i) {
    if (out[i] != x[i] * 3.0f + 0.25f) return 0;
  }
  return 1;
}

static int shuffle(void) {
  unsigned char data[32], out[32];
  volatile unsigned char seed = 7;
  for (unsigned i = 0; i < 32; ++i) data[i] = i + seed;
  const __m256i a = _mm256_loadu_si256((const __m256i *)data);
  const __m256i reverse = _mm256_setr_epi8(
    15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,0);
  __m256i swapped = _mm256_shuffle_epi8(a, reverse);
  __asm__ volatile("vperm2i128 $1, %1, %1, %0" : "=x"(swapped) : "x"(swapped));
  _mm256_storeu_si256((__m256i *)out, swapped);
  for (unsigned i = 0; i < 32; ++i) {
    if (out[i] != data[31 - i]) return 0;
  }
  return 1;
}

static volatile sig_atomic_t gather_seen, gather_correct;
static size_t page_size;
static unsigned char *guard;

static BASELINE void gather_handler(int sig, siginfo_t *info, void *ctx) {
  (void)sig;
  ucontext_t *uc = ctx;
  const unsigned char *fx = (const unsigned char *)uc->uc_mcontext.fpregs + FX_OFFSET;
  int lane, mask[2];
  memcpy(&lane, fx + 160, sizeof(lane));
  memcpy(mask, fx + 176, sizeof(mask));
  gather_correct = info->si_addr == guard && lane == 11 && mask[0] == 0 && mask[1] == -1;
  ++gather_seen;
  // Make the remaining lane accessible, then resume at the same gather instruction.
  if (mprotect(guard, page_size, PROT_READ | PROT_WRITE)) _exit(1);
  *(int *)guard = 99;
}

static void memory_cases(void) {
  page_size = (size_t)sysconf(_SC_PAGESIZE);
  unsigned char *pages = mmap(NULL, 2 * page_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (pages == MAP_FAILED || munmap(pages + page_size, page_size)) {
    result("masked gather", 0);
    result("masked moves", 0);
    result("gather resumes with partial results", 0);
    return;
  }
  guard = pages + page_size;
  int *data = (int *)pages;
  for (int i = 0; i < 8; ++i) data[i] = 11 + i;
  const __m256i index = _mm256_setr_epi32(0, page_size / sizeof(int), 2, 3, 4, 5, 6, 7);
  const __m256i mask = _mm256_setr_epi32(-1, 0, -1, -1, -1, -1, -1, -1);
  int out[8];
  _mm256_storeu_si256((__m256i *)out, _mm256_mask_i32gather_epi32(_mm256_set1_epi32(-3), data, index, mask, 4));
  int ok = 1;
  for (int i = 0; i < 8; ++i) ok &= out[i] == (i == 1 ? -3 : 11 + i);
  result("masked gather", ok);

  float *tail = (float *)guard - 4;
  for (int i = 0; i < 4; ++i) tail[i] = i + 1;
  float values[8];
  const __m256i low = _mm256_setr_epi32(-1, -1, -1, -1, 0, 0, 0, 0);
  __m256 loaded = _mm256_maskload_ps(tail, low);
  _mm256_storeu_ps(values, loaded);
  _mm256_maskstore_ps(tail, low, _mm256_add_ps(loaded, _mm256_set1_ps(5)));
  ok = 1;
  for (int i = 0; i < 8; ++i) ok &= values[i] == (i < 4 ? i + 1 : 0);
  for (int i = 0; i < 4; ++i) ok &= tail[i] == i + 6;
  __m256i ints = _mm256_maskload_epi32((int *)tail, low);
  _mm256_maskstore_epi32((int *)tail, low, _mm256_xor_si256(ints, low));
  _mm256_storeu_si256((__m256i *)out, ints);
  for (int i = 0; i < 8; ++i) {
    const float expected = i < 4 ? i + 6 : 0;
    int bits;
    memcpy(&bits, &expected, sizeof(bits));
    ok &= out[i] == bits;
    if (i < 4) {
      memcpy(&bits, tail + i, sizeof(bits));
      ok &= bits == ~out[i];
    }
  }
  result("masked moves", ok);

  struct sigaction action = {.sa_sigaction = gather_handler, .sa_flags = SA_SIGINFO}, old;
  sigemptyset(&action.sa_mask);
  ok = mmap(guard, page_size, PROT_NONE, MAP_FIXED | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0) == guard &&
       !sigaction(SIGSEGV, &action, &old);
  if (ok) {
    const __m256i all = _mm256_set1_epi32(-1);
    __asm__ volatile("vmovdqu %[index], %%ymm2\n\tvmovdqu %[mask], %%ymm1\n\tvpxor %%ymm0, %%ymm0, %%ymm0\n\t"
                     "vpgatherdd %%ymm1, (%[base],%%ymm2,4), %%ymm0\n\tvmovdqu %%ymm0, %[out]"
                     : [out] "=m"(out) : [index] "m"(index), [mask] "m"(all), [base] "r"(data)
                     : "ymm0", "ymm1", "ymm2", "memory");
    ok = gather_seen == 1 && gather_correct && out[0] == 11 && out[1] == 99 && out[7] == 18;
    sigaction(SIGSEGV, &old, NULL);
  }
  result("gather resumes with partial results", ok);
  munmap(pages, 2 * page_size);
}

static int vector_memory(void) {
  _Alignas(32) unsigned streamed[8] = {0};
  unsigned source[9] = {0};
  unsigned dest[9] = {0};
  volatile unsigned seed = 7;
  source[1] = seed;
  __asm__ volatile("vpbroadcastd %2, %%ymm0\n\tvmovntdq %%ymm0, %0\n\tsfence\n\t"
                   "vmovdqu 4(%3), %%ymm1\n\tvmovdqu %%ymm1, 4(%4)"
                   : "=m"(streamed), "=m"(dest) : "m"(source[1]), "r"(source), "r"(dest)
                   : "ymm0", "ymm1", "memory");
  for (int i = 0; i < 8; ++i) if (streamed[i] != seed) return 0;
  return !memcmp(source, dest, sizeof(source));
}

static const unsigned input[8] = {1, 2, 3, 4, 5, 6, 7, 8};
static const unsigned replacement[4] = {105, 106, 107, 108};
static volatile sig_atomic_t signal_mode, signal_xstate_ok;

static BASELINE void signal_handler(int sig, siginfo_t *info, void *ctx) {
  unsigned initial[8];
  const unsigned zeros[8] = {0};
  __asm__ volatile("vmovdqu %%ymm0, %0" : "=m"(initial));
  (void)sig;
  (void)info;
  ucontext_t *uc = ctx;
  unsigned char *fx = (unsigned char *)uc->uc_mcontext.fpregs + FX_OFFSET;
  uint32_t magic, size, state_size, tail;
  uint64_t features, state;
  memcpy(&magic, fx + 464, 4);
  memcpy(&size, fx + 468, 4);
  memcpy(&features, fx + 472, 8);
  memcpy(&state_size, fx + 480, 4);
  memcpy(&state, fx + 512, 8);
  if (magic != 0x46505853 || state_size < 832 || size != state_size + FX_OFFSET + 4) return;
  memcpy(&tail, fx + state_size, 4);
  signal_xstate_ok = !((uintptr_t)fx & 63) && (uc->uc_flags & 1) && (features & state & 4) &&
                    tail == 0x46505845 && !memcmp(fx + 576, input + 4, 16) &&
                    !memcmp(initial, zeros, sizeof(initial));
  if (signal_mode == 1) memcpy(fx + 576, replacement, 16);
  if (signal_mode == 2) {
    tail = 0;
    memcpy(fx + state_size, &tail, 4);
  }
  __asm__ volatile("vzeroall" ::: "memory");
}

#ifdef __i386__
static BASELINE void legacy_handler(int sig) {
  (void)sig;
  __asm__ volatile("vzeroall" ::: "memory");
}
#endif

static void signal_cases(void) {
  struct sigaction action = {.sa_sigaction = signal_handler, .sa_flags = SA_SIGINFO}, old;
  sigemptyset(&action.sa_mask);
  const int installed = !sigaction(SIGTRAP, &action, &old);
  for (signal_mode = 0; signal_mode < 3; ++signal_mode) {
    unsigned out[8] = {0};
    signal_xstate_ok = 0;
    if (installed) {
      __asm__ volatile("vmovdqu %1, %%ymm0\n\tint3\n\tvmovdqu %%ymm0, %0"
                       : "=m"(out) : "m"(input) : "ymm0", "memory");
    }
    const unsigned zeros[4] = {0};
    const unsigned *expected = signal_mode == 0 ? input + 4 : signal_mode == 1 ? replacement : zeros;
    result(signal_mode == 0 ? "signal preserves YMM" : signal_mode == 1 ? "signal edits YMM" : "legacy FP fallback",
           signal_xstate_ok && getauxval(51) >= 832 && !memcmp(out, input, 16) && !memcmp(out + 4, expected, 16));
  }
#ifdef __i386__
  action.sa_handler = legacy_handler;
  action.sa_flags = 0;
  int ok = installed && !sigaction(SIGTRAP, &action, NULL);
  if (ok) {
    unsigned out[8];
    __asm__ volatile("vmovdqu %1, %%ymm0\n\tint3\n\tvmovdqu %%ymm0, %0"
                     : "=m"(out) : "m"(input) : "ymm0", "memory");
    ok = !memcmp(out, input, sizeof(out));
  }
  result("i386 non-RT signal preserves YMM", ok);
#endif
  if (installed) sigaction(SIGTRAP, &old, NULL);
}

static int zero_upper(void) {
  unsigned out[8];
  const unsigned zeros[4] = {0};
  __asm__ volatile("vmovdqu %1, %%ymm0\n\tvzeroupper\n\tvmovdqu %%ymm0, %0"
                   : "=m"(out) : "m"(input) : "ymm0");
  return !memcmp(out, input, 16) && !memcmp(out + 4, zeros, 16);
}

static int xsave_case(int kind) {
  _Alignas(64) unsigned char area[832] = {0};
  unsigned out[8];
  if (kind == 3) {
    __asm__ volatile("vmovdqu %[in], %%ymm0\n\tfxsave %[area]\n\t"
                     "vpxor %%xmm0, %%xmm0, %%xmm0\n\tvinserti128 $1, %[upper], %%ymm0, %%ymm0\n\t"
                     "fxrstor %[area]\n\tvmovdqu %%ymm0, %[out]"
                     : [area] "+m"(area), [out] "=m"(out)
                     : [in] "m"(input), [upper] "m"(replacement) : "ymm0", "memory");
    return !memcmp(out, input, 16) && !memcmp(out + 4, replacement, 16);
  }
#define SAVE_RESTORE(instruction) \
  __asm__ volatile("vmovdqu %[in], %%ymm0\n\t" instruction " %[area]\n\t" \
                   "vzeroall\n\txrstor %[area]\n\tvmovdqu %%ymm0, %[out]" \
                   : [area] "+m"(area), [out] "=m"(out) : [in] "m"(input), "a"(7), "d"(0) : "ymm0", "memory")
  if (kind == 0) SAVE_RESTORE("xsave");
  if (kind == 1) SAVE_RESTORE("xsaveopt");
  if (kind == 2) SAVE_RESTORE("xsavec");
#undef SAVE_RESTORE
  uint64_t state, format;
  memcpy(&state, area + 512, 8);
  memcpy(&format, area + 520, 8);
  return (state & 6) == 6 && format == (kind == 2 ? (UINT64_C(1) << 63) | 7 : 0) &&
         !memcmp(area + 576, input + 4, 16) && !memcmp(out, input, sizeof(out));
}

static int xsave_masks(void) {
  _Alignas(64) unsigned char area[832] = {0};
  unsigned out[8];
  const unsigned changed[8] = {12, 13, 14, 15, 16, 17, 18, 19};
  uint64_t state = 2;
  memcpy(area + 512, &state, 8);
  __asm__ volatile("vmovdqu %[in], %%ymm0\n\txsave %[area]\n\t"
                   "vmovdqu %[changed], %%ymm0\n\txrstor %[area]\n\tvmovdqu %%ymm0, %[out]"
                   : [area] "+m"(area), [out] "=m"(out)
                   : [in] "m"(input), [changed] "m"(changed), "a"(4), "d"(0) : "ymm0", "memory");
  memcpy(&state, area + 512, 8);
  return state == 6 && !memcmp(out, changed, 16) && !memcmp(out + 4, input + 4, 16);
}

#ifdef __x86_64__
// Two `mov $16, %ecx; rep stosq` in one block, as glibc's FD_ZERO of apt's two select sets: on Switch 2 the register
// allocator once dropped the second RCX store as redundant, so the second fill ran with RCX 0 (Milestone 9).
static BASELINE int rep_stos_twice(void) {
  uint64_t first[16], second[16];
  memset(first, 0xff, sizeof(first));
  memset(second, 0xff, sizeof(second));
  uint64_t rcx;
  __asm__ volatile("xor %%eax, %%eax\n\tmov $16, %%ecx\n\tmov %[a], %%rdi\n\trep stosq\n\t"
                   "mov $16, %%ecx\n\tmov %[b], %%rdi\n\trep stosq"
                   : "=c"(rcx) : [a] "r"(first), [b] "r"(second) : "rax", "rdi", "memory");
  for (int i = 0; i < 16; ++i) {
    if (first[i] || second[i]) return 0;
  }
  return rcx == 0;
}
#endif

static __attribute__((noinline)) void run(int fma) {
  result("vector integer and float arithmetic", arithmetic());
  result("FMA", fma ? arithmetic_fma() : -1);
  result("vpshufb and vperm2i128", shuffle());
  memory_cases();
  result("broadcast, streaming and unaligned memory", vector_memory());
  result("vzeroupper", zero_upper());
  signal_cases();
  result("xsave/xrstor", xsave_case(0));
  result("XSAVE preserves unrequested bits and XRSTOR preserves unrequested registers", xsave_masks());
  result("xsaveopt/xrstor", xsave_features & 1 ? xsave_case(1) : -1);
  result("xsavec/xrstor", xsave_features & 2 ? xsave_case(2) : -1);
  result("fxsave/fxrstor lower half only", xsave_case(3));
}

int BASELINE main(void) {
  unsigned a, b, c, d;
  puts("TAP version 13");
#ifdef __x86_64__
  result("rep stosq twice with the same count", rep_stos_twice());
#endif
  __cpuid(1, a, b, c, d);
  const unsigned leaf1 = c;
  const unsigned avx = BIT(26) | BIT(27) | BIT(28);
  __cpuid_count(7, 0, a, b, c, d);
  if ((leaf1 & avx) != avx || !(b & BIT(5)) || (xgetbv() & 6) != 6) {
    result("AVX2 suite", -1);
  } else {
    const unsigned leaf7 = b;
    const uint64_t xcr0 = xgetbv();
    __cpuid_count(0xd, 0, a, b, c, d);
    const int base_xstate_only = a == 7 && d == 0;
    const int size_ok = (a & 7) == 7 && (base_xstate_only ? b == 832 && c == 832 : b >= 832 && c >= b);
    __cpuid_count(0xd, 1, a, b, c, d);
    xsave_features = a;
    __cpuid_count(0xd, 2, a, b, c, d);
    result("CPUID AVX, FMA, F16C, BMI and XSAVE sizes",
           (leaf1 & (BIT(12) | BIT(29))) == (BIT(12) | BIT(29)) &&
           (leaf7 & (BIT(3) | BIT(8))) == (BIT(3) | BIT(8)) && size_ok && a == 256 && b == 576);
    result("XGETBV x87, SSE and AVX", base_xstate_only ? xcr0 == 7 : (xcr0 & 7) == 7);
    run(leaf1 & BIT(12));
  }
  printf("1..%u\n# " SUITE " summary: %u/%u/%u (passed/failed/skipped)\n", passed + failed + skipped, passed, failed, skipped);
  const char *path = getenv("FEX_SUITE_RESULTS");
  if (path) {
    int fd = open(path, O_WRONLY | O_APPEND | O_CLOEXEC);
    if (fd >= 0) {
      dprintf(fd, SUITE " %u %u %u\n", passed, failed, skipped);
      close(fd);
    }
  }
  return failed ? 1 : 42;
}
