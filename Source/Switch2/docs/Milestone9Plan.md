# Milestone 9: 32-bit guests

Status: in progress. Reviewed with the user 2026-12-01 (after M8, 3b06c1ccb); decisions 1 and 2 changed
2026-12-02 (below). Upstream FEX merged as 237891a57; FEXCore mixed-mode changes done (Task 1 findings).

Review decisions (2026-12-01, updated 2026-12-02):

1. Mixed 32/64-bit code in one process is part of M9 (user, 2026-12-02): the current Steam client is a
   64-bit binary that runs 32-bit helpers, and Wine's WoW64 mode switches code segments in one
   process. Separate 32-bit processes and mixed processes use the same FEXCore path (Task 1
   findings), so Task 6 is a regular task.
2. Upstream FEX is merged first (237891a57, upstream 42b6753a2: int 0x81, WOW64 syscall zero
   extension, 32-bit AVX, fault-free synchronous signals). Upstream's i386 syscall layer
   (`Source/Tools/LinuxEmulation/LinuxSyscalls/x32`, its `Types.h` layouts and translation logic) is
   ported into `GuestCompat32.h` in front of our own handlers, following the changes our 64-bit
   handlers made against upstream (checked guest memory, the runtime lock, namespaces, the inode
   store); it is not linked.
3. The i386 architecture and packages are always installed by the RootFS setup.
4. Acceptance: suites and the i386 tools only; real 32-bit programs (Wine, games) come with M10.
The Steam client check stays with graphics (M10). Every change keeps the performance gate of M8
(no regression on the `docs/perf` probes).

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
- Each guest thread runs on its own host thread (multithreading milestone,
  b588df4c3); syscall handlers run under the runtime lock as today.
  Validate every guest memory access.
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

Findings (orchestrator, 2026-12-02):

- FEXCore decodes every block in the mode of the thread's current code segment
  (`Frontend.cpp`: `BlockInfo.Is64BitMode = CSSegment->L`), and the opcode dispatcher, address
  sizes, far `jmp`/`call`/`ret` (which load `cs_idx`) and `iret` already follow the block's mode.
  Only two asserts ("operating mode does not change at runtime") forbade a switch; they now only
  reject 64-bit code in a context configured for 32-bit mode.
- The global `Config.Is64BitMode` stays 1 on Switch 2. It selects the x64 register maps (a superset:
  32-bit blocks leave r8-r15 alone), the 64-bit address range and 16 XMM registers, all valid for
  32-bit blocks. Every guest process shares that global configuration, so a 32-bit process and a
  mixed process take the same path.
- Per-block now: the x87 stack pass's address size (`PassManager::SetGuestGPRSize`), the Zydis
  disassembly mode, and the code cache key (`DiskCache::Lookup` hashes the code-segment mode with
  the guest bytes: `C3` pops 4 or 8 bytes). `FormatVersion` 54.
- Syscall ABI: `int 0x80` from 64-bit code was refused; it is now a syscall that stores
  `CPUState::SyscallEntry = 1` (`syscall` stores 0; 64-bit blocks only, one `strb`). The runtime
  uses the i386 table when CS is a 32-bit segment or `SyscallEntry` is 1, as Linux does.
- `sysenter` has no dispatch entry (SIGILL); the 32-bit vDSO's `__kernel_vsyscall` uses
  `int 0x80`, so i386 glibc never executes it. `syscall` in a 32-bit code segment (AMD only) is
  treated as `int 0x80`.
- Known difference: the in-memory block lookup is keyed by address only, so one address
  executed in both modes runs the first mode's translation. Real programs keep 32-bit and 64-bit
  code at different addresses; recorded in `Compat32Inventory.md`.
- Selectors as Linux: 0x33 (GDT 6, 64-bit code), 0x23 (GDT 4, 32-bit code), 0x2b (GDT 5, data);
  TLS entries 12-14. The runtime used 0x30 so far.

Runtime part:

- GDT entries and selectors as Linux (0x33, 0x23, 0x2b) for every process; `cs` and the data
  selectors read by `mov` hold the Linux values.
- Syscall routing: `HandleSyscall` picks the i386 table from the code segment and
  `SyscallEntry`; a `GuestCompat32.h` skeleton with the i386 number map and `exit`/`exit_group`,
  so a static i386 program can run to its exit status. `Compat32Inventory.md` created.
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

