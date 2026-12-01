# Performance probes (M8 Perf 0)

EXPERIMENT. These probes measure the console before the M8 performance work
(`docs/Milestone8Plan.md`, "Perf 0"; the roadmap's P0). Every later change is
compared against a baseline stored here.

## Programs

| Program | Built by | Runs as | Results |
|---|---|---|---|
| `fex-switch2-perfprobe.nro` | `make perf-probe` | its own NRO, no FEXCore | `sdmc:/fex/perf/native.jsonl` |
| `perf-suite.elf` | `make filesystem-runtime` | launcher game, user `fex` | `PERF {json}` lines in the launcher log |
| `perf-suite-big.elf` | same | same, namespace group only, adds 30,000 and 100,000 names | same |
| `perf-workloads.elf` | same (bash + `perf-workloads.sh`) | launcher game, user `fex` | same |

The native probe is the AArch64 control: the same measurements without FEX
(newlib instead of glibc, Horizon IPC instead of guest system calls).

### Native probe steps

`info`, `cpu.counters`, `cpu.base_features` (the A78C's documented
instructions, run with known answers on every core), `cpu.bench`,
`memory.bench`, `memory.mapping`, `jit.publish` (kaihen code publishing),
`threads.bench`, `fs.sd_sequential`, `ipc.fs_buffer_states` (which memory the
fs service takes as a buffer), `fs.sd_small_files`, `ipc.fs_limits` (open
files, directories and sessions until refusal, then all closed), `fs.sd_names`,
`fs.sd_concurrency`, `libc.newlib`. Then the steps that can end the app:
`cpu.cntvct`, `cpu.dczid`, `cpu.ctr_el0`, `cpu.dc_zva`, the ID registers and
one step per newer instruction (LRCPC2, LSE2, JSCVT, FCMA, FlagM, ...).

Horizon delivers no fault to an application: a missing instruction or an
unreadable register ends the app. The probe writes `start <step>` to
`sdmc:/fex/perf/native-progress.txt` before each step and `done <step>`
after. The next launch records a started step as crashed and continues.
Relaunch until the screen says "finished"; the launch after that starts a
new run. When the ID registers are readable, absent features are recorded
from them and not executed. When they are not, only the plausible features
are executed; `sdmc:/fex/perf/native.speculative` (any content) also
executes SVE, MOPS, CSSC and the other newer ones, one launch per missing
instruction.

The scratch folder is `sdmc:/fex/perf/scratch`; it is removed at the end.

### Guest suite groups

`cpu`, `memory`, `jit`, `syscalls`, `threads`, `libc`, `fs`, `namespace`,
`strings` (REP MOVS/STOS results against an element-by-element model:
sizes, directions, page crossings, overlaps, a fault in the middle),
`risky` (locked operations on misaligned memory, also from two threads;
last because they can end the launcher). Each group runs in a child process; a guest fault ends only
that group (`group_failed`). `$HOME/.fex-perf-progress` resumes a run after
the launcher itself ended. Scratch: `$HOME/fex-perf-scratch`, removed at the
end. `-g group,...` runs single groups without touching the progress file.

## Result format

One JSON object per line. Common fields: `kind` (`native`, `guest`,
`workload`), `run`, `commit`, `group`, `probe`, optional `config`, and for
timed probes `samples`, `median_ns`, `p95_ns`, `p99_ns`, `min_ns`, `max_ns`
(per operation unless `notes` says otherwise). Rates (`gb_per_s`,
`mb_per_s`) are computed from the median. A crashed step has
`"status":"crashed"`.

## Collecting a run

```sh
tools/PerfReport.py --name 2026-11-30-baseline \
  --native native.jsonl --log ~/fex-switch2-guest.log
```

It writes `docs/perf/<name>/{native,guest,workloads}.jsonl` and `report.md`
(guest/native ratios, all records, crashed steps).

## Not measured, and why

- Clocks, temperature, docked state: no service an application can use.
- Cold host caches: the SD card cache is not controlled; reads note it.
- Desktop launch time: read from the launcher log's Wayland and XWayland
  lines, not from a guest script.
- Steam, Proton, graphics: M9 and the Steam ladder.
