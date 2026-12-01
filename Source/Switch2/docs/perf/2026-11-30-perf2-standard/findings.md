# Standard logging, syscalls group (2026-11-30, launcher 0.20.49)

`perf-suite-syscalls.elf` (`-g syscalls`, `.log-output` sidecar) at Standard
logging, against the same group at Detailed in `../2026-11-30-perf2/`
(0.20.45; 0.20.46-0.20.49 change only logging and settings code).

- Cheap system calls about 0.47 us faster: getpid 1.87 -> 1.41 us, clock_gettime
  2.18 -> 1.71 us, futex_wake 2.13 -> 1.63 us. At Detailed, every runtime lock
  reads the core number and the thread's CPU time (two SVCs) for the
  long-hold log; Standard skips them (Perf 1). Kept.
- pthread_create+join 2.70 -> 1.08 ms, fork 16.7 -> 13.1 ms, futex round
  trip between threads 16.8 -> 13.0 us.
- stat of a missing file 1.94 -> 0.29 ms: at Detailed each failed call
  writes a log line to the SD at once. The perf baselines therefore
  overstate failing-path costs; ordinary use runs at Standard.
- Unchanged where the SD dominates (stat/open of an existing file).

Comparisons between runs stay at Detailed (the Perf 0 baseline's level);
this run measures what Standard adds on top.
