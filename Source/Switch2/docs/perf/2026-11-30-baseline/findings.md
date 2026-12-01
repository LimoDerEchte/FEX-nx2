# Baseline findings (2026-11-30, launcher 0.20.43, firmware 20.0.0)

Console run of `fex-switch2-perfprobe.nro`, `perf-suite.elf`, `perf-suite-big.elf`
and `perf-workloads.elf` at FEX-2611-78-ga1a2b11c12c1-dirty. Raw records and
tables: `native.jsonl`, `guest.jsonl`, `workloads.jsonl`, `report.md`.

## CPU

- Effective clock about 1.0 GHz: one dependent add per ns, natively and
  through FEX (guest/native 1.00). Plain integer code runs at native speed.
- Executed with correct results on all 6 cores: CRC32, AES, PMULL (128-bit),
  SHA1, SHA256, LSE, RCPC, DotProd, FP16, RDM, EL0 cache maintenance.
  Also present: LRCPC2, LSE2 (unaligned atomics within 16 bytes), FlagM,
  DC ZVA (64-byte blocks, allowed), pointer authentication (hint forms sign).
- Absent (ended the app): JSCVT, FCMA. AFP absent (FPCR.AH does not stick).
- Not readable from EL0 (ended the app): the ID registers, CNTVCT_EL0.
  CNTPCT_EL0 and CTR_EL0 (64-byte lines) are readable. Guest `rdtsc` works.
- Not tried (no ID registers, no speculative sidecar): FlagM2, FRINTTS, SHA3,
  I8MM, BF16, RNG, SVE, CSSC, MOPS, ECV, WFxT.
- Cross-core counters agree within 2 ticks (about 100 ns).
- Guest CPUID offers no SSE4.2, AES, PCLMUL, SHA, AVX: the runtime passes
  only Atomics, RCPC and TSOImm9 to FEXCore, though the CPU has CRC, AES,
  PMULL, SHA, FlagM and DC ZVA (Perf 1: one verified HostFeatures provider).
- x87 `fsin` 1.8 us; `cpuid` and `rdtsc` cheap.

## Memory and JIT

- Checked memory: SSE reads 1.7-2.1x native, pointer chase 1.4-3.0x.
- `rep movsb` 21.8 ns per byte (46 MB/s), 200-340x native memcpy. The guest
  CPUID advertises ERMS and FSRM, so glibc's memset uses `rep stosb`:
  memset 55-96x native. memcpy 3-4x, memcmp 4-7.5x, strlen 2.8-3.3x.
- First call of a new small function 44 us; translation about 1.5 us per
  guest instruction; a translated call 0.26 us; indirect call to one of 256
  targets 0.53 us (22 ns for one target).
- Self-modifying code: patch + call 0.40 ms; mprotect cycle 0.37 ms.
- TSO with a second thread: 1.96x on a load/store loop. Message-passing
  litmus: 0 violations.
- `svcMapPhysicalMemory` 2 MiB: 3.2 us; 16 MiB at once refused (2001-0132).

## System calls, threads, processes

- Cheapest system call about 2.3 us (getpid, gettid); clock_gettime 2.9 us
  (no vDSO fast path).
- stat of an existing file 0.21 ms, of a missing one 1.9 ms; open+close of
  /etc/passwd 0.19 ms, of /dev/null 0.05 ms.
- Round trips between threads: futex 11.7 us (native condvar 5.0 us), pipe
  and eventfd 77-79 us. Between processes: pipe or unix socket 80 us.
- pthread_create + join 2.8 ms (native 37 us, 75x); fork + exit + wait 16 ms;
  vfork/posix_spawn + exec /bin/true 155-162 ms.
- Six threads scale perfectly on six cores; eight take 1.37x.
- Sleep accuracy matches native for 1 ms and 10 ms.

## Storage

- Native SD: writes 4 MB/s at 4 KiB, 57 MB/s at 64 KiB, 266 MB/s at 1 MiB,
  385 MB/s at 8 MiB; reads 71 / 267 / 509 / 827 MB/s at the same sizes.
- Through the launcher, 1 MiB writes are 5.6x slower than native and reads
  2x: the 64 KiB bounce buffer splits them (Perf 3 / roadmap P5).
- Every buffer kind worked as an fs IPC buffer, including physical memory
  mapped into the alias region (the launcher's guest arena kind), at the
  same speed. The comment at `SdBounceBytes` (GuestRuntime.cpp) says arena
  memory is rejected with 2001-0106; to be checked against real arena
  pages before the bounce buffer is changed.
- Handle limits: 639 open files, 32 open directories (both stopped by
  2002-5025); 64 SD sessions without refusal.
- Guest metadata against native: create+write+close 4.7x, stat 4x, unlink
  19x (21.6 ms against 1.15 ms).
- Namespace datasets (10 % managed names, 100 per folder): build 10.6-12.8 ms
  per name, remove 18.3 ms (1,000) rising to 29.1 ms (100,000) per name.
  Native stat hit rises from 0.34 ms (1,000) to 3.5 ms (100,000); managed
  hit 0.34 to 0.83 ms; misses stay 1.6 ms; the unrelated control stays
  0.16 ms. Renaming a 100-name folder 20 ms to 42 ms.

## Workloads (seconds)

bash -c true x50 22.1; python3 -c pass x10 26.5; compileall (json, email,
http, xml, asyncio) 64.8; heavy imports 39.3; xz -T1 16 MiB 109.3; xz -T4
38.5; gzip 8.8; sha256sum 0.75; sort 400k 11.7; tar create /usr/share/doc
22.2; extract 76.1; find 9.8; rm -rf 100.6; find /usr 24.9; grep -r 15.0;
ls -lR /usr/lib 33.4; dpkg-query 0.66; apt-cache policy 13.7; apt-get -s
upgrade 17.7. gcc hello: exit 1 (not investigated).

## Failures and probe problems

- Guest `lock add` on a misaligned address (offset 1, inside 16 bytes) gets
  SIGILL (code 2) although the CPU has LSE2. x86 allows it: a correctness
  bug for M8. The split-cache-line and cmpxchg16b probes did not run after it.
- Native `jit.publish` ended the app. The launcher's JIT works, so the probe
  likely uses the kaihen interface wrongly; to fix before the JIT publish
  numbers are needed.
