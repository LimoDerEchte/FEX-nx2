# Milestone 6: non-PIE executables (low guest address window)

## Execution plan after M5

Baseline: `nx2` at `b358dae49`. Run the following tasks sequentially with gpt-6.2-sol at medium effort.
Each task hands its diff, verification commands, results and remaining coverage to the next. The orchestrator
owns hardware debugging and the acceptance suite. Run one whole-milestone review after implementation.
The original proposal below is retained for context. Use this section where the two differ.

### Findings and decisions

- The present ELF loader rejects ET_EXEC before examining load segments. It also bounds absolute virtual addresses
  by MaxElfSize, rejects alignment above 4 KiB, allocates from zero through ImageEnd plus decoder lookahead, and
  derives segment addresses from the allocation pointer. Changing the type check alone cannot work. Separate file
  size, mapped guest span, load bias and backing ownership. Inspect the target Python and its interpreter with
  `readelf -hW -lW` before choosing limits. Preserve validation of truncated headers, entry and dynamic data.
- The alias arena already implements reservation, commitment and rollback in runtime/memory/GuestArena.h.
  Reserve through it. A low guest address and the numeric high address of its backing must never give two
  guest-accessible names to one page. Test this through both syscall copy and generated code. Merely reserving
  backing prevents allocator reuse but does not prevent a guest from constructing the high pointer.
- Keep address translation per address space, with separate operations for guest address lookup, host access
  and reverse fault lookup. Classify by the whole access range. Scalar accesses crossing a mapping boundary,
  REP in either direction, masked vector lanes and gathers cannot all translate just their starting address.
  Keep RIP, signal state, futex identity and cache invalidation keys in guest coordinates.
- Use software translation for isolated fork children. Each guest address space owns a sparse map from guest
  page ranges to backing objects, offsets and guest permissions. For an access within one range, the host address
  is the backing base plus its mapping offset plus the displacement within the range. A constant delta can
  optimize a uniform range. Look up sparse exceptions for shared pages. A guest address with no mapping faults.
  This choice needs only one host mapping of each shared object. The M3 probe showed that svcMapMemory revokes
  access at its source while the alias exists (Milestone3Sdk.md, console results).
- At fork, quiesce the parent's threads while constructing the child view. Keep guest addresses, eagerly copy
  resident private pages into independent backing, retain lazy zero pages, omit DONTFORK and zero WIPEONFORK
  ranges. For each shared range retain the same object and offset, including anonymous shared pages inside an
  otherwise private reservation. Preserve per-view permissions. Publish the child only after all copies and
  references succeed. On allocation failure unwind and resume the parent. Threads sharing an mm use one view.
- RegisterSharedFile already retains storage for memfd and SysV mappings. Give anonymous shared allocations
  equally stable identity. Overlapping shared file views must resolve common file pages to common backing before
  parallel use. A shared futex key uses backing identity and aligned byte offset. A private futex key uses mm
  identity and guest address. Retain shared identity while waiters reference it so reuse cannot wake an old
  waiter. Update GuestRuntime's MakeFutexKey caller and GuestFutex.h together. Guest atomics and syscall-side
  atomic operations must access the same host word.
- Keep the parent on its established backing when possible. Transition any identity-mode context that can
  address another view's backing to checked translation before resuming it. Synchronize this switch with active
  JIT blocks and invalidate affected translations. Cross-process reads select the target view explicitly.
  Isolated fork pairs must run without ForkView resident swaps or SavePrivatePages/RestorePrivatePages calls.
  Keep the current scheduler for legacy views during implementation.
- First integration gate: fork two workers at identical guest VAs, write distinct private sentinels, and have
  both increment a shared word with LOCK XADD. Verify both final counts and sentinels. Map one shared object at
  different guest VAs and verify futex wait/wake across the aliases. Replace one mapping and prove that the old
  alias still addresses the original object. Instrument dispatch to confirm both workers overlap with zero
  snapshot swaps. Run through the normal console launcher before accepting the parallel path.
- This checkout runs on x86-64. Native Linux can validate ELF fixtures, allocator behavior and syscall expectations.
  Executing the AArch64 JIT requires an AArch64 runner or the console. Code generation alone proves emission only.

### Task 1 — Address model, backing and ELF preparation

