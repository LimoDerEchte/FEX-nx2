# Performance run 2026-12-01-perf5b

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0ef4c2, w1796142775.
Records: 336 native, 350 guest, 21 workloads.

## Crashed or failed steps

- native jit.publish: jit.publish status=crashed
- native cpu.cntvct: cpu.cntvct status=crashed
- native cpu.id_registers_probe: cpu.id_registers_probe status=crashed
- native feature.jscvt: feature.jscvt status=crashed
- native feature.fcma: feature.fcma status=crashed

## Guest against native

Same measurement through FEX and natively; ratio = guest / native time (1.0 = native speed).

| guest probe | native probe | config | guest ns | native ns | ratio |
|---|---|---|---|---|---|
| cpu.dependent_add | cpu.dependent_add |  | 1.003 | 1.002 | 1.001 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1609 | 0.0939 | 1.713 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1621 | 0.09391 | 1.726 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1617 | 0.09394 | 1.722 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1904 | 0.09629 | 1.977 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.1909 | 0.09471 | 2.016 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1885 | 0.09398 | 2.006 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.05 | 4.006 | 3.006 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 20.18 | 11.58 | 1.743 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 22.94 | 15.67 | 1.464 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 148.9 | 39.85 | 3.736 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 254.6 | 168.3 | 1.513 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 283.9 | 198.9 | 1.427 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.08738 | 0.06372 | 1.371 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1856 | 0.08142 | 2.279 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.1423 | 0.1168 | 1.218 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.1214 | 0.1186 | 1.024 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.1132 | 0.1085 | 1.043 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.1122 | 0.1058 | 1.06 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 33.12 | 4.007 | 8.267 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 29.6 | 3.342 | 8.856 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 29.67 | 3.339 | 8.884 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 42.99 | 6.83 | 6.295 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 82.74 | 9.684 | 8.544 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 112.4 | 20.04 | 5.608 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 392.9 | 79 | 4.973 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1355 | 308.5 | 4.394 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 6052 | 1105 | 5.478 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.473e+04 | 4169 | 5.932 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.989e+04 | 2.455e+04 | 4.069 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.977e+05 | 1.23e+05 | 3.234 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.59e+06 | 4.596e+05 | 3.469 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.13e+06 | 1.79e+06 | 3.432 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.45e+07 | 7.15e+06 | 3.425 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 32.98 | 4.007 | 8.23 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 29.95 | 3.339 | 8.968 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 30.05 | 3.382 | 8.886 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 43.22 | 5.722 | 7.553 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 91.27 | 12.04 | 7.582 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 139.8 | 22.18 | 6.304 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 426.7 | 93.28 | 4.574 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1658 | 358.4 | 4.624 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6466 | 1356 | 4.77 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.596e+04 | 5186 | 5.006 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.04e+05 | 3.018e+04 | 3.446 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.125e+05 | 1.276e+05 | 3.233 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.65e+06 | 4.916e+05 | 3.353 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.34e+06 | 1.92e+06 | 3.308 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.54e+07 | 7.63e+06 | 3.332 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 32 | 11.98 | 2.671 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 32.38 | 12.36 | 2.62 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 29.77 | 13.96 | 2.132 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 42.69 | 15.14 | 2.819 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 105.7 | 23.53 | 4.493 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 133.9 | 20.98 | 6.383 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 397.4 | 93.47 | 4.252 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1361 | 380.5 | 3.578 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5268 | 1536 | 3.429 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.099e+04 | 6265 | 3.35 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.494e+04 | 3.641e+04 | 2.333 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.416e+05 | 1.449e+05 | 2.357 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.46e+06 | 5.827e+05 | 2.501 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 5.79e+06 | 2.33e+06 | 2.49 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.34e+07 | 9.3e+06 | 2.518 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 32.28 | 11.98 | 2.695 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 32.89 | 11.72 | 2.806 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 29.91 | 14.23 | 2.101 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 43.07 | 17.24 | 2.498 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 105.6 | 23.04 | 4.584 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 151.7 | 22.81 | 6.651 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 413.1 | 95.92 | 4.306 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1575 | 384 | 4.102 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5496 | 1544 | 3.56 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.181e+04 | 6279 | 3.474 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.546e+04 | 3.641e+04 | 2.347 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.381e+05 | 1.449e+05 | 2.333 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.46e+06 | 5.832e+05 | 2.502 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 5.84e+06 | 2.33e+06 | 2.51 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.33e+07 | 9.29e+06 | 2.508 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 24.05 | 3.094 | 7.773 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 23.04 | 4.007 | 5.751 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 21.16 | 6.01 | 3.521 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 34.49 | 6.012 | 5.737 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 43.03 | 7.013 | 6.136 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 61.91 | 9.02 | 6.864 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 197.5 | 33.02 | 5.983 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 241.5 | 129 | 1.871 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 732.5 | 518.2 | 1.414 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 2632 | 2082 | 1.264 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 1.482e+04 | 8328 | 1.78 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 7.063e+04 | 5.745e+04 | 1.229 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 2.695e+05 | 2.549e+05 | 1.057 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 1.07e+06 | 1.05e+06 | 1.021 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 4.25e+06 | 4.22e+06 | 1.007 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 26.05 | 3.166 | 8.226 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 20.16 | 4.007 | 5.032 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 20.21 | 3.506 | 5.764 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 34.11 | 8.076 | 4.224 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 42.52 | 9.767 | 4.353 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 71.89 | 12.05 | 5.967 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 206.7 | 35.07 | 5.892 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 257.1 | 133.2 | 1.93 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 746 | 522 | 1.429 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 2652 | 2086 | 1.271 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 1.462e+04 | 8332 | 1.754 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 7.044e+04 | 5.712e+04 | 1.233 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 2.676e+05 | 2.544e+05 | 1.052 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 1.06e+06 | 1.05e+06 | 1.011 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 4.25e+06 | 4.22e+06 | 1.006 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 38.1 | 5.009 | 7.606 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 37.07 | 4.827 | 7.681 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 46.23 | 5.74 | 8.054 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 68.58 | 9.578 | 7.161 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 112.6 | 17.09 | 6.59 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 180.4 | 22.93 | 7.865 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 633.1 | 83.42 | 7.589 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2348 | 312.6 | 7.509 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9928 | 1227 | 8.095 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.056e+04 | 6262 | 6.476 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.626e+05 | 3.476e+04 | 4.678 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.503e+05 | 1.563e+05 | 4.16 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.6e+06 | 6.242e+05 | 4.162 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.317 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.15e+07 | 9.56e+06 | 4.346 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 38.11 | 5.009 | 7.607 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 37.27 | 5.148 | 7.24 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 48 | 6.162 | 7.79 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 71.7 | 10.52 | 6.815 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 117.4 | 19.07 | 6.157 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 215 | 29.75 | 7.226 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 669.6 | 100.5 | 6.665 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2646 | 412.5 | 6.415 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.075e+04 | 1626 | 6.608 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.316e+04 | 9170 | 4.706 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.727e+05 | 3.654e+04 | 4.725 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.894e+05 | 1.587e+05 | 4.344 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.76e+06 | 6.457e+05 | 4.268 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.277 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.41e+07 | 1.03e+07 | 4.267 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 27.61 | 5.62 | 4.912 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 27.51 | 5.619 | 4.896 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 42.72 | 8.234 | 5.188 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 42.64 | 10.11 | 4.219 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 77.71 | 12.99 | 5.981 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 101 | 19.84 | 5.091 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 282.5 | 67.15 | 4.207 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 872.4 | 261.4 | 3.338 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3267 | 1062 | 3.076 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.3e+04 | 4159 | 3.125 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.284e+04 | 1.655e+04 | 3.192 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.095e+05 | 7.628e+04 | 2.747 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.532e+05 | 3.19e+05 | 2.988 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 3.8e+06 | 1.23e+06 | 3.099 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.52e+07 | 4.96e+06 | 3.075 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 28.3 | 5.706 | 4.96 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 28.43 | 5.737 | 4.955 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 43.91 | 8.423 | 5.213 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 78.81 | 11.26 | 6.996 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 89.53 | 14.36 | 6.233 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 113 | 21.12 | 5.352 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 294.4 | 68.87 | 4.275 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 861.2 | 261.3 | 3.296 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3299 | 1064 | 3.101 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.306e+04 | 4157 | 3.142 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.295e+04 | 1.653e+04 | 3.203 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.096e+05 | 7.829e+04 | 2.677 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.518e+05 | 3.206e+05 | 2.969 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.81e+06 | 1.22e+06 | 3.111 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.52e+07 | 4.93e+06 | 3.09 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.55e+06 | 9.237e+05 | 1.68 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.68e+06 | 1.44e+06 | 1.166 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.67e+06 | 1.01e+06 | 1.658 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 2.19e+06 | 1.53e+06 | 1.433 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.66e+06 | 1.85e+06 | 1.442 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 3.23e+06 | 2.6e+06 | 1.242 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 4.71e+06 | 3.89e+06 | 1.21 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 7.39e+06 | 6.43e+06 | 1.15 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.27e+07 | 1.15e+07 | 1.103 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.69e+07 | 2.18e+07 | 1.236 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 4.182e+04 | 3.395e+04 | 1.232 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 1.519e+05 | 1.441e+05 | 1.054 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 2.371e+05 | 2.231e+05 | 1.063 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 3.385e+05 | 3.272e+05 | 1.034 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 5.714e+05 | 5.615e+05 | 1.018 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 9.828e+05 | 9.648e+05 | 1.019 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.14e+06 | 2.13e+06 | 1.009 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.18e+06 | 2.13e+06 | 1.024 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.41e+06 | 3.33e+06 | 1.023 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 5.72e+06 | 5.67e+06 | 1.008 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.2e+07 | 1.03e+07 | 1.162 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 2.555e+05 | 2.514e+05 | 1.016 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 2.686e+05 | 2.642e+05 | 1.017 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.26e+07 | 2.83e+06 | 4.464 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 1.523e+05 | 5.098e+04 | 2.987 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.53e+06 | 3.904e+05 | 3.924 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 4.857e+05 | 2.836e+05 | 1.713 |
| fs.rename | fs.sd.rename |  | 2.2e+06 | 1.43e+06 | 1.533 |
| fs.unlink | fs.sd.delete |  | 1.04e+07 | 1.15e+06 | 9.051 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 3.01e+06 | 9.083e+05 | 3.318 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.02e+06 | 3.709e+04 | 54.57 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.016e+04 | 5041 | 2.016 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 384.1 | 377.2 | 1.018 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 14.71 | 13.27 | 1.108 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 5.642e+04 | 5.162e+04 | 1.093 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 1000000} | 1.01e+06 | 1e+06 | 1.005 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 10000000} | 1e+07 | 1e+07 | 1.001 |

