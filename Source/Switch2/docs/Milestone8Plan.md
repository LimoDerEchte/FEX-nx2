# Milestone 8: performance

Status: M8 was "32-bit guests with a performance track" (renumbered from M9 on 2026-11-30, plan
reviewed with the user that day against the Perf 0 baseline `docs/perf/2026-11-30-baseline/findings.md`).
User decision 2026-12-01: M8 is the performance work only, Perf 0-5, committed once after its final
pass; the 32-bit tasks move to `Milestone9Plan.md` (M9) and graphics acceleration becomes M10
(`Milestone10Plan.md`).

Decisions (2026-11-30, still valid):

1. Performance gate: every change shows a console gain over the 2026-11-30 baseline on the same
   probe, with all correctness suites passing. A change without a measured gain is reverted. No
   fixed targets.
2. The Steam client check moves to the graphics milestone (M10).
3. The big suite (`perf-suite-big.elf`) runs once, at the end of M8.

Order: Perf 0-3 (done), Perf 4 (closing), Perf 5, then the final pass and the commit.

## Performance track (added 2026-11-30, reviewed with the user)

Sources: the M6/M7 review of 2026-11-30 (`NextMilestone.md`, review section)
and the user's roadmap `FEX-nx2-performance-roadmap.md` (2026-11-30, kept
outside the repository; its IDs P0-P13 are used below). Every item needs a
console before/after measurement on the same build settings. Each change
keeps a reference mode until the measurement and correctness suites pass.
No global correctness switch-offs (TSO, durability, isolation).
Graphics, presentation and audio (roadmap P8) stay with graphics (M10).

### Perf 0: probe harness and baseline (roadmap P0, first)

- Extend `probes/` and the mtprobe infrastructure into a resumable suite
  with groups `cpu`, `memory`, `jit`, `ipc`, `fs`, `threads`, `syscalls`,
  `libc`, `workloads`. Write JSON results and a checkpoint line before each
  risky step. Store the results under `docs/perf/`.
- Execute every arm64 instruction class FEX can use (AES, PMULL, SHA, CRC32,
  DotProd, FlagM/FlagM2, FCMA, FP16, DC ZVA, counters, LSE2, unaligned
  atomics). This absorbs the backlog item "Full arm64 feature test".
- Benchmarks for checked memory (sequential, random, stack, vector,
  page-crossing, atomics, `rep movsb`/`stosb`), syscall latency, futex and
  eventfd, SD I/O sweeps (transfer size, handles), the VFS namespace
  scaling datasets, and guest vs native libc (`memcpy`, `strlen`, ...).
- Baseline workloads: Python compileall, apt install, xz -T4, the GTK and
  XWayland desktop launch, and later Steam client start.

### Perf 1: quick wins (roadmap P1, P3, P4.2)

- One verified `HostFeatures` provider for every context (exec, fork,
  probes), fed by Perf 0: CRC32, AES, PMULL (128-bit), SHA, LSE, RCPC,
  LRCPC2 (TSOImm9), LSE2, FlagM and DC ZVA executed on the console; FCMA,
  JSCVT and AFP are absent; FlagM2, FRINTTS, SVE, MOPS and the rest stay off
  until proven. `DCacheLineLog2` stays 4: it is CTR_EL0.DminLine (log2 of
  4-byte words), so 4 means the console's 64-byte lines.
- Correctness: a guest `lock` operation on a misaligned address gets SIGILL
  (Perf 0 `risky` group) although the CPU has LSE2. Fix it with x86
  semantics, including split cache lines, and keep a probe for it.
- Standard logging skips the lock-hold timing in `LockRuntime` (two SVCs
  per lock: core number and thread CPU time); diagnostic logging keeps it.
  The `SdRetry` site table and `LogPerfStats` stay: a few tick reads per
  SD call of 50 us or more cannot show a gain.
- `InodeLinkCount` moved to Perf 3 (finding 2026-11-30): it scans every
  name only between a folder rename and the next save; otherwise it walks
  the names changed since the last save. The growth in the namespace
  datasets comes from the inode-store checkpoint, which rewrites the whole
  store every `JournalCheckpointBytes`, and from a folder rename rebuilding
  the whole name map and forcing a checkpoint.

### Perf 2: checked-memory fast paths (roadmap P2, P6; review findings)

