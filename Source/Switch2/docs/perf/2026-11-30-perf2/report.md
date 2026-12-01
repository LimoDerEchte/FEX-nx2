# Performance run 2026-11-30-perf2

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0dd859, w1796069985.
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
| cpu.dependent_add | cpu.dependent_add |  | 1.002 | 1.002 | 1 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1614 | 0.0939 | 1.719 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1623 | 0.09391 | 1.728 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1619 | 0.09394 | 1.724 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1908 | 0.09629 | 1.981 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.1906 | 0.09471 | 2.013 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1886 | 0.09398 | 2.007 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.05 | 4.006 | 3.008 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 20.11 | 11.58 | 1.736 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 22.74 | 15.67 | 1.451 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 149.1 | 39.85 | 3.74 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 252 | 168.3 | 1.498 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 280.4 | 198.9 | 1.409 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.08883 | 0.06372 | 1.394 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1853 | 0.08142 | 2.276 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.1391 | 0.1168 | 1.191 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.1214 | 0.1186 | 1.024 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.1115 | 0.1085 | 1.028 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.1093 | 0.1058 | 1.032 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 33.04 | 4.007 | 8.245 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 30.86 | 3.342 | 9.234 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 31 | 3.339 | 9.283 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 44.75 | 6.83 | 6.552 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 84.05 | 9.684 | 8.679 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 113.6 | 20.04 | 5.668 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 389.6 | 79 | 4.932 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1351 | 308.5 | 4.379 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 5926 | 1105 | 5.364 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.469e+04 | 4169 | 5.923 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.798e+04 | 2.455e+04 | 3.991 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.922e+05 | 1.23e+05 | 3.189 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.57e+06 | 4.596e+05 | 3.417 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.09e+06 | 1.79e+06 | 3.413 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.44e+07 | 7.15e+06 | 3.405 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 33.43 | 4.007 | 8.344 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 30.49 | 3.339 | 9.13 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 30.54 | 3.382 | 9.03 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 45.28 | 5.722 | 7.913 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 91.29 | 12.04 | 7.584 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 139.4 | 22.18 | 6.284 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 436 | 93.28 | 4.674 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1682 | 358.4 | 4.692 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6620 | 1356 | 4.883 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.639e+04 | 5186 | 5.088 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.042e+05 | 3.018e+04 | 3.454 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.161e+05 | 1.276e+05 | 3.261 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.66e+06 | 4.916e+05 | 3.382 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.32e+06 | 1.92e+06 | 3.3 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.53e+07 | 7.63e+06 | 3.314 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 32.98 | 11.98 | 2.753 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 33.02 | 12.36 | 2.672 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 30.84 | 13.96 | 2.208 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 44.71 | 15.14 | 2.953 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 101.8 | 23.53 | 4.325 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 134 | 20.98 | 6.388 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 395.1 | 93.47 | 4.227 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1357 | 380.5 | 3.566 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5448 | 1536 | 3.547 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.242e+04 | 6265 | 3.579 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.864e+04 | 3.641e+04 | 2.434 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.537e+05 | 1.449e+05 | 2.44 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.52e+06 | 5.827e+05 | 2.607 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 5.94e+06 | 2.33e+06 | 2.554 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.38e+07 | 9.3e+06 | 2.559 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 32.82 | 11.98 | 2.739 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 33.67 | 11.72 | 2.873 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 31.05 | 14.23 | 2.181 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 45.34 | 17.24 | 2.63 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 97.26 | 23.04 | 4.222 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 142.4 | 22.81 | 6.245 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 404.5 | 95.92 | 4.217 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1636 | 384 | 4.261 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5725 | 1544 | 3.708 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.272e+04 | 6279 | 3.617 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.86e+04 | 3.641e+04 | 2.433 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.526e+05 | 1.449e+05 | 2.433 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.48e+06 | 5.832e+05 | 2.538 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 5.79e+06 | 2.33e+06 | 2.489 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.37e+07 | 9.29e+06 | 2.547 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 25.06 | 3.094 | 8.1 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 23.05 | 4.007 | 5.752 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 20.99 | 6.01 | 3.493 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 35.2 | 6.012 | 5.855 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 45.39 | 7.013 | 6.473 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 66.55 | 9.02 | 7.378 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 217.8 | 33.02 | 6.596 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 240.7 | 129 | 1.865 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 724.8 | 518.2 | 1.399 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 2618 | 2082 | 1.258 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 1.289e+04 | 8328 | 1.547 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 6.982e+04 | 5.745e+04 | 1.215 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 2.725e+05 | 2.549e+05 | 1.069 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 1.07e+06 | 1.05e+06 | 1.02 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 4.26e+06 | 4.22e+06 | 1.01 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 24.76 | 3.166 | 7.819 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 20.65 | 4.007 | 5.154 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 20.73 | 3.506 | 5.912 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 34.78 | 8.076 | 4.307 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 44.86 | 9.767 | 4.594 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 78.43 | 12.05 | 6.51 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 228.1 | 35.07 | 6.504 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 256.6 | 133.2 | 1.926 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 741.8 | 522 | 1.421 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 2653 | 2086 | 1.271 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 1.568e+04 | 8332 | 1.881 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 7.061e+04 | 5.712e+04 | 1.236 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 2.7e+05 | 2.544e+05 | 1.061 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 1.07e+06 | 1.05e+06 | 1.02 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 4.24e+06 | 4.22e+06 | 1.004 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 38.31 | 5.009 | 7.649 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 37.04 | 4.827 | 7.673 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 46.25 | 5.74 | 8.057 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 68.38 | 9.578 | 7.139 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 113.1 | 17.09 | 6.62 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 181.5 | 22.93 | 7.915 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 630.3 | 83.42 | 7.555 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2339 | 312.6 | 7.481 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9917 | 1227 | 8.085 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.057e+04 | 6262 | 6.479 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.62e+05 | 3.476e+04 | 4.661 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.477e+05 | 1.563e+05 | 4.143 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.59e+06 | 6.242e+05 | 4.147 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.303 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.14e+07 | 9.56e+06 | 4.333 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 38.36 | 5.009 | 7.659 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 37.13 | 5.148 | 7.212 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 47.81 | 6.162 | 7.759 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 73.66 | 10.52 | 7.002 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 118.3 | 19.07 | 6.202 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 216.8 | 29.75 | 7.288 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 669.2 | 100.5 | 6.661 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2662 | 412.5 | 6.452 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.073e+04 | 1626 | 6.596 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.322e+04 | 9170 | 4.713 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.722e+05 | 3.654e+04 | 4.711 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.877e+05 | 1.587e+05 | 4.333 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.75e+06 | 6.457e+05 | 4.255 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.259 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.4e+07 | 1.03e+07 | 4.256 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 28.19 | 5.62 | 5.016 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 28.16 | 5.619 | 5.012 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 43.47 | 8.234 | 5.279 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 43.59 | 10.11 | 4.313 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 81.86 | 12.99 | 6.3 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 103.4 | 19.84 | 5.215 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 286.1 | 67.15 | 4.261 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 879.9 | 261.4 | 3.367 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3280 | 1062 | 3.089 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.357e+04 | 4159 | 3.263 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.312e+04 | 1.655e+04 | 3.209 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.114e+05 | 7.628e+04 | 2.771 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.527e+05 | 3.19e+05 | 2.986 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 3.81e+06 | 1.23e+06 | 3.107 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.52e+07 | 4.96e+06 | 3.066 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 28.37 | 5.706 | 4.973 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 28.34 | 5.737 | 4.941 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 44.01 | 8.423 | 5.225 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 81.86 | 11.26 | 7.267 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 90.61 | 14.36 | 6.308 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 117.2 | 21.12 | 5.549 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 303.3 | 68.87 | 4.403 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 867.7 | 261.3 | 3.32 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3314 | 1064 | 3.115 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.361e+04 | 4157 | 3.273 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.323e+04 | 1.653e+04 | 3.219 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.11e+05 | 7.829e+04 | 2.695 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.569e+05 | 3.206e+05 | 2.985 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.8e+06 | 1.22e+06 | 3.106 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.52e+07 | 4.93e+06 | 3.091 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.63e+06 | 9.237e+05 | 1.764 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.77e+06 | 1.44e+06 | 1.23 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.74e+06 | 1.01e+06 | 1.734 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 2.34e+06 | 1.53e+06 | 1.529 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.78e+06 | 1.85e+06 | 1.508 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 3.36e+06 | 2.6e+06 | 1.291 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 4.81e+06 | 3.89e+06 | 1.237 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 7.4e+06 | 6.43e+06 | 1.152 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.27e+07 | 1.15e+07 | 1.102 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.62e+07 | 2.18e+07 | 1.204 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 1.858e+05 | 3.395e+04 | 5.472 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 2.921e+05 | 1.441e+05 | 2.027 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 4.06e+05 | 2.231e+05 | 1.819 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 5.038e+05 | 3.272e+05 | 1.54 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 7.401e+05 | 5.615e+05 | 1.318 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 1.16e+06 | 9.648e+05 | 1.201 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.38e+06 | 2.13e+06 | 1.122 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.36e+06 | 2.13e+06 | 1.11 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.55e+06 | 3.33e+06 | 1.065 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 6.05e+06 | 5.67e+06 | 1.066 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.22e+07 | 1.03e+07 | 1.185 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 4.27e+05 | 2.514e+05 | 1.698 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 4.374e+05 | 2.642e+05 | 1.656 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.35e+07 | 2.83e+06 | 4.767 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 2.025e+05 | 5.098e+04 | 3.973 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.58e+06 | 3.904e+05 | 4.039 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 6.179e+05 | 2.836e+05 | 2.179 |
| fs.rename | fs.sd.rename |  | 2.31e+06 | 1.43e+06 | 1.615 |
| fs.unlink | fs.sd.delete |  | 1.14e+07 | 1.15e+06 | 9.925 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 3.29e+06 | 9.083e+05 | 3.618 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.7e+06 | 3.709e+04 | 72.82 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.677e+04 | 5041 | 3.327 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 394 | 377.2 | 1.044 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 14.71 | 13.27 | 1.108 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 5.85e+04 | 5.162e+04 | 1.133 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 1000000} | 1.01e+06 | 1e+06 | 1.007 |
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
| memory | read_bandwidth_cores | {"threads": 1, "bytes_each": 33554432} |  |  | total_gb_per_s=10.63 |
| memory | read_bandwidth_cores | {"threads": 2, "bytes_each": 33554432} |  |  | total_gb_per_s=18.79 |
| memory | read_bandwidth_cores | {"threads": 4, "bytes_each": 33554432} |  |  | total_gb_per_s=20.12 |
| memory | read_bandwidth_cores | {"threads": 6, "bytes_each": 33554432} |  |  | total_gb_per_s=19.91 |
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
| fs | sd.sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 9.237e+05 | 1.6e+06 | mb_per_s=3.946, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.44e+06 | 1.73e+06 | mb_per_s=12.47, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.01e+06 | 1.63e+06 | mb_per_s=57.05, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 1.53e+06 | 1.83e+06 | mb_per_s=91.66, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 1.85e+06 | 2.17e+06 | mb_per_s=134.2, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 2.6e+06 | 3.01e+06 | mb_per_s=193.6, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 3.89e+06 | 4.18e+06 | mb_per_s=266, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 6.43e+06 | 7.26e+06 | mb_per_s=306.1, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.15e+07 | 1.78e+07 | mb_per_s=341.7, result=0 (2000-0000) |
| fs | sd.sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.18e+07 | 2.23e+07 | mb_per_s=384.6, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 3.395e+04 | 1.684e+05 | mb_per_s=70.66, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.441e+05 | 2.449e+05 | mb_per_s=139.8, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 2.231e+05 | 3.789e+05 | mb_per_s=267.2, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 3.272e+05 | 4.652e+05 | mb_per_s=385.5, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 5.615e+05 | 7.666e+05 | mb_per_s=458, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 9.648e+05 | 1.17e+06 | mb_per_s=533.9, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.12e+06 | 2.27e+06 | mb_per_s=509, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.13e+06 | 2.37e+06 | mb_per_s=497.9, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.33e+06 | 3.42e+06 | mb_per_s=633.9, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.67e+06 | 5.95e+06 | mb_per_s=742.5, result=0 (2000-0000) |
| fs | sd.sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.03e+07 | 1.03e+07 | mb_per_s=826.7, result=0 (2000-0000) |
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
| fs | sd.concurrent_read_own_files | {"threads": 1, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=410.6, errors=0 |
| fs | sd.concurrent_read_own_files | {"threads": 2, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=528.8, errors=0 |
| fs | sd.concurrent_read_own_files | {"threads": 4, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=743.6, errors=0 |
| fs | sd.concurrent_read_own_files | {"threads": 6, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=761.8, errors=0 |
| fs | sd.concurrent_read_same_file | {"threads": 1, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=408.4, errors=0 |
| fs | sd.concurrent_read_same_file | {"threads": 2, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=541.6, errors=0 |
| fs | sd.concurrent_read_same_file | {"threads": 4, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=779.1, errors=0 |
| fs | sd.concurrent_read_same_file | {"threads": 6, "transfer_bytes": 262144, "bytes_each": 16777216} |  |  | total_mb_per_s=763.6, errors=0 |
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
| cpu | dependent_add |  | median_ns 1.002 | 1.011 |  |
| cpu | dependent_imul64 |  | median_ns 2.004 | 2.021 |  |
| cpu | div64 |  | median_ns 7.015 | 7.024 |  |
| cpu | add_adc_chain |  | median_ns 3.006 | 3.007 |  |
| cpu | pushf_popf |  | median_ns 29.85 | 31.85 |  |
| cpu | branch_random |  | median_ns 4.022 | 4.033 |  |
| cpu | crc32_sse42 |  | median_ns 0.3921 | 0.6585 | gb_per_s=2.551 |
| cpu | aesenc_latency |  | median_ns 4.01 | 4.018 |  |
| cpu | pclmulqdq_latency |  | median_ns 4.01 | 4.294 |  |
| cpu | sha256rnds2_latency |  | median_ns 16.03 | 16.04 |  |
| cpu | popcnt |  | median_ns 5.459 | 5.633 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09399 | 0.09419 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 172.1 | 172.3 |  |
| cpu | x87_fsqrt |  | median_ns 186.5 | 187.3 |  |
| cpu | x87_fsin |  | median_ns 1512 | 1515 |  |
| cpu | cpuid_leaf0 |  | median_ns 76.24 | 88.86 |  |
| cpu | rdtsc |  | median_ns 25.41 | 28.5 |  |
| cpu | lock_add |  | median_ns 14.71 | 15.07 |  |
| cpu | mfence |  | median_ns 7.265 | 7.6 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1782 | 0.1951 | gb_per_s=5.611 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1614 | 0.2038 | gb_per_s=6.195 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1927 | 0.1937 | gb_per_s=5.19 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.08883 | 0.1133 | gb_per_s=11.26 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.02899 | 0.03142 | gb_per_s=34.5 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1851 | 0.1936 | gb_per_s=5.403 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1623 | 0.1899 | gb_per_s=6.162 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1921 | 0.1927 | gb_per_s=5.206 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1853 | 0.1868 | gb_per_s=5.396 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.08594 | 0.08645 | gb_per_s=11.64 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1751 | 0.1903 | gb_per_s=5.711 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1619 | 0.1622 | gb_per_s=6.175 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.1924 | 0.1927 | gb_per_s=5.197 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.1391 | 0.1409 | gb_per_s=7.191 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.0711 | 0.07246 | gb_per_s=14.06 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.1875 | 0.2023 | gb_per_s=5.332 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1908 | 0.1935 | gb_per_s=5.242 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4359 | 0.4389 | gb_per_s=2.294 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.1214 | 0.1275 | gb_per_s=8.24 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.06528 | 0.06554 | gb_per_s=15.32 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.2566 | 0.2994 | gb_per_s=3.898 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.1906 | 0.2026 | gb_per_s=5.246 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.434 | 0.4598 | gb_per_s=2.304 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.1115 | 0.1117 | gb_per_s=8.965 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.0639 | 0.08846 | gb_per_s=15.65 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2557 | 0.2577 | gb_per_s=3.911 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1886 | 0.1887 | gb_per_s=5.303 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.4296 | 0.4356 | gb_per_s=2.328 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.1093 | 0.1137 | gb_per_s=9.152 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.06318 | 0.06384 | gb_per_s=15.83 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.05 | 12.08 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 20.11 | 20.92 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 22.74 | 23.52 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 149.1 | 152.4 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 252 | 252.3 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 280.4 | 280.5 |  |
| memory | load_crossing_page |  | median_ns 115.1 | 117 |  |
| memory | load_aligned_strided |  | median_ns 99.01 | 99.46 |  |
| memory | load16_crossing_line |  | median_ns 6.548 | 8.136 |  |
| memory | push_pop_pair2 |  | median_ns 8.26 | 8.325 |  |
| memory | mmap_munmap_64k |  | median_ns 8.195e+04 | 8.502e+04 |  |
| memory | mprotect_64k |  | median_ns 9.798e+04 | 1.003e+05 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 98.53 | 100.1 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 97.82 | 99.23 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3614 | 0.3742 | gb_per_s=2.767 |
| memory | lock_xadd |  | median_ns 14.93 | 15.04 |  |
| memory | lock_cmpxchg |  | median_ns 22.74 | 22.81 |  |
| memory | xchg_mem |  | median_ns 15.02 | 15.03 |  |
| jit | first_call |  | median_ns 4.402e+04 | 6.633e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 202 | 243 |  |
| jit | indirect_call_256 |  | median_ns 525.4 | 531.7 |  |
| jit | indirect_call_same |  | median_ns 16.06 | 16.22 |  |
| jit | first_call_4000_instructions |  | median_ns 1579 | 1669 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 3.983e+05 | 4.127e+05 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 72.8 | 143.8 |  |
| jit | mprotect_patch_cycle |  | median_ns 3.755e+05 | 3.831e+05 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 15.26 | 38.91 |  |
| syscalls | getpid |  | median_ns 1874 | 1886 |  |
| syscalls | gettid |  | median_ns 1877 | 1882 |  |
| syscalls | getuid |  | median_ns 1879 | 1880 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 2184 | 2185 |  |
| syscalls | clock_gettime_realtime |  | median_ns 2189 | 2206 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 2168 | 2169 |  |
| syscalls | gettimeofday |  | median_ns 2163 | 2170 |  |
| syscalls | sched_yield |  | median_ns 2097 | 2099 |  |
| syscalls | sigprocmask |  | median_ns 2091 | 2092 |  |
| syscalls | futex_wake_nobody |  | median_ns 2130 | 2131 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 2054 | 4146 |  |
| syscalls | write_dev_null_1 |  | median_ns 1917 | 1921 |  |
| syscalls | write_dev_null_64k |  | median_ns 1917 | 1973 |  |
| syscalls | read_dev_zero_1 |  | median_ns 2728 | 2741 |  |
| syscalls | read_dev_zero_64k |  | median_ns 4266 | 4275 |  |
| syscalls | fstat |  | median_ns 4241 | 4243 |  |
| syscalls | stat_etc_passwd |  | median_ns 2.114e+05 | 2.119e+05 |  |
| syscalls | stat_missing |  | median_ns 1.94e+06 | 1.97e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 4.814e+04 | 4.827e+04 |  |
| syscalls | open_close_etc_passwd |  | median_ns 1.906e+05 | 1.908e+05 |  |
| syscalls | getcwd |  | median_ns 2548 | 2550 |  |
| syscalls | poll_ready |  | median_ns 2499 | 2501 |  |
| syscalls | select_ready |  | median_ns 3003 | 3011 |  |
| syscalls | epoll_wait_ready |  | median_ns 2466 | 2485 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.2e+04 | 1.2e+04 |  |
| syscalls | brk_query |  | median_ns 3558 | 3566 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 7.739e+04 | 8.038e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 7.59e+04 | 7.62e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.677e+04 | 2.649e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 7.851e+04 | 8.085e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 7.96e+04 | 8.297e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.963e+04 | 2.967e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 4832 | 4896 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 5.85e+04 | 5.962e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.01e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.7e+06 | 3.42e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.67e+07 | 1.73e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 1.43e+08 | 1.48e+08 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 1.33e+08 | 1.35e+08 |  |
| threads | tso_cost |  |  |  | ratio=1.014 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.28e+07 | 6.28e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.02e+07 | 6.03e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.02e+07 | 6.33e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 7.93e+07 | 9.15e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 433.7 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 394 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 33.04 | 33.17 | gb_per_s=0.2422 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 32.98 | 33 | gb_per_s=0.2426 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 25.06 | 25.08 | gb_per_s=0.3193 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 38.31 | 38.35 | gb_per_s=0.2088 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 28.19 | 28.34 | gb_per_s=0.2838 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 30.86 | 30.89 | gb_per_s=0.5184 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 33.02 | 33.15 | gb_per_s=0.4846 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 23.05 | 23.05 | gb_per_s=0.6943 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 37.04 | 37.05 | gb_per_s=0.432 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 28.16 | 28.33 | gb_per_s=0.5681 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 31 | 31.29 | gb_per_s=1.032 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 30.84 | 31.05 | gb_per_s=1.038 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 20.99 | 21.58 | gb_per_s=1.524 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 46.25 | 46.27 | gb_per_s=0.6919 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 43.47 | 43.55 | gb_per_s=0.7361 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 44.75 | 44.77 | gb_per_s=1.43 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 44.71 | 45.05 | gb_per_s=1.431 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 35.2 | 35.32 | gb_per_s=1.818 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 68.38 | 68.39 | gb_per_s=0.936 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 43.59 | 43.61 | gb_per_s=1.468 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 84.05 | 84.5 | gb_per_s=1.523 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 101.8 | 101.8 | gb_per_s=1.258 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 45.39 | 45.8 | gb_per_s=2.82 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 113.1 | 113.5 | gb_per_s=1.132 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 81.86 | 85.14 | gb_per_s=1.564 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 113.6 | 116.4 | gb_per_s=2.254 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 134 | 134.8 | gb_per_s=1.91 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 66.55 | 66.97 | gb_per_s=3.846 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 181.5 | 182.8 | gb_per_s=1.41 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 103.4 | 115.2 | gb_per_s=2.475 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 389.6 | 395.6 | gb_per_s=2.628 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 395.1 | 412.8 | gb_per_s=2.592 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 217.8 | 218.9 | gb_per_s=4.702 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 630.3 | 630.5 | gb_per_s=1.625 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 286.1 | 287.1 | gb_per_s=3.579 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1351 | 1352 | gb_per_s=3.032 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1357 | 1426 | gb_per_s=3.018 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 240.7 | 241.9 | gb_per_s=17.02 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2339 | 2340 | gb_per_s=1.751 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 879.9 | 886.8 | gb_per_s=4.655 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 5926 | 5999 | gb_per_s=2.765 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5448 | 5546 | gb_per_s=3.007 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 724.8 | 732.1 | gb_per_s=22.61 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9917 | 9919 | gb_per_s=1.652 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3280 | 3288 | gb_per_s=4.995 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.469e+04 | 2.49e+04 | gb_per_s=2.654 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.242e+04 | 2.253e+04 | gb_per_s=2.923 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 2618 | 2643 | gb_per_s=25.03 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.057e+04 | 4.058e+04 | gb_per_s=1.615 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.357e+04 | 1.362e+04 | gb_per_s=4.829 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.798e+04 | 9.875e+04 | gb_per_s=2.675 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.864e+04 | 8.931e+04 | gb_per_s=2.957 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 1.289e+04 | 1.628e+04 | gb_per_s=20.34 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.62e+05 | 1.622e+05 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.312e+04 | 5.324e+04 | gb_per_s=4.935 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.922e+05 | 3.94e+05 | gb_per_s=2.674 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.537e+05 | 3.667e+05 | gb_per_s=2.965 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 6.982e+04 | 7.027e+04 | gb_per_s=15.02 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.477e+05 | 6.48e+05 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.114e+05 | 2.123e+05 | gb_per_s=4.96 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.57e+06 | 1.61e+06 | gb_per_s=2.671 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.52e+06 | 1.52e+06 | gb_per_s=2.761 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 2.725e+05 | 2.749e+05 | gb_per_s=15.39 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.59e+06 | 2.59e+06 | gb_per_s=1.62 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.527e+05 | 9.559e+05 | gb_per_s=4.403 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.09e+06 | 6.13e+06 | gb_per_s=2.754 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 5.94e+06 | 6e+06 | gb_per_s=2.824 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 1.07e+06 | 1.09e+06 | gb_per_s=15.75 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.62 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 3.81e+06 | 3.82e+06 | gb_per_s=4.404 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.44e+07 | 2.44e+07 | gb_per_s=2.755 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.38e+07 | 2.39e+07 | gb_per_s=2.82 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 4.26e+06 | 4.27e+06 | gb_per_s=15.75 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.14e+07 | 4.14e+07 | gb_per_s=1.62 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.52e+07 | 1.52e+07 | gb_per_s=4.416 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 33.43 | 33.59 | gb_per_s=0.2393 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 32.82 | 33.01 | gb_per_s=0.2438 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 24.76 | 24.8 | gb_per_s=0.3231 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 38.36 | 38.38 | gb_per_s=0.2085 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 28.37 | 28.39 | gb_per_s=0.2819 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 30.49 | 30.52 | gb_per_s=0.5248 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 33.67 | 33.87 | gb_per_s=0.4752 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 20.65 | 20.76 | gb_per_s=0.7747 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 37.13 | 37.14 | gb_per_s=0.431 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 28.34 | 28.43 | gb_per_s=0.5645 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 30.54 | 30.58 | gb_per_s=1.048 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 31.05 | 31.1 | gb_per_s=1.031 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 20.73 | 20.82 | gb_per_s=1.544 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 47.81 | 47.83 | gb_per_s=0.6693 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 44.01 | 44.04 | gb_per_s=0.7271 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 45.28 | 46.22 | gb_per_s=1.414 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 45.34 | 45.59 | gb_per_s=1.411 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 34.78 | 34.86 | gb_per_s=1.84 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 73.66 | 73.71 | gb_per_s=0.8689 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 81.86 | 83.5 | gb_per_s=0.7818 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 91.29 | 92.13 | gb_per_s=1.402 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 97.26 | 97.29 | gb_per_s=1.316 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 44.86 | 44.94 | gb_per_s=2.853 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 118.3 | 118.5 | gb_per_s=1.082 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 90.61 | 103.3 | gb_per_s=1.413 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 139.4 | 141.7 | gb_per_s=1.837 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 142.4 | 143.1 | gb_per_s=1.798 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 78.43 | 82.18 | gb_per_s=3.264 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 216.8 | 217.2 | gb_per_s=1.181 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 117.2 | 120.5 | gb_per_s=2.184 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 436 | 456.2 | gb_per_s=2.349 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 404.5 | 420.1 | gb_per_s=2.531 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 228.1 | 230.1 | gb_per_s=4.489 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 669.2 | 669.4 | gb_per_s=1.53 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 303.3 | 303.9 | gb_per_s=3.376 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1682 | 1723 | gb_per_s=2.436 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1636 | 1675 | gb_per_s=2.503 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 256.6 | 259 | gb_per_s=15.96 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2662 | 2663 | gb_per_s=1.539 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 867.7 | 888.3 | gb_per_s=4.721 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6620 | 6645 | gb_per_s=2.475 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5725 | 5826 | gb_per_s=2.862 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 741.8 | 748.3 | gb_per_s=22.09 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.073e+04 | 1.073e+04 | gb_per_s=1.527 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3314 | 3325 | gb_per_s=4.944 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.639e+04 | 2.643e+04 | gb_per_s=2.483 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.272e+04 | 2.32e+04 | gb_per_s=2.885 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 2653 | 2679 | gb_per_s=24.7 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.322e+04 | 4.323e+04 | gb_per_s=1.516 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.361e+04 | 1.365e+04 | gb_per_s=4.816 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.042e+05 | 1.049e+05 | gb_per_s=2.515 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.86e+04 | 8.989e+04 | gb_per_s=2.959 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 1.568e+04 | 1.596e+04 | gb_per_s=16.72 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.722e+05 | 1.722e+05 | gb_per_s=1.523 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.323e+04 | 5.376e+04 | gb_per_s=4.925 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.161e+05 | 4.198e+05 | gb_per_s=2.52 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.526e+05 | 3.631e+05 | gb_per_s=2.973 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 7.061e+04 | 7.09e+04 | gb_per_s=14.85 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.877e+05 | 6.879e+05 | gb_per_s=1.525 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.11e+05 | 2.116e+05 | gb_per_s=4.971 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.66e+06 | 1.68e+06 | gb_per_s=2.522 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.48e+06 | 1.54e+06 | gb_per_s=2.834 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 2.7e+05 | 2.706e+05 | gb_per_s=15.53 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.75e+06 | 2.75e+06 | gb_per_s=1.527 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.569e+05 | 9.591e+05 | gb_per_s=4.383 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.32e+06 | 6.34e+06 | gb_per_s=2.654 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 5.79e+06 | 5.98e+06 | gb_per_s=2.897 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 1.07e+06 | 1.09e+06 | gb_per_s=15.67 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.528 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.8e+06 | 3.81e+06 | gb_per_s=4.411 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.53e+07 | 2.54e+07 | gb_per_s=2.656 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.37e+07 | 2.39e+07 | gb_per_s=2.834 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 4.24e+06 | 4.27e+06 | gb_per_s=15.84 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.4e+07 | 4.4e+07 | gb_per_s=1.526 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.52e+07 | 1.52e+07 | gb_per_s=4.404 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.63e+06 | 2.17e+06 | mb_per_s=2.385, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.77e+06 | 2.37e+06 | mb_per_s=8.763, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.74e+06 | 2.52e+06 | mb_per_s=34.47, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 2.34e+06 | 3.02e+06 | mb_per_s=56.95, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.78e+06 | 3.44e+06 | mb_per_s=89.55, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 3.36e+06 | 4.08e+06 | mb_per_s=147, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 4.81e+06 | 5.76e+06 | mb_per_s=203.1, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 7.4e+06 | 8.36e+06 | mb_per_s=274.5, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.27e+07 | 1.83e+07 | mb_per_s=310, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.62e+07 | 3.3e+07 | mb_per_s=299.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 1.858e+05 | 4.075e+05 | mb_per_s=17.51, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 2.921e+05 | 5.3e+05 | mb_per_s=53.45, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 4.06e+05 | 7.18e+05 | mb_per_s=140.8, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 5.038e+05 | 8.245e+05 | mb_per_s=237.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 7.401e+05 | 1.1e+06 | mb_per_s=334.5, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 1.16e+06 | 1.76e+06 | mb_per_s=423.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.38e+06 | 2.61e+06 | mb_per_s=436.5, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.36e+06 | 2.57e+06 | mb_per_s=446.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.55e+06 | 4.07e+06 | mb_per_s=576.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 6.05e+06 | 6.97e+06 | mb_per_s=689.8, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.22e+07 | 1.23e+07 | mb_per_s=707.4, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 4.27e+05 | 7.291e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 4.374e+05 | 7.704e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 112.1 |  | mb_per_s=3.232e+04 |
| fs | create_write_4k_close |  | median_ns 1.35e+07 | 1.45e+07 |  |
| fs | stat_hit |  | median_ns 2.025e+05 | 3.997e+05 |  |
| fs | stat_miss |  | median_ns 1.58e+06 | 2.21e+06 |  |
| fs | open_read_4k_close |  | median_ns 6.179e+05 | 9.766e+05 |  |
| fs | rename |  | median_ns 2.31e+06 | 3.23e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.54e+07 | 2.68e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.72e+06 | 4.48e+06 |  |
| fs | chmod |  | median_ns 1.46e+06 | 1.94e+06 |  |
| fs | link_unlink |  | median_ns 3.53e+06 | 4.22e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 3.29e+06 | 4.1e+06 |  |
| fs | unlink |  | median_ns 1.14e+07 | 1.22e+07 |  |
| fs | readdir |  | median_ns 4.46e+06 | 8.85e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.565e+05 | 3.497e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.07e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 3.398e+05 | 9.239e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.59e+06 | 2.13e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.93e+05 | 5.731e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.58e+06 | 2.09e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.62e+06 | 3.78e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.19e+07 | 1.42e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.574e+05 | 3.497e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.02e+07 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.16e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.946e+05 | 2.42e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.27e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.47e+05 | 8.499e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.61e+06 | 2.13e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.13e+06 | 4.89e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.23e+07 | 1.61e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.579e+05 | 3.463e+05 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.09e+07 |  |  |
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
| risky | lock_add_aligned32 |  | median_ns 14.84 | 68.18 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 14.89 | 23.08 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 1457 | 1460 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 1.293e+04 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 29.75 | 80.66 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 21.14 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 26.05 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 58.17 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 37.68 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 102.1 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 27.16 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 7.916 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.4578 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 9.236 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 22.1 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 69.78 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 9.755 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 51.75 |  | status=exit 0 |
| workloads | find_usr |  | seconds 24.68 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 14.99 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 33.2 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.5411 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 13.06 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 14.63 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.7137 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