## Native (AArch64, no FEX)

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| info | system |  |  |  |  |
| cpu | counter.cntpct |  | median_ns 25.49 | 25.51 |  |
| cpu | counter.cross_core | {"cores": [0, 1]} |  |  |  |
| cpu | counter.cross_core | {"cores": [0, 2]} |  |  |  |
| cpu | counter.cross_core | {"cores": [0, 3]} |  |  |  |
| cpu | counter.cross_core | {"cores": [0, 4]} |  |  |  |
| cpu | counter.cross_core | {"cores": [0, 5]} |  |  |  |
| cpu | feature.crc32 |  |  |  | correct=True, executed=True |
| cpu | feature.aes |  |  |  | correct=True, executed=True |
| cpu | feature.pmull_128 |  |  |  | correct=True, executed=True |
| cpu | feature.sha1 |  |  |  | correct=True, executed=True |
| cpu | feature.sha256 |  |  |  | correct=True, executed=True |
| cpu | feature.lse |  |  |  | correct=True, executed=True |
| cpu | feature.rcpc |  |  |  | correct=True, executed=True |
| cpu | feature.dotprod |  |  |  | correct=True, executed=True |
| cpu | feature.fp16 |  |  |  | correct=True, executed=True |
| cpu | feature.rdm |  |  |  | correct=True, executed=True |
| cpu | feature.cache_maintenance_el0 |  |  |  | correct=True, executed=True |
| cpu | feature.tpidrro_el0 |  |  |  |  |
| cpu | feature.pauth_hint |  |  |  |  |
| cpu | feature.afp |  |  |  |  |
| cpu | feature.all_cores |  |  |  |  |
| cpu | dependent_add |  | median_ns 1.002 | 1.002 | estimated_ghz=0.9984 |
| cpu | crc32c.hardware |  | median_ns 0.1269 | 0.1415 | gb_per_s=7.883 |
| cpu | crc32c.table |  | median_ns 7.024 | 7.032 | gb_per_s=0.1424 |
| cpu | aes.round_latency |  | median_ns 2.003 | 2.003 |  |
| cpu | pmull.latency |  | median_ns 4.007 | 4.007 |  |
| cpu | neon.fmla_throughput |  | median_ns 0.1252 | 0.1252 |  |
| cpu | atomic.ldaddal |  | median_ns 13.27 | 13.27 |  |
| cpu | atomic.ldaxr_stlxr |  | median_ns 15.02 | 15.02 |  |
| cpu | atomic.contended_same_word | {"threads": 2} | median_ns 64.18 | 64.18 |  |
| cpu | atomic.false_sharing | {"threads": 2} | median_ns 63.25 | 63.25 |  |
| cpu | atomic.separate_lines | {"threads": 2} | median_ns 13.27 | 13.27 |  |
| cpu | atomic.contended_same_word | {"threads": 4} | median_ns 125.9 | 126.3 |  |
| cpu | atomic.false_sharing | {"threads": 4} | median_ns 126.2 | 126.7 |  |
| cpu | atomic.separate_lines | {"threads": 4} | median_ns 13.27 | 13.27 |  |
| cpu | atomic.contended_same_word | {"threads": 6} | median_ns 170.5 | 190.1 |  |
| cpu | atomic.false_sharing | {"threads": 6} | median_ns 172.8 | 191.1 |  |
| cpu | atomic.separate_lines | {"threads": 6} | median_ns 13.28 | 13.29 |  |
| memory | read_bandwidth | {"bytes": 16384} | median_ns 0.0939 | 0.09392 | gb_per_s=10.65 |
| memory | memcpy_bandwidth | {"bytes": 16384} | median_ns 0.06372 | 0.06456 | gb_per_s=15.69 |
| memory | read_bandwidth | {"bytes": 262144} | median_ns 0.09391 | 0.09394 | gb_per_s=10.65 |
| memory | memcpy_bandwidth | {"bytes": 262144} | median_ns 0.08142 | 0.08172 | gb_per_s=12.28 |
| memory | read_bandwidth | {"bytes": 1048576} | median_ns 0.09394 | 0.09402 | gb_per_s=10.64 |
| memory | memcpy_bandwidth | {"bytes": 1048576} | median_ns 0.1168 | 0.1172 | gb_per_s=8.561 |
| memory | read_bandwidth | {"bytes": 4194304} | median_ns 0.09629 | 0.1005 | gb_per_s=10.39 |
| memory | memcpy_bandwidth | {"bytes": 4194304} | median_ns 0.1186 | 0.1197 | gb_per_s=8.434 |
| memory | read_bandwidth | {"bytes": 16777216} | median_ns 0.09471 | 0.09481 | gb_per_s=10.56 |
| memory | memcpy_bandwidth | {"bytes": 16777216} | median_ns 0.1085 | 0.1094 | gb_per_s=9.214 |
| memory | read_bandwidth | {"bytes": 67108864} | median_ns 0.09398 | 0.09403 | gb_per_s=10.64 |
| memory | memcpy_bandwidth | {"bytes": 67108864} | median_ns 0.1058 | 0.1065 | gb_per_s=9.449 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 4.006 | 4.007 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 11.58 | 11.58 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 15.67 | 15.68 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 39.85 | 40.48 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 168.3 | 168.7 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 198.9 | 199 |  |
| memory | read_bandwidth_cores | {"bytes_each": 33554432, "threads": 1} |  |  | total_gb_per_s=10.63 |
| memory | read_bandwidth_cores | {"bytes_each": 33554432, "threads": 2} |  |  | total_gb_per_s=18.79 |
| memory | read_bandwidth_cores | {"bytes_each": 33554432, "threads": 4} |  |  | total_gb_per_s=20.12 |
| memory | read_bandwidth_cores | {"bytes_each": 33554432, "threads": 6} |  |  | total_gb_per_s=19.91 |
| memory | map_physical | {"bytes": 4096} | median_ns 1568 | 4608 | result=0 (2000-0000) |
| memory | map_physical | {"bytes": 65536} | median_ns 6880 | 8224 | result=0 (2000-0000) |
| memory | map_physical | {"bytes": 2097152} | median_ns 3168 | 3520 | result=0 (2000-0000) |
| memory | map_physical | {"bytes": 16777216} |  |  | result=0x10801 (2001-0132) |
| memory | set_memory_permission |  | median_ns 4864 | 7808 | result=0 (2000-0000) |
| memory | query_memory |  | median_ns 279 | 279.7 |  |
| memory | map_memory_alias |  | median_ns 4.81e+04 | 5.344e+04 | result=0 (2000-0000) |
| crash | jit.publish |  |  |  | status=crashed |
| threads | create_start_join |  | median_ns 3.709e+04 | 4.672e+04 |  |
| threads | mutex_uncontended |  | median_ns 31.37 | 31.81 |  |
| syscalls | svc.get_current_processor_number |  | median_ns 181.6 | 182.2 |  |
| syscalls | svc.get_info_used_memory |  | median_ns 286 | 289.1 |  |
| syscalls | svc.sleep_thread_0 |  | median_ns 182.3 | 185.3 |  |
| threads | sleep_accuracy | {"requested_ns": 50000} | median_ns 5.162e+04 | 5.226e+04 |  |
| threads | sleep_accuracy | {"requested_ns": 1000000} | median_ns 1e+06 | 1e+06 |  |
| threads | sleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| threads | condvar_ping_pong.same_core |  | ns_per_round_trip 2485 |  |  |
| threads | condvar_ping_pong.two_cores |  | ns_per_round_trip 5041 |  |  |
| threads | atomic_ping_pong.two_cores |  | ns_per_round_trip 377.2 |  |  |
| threads | core_scaling | {"threads": 1} | median_ns 1e+08 | 1e+08 |  |
| threads | core_scaling | {"threads": 2} | median_ns 1e+08 | 1e+08 |  |
| threads | core_scaling | {"threads": 4} | median_ns 1e+08 | 1e+08 |  |
| threads | core_scaling | {"threads": 6} | median_ns 1e+08 | 1e+08 |  |
| fs | sd.sequential_write | {"total_bytes": 8388608, "transfer_bytes": 4096} | median_ns 9.237e+05 | 1.6e+06 | mb_per_s=3.946, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 8388608, "transfer_bytes": 16384} | median_ns 1.44e+06 | 1.73e+06 | mb_per_s=12.47, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 65536} | median_ns 1.01e+06 | 1.63e+06 | mb_per_s=57.05, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 131072} | median_ns 1.53e+06 | 1.83e+06 | mb_per_s=91.66, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 262144} | median_ns 1.85e+06 | 2.17e+06 | mb_per_s=134.2, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 524288} | median_ns 2.6e+06 | 3.01e+06 | mb_per_s=193.6, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 1048576} | median_ns 3.89e+06 | 4.18e+06 | mb_per_s=266, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 2097152} | median_ns 6.43e+06 | 7.26e+06 | mb_per_s=306.1, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 4194304} | median_ns 1.15e+07 | 1.78e+07 | mb_per_s=341.7, result=0 (2000-0000) |
| fs | sd.sequential_write | {"total_bytes": 33554432, "transfer_bytes": 8388608} | median_ns 2.18e+07 | 2.23e+07 | mb_per_s=384.6, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 8388608, "transfer_bytes": 4096} | median_ns 3.395e+04 | 1.684e+05 | mb_per_s=70.66, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 8388608, "transfer_bytes": 16384} | median_ns 1.441e+05 | 2.449e+05 | mb_per_s=139.8, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 65536} | median_ns 2.231e+05 | 3.789e+05 | mb_per_s=267.2, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 131072} | median_ns 3.272e+05 | 4.652e+05 | mb_per_s=385.5, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 262144} | median_ns 5.615e+05 | 7.666e+05 | mb_per_s=458, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 524288} | median_ns 9.648e+05 | 1.17e+06 | mb_per_s=533.9, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 1048576} | median_ns 2.12e+06 | 2.27e+06 | mb_per_s=509, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 2, "total_bytes": 33554432, "transfer_bytes": 1048576} | median_ns 2.13e+06 | 2.37e+06 | mb_per_s=497.9, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 2097152} | median_ns 3.33e+06 | 3.42e+06 | mb_per_s=633.9, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 4194304} | median_ns 5.67e+06 | 5.95e+06 | mb_per_s=742.5, result=0 (2000-0000) |
| fs | sd.sequential_read | {"pass": 1, "total_bytes": 33554432, "transfer_bytes": 8388608} | median_ns 1.03e+07 | 1.03e+07 | mb_per_s=826.7, result=0 (2000-0000) |
| fs | sd.random_read_4k | {"misalign": 0} | median_ns 2.514e+05 | 3.919e+05 | result=0 (2000-0000) |
| fs | sd.random_read_4k | {"misalign": 123} | median_ns 2.642e+05 | 4.858e+05 | result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "heap_page_aligned", "transfer_bytes": 65536} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "heap_plus_1", "transfer_bytes": 65536} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "heap_plus_64", "transfer_bytes": 65536} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "thread_stack", "transfer_bytes": 65536} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "alias_physical", "transfer_bytes": 65536} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "map_memory_alias", "transfer_bytes": 65536} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "jit_writable_view", "transfer_bytes": 65536} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "heap_page_aligned", "transfer_bytes": 1048576} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "heap_plus_1", "transfer_bytes": 1048576} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "heap_plus_64", "transfer_bytes": 1048576} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "thread_stack", "transfer_bytes": 1048576} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "alias_physical", "transfer_bytes": 1048576} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "map_memory_alias", "transfer_bytes": 1048576} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| ipc | fs_buffer_state | {"buffer": "jit_writable_view", "transfer_bytes": 1048576} |  |  | read_result=0 (2000-0000), write_result=0 (2000-0000) |
| fs | sd.create_write_4k_close |  | median_ns 2.83e+06 | 3.24e+06 |  |
| fs | sd.entry_type_hit |  | median_ns 5.098e+04 | 1.006e+05 |  |
| fs | sd.entry_type_miss |  | median_ns 3.904e+05 | 5.965e+05 |  |
| fs | sd.open_read_4k_close |  | median_ns 2.836e+05 | 4.574e+05 |  |
| fs | sd.open_close |  | median_ns 5.728e+04 | 9.107e+04 |  |
| fs | sd.write_4k_flush |  | median_ns 9.083e+05 | 1.03e+06 |  |
| fs | sd.write_4k_flush_option |  | median_ns 8.887e+05 | 1.03e+06 |  |
| fs | sd.rename |  | median_ns 1.43e+06 | 1.76e+06 |  |
| fs | sd.delete |  | median_ns 1.15e+06 | 1.4e+06 |  |
| fs | sd.list_directory |  | median_ns 1.46e+06 | 1.59e+06 | result=0 (2000-0000) |
| ipc | limit.open_files |  |  |  | opened=639, stopped_by=0xa8674202 (2002-5025) |
| ipc | limit.open_directories |  |  |  | opened=32, stopped_by=0xa8a74202 (2002-5025) |
| ipc | limit.sd_sessions |  |  |  | opened=64, stopped_by=0 (2000-0000) |
| fs | sd.name_length |  |  |  | result=0 (2000-0000) |
| fs | sd.name_length |  |  |  | result=0 (2000-0000) |
| fs | sd.name_length |  |  |  | result=0 (2000-0000) |
| fs | sd.name_length |  |  |  | result=0x2ee602 (2002-6003) |
| fs | sd.name_length |  |  |  | result=0x2ee602 (2002-6003) |
| fs | sd.name_length |  |  |  | result=0x2ee602 (2002-6003) |
| fs | sd.path_length |  |  |  | stopped_by=0xa92ee602 (2002-6003) |
| fs | sd.case |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.name_characters |  |  |  |  |
| fs | sd.unicode_normalization |  |  |  |  |
| fs | sd.concurrent_read_own_files | {"bytes_each": 16777216, "threads": 1, "transfer_bytes": 262144} |  |  | total_mb_per_s=410.6, errors=0 |
| fs | sd.concurrent_read_own_files | {"bytes_each": 16777216, "threads": 2, "transfer_bytes": 262144} |  |  | total_mb_per_s=528.8, errors=0 |
| fs | sd.concurrent_read_own_files | {"bytes_each": 16777216, "threads": 4, "transfer_bytes": 262144} |  |  | total_mb_per_s=743.6, errors=0 |
| fs | sd.concurrent_read_own_files | {"bytes_each": 16777216, "threads": 6, "transfer_bytes": 262144} |  |  | total_mb_per_s=761.8, errors=0 |
| fs | sd.concurrent_read_same_file | {"bytes_each": 16777216, "threads": 1, "transfer_bytes": 262144} |  |  | total_mb_per_s=408.4, errors=0 |
| fs | sd.concurrent_read_same_file | {"bytes_each": 16777216, "threads": 2, "transfer_bytes": 262144} |  |  | total_mb_per_s=541.6, errors=0 |
| fs | sd.concurrent_read_same_file | {"bytes_each": 16777216, "threads": 4, "transfer_bytes": 262144} |  |  | total_mb_per_s=779.1, errors=0 |
| fs | sd.concurrent_read_same_file | {"bytes_each": 16777216, "threads": 6, "transfer_bytes": 262144} |  |  | total_mb_per_s=763.6, errors=0 |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 4.007 | 4.007 | gb_per_s=1.996 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 11.98 | 12.64 | gb_per_s=0.6678 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 3.094 | 3.096 | gb_per_s=2.586 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 5.009 | 5.02 | gb_per_s=1.597 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 5.62 | 5.622 | gb_per_s=1.423 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 3.342 | 3.384 | gb_per_s=4.787 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 12.36 | 12.92 | gb_per_s=1.295 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 4.007 | 4.007 | gb_per_s=3.993 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 4.827 | 4.828 | gb_per_s=3.315 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 5.619 | 5.621 | gb_per_s=2.847 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 3.339 | 3.343 | gb_per_s=9.583 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 13.96 | 14 | gb_per_s=2.292 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 6.01 | 6.01 | gb_per_s=5.325 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 5.74 | 5.743 | gb_per_s=5.575 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 8.234 | 8.235 | gb_per_s=3.886 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 6.83 | 6.838 | gb_per_s=9.371 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 15.14 | 16.1 | gb_per_s=4.227 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 6.012 | 9.015 | gb_per_s=10.65 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 9.578 | 9.584 | gb_per_s=6.682 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 10.11 | 10.11 | gb_per_s=6.332 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 9.684 | 10.02 | gb_per_s=13.22 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 23.53 | 25.02 | gb_per_s=5.44 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 7.013 | 7.013 | gb_per_s=18.25 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 17.09 | 17.09 | gb_per_s=7.491 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 12.99 | 13 | gb_per_s=9.852 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 20.04 | 20.04 | gb_per_s=12.78 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 20.98 | 21.15 | gb_per_s=12.2 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 9.02 | 9.022 | gb_per_s=28.38 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 22.93 | 22.94 | gb_per_s=11.16 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 19.84 | 19.91 | gb_per_s=12.91 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 79 | 79.63 | gb_per_s=12.96 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 93.47 | 93.84 | gb_per_s=10.96 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 33.02 | 33.02 | gb_per_s=31.02 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 83.42 | 83.45 | gb_per_s=12.28 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 67.15 | 69.13 | gb_per_s=15.25 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 308.5 | 311.9 | gb_per_s=13.28 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 380.5 | 383.7 | gb_per_s=10.76 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 129 | 129.1 | gb_per_s=31.74 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 312.6 | 312.7 | gb_per_s=13.1 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 261.4 | 262.1 | gb_per_s=15.67 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 1105 | 1159 | gb_per_s=14.83 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 1536 | 1538 | gb_per_s=10.67 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 518.2 | 518.2 | gb_per_s=31.62 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 1227 | 1227 | gb_per_s=13.36 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 1062 | 1062 | gb_per_s=15.43 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 4169 | 4170 | gb_per_s=15.72 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 6265 | 6266 | gb_per_s=10.46 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 2082 | 2082 | gb_per_s=31.48 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 6262 | 6264 | gb_per_s=10.47 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 4159 | 4160 | gb_per_s=15.76 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 2.455e+04 | 2.471e+04 | gb_per_s=10.68 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 3.641e+04 | 3.643e+04 | gb_per_s=7.199 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 8328 | 8331 | gb_per_s=31.48 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 3.476e+04 | 3.478e+04 | gb_per_s=7.541 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 1.655e+04 | 1.66e+04 | gb_per_s=15.84 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 1.23e+05 | 1.241e+05 | gb_per_s=8.527 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 1.449e+05 | 1.451e+05 | gb_per_s=7.234 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 5.745e+04 | 5.773e+04 | gb_per_s=18.25 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 1.563e+05 | 1.575e+05 | gb_per_s=6.708 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 7.628e+04 | 7.812e+04 | gb_per_s=13.75 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 4.596e+05 | 4.945e+05 | gb_per_s=9.126 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 5.827e+05 | 5.837e+05 | gb_per_s=7.199 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 2.549e+05 | 2.562e+05 | gb_per_s=16.45 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 6.242e+05 | 6.317e+05 | gb_per_s=6.72 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 3.19e+05 | 3.306e+05 | gb_per_s=13.15 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 1.79e+06 | 1.8e+06 | gb_per_s=9.399 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 2.33e+06 | 2.33e+06 | gb_per_s=7.213 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 1.05e+06 | 1.05e+06 | gb_per_s=16.05 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 2.41e+06 | 2.45e+06 | gb_per_s=6.971 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 1.23e+06 | 1.26e+06 | gb_per_s=13.68 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 7.15e+06 | 7.18e+06 | gb_per_s=9.381 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 9.3e+06 | 9.31e+06 | gb_per_s=7.217 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 4.22e+06 | 4.24e+06 | gb_per_s=15.9 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 9.56e+06 | 9.61e+06 | gb_per_s=7.02 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 4.96e+06 | 5.01e+06 | gb_per_s=13.54 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 4.007 | 4.007 | gb_per_s=1.997 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 11.98 | 12.89 | gb_per_s=0.6678 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 3.166 | 3.169 | gb_per_s=2.526 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 5.009 | 5.019 | gb_per_s=1.597 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 5.706 | 5.728 | gb_per_s=1.402 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 3.339 | 3.506 | gb_per_s=4.791 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 11.72 | 13.81 | gb_per_s=1.365 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 4.007 | 4.007 | gb_per_s=3.993 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 5.148 | 5.151 | gb_per_s=3.108 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 5.737 | 5.749 | gb_per_s=2.789 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 3.382 | 4.002 | gb_per_s=9.463 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 14.23 | 14.65 | gb_per_s=2.248 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 3.506 | 3.507 | gb_per_s=9.127 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 6.162 | 6.164 | gb_per_s=5.193 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 8.423 | 8.428 | gb_per_s=3.799 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 5.722 | 5.99 | gb_per_s=11.19 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 17.24 | 17.49 | gb_per_s=3.712 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 8.076 | 8.082 | gb_per_s=7.924 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 10.52 | 10.52 | gb_per_s=6.084 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 11.26 | 11.27 | gb_per_s=5.681 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 12.04 | 12.17 | gb_per_s=10.63 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 23.04 | 27.65 | gb_per_s=5.556 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 9.767 | 9.767 | gb_per_s=13.11 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 19.07 | 19.09 | gb_per_s=6.711 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 14.36 | 14.37 | gb_per_s=8.912 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 22.18 | 22.35 | gb_per_s=11.54 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 22.81 | 23.04 | gb_per_s=11.23 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 12.05 | 12.05 | gb_per_s=21.25 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 29.75 | 29.78 | gb_per_s=8.605 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 21.12 | 21.15 | gb_per_s=12.12 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 93.28 | 93.55 | gb_per_s=10.98 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 95.92 | 97.1 | gb_per_s=10.68 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 35.07 | 35.08 | gb_per_s=29.2 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 100.5 | 100.8 | gb_per_s=10.19 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 68.87 | 69.35 | gb_per_s=14.87 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 358.4 | 361.1 | gb_per_s=11.43 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 384 | 385.2 | gb_per_s=10.67 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 133.2 | 133.3 | gb_per_s=30.74 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 412.5 | 415.8 | gb_per_s=9.93 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 261.3 | 263.4 | gb_per_s=15.67 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 1356 | 1357 | gb_per_s=12.09 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 1544 | 1551 | gb_per_s=10.61 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 522 | 522.1 | gb_per_s=31.39 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1626 | 1648 | gb_per_s=10.07 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 1064 | 1064 | gb_per_s=15.4 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 5186 | 5192 | gb_per_s=12.64 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 6279 | 6281 | gb_per_s=10.44 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 2086 | 2086 | gb_per_s=31.41 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 9170 | 9172 | gb_per_s=7.146 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 4157 | 4158 | gb_per_s=15.76 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 3.018e+04 | 3.035e+04 | gb_per_s=8.687 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 3.641e+04 | 3.643e+04 | gb_per_s=7.199 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 8332 | 8387 | gb_per_s=31.46 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 3.654e+04 | 3.656e+04 | gb_per_s=7.173 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 1.653e+04 | 1.655e+04 | gb_per_s=15.85 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 1.276e+05 | 1.303e+05 | gb_per_s=8.218 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 1.449e+05 | 1.45e+05 | gb_per_s=7.235 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 5.712e+04 | 5.737e+04 | gb_per_s=18.36 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 1.587e+05 | 1.593e+05 | gb_per_s=6.607 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 7.829e+04 | 7.933e+04 | gb_per_s=13.39 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 4.916e+05 | 5.022e+05 | gb_per_s=8.531 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 5.832e+05 | 5.871e+05 | gb_per_s=7.192 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 2.544e+05 | 2.563e+05 | gb_per_s=16.49 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 6.457e+05 | 6.48e+05 | gb_per_s=6.496 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 3.206e+05 | 3.233e+05 | gb_per_s=13.08 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 1.92e+06 | 1.93e+06 | gb_per_s=8.758 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 2.33e+06 | 2.33e+06 | gb_per_s=7.213 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 1.05e+06 | 1.06e+06 | gb_per_s=15.97 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 2.58e+06 | 2.58e+06 | gb_per_s=6.508 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 1.22e+06 | 1.23e+06 | gb_per_s=13.7 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 7.63e+06 | 7.63e+06 | gb_per_s=8.8 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 9.29e+06 | 9.3e+06 | gb_per_s=7.22 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 4.22e+06 | 4.23e+06 | gb_per_s=15.9 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 1.03e+07 | 1.03e+07 | gb_per_s=6.494 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 4.93e+06 | 5e+06 | gb_per_s=13.61 |
| crash | cpu.cntvct |  |  |  | status=crashed |
| cpu | register.dczid_el0 |  |  |  |  |
| cpu | register.ctr_el0 |  |  |  |  |
| cpu | feature.dc_zva |  | median_ns 0.05466 | 0.06534 | correct=True, executed=True |
| crash | cpu.id_registers_probe |  |  |  | status=crashed |
| cpu | feature.lrcpc2 |  |  |  | correct=True, executed=True, present=True |
| cpu | feature.lse2_unaligned_atomic |  |  |  | correct=True, executed=True, present=True |
| crash | feature.jscvt |  |  |  | status=crashed |
| crash | feature.fcma |  |  |  | status=crashed |
| cpu | feature.flagm |  |  |  | correct=True, executed=True, present=True |
| cpu | feature.flagm2 |  |  |  | executed=False |
| cpu | feature.frintts |  |  |  | executed=False |
| cpu | feature.sha3 |  |  |  | executed=False |
| cpu | feature.i8mm |  |  |  | executed=False |
| cpu | feature.bf16 |  |  |  | executed=False |
| cpu | feature.rng |  |  |  | executed=False |
| cpu | feature.sve |  |  |  | executed=False |
| cpu | feature.cssc |  |  |  | executed=False |
| cpu | feature.mops |  |  |  | executed=False |
| cpu | feature.ecv |  |  |  | executed=False |
| cpu | feature.wfxt |  |  |  | executed=False |

