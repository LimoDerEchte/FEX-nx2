# 0.20.55 console run (Perf 4 part 2), Detailed logging

`perf-suite-syscalls.elf` from the launcher, against 0.20.54 (`../2026-12-01-perf4d`).

- Plain system calls 20-22 % faster (getpid 1870 -> 1457 ns, write /dev/null 1914 -> 1496 ns,
  raw clock_gettime 2127 -> 1708 ns): two `svcGetCurrentProcessorNumber` kernel calls per syscall
  removed. Kept.
- Round trips 13 % faster (pipe threads 76.5 -> 66.7 us, eventfd 74.8 -> 64.9 us, unix socket
  79.1 -> 68.9 us, futex 11.1 -> 10.2 us). The echo threads still show 3 guest entries per round
  trip (expected: rerun dispatch, read return, write return), so the targeted I/O wakeups found no
  spurious wakes in this probe; they stay (they remove wakes of unrelated blocked threads, as Linux).
  Per round trip each echo thread spent about 22 us on the CPU, 29 us blocked and 30 us waiting
  for the runtime lock. 0.20.57 signals the wakes after the lock is given back (see the checkpoint).
- `clock_gettime_*` 193 -> 440 ns while `gettimeofday` stayed at 158 ns. Nothing on that path
  changed; suspected aliasing in FEX's direct-mapped L1 lookup cache (indexed by the low guest
  address bits, so it depends on where the vDSO and libc land). Open: recheck on the next run.
- Suites: comm 125/0/1, proc 244/0/6, kernel-files (root) 33/0/1, thread 35/1/0:
  `proc_stat_counts_busy_cpu` failed. It pins itself and busy-loops with no system call (its clock
  reads now go through the vDSO); with the core sampled once per dispatch the busy time went to
  the core before the pin. Fixed in 0.20.57: `SetAffinity` on the caller commits the time so far
  and moves `LastCpu` into the new mask.
