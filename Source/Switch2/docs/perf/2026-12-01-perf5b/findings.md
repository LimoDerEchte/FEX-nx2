# 0.20.60 console run (shared translation cache, first try), Detailed logging

## The cache never ran

Every "JIT of thread" line shows 0 hits: `DiskCache::Init` runs only for contexts without a GuestMemory owner
(`Core.cpp`, `if (!GuestMemory)`), so on Switch 2 it stayed off. 0.20.63 calls it there. The validate run below
therefore checked nothing; it has to be repeated.

Probes and workloads: within 10 % of 0.20.59 everywhere, as expected with the cache off.

## Correctness

- `final-pass-suite-jitcheck.elf`: 10/10 clean, 665/0/16 (display-suite skips its 6 cases when launched from the
  games list: no Wayland endpoint). No `DiskCache: validate` lines (nothing was served).
- Final Pass, user half: 10/10 clean, 671/0/10.

## What translation costs (first complete per-program numbers)

Sum over the perf-suite and perf-workloads sessions, all from an empty cache:

| program | cores | blocks | JIT ms |
|---|---|---|---|
| python3.12 | 12 | 331996 | 58850 |
| bash | 118 | 104934 | 16670 |
| perf-workloads.elf (bash) | 51 | 30195 | 4930 |
| true | 40 | 26020 | 4214 |
| perf-suite.elf | 111 | 19138 | 3370 |
| apt-get | 5 | 8716 | 1666 |
| apt-cache | 4 | 7212 | 1348 |

- `/bin/true`: 650 blocks and 105 ms of translation per exec, most of `vfork_exec_true_wait` (146 ms).
- bash: about 140 ms of translation per start; python: about 4.9 s per process.
- apt: about 1.5 s of translation per run, so its 53 s of guest time (0.20.59) is apt's own work; the
  `apt_cache_policy` jump since 0.20.53 is the RootFS (the user ran an apt upgrade), not the runtime.
