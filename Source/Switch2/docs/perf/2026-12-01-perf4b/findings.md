# 0.20.53 console run (Perf 4: vDSO layout fix), Detailed logging

Compared with 0.20.52 (`../2026-11-30-perf4`) for the suite and with 0.20.43
(`../2026-11-30-baseline`) for the workloads, all at Detailed logging.

## vDSO: registered, but slower than the system call

`vdso-check.py`: `AT_SYSINFO_EHDR` set, FEX vDSO, data page version 1,
`dlopen linux-vdso.so.1 ok`, libc realtime equal to Python's time. So the
kernel-style layout (`runtime/vdso/GuestVdso.lds`) fixed the glibc 2.39
registration.

The calls themselves got slower:

| probe | 0.20.52 (syscall) | 0.20.53 (vDSO) |
|---|---|---|
| clock_gettime_monotonic | 2.14 us | 7.45 us |
| clock_gettime_realtime | 2.14 us | 7.62 us |
| gettimeofday | 2.13 us | 7.21 us |
| clock_gettime_raw_syscall | 2.13 us | 2.13 us |

Every probe that times single calls with `clock_gettime` reads higher for the
same reason (`jit.second_call` 215 -> 402 ns, `nanosleep_accuracy` 0 ns
4.6 -> 10.7 us, `recursion_depth_1000`, `data_write_on_code_page_and_call`).

Root cause: the vDSO code was registered as a shared region
(`RegisterSharedFile`, page flag `SharedPage`). `CheckedGuestMemory::
RequiresCodeValidation` is true for code on shared pages (another process
could write them), and `DirectCode` refuses them, so the JIT emits a
`ValidateCode` per guest instruction that spills every register and calls
`ReadCode` + crc32 in C. That is roughly 60 instructions at about 100 ns each.

Fix (0.20.54): the [vdso] code is a private copy per process
(`GuestAddressSpace::Allocate`, R+X), like a loaded image. Fork copies it and
a guest `mprotect` of it touches only that process. The [vvar] data page stays
one shared read-only page per runtime; data loads on shared pages take the
normal page-cache path.

## Workloads (first run since the baseline)

Seconds, 0.20.43 baseline -> 0.20.53. These ran with the slow vDSO.

| workload | baseline | 0.20.53 | gain |
|---|---|---|---|
| rm_extracted | 100.58 | 48.79 | 2.06x |
| sha256sum_16MiB | 0.75 | 0.41 | 1.82x |
| xz_T4_16MiB | 38.45 | 29.40 | 1.31x |
| sort_400k | 11.68 | 9.35 | 1.25x |
| gzip_16MiB | 8.75 | 7.17 | 1.22x |
| apt_simulate_upgrade | 17.71 | 14.68 | 1.21x |
| apt_cache_policy | 13.67 | 11.54 | 1.18x |
| tar_extract_usr_share_doc | 76.09 | 65.02 | 1.17x |
| dpkg_query | 0.66 | 0.56 | 1.17x |
| python_compileall | 64.79 | 57.34 | 1.13x |
| tar_create_usr_share_doc | 22.20 | 20.46 | 1.09x |
| ls_lR_usr_lib | 33.38 | 30.99 | 1.08x |
| grep_usr_share_doc | 15.03 | 13.97 | 1.08x |
| bash_startup_x50 | 22.05 | 20.69 | 1.07x |
| find_usr | 24.92 | 23.37 | 1.07x |
| xz_T1_16MiB | 109.33 | 103.93 | 1.05x |
| find_extracted | 9.82 | 9.36 | 1.05x |
| gcc_hello | 0.76 | 0.72 | 1.05x |
| python_import_heavy | 39.35 | 38.04 | 1.03x |
| python_startup_x10 | 26.48 | 25.94 | 1.02x |

`desktop_launch` is blocked (timed from launcher log lines, not a script).

## Rest of the suite against 0.20.52

Within run-to-run spread apart from the clock-timed probes above. Largest other
moves: `rep_stosb` 256 KiB 0.076 -> 0.033 ns/byte, `sequential_write` 6-15 %
faster, `read_scalar` 16-64 MiB 14 % slower, namespace `stat_*` 8-15 % slower
(each times single calls with `clock_gettime`, so they include the slow vDSO).