In order of expected gain (Perf 0: `rep movsb` 21.8 ns per byte, 200-340x
native; glibc's memset uses `rep stosb` because CPUID offers ERMS/FSRM):
0. Bulk `rep movs`/`rep stos`: page-at-a-time copies with precise
   faulting, instead of one element per loop pass (was item 5).
1. Plain `ldr`/`str` on the fast path when the process runs without TSO.
   Today the checked fast path always emits `ldar`/`stlr`, which loses
   M5's TSO-on-demand for single-threaded programs.
2. Inline fast paths for `LoadMemPair`/`StoreMemPair`, aligned atomics
   (CAS, swap, fetch-ops through the page cache with write permission),
   vector element and broadcast loads. All of these now call the C++ helper
   with a full register spill.
3. A per-mm generation counter replaces clearing the 8 KiB page cache in
   every `BeginGuest`. Mapping syscalls bump the generation; quiescence
   stays as the lifetime guarantee.
4. Page lookup in `GuestAddressSpace` becomes a sorted or radix structure
   instead of the linear `TopIndex` scan. The same applies to
   `RequiresCodeValidation` and `ReadCode`.
6. Re-enable push/pop pairing and the disk code cache under checked
   memory once their correctness is shown. The cache key includes the
   memory mode and TSO policy.
7. Measure whether `mmap`/`mprotect` stop-the-world needs narrowing
   (Wine, JITs).
Invariants follow roadmap 8.2: no stale entries after unmap, mprotect,
exec or fork; precise faults; SMC tracking unchanged.

Status 2026-11-30 (0.20.45, console run done: `docs/perf/2026-11-30-perf2/findings.md`, all items kept):
- Done: item 0 (IR `GuestStringOp`: REP MOVS/STOS with 64-bit addresses and
  no FS/GS base run page by page in one runtime call, element-precise on a
  fault; the rest keeps the IR loop). Item 1 (`LoadMem`/`StoreMem` use
  ldr/str; TSO ones ldapr/stlr when aligned, a barrier otherwise; the
  double barrier is gone). Item 2 in part: page cache fast paths for vector
  loads and stores of every size (they covered only 16 and 32 bytes),
  `VLoadVectorElement`, `VStoreVectorElement`, `VBroadcastFromMem` and
  locked operations (`ResolveGuestAtomic`). `LoadMemPair`/`StoreMemPair`
  stay on the helper: only AVX (off) and FXSAVE emit them. Item 3
  (`GuestAddressSpace::MappingGeneration`, bumped by every address space
  change; `BeginGuest` clears a thread's page cache only when it moved).
- Deferred until a console profile shows them: item 4 (`TopIndex` scan; with
  item 3 it runs only on cache misses), item 6, item 7.

### Perf 3: storage (roadmap P4.3-P4.6, P5)

Unified `ResolvedEntry` lookups. Per-directory exception index so that
listing a directory touches only its direct children. Cached `FsFile`
handles per open file description (bounded, generation-keyed). Bounce
buffer size chosen from the Perf 0 sweep. A multi-file read cache with
readahead. Durability semantics stay unchanged.

Inode store: the checkpoint rewrites every name and record every
`JournalCheckpointBytes` of journal (O(names) per checkpoint), and a folder
rename rebuilds the whole name map and forces a checkpoint (rename of a
100-name folder 20 ms at 1,000 names, 42 ms at 100,000).

Perf 0 numbers to beat: guest 1 MiB writes 5.6x and reads 2x native (the
64 KiB bounce buffer; native writes reach 266 MB/s at 1 MiB against
57 MB/s at 64 KiB); unlink 21.6 ms (native 1.15 ms); create 13.4 ms; stat
of an existing native name 0.34 ms at 1,000 names and 3.5 ms at 100,000.
First check whether real arena pages work as fs IPC buffers (the probe's
alias-region memory did, contrary to the `SdBounceBytes` comment); if so,
transfer without copying. Handle limits: 639 open files and 32 open
directories per process, shared with everything else the launcher opens.

Status 2026-11-30 (0.20.45, console run done: `docs/perf/2026-11-30-perf2/findings.md`, all items kept):
- `SdDirectGuestBuffers` (GuestRuntime.cpp; no longer an experiment after the console run): guest buffers go to
  `fsFileRead`/`fsFileWrite` directly; the first kernel InvalidMemoryState
  turns that off for the session (logged) and the 64 KiB bounce buffer takes
  over. Guest reads and writes reach the SD in 4 MiB calls
  (`WriteChunkBytes` in GuestFileWrite.h, the read loop in `ReadDiskData`)
  instead of 64 KiB. Keep only if the console log shows no fallback line and
  `fs.write_1m`/`fs.read_1m` improve.
- Folder rename (`RenameStoreEntries`) moves only the names at and below
  the two paths as tracked edits, so the save writes a journal frame instead
  of a checkpoint. Expected: `namespace.rename_folder` flat across dataset
  sizes.
- Native unlink, rename and directory replace (`MoveNativeEntry`, the
  directory rename) keep only the names they drop for a rollback instead of
  a copy of the whole name map. Expected: `namespace` remove no longer
  rising with the dataset size.
- 0.20.50 (console pending), from the 0.20.45/0.20.49 SD site counters:
  - Native unlink, rename and create finish their intent directly when the
    move and the metadata save succeeded (the plan recovery would choose is
    known), instead of re-reading the intent and probing the paths: about 5
    fewer SD calls each. Crash ordering unchanged.
  - One shared SD card session (`OpenSdSession`) instead of one per path
    system call (31 us for the open alone; every `openat`, even of
    `/dev/null`, paid it).
  - Up to 16 read-only file handles stay open between system calls
    (`WithDiskFile`): reads skip `fsFsOpenFile` (52 us) and the close. Every
    SD call not known to keep the namespace and contents (`SdCallKeepsFiles`)
    closes them first, as does the end of the guest runtime.
- Left out, with the evidence: the checkpoint (one per 4 MiB of journal,
  172 ms, 134 ms of it encoding: negligible per operation); the
  per-directory index, unified lookups and a readahead cache wait for a
  console profile that shows them.

### Perf 4: syscalls, scheduling and time (roadmap P7, P9)

User decision 2026-11-30 (later the same day): Perf 4 is worked on in M8 after Perf 3.

Perf 0 adds: thread creation 2.8 ms (75x native), fork 16 ms, exec about
155 ms (Python starts in 2.6 s), the cheapest system call 2.3 us.

A guest vDSO `clock_gettime`/`gettimeofday`/`time`/`getcpu` fast path
without the runtime lock. Ready queues instead of full thread sweeps.
Split the runtime lock by subsystem gradually, with a defined lock order.
Fast paths for futex, eventfd and epoll, which Wine needs.

Status 2026-12-01 (0.20.55 staged, console run pending):

- Guest vDSO (`runtime/vdso/GuestVdso.c`, data page `GuestVdsoData.h`,
  built by `tools/MakeVdso.py` with the build machine's x86-64 compiler
  into a generated header, never committed). Each new program image gets a
  read-only `[vvar]` page (one per runtime, shared storage), a private
  read-execute `[vdso]` copy (code on shared pages is validated per
  instruction by the JIT, which made 0.20.53's vDSO calls 7.4 us) and
  `AT_SYSINFO_EHDR`. The image is linked like Linux's (one R+X PT_LOAD,
  `GuestVdso.lds`); Ubuntu glibc 2.39 ignores a vDSO laid out as an
  ordinary shared object. `clock_gettime` (REALTIME,
  MONOTONIC, MONOTONIC_RAW, the COARSE clocks, BOOTTIME, TAI),
  `gettimeofday` without a timezone, and `time` read guest `rdtsc` (the
  host counter, scaled by FEXCore TSCScale) and the realtime base under a
  sequence count; everything else is the system call. The runtime
  republishes the base on clock_settime, settimeofday and adjtimex.
  `getcpu` is not served (no per-CPU data in the page). Host:
  `make check-guest-vdso` starts the host and the RootFS ld.so with the
  image as the vDSO and checks every clock through glibc (passed); the object has no
  relocations and no writable segment.
- Thread creation: no 4 MiB JIT call-return stack per thread (the Switch 2
  JIT does not use one, `UseCallRetStack`), and the FEXCore lookup cache
  (5.5 MiB per thread) is no longer zeroed up front on Switch 2: the page
  table and the L1 entries in use are zeroed, page backing as it is handed
  out, L1 as it grows (`LookupCache.cpp/.h`, `host/HostMemory.cpp`
  `VirtualAlloc` with Commit false). Both used to be memset per thread and
  again on every code-cache clear.
- Vdso console result (0.20.54): `clock_gettime` 2.14 -> 0.19 us,
  `gettimeofday` 0.16 us (`docs/perf/2026-12-01-perf4d`).
- Targeted I/O wakeups (0.20.55): reads and writes of pipes, unix streams
  and eventfds bump the global I/O epoch only when a waiter can exist
  (Linux `was_full`, `was_empty`, `poll_usage`, a blocked eventfd writer).
  Before, every read woke every blocked I/O thread: pipe ping-pong 76 us
  against 11 us through a futex. Two `svcGetCurrentProcessorNumber` calls
  per syscall dropped (once per dispatch now). Console run pending.
- Console (0.20.55/0.20.57): syscalls 20-22 % faster (getpid 1870 -> 1457
  ns), pipe/eventfd/unix round trips 13 % faster; kept. Signalling wakes
  after the unlock (0.20.57) cost futex round trips 2.4x: reverted.
  What is left of a pipe round trip (about 67 us) is the one runtime lock:
  each echo thread waits about 30 us per round trip for it.
- Not started: ready queues (per-object wait queues instead of the global
  epoch), the lock split. Fork and exec are dominated by cold JIT
  translation in each new process (exec of `/bin/true`: 110 of 127 ms in
  guest code), which is Perf 5 work (shared or inherited translations).

### Perf 5: JIT and libraries (roadmap P10, P11, P12)

Draft 2026-12-01, to review with the user before Perf 5.1 starts.

Why: after Perf 1-4 the largest costs left are translation. Each process gets a fresh FEX context with an
empty code cache, fork included, so a fork child and every exec'd program translate ld.so and libc again
(0.20.54: exec of `/bin/true` 146 ms, 110 ms of it in guest code; fork + `_exit` 16 ms; `bash_startup_x50`
20.7 s, about 0.4 s per bash). The direct-mapped L1 lookup cache (low guest address bits) is suspected of
run-to-run aliasing (`clock_gettime` 193 or 440 ns with no change on its path).

- **Perf 5.0, probe (0.20.59, EXPERIMENT).** With diagnostic logging every thread counts its translation (FEX
  `ThreadStats`): the thread line at its end adds "JIT <blocks> blocks in <ms> ms (publish <ms> ms),
  <n> lookup-cache misses; program <path>". The L1-miss lock timing is left out on Switch 2 (two `isb` per
  miss). Baseline: perf-suite and perf-workloads at Detailed logging; per program, how much of its life is
  translation, and the miss rate of the hot loops.
- **Perf 5.1, fork keeps translations.** A fork child starts with its parent's translations instead of an
  empty context (same guest addresses, same code), as FEX on Linux gets for free from fork. Measure:
  `fork_exit_wait`, `bash_startup_x50`, shell pipelines.
- **Status 2026-12-01:** 5.2 implemented first, as it also covers fork: 0.20.60 (EXPERIMENT, console run
  pending), see `NextMilestone.md`. 5.1 is needed only if 5.2 leaves fork children slow.
- **Perf 5.2, translations shared across exec.** FEXCore's WIP code cache (`EnableCodeCachingWIP`,
  `Core/CodeCache.cpp`, `DiskCache`) keys relocatable translations by the mapped file. Back it with memory
  shared by every process of the runtime first, the SD card later (persistent cache). Measure:
  `vfork_exec_true_wait`, `posix_spawn_true_wait`, `python_startup_x10`, `apt_*`.