Trace normal launcher, exec and fork callers before edits. Implement the address-space representation and a checked
range translator for identity, private translated and shared backing. Define ownership across fork, exec and exit.
Reserve the low window once per independent view, commit touched pages and retain guest page permissions. Reject
overflow, holes, protected pages and fixed-placement collisions. Verify null-page behavior against the guest policy.
Separate ELF validation from placement. For ET_EXEC use link addresses, zero BSS and preserve gaps. For ET_DYN
keep its existing bias. Build and release a candidate image transactionally so a failed exec preserves the caller.
Keep the normal launcher on the working path until JIT and syscall consumers are ready.

Done when host tests cover two independent views at the same guest address, shared bytes, lazy commitment,
partial unmap, failed allocation rollback, alignment and malformed images. Record the actual host addresses
used to establish that guest and backing differ. Verify existing ELF and memory targets.

### Task 2 — Instruction fetch, JIT and fork feasibility

Start at FEXCore/Source/Interface/Core/Frontend.cpp (AdjustAddrForSpecialRegion), JIT/MemoryOps.cpp,
JIT/AtomicOps.cpp and Dispatcher/Dispatcher.cpp. Inventory individual dereference sites, including helper calls,
code validation, REP, implicitly accessed stack memory, masked and gathered lanes, and instruction fetch at page
ends. Identify host-only pointers such as CPU state and spill slots. Translate final guest effective addresses
after segment-base addition and x86 address-size wrapping. Preserve guest PCs for branches and RIP-relative data.
Keep common FEXCore changes opt-in and platform-neutral. Prevent block or disk-cache reuse across incompatible
translation modes and backing lifetimes. Ensure the identity path emits unchanged instructions for a fixed corpus.

Run a small translated fixture with two different backings and identical guest RIPs. Check byte-exact loads,
stores, LOCK operations, forward/backward REP, per-lane accesses and indirect calls. Check modified code after
invalidation. Demonstrate fork sharing and private isolation under contention before enabling concurrent fork
dispatch. Record platform and measurements for both PIE and translated workloads.

### Task 3 — Runtime integration and normal launch

Audit runtime pointer casts by consumer, including nested iovecs, signals and sigreturn, pointer-valued ioctl
fields, socket messages, clone TID writes, robust lists, pipe-held pages and process_vm/proc memory transfers.
Every copy names the target process and checks the entire range or preserves Linux partial-copy behavior.
Use guest addresses for brk, mmap results, maps, auxv, signal frames and pointers returned inside structures.
Keep shared futex keys stable across views. Preserve fork inheritance, CLOEXEC and thread teardown. Cover both
launcher SpawnSession and ExecGuest, static entry and dynamic interpreter startup. Exercise PIE → ET_EXEC →
PIE exec and failure in the middle. Respect MAP_FIXED_NOREPLACE, hints and MAP_32BIT limits, and document
unsupported placements. Test simultaneous tabs running the same non-PIE binary with independent writable data.

[RunMappingSyscall](../runtime/GuestRuntime.cpp) holds the checked process's siblings out of translated
code while it changes mappings, backing, or page flags. The caller resumes through dispatch after the
syscall. At that boundary, generated atomics have finished with any borrowed host pointer. Other
runtime paths that replace the address space (view swaps, exec and retirement) already stop the affected
threads. [DeliverSynchronousFault](../runtime/GuestRuntime.cpp) receives translated trap metadata
through the normal dispatch return.

Every normal launcher session uses checked memory. Fork constructs an independent child view before
publication, and exec installs the candidate into the existing process mm after retiring its siblings.
The 0.19.2 console run confirmed overlapping dispatch and independent private writes. The 0.19.3 run
confirmed futex wake across aliases and Ubuntu Python compileall.

The review traced low data through checked fetch and syscall copies, private and shared pages through
fork, and prepared ELF ownership through failed exec and publication. In particular, nested socket
vectors now resolve guest addresses before reaching host buffers, and pipe pins track guest ranges
for invalidation. Check aligned scalar operations and signal delivery in Final Pass. Unaligned and split
locked accesses remain unsupported in checked mode. The gather emitter still needs to preserve
partial result and mask state on fault. The SD file view can reuse a covering backing across processes.
Partially overlapping views that need a larger backing still fail with ENOMEM.
Cross-mm invalidation for shared executable writes remains open. The console Final Pass also needs to
establish compatibility and timing for every ordinary launcher session.

### Whole-milestone review and acceptance

