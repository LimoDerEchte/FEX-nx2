# Milestone 8: 32-bit guests

Status: renumbered from M9 to M8 on 2026-11-30 (user decision: 32-bit runs before graphics
acceleration, together with performance work). This plan predates M6 checked guest memory
and the M7 desktop. Refresh it with the user before Task 1.

Goal: run 32-bit x86 Linux programs (i386 Debian binaries, 32-bit games,
Proton's and Wine's 32-bit processes) next to 64-bit ones. This needs
32-bit process start, the separate 32-bit syscall table with its
structure layouts, and the descriptor-table calls `modify_ldt`,
`set_thread_area` and `get_thread_area`. Task 0 (one host thread per
guest thread) is done by the multithreading milestone (b588df4c3).
Graphics is out of scope.

Today the runtime forces 64-bit mode (`GuestRuntime.cpp`:
`Features.ProcessFeatures.Is64BitMode = true`,
`CONFIG_IS64BIT_MODE "1"`) and loads ELF64 only.

## Process

1. The tasks below run **one after another**, each implemented by **one
   Sonnet agent**. Never run two tasks at once. Each agent gets the
   "Global constraints" and its task text as a brief file in
   `.superpowers/sdd/`, writes its report next to it and returns status,
   a one-line test summary and concerns.
2. After the last task, **one Sonnet agent reviews the whole milestone**
   and writes one findings file, ranked by severity.
3. The **Opus orchestrator** fixes the findings, writes the test suite,
   makes it pass natively (an i386 build of the same suite on Linux), builds
   the console NRO, hands the user console runs to debug until acceptance
   passes, reconciles the inventory and checkpoint and commits once on
   `nx2`.

## Global constraints

- Follow `AGENTS.md` (real semantics, root causes, no commits by task
  agents, separate host, native and console evidence).
- Until Task 0 lands, one host thread runs all guest threads
  cooperatively; never block it. After Task 0, each guest thread runs on
  its own host thread (Task 0 rules). Validate every guest memory access.
- A 32-bit process's memory lies below 4 GiB of guest address space and
  must come from the guest arena (`GuestArena.h`); 64-bit processes are
  unchanged.
- 32-bit syscalls share the 64-bit handlers wherever the semantics match.
  Translation lives in one place (a new `GuestCompat32.h`), not copied
  into each handler.
- Each task adds host tests with a `make check-guest-*` target, keeps all
  existing checks and `guest_nro` passing with 0 warnings and updates a new
  `Source/Switch2/Compat32Inventory.md` (one row per i386 syscall number:
  name, shared handler or own, Routed/Partial/Unrouted, differences).
- Do not bump the launcher version.

## Tasks

### Task 0: a host thread per guest thread (added 2026-11-25, user request)

Superseded 2026-11-26 by the full plan [MultithreadingPlan.md](MultithreadingPlan.md) (its own milestone, completed in b588df4c3, before the 32-bit
tasks). The sketch below is kept for history.

