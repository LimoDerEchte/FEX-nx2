# Switch 2 runtime profiling

An empty `.profile` sidecar enables profiling for a Run ELF launch and
its descendants at the default 64-instruction cap. A number from 1 to
5000 in that sidecar overrides the cap for the profile process tree.
Use standard launcher logging for comparable results.
Only run one profiled launch at a time. The runtime report includes shared
launcher activity during the measurement. Guest CPU samples and JIT
counters are collected from the profile process tree.

The log records mapped guest file offsets from scheduler samples, JIT
compilation and publication time, lookup lock time, dispatch and wait
time, host heap and guest arena usage, writable file snapshots, and
Wayland server polling. End-of-run summaries rank syscalls and SD call
sites and include inode journal/checkpoint time. Resolve SD call sites
with the matching launcher ELF and guest offsets with the mapped guest
ELF. Dispatch includes time spent in the JIT and some runtime work.
Totals can overlap or accumulate across multiple cores. The reported
heap low is sampled, so it can miss short peaks. This profile does not
sample GPU hardware or report individual graphics driver passes.

`make -C Source/Switch2 stage-runtime-profile` stages the stock Ubuntu
bash executable, a command sidecar and an empty profile sidecar. Select
`profile-localedef.elf` in **Settings > Developer > Run ELF**. It builds
two locales using stock `localedef` into a fresh archive under the guest
home directory, prints the two timings and checks that the archive
lists both locales. This leaves the system archive and package selection
alone. Profile snapshots are written about every 30 seconds while the
workload runs. Export `fex-switch2-guest.log` after the program exits.
Use the `stage-runtime-profile-5000` target for the same workload with
the mainline cap. The log records the selected `MaxInst`.

## Package installation bottleneck

The latest install was reported at roughly 30 minutes unpacking and 10
minutes configuring, with downloads around 4 MB/s. A historical 0.18.25
apt session in `~/fex-switch2-guest-apt-run.log` records 821,070 SD calls
and 242.7 seconds inside them. Its largest syscall bucket was rename
(9,029 calls, 125.6 s), followed by openat (31,862 calls, 66.6 s) and
fstat (18,450 calls, 47.1 s). It also wrote 14,730 inode-journal frames
(29.0 s) and 100 checkpoints (16.1 s and about 751 MiB written).
These counters cover the session, overlap, and cannot apportion the
current unpack/configure times.

- Start with rename. `MoveNativeEntry` publishes a recovery intent,
  copies the tracked name table for rollback, performs the HOS rename,
  saves metadata, then runs recovery finalization. The installer bulk
  path already avoids some of this work. For live dpkg, investigate
  recording just the affected names for file renames and reusing the
  in-memory intent during finalization. Verify rollback and replay at
  the existing before/after-checkpoint recovery gates.
- Next, count repeat opens and size queries for small writes.
  `WriteFileAt` calls `WithDiskFile` to open SD and the native file for
  each ordinary write, then queries its size. Test reusing an owned
  native handle on the open description, accounting for rename,
  backing promotion, unlink and descriptor close. Preserve append
  semantics, fdatasync/fsync and journal durability.
- Measure before changing checkpoint thresholds or batching commits.
  The historical data shows substantial write amplification, but
  current phase-specific timings are missing. Use an identical cached
  .deb set from equivalent filesystem snapshots, time unpack and
  configure separately, and capture SD calls, rename time, journal
  bytes and checkpoints for each phase. Measure locale generation
  separately when configure includes it.

## Mainline comparison

Compared with mainline FEX CPU defaults and the fork's Switch 2 runtime.

| Area | Switch 2 difference |
| --- | --- |
| Block size | The runtime forces `MaxInst=64`; mainline defaults to 5000. Benchmark cold and warm workload times before raising the cap. Larger blocks change code size, compile latency, and how often the JIT hits a dispatch boundary. |
| Multiblock | Enabled by default in both. Single-block is a launch choice. |
| Disk cache | Off by default upstream and forced off on Switch 2. The mainline disk-cache lookup also requires direct guest memory, so flipping the setting alone would leave the checked-memory launch path without disk-cache hits. |
| Runtime calls | `DISABLE_VIXL_INDIRECT_RUNTIME_CALLS` matches the mainline default. This is a simulator setting. |
| Guest memory | The normal Switch 2 launcher uses checked guest memory for independent address spaces. Mainline Linux normally uses native host mappings. Measure checked memory translation and its helpers before changing this correctness boundary. |
| Block links | Mainline can patch an executable branch directly. Switch 2 keeps the published view immutable and links through writable data slots. Slots now retire with their code buffer. |
| Host features | Switch 2 enables probed LSE, RCpc, and LRCPC2. Mainline's broader feature-detection path has no equivalent in this launcher. Verify candidate instruction support on hardware before enabling other fast paths. |

Mainline settings are in [Config.json.in](https://github.com/FEX-Emu/FEX/blob/main/FEXCore/Source/Interface/Config/Config.json.in).

Fixed shared SD file overlays and deferred no-access file views are
implemented in the checked-memory path used by the launcher. The legacy
direct-memory path keeps its prior restrictions. Expanding a view across
an independently live alias still needs shared backing that can grow
without breaking coherence.