- The installer runs guest dpkg and APT as root before writing the completion
  marker, including with optional extras disabled. dpkg writes the foreign
  architecture and APT fetches i386 indexes and resolves matching library
  versions for both architectures. Existing installations can run the
  same commands in place in the launcher shell.
- `make check-rootfs-install` verifies command ordering, the package list and
  cleanup on an index refresh failure. Ubuntu dpkg and APT also produced the
  expected architecture file and i386 index URLs in a native scratch test.
- `make debian-sysroot-i386` fetches the Debian tool packages.
  `make stage-compat32-acceptance` stages the tools, static launcher, script,
  suite and UID/GID sidecars under `sd/fex/games`. Run this after
  `filesystem-runtime` when regenerating the full games tree.
- `make check-compat32-acceptance-native` runs the same script with Debian's
  i386 loader and library path. Download, native execution and console
  acceptance are pending. See `.superpowers/sdd/m9-task5-report.md`.

### Task 6: mixed 32/64-bit processes

- Far calls, jumps and returns between code segments 0x23 and 0x33 in one
  process; the 32-bit syscall entry from a 64-bit process (`int 0x80`)
  uses the i386 table.
- A Compat32Suite case switching modes in both directions (64-bit program far-calls 32-bit code
  below 4 GiB that makes an `int 0x80` syscall and returns with `lret`), and a 64-bit program
  that runs a 32-bit helper with `execve` (the Steam client pattern).

### Task 7: AVX and AVX2 (user, 2026-12-02; before the M10 Steam work)

Upstream FEX offers AVX/AVX2 on every ARM64 Linux host through its AVX128 path (NEON, each 256-bit
operation split into two 128-bit halves); `ConsoleHostFeatures` never set `SupportsAVXInst`, so the
guest CPUID hides AVX and the decoder has no VEX table. The Steam runtime, many games and
x86-64-v3 distribution builds expect AVX/AVX2.

- Enabled the AVX128 NEON decoder and dispatcher for both code segments. CPUID advertises
  AVX, AVX2, FMA, F16C, BMI1/2, XSAVE, XSAVEOPT and XSAVEC. Guest XCR0 enables x87, SSE and AVX.
- Checked guest vector accesses use transfers of at most 16 bytes. Masked moves skip inactive
  lanes. Gathers commit each successful lane and clear its mask before the next faultable load.
- XSAVE uses the 832-byte standard layout. XSAVEC writes the compacted header and XRSTOR
  honors the requested and present bits for both formats. FXSAVE and FXRSTOR cover only legacy
  state. The signal frame exposes the aligned XSAVE image, including both Linux magic values,
  for x86-64 RT and i386 RT and non-RT delivery. Sigreturn reads the guest frame.
- Native x86-64 passed `avx-suite` at 18/0/0. The i386 variant built, but this sandbox
  blocks i386 syscalls. The normal launcher artifact and test ELFs are ready for console validation.
- On the console, run `avx-suite.elf` and `avx-suite32.elf` as UID/GID 1000. Expect
  18/0/0 and 19/0/0 respectively, with exit 42 and matching Final Pass Suite totals.
  Run `perf-suite-avx.elf` with Debian glibc lazy binding enabled and expect three PERF
  records for 1 MiB memcpy, 1 MiB strlen and dependent YMM arithmetic.
- Run the full `perf-suite` and `perf-workloads` before and after the AVX change on the console.
  Report measurements before changing glibc's function selection. Artifact paths and verification
  are in `.superpowers/sdd/m9-task7-report.md`.

## Test suite and acceptance (orchestrator)

- Build ProcSuite, CommSuite and the filesystem suite for i386 (`-m32`)
  where their cases apply, plus `Compat32Suite.c` for the i386-only paths
  (socketcall, ipc, time64 calls, LDT, signal frames).
- Tools: i386 `bash`, `coreutils` and `xz` from Debian.
- `compat32-acceptance.elf` printing `Compat32 acceptance results: suite
  42, tools 42`. Native: an i386 run on Linux, as uid 1000 and namespace
  root. Console: that line plus the 64-bit acceptance programs as
  regressions.
- The Steam client desktop check (Milestone 7 plan, decision 4) moved to the graphics milestone (M10) (user decision 2026-11-30).
