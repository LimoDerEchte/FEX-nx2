# 0.20.66 console run (Perf 5.2: shared translation cache), Detailed logging

First run with the real in-memory translation cache (0.20.60-0.20.63 compiled a stub, 0.20.64 crashed on stale
block-link slots, 0.20.65 validation found two relocation bugs). Compared with 0.20.59 (`../2026-12-01-perf5a`).
Raw log: `.superpowers/sdd/console-0.20.66.log`.

## Correctness

- `final-pass-suite-jitcheck.elf` (cache validation on): 665/0/16, the same as without the cache.
- 3 `DiskCache: validate` lines, all one block: a 32-bit `EntrypointOffset` (`(Entry + Offset) & 0xffffffff`)
  was stored masked, so the relocation added the block entry to a truncated address. Fixed in 0.20.67
  (`RelocGuestRIPMoveTruncate32`).
- Across all runs: 448785 cache hits, 336462 misses, over 1396 threads.

## Gains (0.20.59 -> 0.20.66)

| probe | 0.20.59 | 0.20.66 | |
|---|---|---|---|
| vfork_exec_true_wait | 146 ms | 83 ms | 0.57x |
| posix_spawn_true_wait | 141 ms | 85 ms | 0.60x |
| open_close_etc_passwd | 132 us | 59 us | 0.45x |
| stat_etc_passwd | 151 us | 77 us | 0.51x |
| open_read_4k_close | 485 us | 261 us | 0.54x |
| stat_missing | 1.87 ms | 1.59 ms | 0.85x |
| python_startup_x10 | 26.0 s | 17.0 s | 0.65x |
| bash_startup_x50 | 20.7 s | 16.4 s | 0.79x |
| python_import_heavy | 37.9 s | 32.2 s | 0.85x |
| gcc_hello | 0.48 s | 0.41 s | 0.84x |
| dpkg_query | 0.59 s | 0.49 s | 0.83x |

The open/stat gains come from the SD read-handle reuse and name cache (0.20.62), the exec, spawn and startup
gains from the cache.

## Costs and open points

- JIT probes 10-14 % slower (`first_call` 44.5 -> 49.3 us, `second_call` 145 -> 165 ns,
  `indirect_call_same` 15.0 -> 17.1 ns): each miss now hashes the guest bytes and takes the index lock.
  Single-sample probes; recheck before acting.
- `stat_managed_hit` 298 -> 437 us at 10000 names (285 vs 244 at 1000): min 97-158 us, p95 0.5-1 ms in both
  runs, so within the probe's spread.
- `stat_*_miss` unchanged at about 1.55 ms: the missing-name cache does not serve these lookups. To trace.
- `xz_T1/T4` 5-6 % slower, apt unchanged (RootFS-bound, see perf5a).
