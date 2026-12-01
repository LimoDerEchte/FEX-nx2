# 0.20.54 console run (Perf 4: private vDSO code), Detailed logging

`perf-suite.elf -g syscalls,jit,namespace`, started from a shell (earlier runs
were launched as launcher games). Compared with 0.20.52 (`../2026-11-30-perf4`).

## vDSO

| probe | 0.20.52 (syscall) | 0.20.53 (vDSO, shared code) | 0.20.54 (vDSO, private code) |
|---|---|---|---|
| clock_gettime_monotonic | 2142 ns | 7452 ns | 190 ns |
| clock_gettime_realtime | 2144 ns | 7617 ns | 192 ns |
| gettimeofday | 2131 ns | 7214 ns | 155 ns |
| clock_gettime_raw_syscall | 2130 ns | 2126 ns | 2270 ns |

Kept: about 11x faster than the system call. Probes that time single calls
read lower again (`jit.second_call` 215 -> 148 ns, `nanosleep_accuracy` 0 ns
4.6 -> 2.8 us). `/proc/self/maps` lists `[vvar]` r--p and `[vdso]` r-xp;
`date` printed the right local time.

Suites (Detailed, 0.20.54): proc-suite 244/0/6, comm-suite 125/0/1.

## Open: slower round trips in this run

Plain system calls read 5-7 % slower (getpid 1877 -> 1991 ns), and the
cross-thread/process wakeups 40 % slower (pipe threads 76 -> 108 us, eventfd
74 -> 106 us, unix socket 79 -> 111 us, `signal_self_round_trip` 29 -> 43 us),
while `futex_round_trip_threads` improved 15.9 -> 11.2 us. 0.20.53 (launcher
game run) still had the 0.20.52 values, and the 0.20.54 change touches only
the vDSO mapping, so the shell/terminal session is the suspect. To be
confirmed with `perf-suite-syscalls.elf` launched as a launcher game.

Resolved (`../2026-12-01-perf4d`, `perf-suite-syscalls.elf` launched as a
launcher game, Detailed): every system call and round trip equals 0.20.52
within 1 % (getpid 1870 ns, pipe threads 76.5 us, signal 29.1 us), the clocks
stay at 0.19 us and `futex_round_trip_threads` 11.1 us. The slowdown above
came from running in a shell session; no regression in 0.20.54.
