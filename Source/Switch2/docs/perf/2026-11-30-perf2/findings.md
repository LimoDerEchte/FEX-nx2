# Perf 2 and Perf 3 (part) findings (2026-11-30, launcher 0.20.45, firmware 20.0.0)

Console run of `perf-suite.elf` and `perf-workloads.elf` with Detailed
logging, as the baseline. Compared with Perf 1 (0.20.44). Native numbers are
the Perf 0 `native.jsonl`. No "rejected guest memory as an IPC buffer" line
in the log. Every `strings` and `risky` record `correct: true`, including
`movsb_fault_precise`.

## Memory and JIT (Perf 2)

- `rep movsb` 21.8 -> 0.11 ns per byte, `rep stosb` 4.0 -> 0.06 ns per
  byte, libc `memset` 205 -> 4.2 ms (`GuestStringOp`).
- Locked operations: `lock add` 91 -> 14.7 ns, `lock xadd` 96 -> 14.9 ns,
  `xchg` 96 -> 15.0 ns, `lock cmpxchg` 100 -> 22.7 ns, `cmpxchg16b`
  109 -> 29.8 ns, misaligned `lock add` 87 -> 14.9 ns. Contended mutex
  1.64 -> 0.43 us, atomic ping-pong 641 -> 394 ns.
- Scalar reads of large buffers 6.2 -> 0.18 ns per byte; the two smallest
  sizes 0.22 -> 0.26 ns per byte (small regression, kept for the net gain).
- System calls about 0.53 us faster (getpid 2.41 -> 1.87 us, below the
  2.32 us baseline: the Perf 1 regression is gone); posix_spawn 152 ->
  133 ms. The page cache is no longer cleared on every return to guest code.
- x87 fmul round trip 501 -> 172 ns, fsqrt 399 -> 187 ns; TSO cost alone
  22.4 -> 15.4 ns.

## Storage (Perf 3 so far)

- Sequential writes at 4 MiB per call 52 -> 299 MB/s, 2 MiB 50 -> 310 MB/s
  (native 385 MB/s at 8 MiB); reads 223 -> 707 MB/s (native 827 MB/s).
  Small calls unchanged (they never used more than one bounce chunk).
- Unlink 20.0 -> 11.4 ms, mkdir+rmdir 35.7 -> 25.4 ms; at 1,000 names
  remove 18.3 -> 10.2 ms per name, folder rename 22.4 -> 11.9 ms, managed
  stat 0.43 -> 0.29 ms.

## Workloads (seconds, baseline -> 0.20.45)

rm -rf 100.6 -> 51.8; xz -T4 38.5 -> 27.2; sha256sum 0.75 -> 0.46; sort
11.7 -> 9.2; apt-get -s upgrade 17.7 -> 14.6; compileall 64.8 -> 58.2; xz
-T1 109.3 -> 102.1; tar extract 76.1 -> 69.8; gzip 8.8 -> 7.9. Nothing
slower than the baseline.

## Open

- `futex_round_trip_threads` median 11.6 -> 16.8 us with a wide spread
  (13.2-26.5 us; Perf 1 11.5-12.9 us). Unexplained; watch in the next run.
- `signal_self_round_trip` 28.1 -> 29.6 us (+5 %), `readdir` +6 %.
- The AES/PCLMUL/SHA latency probes now measure: aesenc 4.0 ns, pclmulqdq
  4.0 ns, sha256rnds2 16.0 ns per dependent instruction.
