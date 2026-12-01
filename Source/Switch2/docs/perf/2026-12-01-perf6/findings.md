# 0.20.74 console run (Perf 6: CPU clock 1700 MHz requested), Detailed logging

Compared with 0.20.66 (`../2026-12-01-perf5c`, system clock 998 MHz). Raw log `.superpowers/sdd/console-0.20.74.log`.

clkrst reports the CPU rates as a Range [115, 1702] MHz; 1700 MHz requested reads back 1689 MHz;
`/proc/cpuinfo` showed 1689.000; every session end restored 998 MHz.

- CPU probes (`cpu` group): 0.59-0.61x the time, i.e. 998/1689 = 0.59: they scale with the clock exactly.
- Workloads (seconds): bash_startup_x50 16.4 -> 7.9, python_startup_x10 17.0 -> 11.0, xz_T1 108.8 -> 67.8,
  xz_T4 29.5 -> 17.9, gzip 7.3 -> 4.4, apt_cache_policy 66.7 -> 44.2, apt_simulate_upgrade 73.3 -> 45.7,
  python_compileall 54.8 -> 36.2; storage-bound ones gain least (tar_extract 0.81x, rm_extracted 0.79x,
  ls_lR 0.77x).

0.20.76 stops the 2-second check from re-setting the clock when the hardware only rounded it (1689 < 1700).