## Guest (x86-64 through FEX)

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| cpu | cpuid |  |  |  |  |
| cpu | dependent_add |  | median_ns 1.003 | 1.015 |  |
| cpu | dependent_imul64 |  | median_ns 2.006 | 2.037 |  |
| cpu | div64 |  | median_ns 7.021 | 7.028 |  |
| cpu | add_adc_chain |  | median_ns 3.009 | 3.011 |  |
| cpu | pushf_popf |  | median_ns 29.89 | 32.1 |  |
| cpu | branch_random |  | median_ns 4.026 | 4.044 |  |
| cpu | crc32_sse42 |  | median_ns 0.4163 | 0.7621 | gb_per_s=2.402 |
| cpu | aesenc_latency |  | median_ns 4.007 | 4.015 |  |
| cpu | pclmulqdq_latency |  | median_ns 4.007 | 4.296 |  |
| cpu | sha256rnds2_latency |  | median_ns 16.03 | 16.03 |  |
| cpu | popcnt |  | median_ns 5.31 | 5.375 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09392 | 0.09414 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 183.6 | 183.6 |  |
| cpu | x87_fsqrt |  | median_ns 191.2 | 191.5 |  |
| cpu | x87_fsin |  | median_ns 1515 | 1516 |  |
| cpu | cpuid_leaf0 |  | median_ns 76.77 | 89.83 |  |
| cpu | rdtsc |  | median_ns 25.4 | 28.57 |  |
| cpu | lock_add |  | median_ns 14.71 | 15.07 |  |
| cpu | mfence |  | median_ns 7.262 | 7.605 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1747 | 0.1956 | gb_per_s=5.724 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1609 | 0.1827 | gb_per_s=6.216 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1922 | 0.1923 | gb_per_s=5.203 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.08738 | 0.1326 | gb_per_s=11.44 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.02886 | 0.02922 | gb_per_s=34.65 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1752 | 0.1895 | gb_per_s=5.706 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1621 | 0.1884 | gb_per_s=6.169 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.192 | 0.1923 | gb_per_s=5.207 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1856 | 0.187 | gb_per_s=5.389 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.0405 | 0.06874 | gb_per_s=24.69 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1749 | 0.1895 | gb_per_s=5.717 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1617 | 0.1619 | gb_per_s=6.183 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.1923 | 0.1923 | gb_per_s=5.2 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.1423 | 0.1448 | gb_per_s=7.028 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.06949 | 0.07061 | gb_per_s=14.39 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.187 | 0.2024 | gb_per_s=5.348 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1904 | 0.1908 | gb_per_s=5.253 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4153 | 0.4307 | gb_per_s=2.408 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.1214 | 0.1217 | gb_per_s=8.239 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.06488 | 0.06513 | gb_per_s=15.41 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.2564 | 0.311 | gb_per_s=3.901 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.1909 | 0.191 | gb_per_s=5.238 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.4355 | 0.4614 | gb_per_s=2.296 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.1132 | 0.12 | gb_per_s=8.836 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.06494 | 0.08461 | gb_per_s=15.4 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2556 | 0.2561 | gb_per_s=3.912 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1885 | 0.1887 | gb_per_s=5.304 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.4257 | 0.4345 | gb_per_s=2.349 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.1122 | 0.114 | gb_per_s=8.916 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.06338 | 0.06383 | gb_per_s=15.78 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.05 | 12.06 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 20.18 | 20.21 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 22.94 | 23.67 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 148.9 | 150.6 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 254.6 | 254.6 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 283.9 | 283.9 |  |
| memory | load_crossing_page |  | median_ns 116.5 | 117.3 |  |
| memory | load_aligned_strided |  | median_ns 102.2 | 102.3 |  |
| memory | load16_crossing_line |  | median_ns 6.526 | 8.131 |  |
| memory | push_pop_pair2 |  | median_ns 8.268 | 8.334 |  |
| memory | mmap_munmap_64k |  | median_ns 7.837e+04 | 8.211e+04 |  |
| memory | mprotect_64k |  | median_ns 9.701e+04 | 9.942e+04 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 100.3 | 102.1 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 100.2 | 101.2 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3648 | 0.3655 | gb_per_s=2.741 |
| memory | lock_xadd |  | median_ns 15.03 | 15.03 |  |
| memory | lock_cmpxchg |  | median_ns 22.37 | 22.62 |  |
| memory | xchg_mem |  | median_ns 15.02 | 15.33 |  |
| jit | first_call |  | median_ns 4.37e+04 | 6.505e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 153 | 217 |  |
| jit | indirect_call_256 |  | median_ns 592.2 | 605.7 |  |
| jit | indirect_call_same |  | median_ns 13.03 | 14.03 |  |
| jit | first_call_4000_instructions |  | median_ns 1553 | 1755 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 9.023e+04 | 1.083e+05 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 62.88 | 172.8 |  |
| jit | mprotect_patch_cycle |  | median_ns 6.87e+04 | 8.021e+04 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 15.42 | 20.96 |  |
| syscalls | getpid |  | median_ns 1467 | 1474 |  |
| syscalls | gettid |  | median_ns 1465 | 1478 |  |
| syscalls | getuid |  | median_ns 1468 | 1468 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 189.4 | 191.5 |  |
| syscalls | clock_gettime_realtime |  | median_ns 187.9 | 202.2 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 1732 | 1733 |  |
| syscalls | gettimeofday |  | median_ns 152.1 | 152.6 |  |
| syscalls | sched_yield |  | median_ns 1680 | 1682 |  |
| syscalls | sigprocmask |  | median_ns 1647 | 1648 |  |
| syscalls | futex_wake_nobody |  | median_ns 1755 | 1756 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 1686 | 3326 |  |
| syscalls | write_dev_null_1 |  | median_ns 1509 | 1510 |  |
| syscalls | write_dev_null_64k |  | median_ns 1518 | 1527 |  |
| syscalls | read_dev_zero_1 |  | median_ns 2377 | 2379 |  |
| syscalls | read_dev_zero_64k |  | median_ns 3985 | 4003 |  |
| syscalls | fstat |  | median_ns 3590 | 3592 |  |
| syscalls | stat_etc_passwd |  | median_ns 1.511e+05 | 1.513e+05 |  |
| syscalls | stat_missing |  | median_ns 1.87e+06 | 1.9e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 9636 | 9644 |  |
| syscalls | open_close_etc_passwd |  | median_ns 1.322e+05 | 1.324e+05 |  |
| syscalls | getcwd |  | median_ns 2090 | 2091 |  |
| syscalls | poll_ready |  | median_ns 2021 | 2023 |  |
| syscalls | select_ready |  | median_ns 2495 | 2497 |  |
| syscalls | epoll_wait_ready |  | median_ns 2012 | 2042 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.162e+04 | 1.166e+04 |  |
| syscalls | brk_query |  | median_ns 3073 | 3081 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 6.667e+04 | 7.016e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 6.487e+04 | 6.516e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.016e+04 | 1.37e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 6.831e+04 | 7.075e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 6.887e+04 | 7.185e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.674e+04 | 2.704e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 2240 | 2336 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 5.642e+04 | 5.773e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.01e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.02e+06 | 2.75e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.75e+07 | 1.81e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 1.46e+08 | 1.49e+08 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 1.41e+08 | 1.44e+08 |  |
| threads | tso_cost |  |  |  | ratio=1.009 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.07e+07 | 6.07e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.03e+07 | 6.03e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.02e+07 | 6.3e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 8.11e+07 | 9.85e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 441 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 384.1 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 33.12 | 33.52 | gb_per_s=0.2415 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 32 | 32.12 | gb_per_s=0.25 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 24.05 | 24.05 | gb_per_s=0.3327 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 38.1 | 38.12 | gb_per_s=0.21 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 27.61 | 27.62 | gb_per_s=0.2898 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 29.6 | 29.82 | gb_per_s=0.5405 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 32.38 | 32.52 | gb_per_s=0.4942 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 23.04 | 23.05 | gb_per_s=0.6943 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 37.07 | 37.14 | gb_per_s=0.4316 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 27.51 | 27.52 | gb_per_s=0.5815 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 29.67 | 29.68 | gb_per_s=1.079 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 29.77 | 29.84 | gb_per_s=1.075 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 21.16 | 21.22 | gb_per_s=1.512 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 46.23 | 46.28 | gb_per_s=0.6921 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 42.72 | 42.85 | gb_per_s=0.7491 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 42.99 | 43.22 | gb_per_s=1.489 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 42.69 | 42.93 | gb_per_s=1.499 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 34.49 | 34.57 | gb_per_s=1.856 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 68.58 | 68.61 | gb_per_s=0.9332 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 42.64 | 42.72 | gb_per_s=1.501 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 82.74 | 82.97 | gb_per_s=1.547 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 105.7 | 105.8 | gb_per_s=1.211 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 43.03 | 43.09 | gb_per_s=2.975 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 112.6 | 112.7 | gb_per_s=1.137 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 77.71 | 77.78 | gb_per_s=1.647 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 112.4 | 112.5 | gb_per_s=2.279 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 133.9 | 134 | gb_per_s=1.912 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 61.91 | 62.85 | gb_per_s=4.135 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 180.4 | 180.5 | gb_per_s=1.419 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 101 | 101.1 | gb_per_s=2.535 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 392.9 | 395.2 | gb_per_s=2.606 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 397.4 | 415.7 | gb_per_s=2.577 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 197.5 | 202.5 | gb_per_s=5.184 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 633.1 | 633.3 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 282.5 | 282.9 | gb_per_s=3.625 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1355 | 1358 | gb_per_s=3.022 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1361 | 1365 | gb_per_s=3.009 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 241.5 | 242 | gb_per_s=16.96 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2348 | 2348 | gb_per_s=1.745 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 872.4 | 872.4 | gb_per_s=4.695 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 6052 | 6129 | gb_per_s=2.707 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5268 | 5369 | gb_per_s=3.11 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 732.5 | 735.5 | gb_per_s=22.37 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9928 | 9934 | gb_per_s=1.65 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3267 | 3269 | gb_per_s=5.014 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.473e+04 | 2.49e+04 | gb_per_s=2.65 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.099e+04 | 2.1e+04 | gb_per_s=3.123 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 2632 | 2653 | gb_per_s=24.9 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.056e+04 | 4.056e+04 | gb_per_s=1.616 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.3e+04 | 1.301e+04 | gb_per_s=5.042 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.989e+04 | 1.006e+05 | gb_per_s=2.624 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.494e+04 | 8.578e+04 | gb_per_s=3.086 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 1.482e+04 | 1.567e+04 | gb_per_s=17.68 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.626e+05 | 1.627e+05 | gb_per_s=1.612 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.284e+04 | 5.315e+04 | gb_per_s=4.961 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.977e+05 | 4.011e+05 | gb_per_s=2.636 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.416e+05 | 3.464e+05 | gb_per_s=3.07 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 7.063e+04 | 7.373e+04 | gb_per_s=14.85 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.503e+05 | 6.506e+05 | gb_per_s=1.613 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.095e+05 | 2.097e+05 | gb_per_s=5.005 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.59e+06 | 1.6e+06 | gb_per_s=2.631 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.46e+06 | 1.47e+06 | gb_per_s=2.878 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 2.695e+05 | 2.705e+05 | gb_per_s=15.56 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.6e+06 | 2.6e+06 | gb_per_s=1.615 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.532e+05 | 9.569e+05 | gb_per_s=4.4 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.13e+06 | 6.14e+06 | gb_per_s=2.738 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 5.79e+06 | 5.87e+06 | gb_per_s=2.897 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 1.07e+06 | 1.08e+06 | gb_per_s=15.73 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.615 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 3.8e+06 | 3.82e+06 | gb_per_s=4.416 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.45e+07 | 2.45e+07 | gb_per_s=2.739 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.34e+07 | 2.38e+07 | gb_per_s=2.866 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 4.25e+06 | 4.25e+06 | gb_per_s=15.8 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.15e+07 | 4.16e+07 | gb_per_s=1.615 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.52e+07 | 1.53e+07 | gb_per_s=4.403 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 32.98 | 33.38 | gb_per_s=0.2426 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 32.28 | 32.35 | gb_per_s=0.2478 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 26.05 | 26.05 | gb_per_s=0.3071 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 38.11 | 38.14 | gb_per_s=0.2099 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 28.3 | 28.32 | gb_per_s=0.2827 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 29.95 | 30.01 | gb_per_s=0.5343 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 32.89 | 32.94 | gb_per_s=0.4864 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 20.16 | 20.38 | gb_per_s=0.7936 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 37.27 | 37.33 | gb_per_s=0.4293 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 28.43 | 28.44 | gb_per_s=0.5628 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 30.05 | 30.08 | gb_per_s=1.065 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 29.91 | 29.94 | gb_per_s=1.07 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 20.21 | 20.55 | gb_per_s=1.583 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 48 | 48.02 | gb_per_s=0.6666 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 43.91 | 43.95 | gb_per_s=0.7287 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 43.22 | 43.63 | gb_per_s=1.481 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 43.07 | 43.13 | gb_per_s=1.486 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 34.11 | 34.24 | gb_per_s=1.876 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 71.7 | 71.73 | gb_per_s=0.8927 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 78.81 | 80.04 | gb_per_s=0.8121 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 91.27 | 91.6 | gb_per_s=1.402 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 105.6 | 106.6 | gb_per_s=1.212 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 42.52 | 42.57 | gb_per_s=3.01 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 117.4 | 117.5 | gb_per_s=1.09 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 89.53 | 89.88 | gb_per_s=1.43 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 139.8 | 141.3 | gb_per_s=1.831 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 151.7 | 153 | gb_per_s=1.688 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 71.89 | 72.05 | gb_per_s=3.561 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 215 | 215.1 | gb_per_s=1.191 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 113 | 113.1 | gb_per_s=2.265 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 426.7 | 446.8 | gb_per_s=2.4 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 413.1 | 415.5 | gb_per_s=2.479 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 206.7 | 210.3 | gb_per_s=4.955 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 669.6 | 669.9 | gb_per_s=1.529 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 294.4 | 295.6 | gb_per_s=3.478 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1658 | 1738 | gb_per_s=2.471 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1575 | 1635 | gb_per_s=2.6 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 257.1 | 257.7 | gb_per_s=15.93 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2646 | 2648 | gb_per_s=1.548 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 861.2 | 865.6 | gb_per_s=4.756 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6466 | 6490 | gb_per_s=2.534 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5496 | 5796 | gb_per_s=2.981 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 746 | 749.6 | gb_per_s=21.96 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.075e+04 | 1.075e+04 | gb_per_s=1.525 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3299 | 3301 | gb_per_s=4.966 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.596e+04 | 2.611e+04 | gb_per_s=2.525 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.181e+04 | 2.239e+04 | gb_per_s=3.005 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 2652 | 2662 | gb_per_s=24.71 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.316e+04 | 4.318e+04 | gb_per_s=1.518 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.306e+04 | 1.309e+04 | gb_per_s=5.017 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.04e+05 | 1.043e+05 | gb_per_s=2.521 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.546e+04 | 8.577e+04 | gb_per_s=3.067 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 1.462e+04 | 1.487e+04 | gb_per_s=17.93 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.727e+05 | 1.727e+05 | gb_per_s=1.518 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.295e+04 | 5.322e+04 | gb_per_s=4.95 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.125e+05 | 4.155e+05 | gb_per_s=2.542 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.381e+05 | 3.478e+05 | gb_per_s=3.102 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 7.044e+04 | 7.394e+04 | gb_per_s=14.89 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.894e+05 | 6.903e+05 | gb_per_s=1.521 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.096e+05 | 2.1e+05 | gb_per_s=5.003 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.65e+06 | 1.69e+06 | gb_per_s=2.545 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.46e+06 | 1.5e+06 | gb_per_s=2.875 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 2.676e+05 | 2.688e+05 | gb_per_s=15.68 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.76e+06 | 2.76e+06 | gb_per_s=1.522 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.518e+05 | 9.565e+05 | gb_per_s=4.407 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.34e+06 | 6.36e+06 | gb_per_s=2.647 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 5.84e+06 | 5.88e+06 | gb_per_s=2.873 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 1.06e+06 | 1.08e+06 | gb_per_s=15.81 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.522 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.81e+06 | 3.82e+06 | gb_per_s=4.404 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.54e+07 | 2.55e+07 | gb_per_s=2.641 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.33e+07 | 2.36e+07 | gb_per_s=2.879 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 4.25e+06 | 4.25e+06 | gb_per_s=15.8 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.41e+07 | 4.41e+07 | gb_per_s=1.522 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.52e+07 | 1.52e+07 | gb_per_s=4.404 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.55e+06 | 2.1e+06 | mb_per_s=2.489, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.68e+06 | 2.3e+06 | mb_per_s=9.264, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.67e+06 | 2.48e+06 | mb_per_s=35.41, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 2.19e+06 | 2.69e+06 | mb_per_s=60.71, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.66e+06 | 3.34e+06 | mb_per_s=94.03, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 3.23e+06 | 3.87e+06 | mb_per_s=156.4, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 4.71e+06 | 5.29e+06 | mb_per_s=209.8, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 7.39e+06 | 8.73e+06 | mb_per_s=265.4, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.27e+07 | 1.34e+07 | mb_per_s=322.6, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.69e+07 | 3.23e+07 | mb_per_s=300.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 4.182e+04 | 1.806e+05 | mb_per_s=57.55, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.519e+05 | 2.476e+05 | mb_per_s=126.8, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 2.371e+05 | 4.215e+05 | mb_per_s=243.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 3.385e+05 | 5.491e+05 | mb_per_s=359.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 5.714e+05 | 8.157e+05 | mb_per_s=433.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 9.828e+05 | 1.21e+06 | mb_per_s=508.8, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.14e+06 | 2.85e+06 | mb_per_s=490.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.18e+06 | 2.54e+06 | mb_per_s=481.8, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.41e+06 | 4.06e+06 | mb_per_s=604.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.72e+06 | 6.85e+06 | mb_per_s=725.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.2e+07 | 1.22e+07 | mb_per_s=705.3, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 2.555e+05 | 4.835e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 2.686e+05 | 5.034e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 112.6 |  | mb_per_s=3.224e+04 |
| fs | create_write_4k_close |  | median_ns 1.26e+07 | 1.38e+07 |  |
| fs | stat_hit |  | median_ns 1.523e+05 | 3.641e+05 |  |
| fs | stat_miss |  | median_ns 1.53e+06 | 1.98e+06 |  |
| fs | open_read_4k_close |  | median_ns 4.857e+05 | 1.04e+06 |  |
| fs | rename |  | median_ns 2.2e+06 | 3.14e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.35e+07 | 2.5e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.45e+06 | 4.22e+06 |  |
| fs | chmod |  | median_ns 1.4e+06 | 1.8e+06 |  |
| fs | link_unlink |  | median_ns 3.09e+06 | 4.1e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 3.01e+06 | 3.73e+06 |  |
| fs | unlink |  | median_ns 1.04e+07 | 1.11e+07 |  |
| fs | readdir |  | median_ns 4.32e+06 | 8.8e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.074e+05 | 2.436e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.01e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.828e+05 | 5.673e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.54e+06 | 2.06e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.633e+05 | 4.854e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.53e+06 | 2.04e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.54e+06 | 3.54e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.15e+07 | 1.39e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.046e+05 | 2.146e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.54e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.1e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.423e+05 | 2.36e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.54e+06 | 2.11e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.226e+05 | 8.55e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.54e+06 | 2.07e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.09e+06 | 4.04e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.2e+07 | 6.59e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.081e+05 | 1.92e+05 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.01e+07 |  |  |
| strings | movsb_forward_pages |  |  |  | correct=True |
| strings | movsq_forward_pages |  |  |  | correct=True |
| strings | movsb_forward_overlap_1 |  |  |  | correct=True |
| strings | movsl_forward_overlap_6 |  |  |  | correct=True |
| strings | movsb_backward_pages |  |  |  | correct=True |
| strings | movsq_backward_overlap_8 |  |  |  | correct=True |
| strings | movsw_backward_overlap_down_1 |  |  |  | correct=True |
| strings | movsb_forward_overlap_up_reverse |  |  |  | correct=True |
| strings | stosb_forward_pages |  |  |  | correct=True |
| strings | stosw_backward_pages |  |  |  | correct=True |
| strings | stosq_forward_misaligned |  |  |  | correct=True |
| strings | movsb_fault_precise |  |  |  | correct=True |
| risky | lock_add_aligned32 |  | median_ns 14.62 | 70.89 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 14.62 | 27.48 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 1278 | 1279 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 1.271e+04 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 29.3 | 84.72 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 20.94 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 26.15 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 57.36 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 38 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 103 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 28.3 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 7.955 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.4126 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 9.504 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 20.53 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 64.55 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 9.368 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 47.41 |  | status=exit 0 |
| workloads | find_usr |  | seconds 23.4 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 13.94 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 31.22 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.5889 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 67.25 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 72.09 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.4922 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
