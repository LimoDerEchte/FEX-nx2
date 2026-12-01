# 0.20.52 console run (Perf 3 rest + Perf 4 part 1), Detailed logging

Compared with 0.20.45 (`../2026-11-30-perf2`), same logging level. `perf-workloads.elf` was not run.

## Correctness

Final Pass Suite: 1267/0/12, as 0.20.43. `/proc/self/maps` lists `[vvar]` and `[vdso]`.

## Gains (0.20.45 -> 0.20.52)

- syscalls `open_close_dev_null` 48.1 -> 10.7 us; `open_close_etc_passwd` 191 -> 132 us; `stat_etc_passwd` 211 -> 150 us
- fs `random_read_4k` 427 -> 257 us; `stat_hit` 203 -> 156 us; `sequential_read` 1.2x-4.2x faster
- fs `unlink` 11.4 -> 10.6 ms; `create_write_4k_close` 13.5 -> 12.8 ms; `mkdir_rmdir` 25.4 -> 23.9 ms; `rename` 2.31 -> 2.16 ms
- jit `mprotect_patch_cycle` 376 -> 70 us; `smc_patch_and_call` 398 -> 91 us (lookup cache no longer zeroed in full on a clear)
- syscalls `pthread_create_join` 2.70 -> 2.02 ms
- Largest slowdowns: small `libc.memmove_overlap`/`memset`/`memcpy` cases 5-18 %, within the spread seen between earlier runs.

## Not working: the vDSO

`clock_gettime_monotonic` 2.14 us, `clock_gettime_realtime` 2.14 us, `gettimeofday` 2.13 us: the same as
`clock_gettime_raw_syscall` (2.13 us). Syscall 228 still ran 752,635 times. On the host, glibc loaded through a test
harness with `AT_SYSINFO_EHDR` at the same image calls the vDSO and gets the page's time, so the image is accepted by
glibc. Next: `vdso-check.py` on the console (auxv, vvar slot and page contents, call cost).

Console `vdso-check.py`: `dlopen("linux-vdso.so.1", RTLD_NOLOAD)` failed, so glibc never registered the vDSO. Cause,
reproduced on the host: the RootFS's glibc (Ubuntu 2.39) rejects the image as linked (four PT_LOADs, RELRO,
GNU_PROPERTY) while the host's 2.42 accepts it; with the host kernel's own vDSO 2.39 works. Fix in 0.20.53: a
kernel-style linker script (`runtime/vdso/GuestVdso.lds`, one read-execute PT_LOAD). `make check-guest-vdso` now
starts both loaders with the image as `AT_SYSINFO_EHDR` and checks every clock through glibc: both pass.