Today `GuestSyscalls::RunThreads` runs every guest thread of every process
on one host thread (ProcessInventory.md "Process model"), so a
multithreaded program uses one CPU core and a blocking call stalls all
guests. Goal: each guest thread (clone with CLONE_THREAD, and each
process's main thread) runs its FEX core on its own host thread
(`threadCreate`, guest stack size from the clone, preferred core left to
the host scheduler), with Linux semantics unchanged.

- **Feasibility first** (report before the rest; stop and report if a
  blocker shows): how many host threads a homebrew process may create
  and their stack/TLS cost on the console; how a thread blocked in the
  JIT or in a host wait is interrupted for signal delivery without fault
  catching (Milestone3Sdk.md: no resumable faults), e.g. FEX's
  safe-point checks, `svcSetThreadActivity`, or event waits; FEXCore
  multi-thread state (one `FEXCore::Context`, per-thread
  `InternalThreadState`, `CodeInvalidationMutex`, block cache).
- **Memory model:** x86 TSO on ARM needs FEX's TSO emulation once guest
  threads run in parallel (FEX `TSOEnabled` and its options, measured
  cost); single-threaded processes keep the fast path where FEX allows.
- **Runtime locking:** syscall handlers that touch shared state (process
  and thread tables, descriptor tables, inode store and journal, mounts,
  namespaces, futex and wait queues, timers, signals, ptys, FTP service
  hooks) take a lock; start with one runtime lock held only inside the
  handler (never across a blocking wait or guest code), then split hot
  paths where measurements show contention. SD calls (`SdRetry`) and the
  `SdDirectories` cache are covered by it.
- **Blocking calls become real waits:** futex, wait4, read/poll/epoll on
  pipes, sockets and ptys, nanosleep and clock_nanosleep block their own
  host thread (condition variables or Horizon events) instead of yielding
  to the cooperative scheduler; they wake on the Linux events and on
  signal delivery (EINTR / restart rules unchanged).
- **Signals and exit:** thread-directed and process-directed signals reach
  a running or blocked thread promptly; `exit_group`, `execve` and fatal
  signals stop all of a process's threads (each host thread joins);
  `fork` from a multithreaded process copies only the calling thread.
- **Scheduler calls:** `sched_setaffinity` is enforced through the host
  core mask where Horizon allows it; `sched_yield`, `getcpu` and nice
  report real values. Update ProcessInventory.md and ContainerInventory.md
  rows that say "cooperative" or "one host thread".
- **Tests:** a threads suite (`tests/guest/ThreadSuite.c`, native Linux
  first): N threads spinning in parallel finish in about 1/N of the
  single-thread time up to the core count; futex ping-pong; mutex/condvar
  stress with TSO-sensitive message passing (fails without TSO);
  signal to a thread blocked in futex, read and nanosleep; exit_group with
  threads blocked; fork and execve from a threaded process; pthread_cancel.
  All existing suites (process, comm, filesystem, container) pass again.

### Task 1: feasibility and 32-bit process start

- Establish what this FEXCore checkout supports for 32-bit guests: a
  context with `Is64BitMode` false, 32-bit decoding and the syscall entry
  paths (`int 0x80`, `sysenter`, `syscall` in compatibility mode), and
  whether 32-bit and 64-bit code can share one process (far jumps between
  code segments 0x23 and 0x33, which Wine's new WoW64 mode uses). Write
  the findings into the plan before changing code; if mixed-mode is not
  supported, record it as a deliberate difference.
- ELF32 loading (`GuestElf.cpp`): `ld-linux.so.2` interpreter, PT_LOAD
  below 4 GiB, 32-bit auxv, stack layout and the 32-bit vDSO entry or
  AT_SYSINFO handling.
- `execve` picks the mode from the ELF class; fork keeps it.
- `personality(PER_LINUX32)` and `uname` machine (`i686` for 32-bit
  callers with `PER_LINUX32`, else `x86_64`).

### Task 2: the 32-bit syscall table, core calls

- The i386 number map to the shared handlers, with 32-bit argument
  widening (sign versus zero extension per argument) and 64-bit values
  split across register pairs (`pread64`, `ftruncate64`, `fadvise64_64`,
  `sync_file_range`, `fallocate`).
- Structure translation for files and memory: `stat64`, `statfs64`,
  `old_*` variants that i386 still has, `iovec`, `dirent`/`getdents`,
  `rlimit`, `rusage`, `timeval`/`timespec` in both 32-bit and `time64`
  forms (the `*_time64` syscalls 403–423), `mmap2` (page offset),
  `old_mmap`, `select`/`_newselect`, `old_readdir`.
- Process and credential calls including the 16-bit uid/gid variants.

### Task 3: signals, sockets, IPC and threads

- 32-bit signal frames (`sigaction`, `rt_sigaction`, `sigreturn`,
  `rt_sigreturn`, `siginfo`, `ucontext`, `sigaltstack`, FPU and XSAVE
  state layout), signal delivery and return.
- `socketcall` and `ipc` multiplexers plus the direct socket numbers;
  `msghdr`, `cmsghdr` (SCM_RIGHTS, SCM_CREDENTIALS), `mmsghdr`, socket
  options with 32-bit `timeval`.
- `epoll_event` (packed on x86-64 and i386 alike), `sigset` sizes,
  `futex` with 32-bit `robust_list`, `set_robust_list`, `clone` argument
  order for i386 and the TLS argument as a `user_desc`.
- Terminal and generic `ioctl` compatibility (same numbers, 32-bit
  pointer arguments).

### Task 4: descriptor tables

- `set_thread_area` and `get_thread_area` (GDT TLS entries 12–14,
  `entry_number = -1` allocation), `modify_ldt` (read, write, write_old,
  read_default; per-process LDT inherited by fork) for 32-bit and 64-bit
  callers.
- Segment register loads (`mov %gs`, `%fs`) resolving bases from GDT and
  LDT entries through FEXCore.
- `arch_prctl` (64-bit) unchanged; `ARCH_GET_CPUID`/`ARCH_SET_CPUID` as
  Linux.

### Task 5: i386 rootfs

- `FetchDebian.py`, `StageDebian.py` and the console rootfs setup
  (`GuestRootfsSetup.h`) add the i386 architecture (dpkg
  `--add-architecture i386` state) and install `libc6:i386` and the i386
  packages the test suite needs, alongside the 64-bit ones.
- `make check-rootfs-setup` covers the i386 packages.

## Performance track (added 2026-11-30, draft for review with the user)

Sources: the M6/M7 review of 2026-11-30 (`NextMilestone.md`, review section)
and the user's roadmap `FEX-nx2-performance-roadmap.md` (2026-11-30, kept
outside the repository; its IDs P0-P13 are used below). Every item needs a
console before/after measurement on the same build settings. Each change
keeps a reference mode until the measurement and correctness suites pass.
No global correctness switch-offs (TSO, durability, isolation).
Graphics, presentation and audio (roadmap P8) stay in M9.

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
  probes), fed by Perf 0. Re-check `DCacheLineLog2` against the backend.