- **Perf 5.3, lookup cache.** If the probe confirms L1 aliasing: a hashed or two-way L1 index (the JIT's
  inline lookup and the dispatcher change together). Measure: `jit.indirect_call_*`, the clock probes over
  several runs.
- **Perf 5.4, block size and linking.** Profile `MaxInst`, block linking and invalidation on the workloads.
- Later, only when the probes show them hot: JIT intrinsics or native fast paths for
  `memcpy`/`memset`/`memcmp`/`strlen`; toolchain trials (`-mcpu`, LTO/PGO, the cost of `-femulated-tls`).

### Perf 6: CPU clock (added 2026-12-01, user request)

Today the runtime never sets the CPU clock; guests run at the system default. The user reports 1702 MHz as
the highest CPU clock an application may request (unverified; an older note said 1.3 GHz).

- **Status:** the 0.20.67 probe hung the console in `pcvInitialize` (pcv is pre-8.0.0; a hung service request
  also hangs kaihen, with no recovery). Removed in 0.20.69. Perf 6 continues only from a known-working
  implementation for HOS 23.0.1 (user to supply the OC repo); every service it calls is checked first.
  Update 2026-12-01: Switch 2 homebrew developers (via the user) advise clkrst with a cap of 1702 MHz; 6.1
  implemented in 0.20.73 at 1700 MHz, opt-in, without a separate probe.
