# 0.20.59 console run (Perf 4 as kept + Perf 5.0 probe), Detailed logging

`perf-suite.elf` and `perf-workloads.elf` from the launcher.

## Perf 4 as kept (0.20.58 revert confirmed)

As 0.20.55: `futex_round_trip_threads` 10.2 us (0.20.57: 24.0), pipe round trip 66.6 us, eventfd 65.0 us,
unix socket 68.9 us, getpid 1454 ns, `clock_gettime` 195 ns, `gettimeofday` 152 ns, signal 24.7 us.

## Process start (Perf 5 targets)

`fork_exit_wait` 16.0 ms, `posix_spawn_true_wait` 140.7 ms, `vfork_exec_true_wait` 146.0 ms. `bash_startup_x50`
20.7 s and `python_startup_x10` 26.0 s, as 0.20.53.

## Translation probe

The per-thread JIT counts reached the log only for threads that end on their own (perf-suite's worker threads, xz's
threads): a process's last thread has its FEX core destroyed by exit or exec before the thread line is written. Seen:
perf-suite threads 523 blocks, 208 ms; xz -T4 525 blocks, 156 ms of 103 s CPU. 0.20.60 logs the counts when a core
is destroyed (one line per thread and program image).

## Workloads against 0.20.53

Flat apart from apt: `apt_cache_policy` 11.5 -> 65.8 s, `apt_simulate_upgrade` 14.7 -> 73.0 s. The apt process
spent 53.2 s in guest code (65.8 s alive, 0.8 s blocked, 13 ms runtime-lock wait), so the time is guest CPU work,
not I/O or locking. It read apt lists of `archive.ubuntu.com`, `repo.steampowered.com`, a Launchpad PPA and
`security.ubuntu.com` (3641 failed opens of absent compressed variants, ENOENT), which the 0.20.53 run's sources
probably did not have. Open: confirm the RootFS sources changed (user); if not, bisect 0.20.54-0.20.59.

## Filesystem

`stat_missing` 1.87 ms, unchanged since the baseline (1.95 ms): a failed lookup costs about 12x a successful one
(`stat_etc_passwd` 151 us). apt's 3641 ENOENT opens cost about 7 s of `apt_cache_policy` on their own. Candidate for
a negative lookup cache (Perf 3 follow-up).