- Release builds skip lock and SD-site instrumentation (`LockRuntime`
  ticks, core queries, `SdRetry` site tables, `LogPerfStats`). Keep that
  instrumentation in a profile mode.
- `InodeLinkCount` becomes an O(1) derived count, with a debug cross-check
  against the slow scan.

### Perf 2: checked-memory fast paths (roadmap P2, P6; review findings)

In order of expected gain:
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
5. Bulk `rep movs`/`rep stos`: page-at-a-time copies with precise
   faulting, instead of one element per loop pass.
6. Re-enable push/pop pairing and the disk code cache under checked
   memory once their correctness is shown. The cache key includes the
   memory mode and TSO policy.
7. Measure whether `mmap`/`mprotect` stop-the-world needs narrowing
   (Wine, JITs).
Invariants follow roadmap 8.2: no stale entries after unmap, mprotect,
exec or fork; precise faults; SMC tracking unchanged.

### Perf 3: storage (roadmap P4.3-P4.6, P5)

Unified `ResolvedEntry` lookups. Per-directory exception index so that
listing a directory touches only its direct children. Cached `FsFile`
handles per open file description (bounded, generation-keyed). Bounce
buffer size chosen from the Perf 0 sweep. A multi-file read cache with
readahead. Durability semantics stay unchanged.

### Perf 4: syscalls, scheduling and time (roadmap P7, P9)

A guest vDSO `clock_gettime`/`gettimeofday`/`time`/`getcpu` fast path
without the runtime lock. Ready queues instead of full thread sweeps.
Split the runtime lock by subsystem gradually, with a defined lock order.
Fast paths for futex, eventfd and epoll, which Wine needs.

### Perf 5: JIT and libraries (roadmap P10, P11, P12)

Profile block size (`MaxInst`), linking, invalidation and code-cache size.
Persistent cache per above. JIT intrinsics or native fast paths for
`memcpy`/`memset`/`memcmp`/`strlen` only after Perf 0 shows them hot.
Toolchain: `-mcpu` from Perf 0, LTO/PGO trials, the cost of
`-femulated-tls`.

### Steam ladder (roadmap P13)

32-bit support unlocks the Steam client (`ubuntu12_32`). Acceptance adds
roadmap ladder levels B, D and E (shell and package workloads, Steam
start/login/library, a download/verify) with cold and warm timings.

Ordering proposal: Perf 0 first, then Perf 1 and Perf 2 interleaved with
32-bit Tasks 1-3. 32-bit Task 1 needs the checked-memory model for the
low 4 GiB window anyway. Perf 3-5 follow 32-bit Task 4/5 or move to their
own milestone if M8 grows too large.

## Test suite and acceptance (orchestrator)

- Build ProcSuite, CommSuite and the filesystem suite for i386 (`-m32`)
  where their cases apply, plus `Compat32Suite.c` for the i386-only paths
  (socketcall, ipc, time64 calls, LDT, signal frames).
- Tools: i386 `bash`, `coreutils` and `xz` from Debian.
- `compat32-acceptance.elf` printing `Compat32 acceptance results: suite
  42, tools 42`. Native: an i386 run on Linux, as uid 1000 and namespace
  root. Console: that line plus the 64-bit acceptance programs as
  regressions.
- Added by the Milestone 7 plan (decision 4): the Steam client is 32-bit, so its desktop check moves here. Steam opens under
  XWayland in the M7 desktop session with server-side decorations and its real icon, and can be moved, resized, maximized,
  minimized and closed.