- **Perf 6.0, probe.** From the NRO on HOS (no Atmosphère): which clock service and session the
  application may open (`clkrst` / `pcv` CPU module, `apm` performance mode), the current and the allowed
  CPU rates, and whether a set rate holds under load (reads back, `perf-suite` loop timings scale).
- **Perf 6.1, setting.** Launcher setting "CPU clock" (default: system), applied while a guest session runs
  and restored on exit, crash and suspend. `/sys` cpufreq reports the real clock (`scaling_cur_freq`,
  `cpuinfo_max_freq`; today the fixed `CpuFreqKHz`). Measure: perf-suite CPU probes and perf-workloads at
  default and at the cap; note battery and thermal behaviour.

### Steam ladder (roadmap P13)

32-bit support unlocks the Steam client (`ubuntu12_32`). Moved to the
graphics milestone (M10, user decision 2026-11-30). M8 keeps ladder level B
(shell and package workloads, `perf-workloads.elf`) with cold and warm
timings.

Order: see the top of this plan (user decision 2026-12-01).

## Acceptance (orchestrator)

- The Perf 0 probes, `perf-workloads.elf` and, once, `perf-suite-big.elf` rerun on the console;
  every kept change shows a gain over `docs/perf/2026-11-30-baseline`.
- Final Pass Suite (full): no failures.