Give one fresh reviewer the baseline, full diff and task evidence. Trace a low instruction, a nested syscall
pointer, a fork-shared atomic and a failed exec from entry to cleanup. Check boundary arithmetic, alias exposure,
cross-process invalidation, signal delivery, lifetime races and disabled-mode changes to Linux and Windows.
Report findings with file, line, trigger and observable consequence. The orchestrator fixes findings and adds
regressions for each confirmed defect.

Build static and dynamically linked x86-64 ET_EXEC fixtures and verify ELF type and PT_INTERP with readelf.
Run them natively first. Cover absolute and RIP-relative references, BSS, function pointers, syscall buffers,
AT_ENTRY/AT_PHDR/AT_BASE, brk and fixed mappings, fork/private/shared visibility, cross-process futex wakes,
signals and both exec transitions. Include negative cases for overlapping segments, invalid entry and exhausted
backing. Exercise the installed Ubuntu Python with imports and compileall on writable scratch. Report missing
RootFS prerequisites explicitly. Benchmark a fixed PIE workload and the existing fork-switch workload against M5
on the same console settings. Record timings and any measured regression before acceptance.

Stage suites as ordinary Run ELF entries with sidecars and add them to FINAL_PASS_SUITES in tools/StageDebian.py.
Use the existing results-file format and exit 42 on zero failures. Build guest_nro in build/guest and verify
embedded assets. For debugging, hand off the affected existing suite and expected output. Final acceptance uses
the launcher's Final Pass Suite and the stock Python workload. Record native, host-build and console results
separately in NextMilestone.md. Commit once after hardware acceptance.

## Original design proposal

## Why

Ubuntu's `/usr/bin/python3.12` (and other distro binaries) is a non-PIE x86-64
executable (`ET_EXEC`, linked at `0x400000`). The launcher loads only `ET_DYN`
images (`runtime/GuestElf.cpp`: "Expected a little-endian x86-64
position-independent ELF.", execve returns ENOEXEC). Console log 0.17.0
(`.superpowers/sdd/ui-task7-console-0.17.0.log` line 3039): dash falls back to
running `/usr/bin/py3clean` as a shell script and every python3-* maintainer
script fails during `apt upgrade`.

Guest addresses are host pointers today. The console cannot map anything below
`0x8000000` (`docs/Milestone3Sdk.md`: `svcMapPhysicalMemory` there returns
`0xdc01`; it works only in the alias region, 128 GiB at `0x405f800000`).
A non-PIE image cannot be relocated: its code holds absolute addresses as
imm32/disp32 and its data holds absolute pointers, with no runtime relocations.

## Design

**Low window.** Guest addresses in `[0, 0x8000000)` (128 MiB, `WindowEnd`) are
translated: host = guest + `WindowDelta`. Every other guest address stays a host
pointer (identity), exactly as today. The console never hands out host addresses
below `0x8000000` (unmapped), so the two ranges cannot collide.

- **Backing.** The window is backed by a reserved host range of 128 MiB:
  - console: alias region (`svcMapPhysicalMemory`, 2 MiB granules, mapped on
    demand when the guest maps something in the window; permissions via
    `svcSetMemoryPermission`);
  - native Linux host builds: `mmap(PROT_NONE)` reservation, committed on demand.
  `WindowDelta` = host base of that range. Guest page 0 (null page) stays
  unmapped, so a null dereference still faults.
- **JIT.** In processes that use the window, every guest memory access
  translates its final address: `tst addr, #0xfffffffff8000000; add t, addr,
  delta; csel addr', addr, t, ne` (3 instructions). This covers loads, stores,
  TSO/LRCPC accesses, atomics, vector and SVE accesses, gathers, string ops
  (MemCpy/MemSet), prefetch/cache ops and any other op whose operand is a guest
  address. Instruction fetch in the frontend reads guest code through the
  window too. Processes without a window generate exactly today's code (no
  overhead for PIE-only guests).
- **Runtime.** Every host-side access to guest memory goes through one
  translation helper (`GuestHost(Address)`), including `Available()`, syscall
  argument reads and writes, signal frames, stack/auxv setup, the ELF loader,
  futex words, iovecs, sockaddrs, `/proc/self/mem`. Guest-visible addresses
  (`/proc/self/maps`, auxv, `mmap` results, brk) are always guest addresses.
- **Loader.** `LoadElf` accepts `ET_EXEC` whose segments lie inside the window;
  they are placed at their link addresses. brk starts after the image (in the
  window). `mmap` with `MAP_FIXED` or a hint inside the window, and `MAP_32BIT`,
  allocate in the window. A static non-PIE and a dynamic non-PIE (with
  `/lib64/ld-linux-x86-64.so.2`) both run.
