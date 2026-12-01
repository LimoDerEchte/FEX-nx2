# Perf 1 findings (2026-11-30, launcher 0.20.44, firmware 20.0.0)

Console run of `perf-suite.elf` and `perf-workloads.elf` (the big suite was
not rerun; it runs once at the end of M8). Native numbers are the Perf 0
`native.jsonl`. Logging was Detailed in this run and in the baseline.

## Gains over the baseline

- Workloads: sha256sum 0.75 -> 0.49 s (SHA extensions), sort 400k 11.7 ->
  9.8 s, compileall 64.8 -> 61.2 s, apt-get -s upgrade 17.7 -> 16.7 s,
  xz -T4 38.5 -> 36.8 s, dpkg-query 0.66 -> 0.58 s. The rest within 2 %.
- `cpu.add_adc_chain` 5.0 -> 3.0 ns (FlagM).
- `cpu.crc32_sse42` 2.38 GB/s (new; SSE4.2 was not offered before).
- Guest CPUID now has SSE4.2, AES, PCLMUL and SHA.

## Correctness

- `risky` group complete, no `group_failed`: misaligned `lock add` inside 16
  bytes 87 ns (was SIGILL), split cache line 1.6 us, split lock from two
  threads 13 us per lock and correct, `cmpxchg16b` 109 ns.

## Regressions and open points

- System calls about 80 ns slower (getpid 2.32 -> 2.41 us, sched_yield
  2.54 -> 2.68 us) with a tight spread and the same CPU clock
  (`dependent_add` 1.00 ns). No Perf 1 change is on the system call path;
  cause not found. Re-measured with 0.20.45 (Perf 2 removes the page cache
  clear from every return to guest code).
- `cpu.lock_add` 86.7 -> 91.0 ns: the `FinishGuestAtomic` check after each
  locked operation. Perf 2 moves locked operations to the page cache fast
  path.
- The runtime-lock timing skip only applies with Standard logging; this
  run used Detailed, so it is unmeasured.
- `aesenc`, `pclmulqdq` and `sha256rnds2` latencies (0.003 ns) are invalid:
  the compiler folded the constant chains. Fixed in `PerfSuite.c` for the
  next run (native Linux PC: 0.91, 1.59, 0.91 ns).
- Namespace numbers at 1,000 names match the baseline (Perf 1 did not touch
  storage). The `report.md` ratios for `namespace` compare against the
  baseline's 100,000-name records and are not meaningful.
