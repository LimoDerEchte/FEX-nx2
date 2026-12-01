# 0.20.57 console run, Detailed logging

`perf-suite-syscalls.elf` from the launcher, against 0.20.55 (`../2026-12-01-perf4e`).

- Wakes signalled after the runtime lock is given back: pipe, eventfd and unix-socket round trips
  10 % faster (pipe threads 66.7 -> 60.3 us), but `futex_round_trip_threads` 10.2 -> 24.0 us. The
  futex echo thread now blocked on almost every round trip (46006 guest entries against 25136):
  signalled before the unlock, a woken thread had the lock handed to it at the unlock and stored
  its answer before the waker reached its own futex wait. Futexes carry every mutex and condition
  variable, so the change is reverted (0.20.58).
- `clock_gettime_*` back to 193 ns with no change on its path: the 440 ns of 0.20.55 was run to run.
  Consistent with aliasing in FEX's direct-mapped L1 lookup cache (entries indexed by the low guest
  address bits, so it depends on where the vDSO and libc are mapped). For Perf 5 (JIT).
- Syscalls as 0.20.55 (getpid 1457 ns).
- Final Pass, user half (the new picker): 10/10 suites clean, 671/0/10, 94 s. thread-suite 36/0/0:
  the `proc_stat_counts_busy_cpu` fix (SetAffinity moves LastCpu) holds.