- **Scope out.** 32-bit guests (M8), images linked outside the window (they
  stay ENOEXEC with an explicit log line).

## Tasks

One Sonnet agent per task, sequentially; then one Sonnet review of the whole
milestone; then the orchestrator fixes, writes the suite and runs the console.

### Task 1: JIT and frontend translation (FEXCore)

- Feasibility first: list every Arm64 backend op that dereferences a guest
  address (MemoryOps.cpp, AtomicOps.cpp, VectorOps.cpp, MiscOps.cpp, string
  ops, the dispatcher's own guest reads) and every FEXCore C++ path that reads
  guest memory (frontend decode, `AdjustAddrForSpecialRegion`, signal/x87 or
  thunk helpers). Record the list in this file under "Task 1 inventory".
- Add a per-context window setting (`WindowDelta`, 0 = off) that the JIT reads
  when it compiles a block. When it is non-zero, translate as above. When it is
  zero, emitted code is unchanged (verify by comparing code size of a fixed
  block set before/after).
- Setting the window on a live context flushes its code cache.
- Native test: a host test (FEXCore unit or `check-guest-*` style) that runs a
  tiny x86-64 block through the JIT on the Linux host with a window whose guest
  addresses are not mapped on the host (any missed translation segfaults):
  load, store, atomic add, `rep movsb`, a vector load, an indirect jump through
  a table in the window.

### Task 2: runtime, loader and memory map

- `GuestHost()` helper and a sweep of `runtime/` (GuestRuntime.cpp and the
  headers under memory/, ipc/, process/, fs/): every dereference of a guest
  address goes through it. Grep-based checklist recorded under "Task 2 sweep".
- Window backing (console alias region, Linux reservation), `GuestAddressSpace`
  support for window mappings (MAP_FIXED, hints, MAP_32BIT, munmap, mprotect,
  mremap inside the window), brk in the window, `/proc/self/maps` with guest
  addresses.
- `LoadElf` and the exec path: `ET_EXEC` in the window; the window is enabled on
  the process (Task 1 setting) when its image or interpreter needs it; fork
  keeps it; exec of a PIE image drops it.

### Task 3: tests and acceptance programs

- `tests/guest/NonPieSuite.c` built twice (`-no-pie -static`, `-no-pie`
  dynamic): absolute data pointers, a switch jump table, function pointers,
  `write` from `.rodata`, `read` into `.bss`, brk growth, `mmap(MAP_32BIT)`,
  fork + exec of a non-PIE child, exit 42. Staged like the other suites.
- `tests/guest/NonPieTools.sh` for the RootFS: `python3 -c 'print(42)'`,
  `py3compile` on a file, `python3 -m compileall`, exits 42.

## Acceptance (console)

- NonPieSuite static and dynamic: all checks pass, exit 42.
- In the Shell: `python3 -c 'import sys; print(sys.version)'` prints the
  version; `sudo apt install --reinstall python3-apt` runs its maintainer
  scripts without "Syntax error"; `sudo dpkg --configure -a` finishes.
- Every existing acceptance program still passes (PIE path unchanged).

## Related: isolated memory for fork children (noted 2026-11-27)

Processes made by `fork` share one memory view until `exec` and swap their private pages by copying
(`GuestAddressSpace::SavePrivatePages`/`RestorePrivatePages`) whenever another member of the group runs; only one of them
runs at a time. Multithreading Task 1 measured ~30 ms per swap with 256 MiB private memory (console 0.18.9,
`.superpowers/sdd/console-0.18.9.log`): a parent that polls its forked child stalls both.

The translation this milestone adds is the same mechanism a real fix needs: give a fork child its own per-process
delta (host = guest + delta for every guest address, not only the low window), copy the parent's private pages once into
a disjoint arena range at fork, and both processes run in parallel with no swaps. Same JIT hook (a per-context delta;
for a whole-space delta one `add` per access instead of the window's tst/add/csel), same `GuestHost()` runtime sweep.
Open points: arena space per child (the parent's mapped span must fit again in the 128 GiB alias region), shared
mappings (MAP_SHARED, shared file views) must map one backing at two host ranges, code caches cannot be shared between
deltas, and PIE-only processes keep identity addressing with no cost. Decided by the user on 2026-11-27: M6's translation is
designed as a general per-process delta from the start, covering both non-PIE images and fork children.
