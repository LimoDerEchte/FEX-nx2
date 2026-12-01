# Performance run 2026-12-01-perf6

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0f1d51, w1796152953.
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
| cpu.dependent_add | cpu.dependent_add |  | 0.5933 | 1.002 | 0.5923 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.09558 | 0.0939 | 1.018 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1051 | 0.09391 | 1.119 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1049 | 0.09394 | 1.116 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1271 | 0.09629 | 1.32 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.121 | 0.09471 | 1.277 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1208 | 0.09398 | 1.286 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 7.122 | 4.006 | 1.778 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 12.14 | 11.58 | 1.049 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 13.68 | 15.67 | 0.8733 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 87.63 | 39.85 | 2.199 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 201.9 | 168.3 | 1.2 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 230.1 | 198.9 | 1.156 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.05158 | 0.06372 | 0.8094 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1157 | 0.08142 | 1.421 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.08631 | 0.1168 | 0.7389 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.0831 | 0.1186 | 0.7008 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.08817 | 0.1085 | 0.8124 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.08746 | 0.1058 | 0.8264 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 19.44 | 4.007 | 4.852 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 17.79 | 3.342 | 5.324 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 17.8 | 3.339 | 5.332 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 25.63 | 6.83 | 3.753 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 49.76 | 9.684 | 5.139 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 66.75 | 20.04 | 3.331 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 217.4 | 79 | 2.752 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 755.7 | 308.5 | 2.45 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 3424 | 1105 | 3.1 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 1.412e+04 | 4169 | 3.388 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 5.637e+04 | 2.455e+04 | 2.296 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 2.246e+05 | 1.23e+05 | 1.827 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 9.278e+05 | 4.596e+05 | 2.019 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 3.9e+06 | 1.79e+06 | 2.184 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 1.57e+07 | 7.15e+06 | 2.197 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 20.45 | 4.007 | 5.104 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 18.44 | 3.339 | 5.523 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 18.5 | 3.382 | 5.471 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 26.43 | 5.722 | 4.62 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 54.69 | 12.04 | 4.543 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 83.16 | 22.18 | 3.749 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 253.1 | 93.28 | 2.714 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1018 | 358.4 | 2.841 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 3956 | 1356 | 2.918 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 1.574e+04 | 5186 | 3.035 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 6.263e+04 | 3.018e+04 | 2.076 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 2.493e+05 | 1.276e+05 | 1.954 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.01e+06 | 4.916e+05 | 2.046 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 3.95e+06 | 1.92e+06 | 2.06 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 1.59e+07 | 7.63e+06 | 2.09 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 19.65 | 11.98 | 1.64 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 19.64 | 12.36 | 1.589 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 18.16 | 13.96 | 1.301 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 25.73 | 15.14 | 1.699 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 60.27 | 23.53 | 2.562 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 78.12 | 20.98 | 3.724 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 234 | 93.47 | 2.504 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 803.9 | 380.5 | 2.113 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 3121 | 1536 | 2.032 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 1.322e+04 | 6265 | 2.11 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 5.1e+04 | 3.641e+04 | 1.4 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 1.985e+05 | 1.449e+05 | 1.369 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 8.595e+05 | 5.827e+05 | 1.475 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 3.45e+06 | 2.33e+06 | 1.485 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 1.37e+07 | 9.3e+06 | 1.473 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 19.95 | 11.98 | 1.665 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 19.97 | 11.72 | 1.703 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 17.89 | 14.23 | 1.257 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 25.44 | 17.24 | 1.476 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 58.9 | 23.04 | 2.556 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 86.25 | 22.81 | 3.782 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 241.2 | 95.92 | 2.514 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 925.3 | 384 | 2.41 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 3251 | 1544 | 2.106 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 1.276e+04 | 6279 | 2.032 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 5.071e+04 | 3.641e+04 | 1.393 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 2.02e+05 | 1.449e+05 | 1.394 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 8.695e+05 | 5.832e+05 | 1.491 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 3.48e+06 | 2.33e+06 | 1.496 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 1.39e+07 | 9.29e+06 | 1.498 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 14.34 | 3.094 | 4.635 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 12.95 | 4.007 | 3.231 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 13 | 6.01 | 2.162 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 21.54 | 6.012 | 3.583 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 26.78 | 7.013 | 3.819 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 38.97 | 9.02 | 4.32 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 128.3 | 33.02 | 3.886 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 142.3 | 129 | 1.103 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 428.2 | 518.2 | 0.8265 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 1562 | 2082 | 0.7502 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 9500 | 8328 | 1.141 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 4.133e+04 | 5.745e+04 | 0.7193 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 1.616e+05 | 2.549e+05 | 0.6339 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 6.292e+05 | 1.05e+06 | 0.602 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 2.52e+06 | 4.22e+06 | 0.5968 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 14.17 | 3.166 | 4.474 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 12.29 | 4.007 | 3.068 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 12.61 | 3.506 | 3.595 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 21.19 | 8.076 | 2.624 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 26.46 | 9.767 | 2.709 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 45.4 | 12.05 | 3.769 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 134.1 | 35.07 | 3.823 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 150.5 | 133.2 | 1.13 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 437.3 | 522 | 0.8378 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 1576 | 2086 | 0.7552 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 8615 | 8332 | 1.034 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 4.133e+04 | 5.712e+04 | 0.7236 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 1.602e+05 | 2.544e+05 | 0.6295 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 6.34e+05 | 1.05e+06 | 0.6036 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 2.51e+06 | 4.22e+06 | 0.5956 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 23.35 | 5.009 | 4.661 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 22.39 | 4.827 | 4.64 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 27.84 | 5.74 | 4.849 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 40.64 | 9.578 | 4.243 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 67.63 | 17.09 | 3.958 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 108 | 22.93 | 4.708 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 375.1 | 83.42 | 4.497 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 1392 | 312.6 | 4.453 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 5872 | 1227 | 4.788 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 2.401e+04 | 6262 | 3.834 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 9.618e+04 | 3.476e+04 | 2.767 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 3.842e+05 | 1.563e+05 | 2.458 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 1.54e+06 | 6.242e+05 | 2.463 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 6.15e+06 | 2.41e+06 | 2.556 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 2.46e+07 | 9.56e+06 | 2.573 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 23.33 | 5.009 | 4.657 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 22.45 | 5.148 | 4.362 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 28.56 | 6.162 | 4.634 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 42.45 | 10.52 | 4.035 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 70.54 | 19.07 | 3.698 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 128.2 | 29.75 | 4.31 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 397.2 | 100.5 | 3.954 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 1571 | 412.5 | 3.808 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 6366 | 1626 | 3.914 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 2.559e+04 | 9170 | 2.79 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.023e+05 | 3.654e+04 | 2.799 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 4.085e+05 | 1.587e+05 | 2.574 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 1.63e+06 | 6.457e+05 | 2.529 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 6.53e+06 | 2.58e+06 | 2.534 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 2.61e+07 | 1.03e+07 | 2.527 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 17.36 | 5.62 | 3.089 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 17.3 | 5.619 | 3.079 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 26.45 | 8.234 | 3.213 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 26.42 | 10.11 | 2.614 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 46.89 | 12.99 | 3.609 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 62.08 | 19.84 | 3.129 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 174.6 | 67.15 | 2.601 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 545.8 | 261.4 | 2.089 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 2047 | 1062 | 1.928 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 8193 | 4159 | 1.97 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 3.341e+04 | 1.655e+04 | 2.019 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 1.323e+05 | 7.628e+04 | 1.735 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 6.025e+05 | 3.19e+05 | 1.889 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 2.39e+06 | 1.23e+06 | 1.948 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 9.51e+06 | 4.96e+06 | 1.919 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 17.52 | 5.706 | 3.071 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 17.62 | 5.737 | 3.071 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 25.99 | 8.423 | 3.086 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 47.02 | 11.26 | 4.174 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 55.22 | 14.36 | 3.845 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 68.87 | 21.12 | 3.261 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 182.9 | 68.87 | 2.655 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 537.9 | 261.3 | 2.058 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 2072 | 1064 | 1.947 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 8243 | 4157 | 1.983 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 3.342e+04 | 1.653e+04 | 2.021 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 1.324e+05 | 7.829e+04 | 1.691 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 6.066e+05 | 3.206e+05 | 1.892 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 2.38e+06 | 1.22e+06 | 1.944 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 9.51e+06 | 4.93e+06 | 1.929 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.4e+06 | 9.237e+05 | 1.515 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.57e+06 | 1.44e+06 | 1.09 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.46e+06 | 1.01e+06 | 1.453 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 1.98e+06 | 1.53e+06 | 1.293 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.41e+06 | 1.85e+06 | 1.306 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 3.08e+06 | 2.6e+06 | 1.183 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 6.76e+06 | 3.89e+06 | 1.737 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 8.83e+06 | 6.43e+06 | 1.373 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.14e+07 | 1.15e+07 | 0.9949 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.55e+07 | 2.18e+07 | 1.171 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 2.432e+04 | 3.395e+04 | 0.7163 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 1.156e+05 | 1.441e+05 | 0.8024 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 1.829e+05 | 2.231e+05 | 0.8199 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 2.741e+05 | 3.272e+05 | 0.8376 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 4.684e+05 | 5.615e+05 | 0.8342 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 8.325e+05 | 9.648e+05 | 0.8629 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.01e+06 | 2.13e+06 | 0.9451 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.01e+06 | 2.13e+06 | 0.9469 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.24e+06 | 3.33e+06 | 0.9734 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 5.54e+06 | 5.67e+06 | 0.9764 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.15e+07 | 1.03e+07 | 1.121 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 2.107e+05 | 2.514e+05 | 0.8381 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 2.156e+05 | 2.642e+05 | 0.8159 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.07e+07 | 2.83e+06 | 3.782 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 9.853e+04 | 5.098e+04 | 1.933 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.41e+06 | 3.904e+05 | 3.604 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 2.963e+05 | 2.836e+05 | 1.045 |
| fs.rename | fs.sd.rename |  | 1.8e+06 | 1.43e+06 | 1.257 |
| fs.unlink | fs.sd.delete |  | 9.07e+06 | 1.15e+06 | 7.892 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 2.52e+06 | 9.083e+05 | 2.776 |
| syscalls.pthread_create_join | threads.create_start_join |  | 1.75e+06 | 3.709e+04 | 47.29 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 6170 | 5041 | 1.224 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 234.4 | 377.2 | 0.6215 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 8.716 | 13.27 | 0.6567 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 5.373e+04 | 5.162e+04 | 1.041 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 1000000} | 1e+06 | 1e+06 | 1.002 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 10000000} | 1e+07 | 1e+07 | 1 |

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
| cpu | dependent_add |  | median_ns 0.5933 | 0.5982 |  |
| cpu | dependent_imul64 |  | median_ns 1.187 | 1.202 |  |
| cpu | div64 |  | median_ns 4.155 | 4.16 |  |
| cpu | add_adc_chain |  | median_ns 1.781 | 1.782 |  |
| cpu | pushf_popf |  | median_ns 17.7 | 19.14 |  |
| cpu | branch_random |  | median_ns 2.384 | 2.412 |  |
| cpu | crc32_sse42 |  | median_ns 0.2329 | 0.4748 | gb_per_s=4.293 |
| cpu | aesenc_latency |  | median_ns 2.375 | 2.381 |  |
| cpu | pclmulqdq_latency |  | median_ns 2.375 | 2.611 |  |
| cpu | sha256rnds2_latency |  | median_ns 9.493 | 9.499 |  |
| cpu | popcnt |  | median_ns 3.224 | 3.51 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.05566 | 0.05589 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 109.2 | 109.2 |  |
| cpu | x87_fsqrt |  | median_ns 113.7 | 113.9 |  |
| cpu | x87_fsin |  | median_ns 899 | 899.6 |  |
| cpu | cpuid_leaf0 |  | median_ns 45.32 | 56.74 |  |
| cpu | rdtsc |  | median_ns 15.45 | 17.44 |  |
| cpu | lock_add |  | median_ns 8.716 | 9.041 |  |
| cpu | mfence |  | median_ns 4.301 | 4.602 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1129 | 0.1305 | gb_per_s=8.861 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.09558 | 0.1208 | gb_per_s=10.46 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.114 | 0.1143 | gb_per_s=8.77 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.05158 | 0.07174 | gb_per_s=19.39 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.01698 | 0.01714 | gb_per_s=58.88 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1041 | 0.1169 | gb_per_s=9.602 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1051 | 0.1185 | gb_per_s=9.516 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1139 | 0.1141 | gb_per_s=8.776 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1157 | 0.116 | gb_per_s=8.642 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.05415 | 0.05439 | gb_per_s=18.47 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1041 | 0.1132 | gb_per_s=9.608 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1049 | 0.105 | gb_per_s=9.535 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.1141 | 0.1144 | gb_per_s=8.765 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.08631 | 0.0899 | gb_per_s=11.59 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.04324 | 0.04349 | gb_per_s=23.13 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.1117 | 0.1148 | gb_per_s=8.949 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1271 | 0.1322 | gb_per_s=7.865 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.2446 | 0.2593 | gb_per_s=4.088 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.0831 | 0.0848 | gb_per_s=12.03 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.03817 | 0.03876 | gb_per_s=26.2 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.141 | 0.1614 | gb_per_s=7.092 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.121 | 0.1214 | gb_per_s=8.267 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.2315 | 0.2595 | gb_per_s=4.32 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.08817 | 0.1062 | gb_per_s=11.34 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.03754 | 0.06038 | gb_per_s=26.64 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.1397 | 0.1462 | gb_per_s=7.157 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1208 | 0.1212 | gb_per_s=8.275 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.1904 | 0.2254 | gb_per_s=5.252 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.08746 | 0.09324 | gb_per_s=11.43 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.03773 | 0.03824 | gb_per_s=26.5 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 7.122 | 7.138 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 12.14 | 12.17 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 13.68 | 14.02 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 87.63 | 88.21 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 201.9 | 203.1 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 230.1 | 230.1 |  |
| memory | load_crossing_page |  | median_ns 67.27 | 67.8 |  |
| memory | load_aligned_strided |  | median_ns 59.78 | 60.03 |  |
| memory | load16_crossing_line |  | median_ns 4.399 | 5.489 |  |
| memory | push_pop_pair2 |  | median_ns 4.765 | 4.903 |  |
| memory | mmap_munmap_64k |  | median_ns 4.691e+04 | 5.03e+04 |  |
| memory | mprotect_64k |  | median_ns 5.682e+04 | 5.842e+04 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 58.61 | 59.83 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 59.29 | 59.9 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.2328 | 0.2427 | gb_per_s=4.295 |
| memory | lock_xadd |  | median_ns 8.891 | 8.897 |  |
| memory | lock_cmpxchg |  | median_ns 13.25 | 13.25 |  |
| memory | xchg_mem |  | median_ns 8.746 | 8.751 |  |
| jit | first_call |  | median_ns 3.169e+04 | 4.643e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 153 | 224 |  |
| jit | indirect_call_256 |  | median_ns 347.3 | 351.1 |  |
| jit | indirect_call_same |  | median_ns 10.68 | 10.98 |  |
| jit | first_call_4000_instructions |  | median_ns 418.8 | 567.7 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 5.895e+04 | 6.657e+04 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 40.96 | 69.28 |  |
| jit | mprotect_patch_cycle |  | median_ns 3.11e+04 | 3.493e+04 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 8.576 | 13.76 |  |
| syscalls | getpid |  | median_ns 863 | 865.2 |  |
| syscalls | gettid |  | median_ns 861.9 | 864.1 |  |
| syscalls | getuid |  | median_ns 864.7 | 865 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 115.5 | 117.2 |  |
| syscalls | clock_gettime_realtime |  | median_ns 110.4 | 130.2 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 1016 | 1016 |  |
| syscalls | gettimeofday |  | median_ns 87.84 | 91.56 |  |
| syscalls | sched_yield |  | median_ns 992.2 | 992.5 |  |
| syscalls | sigprocmask |  | median_ns 969.5 | 971.1 |  |
| syscalls | futex_wake_nobody |  | median_ns 1015 | 1017 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 994.4 | 2335 |  |
| syscalls | write_dev_null_1 |  | median_ns 888.2 | 888.9 |  |
| syscalls | write_dev_null_64k |  | median_ns 888.9 | 903.7 |  |
| syscalls | read_dev_zero_1 |  | median_ns 1408 | 1408 |  |
| syscalls | read_dev_zero_64k |  | median_ns 2380 | 2393 |  |
| syscalls | fstat |  | median_ns 2294 | 2295 |  |
| syscalls | stat_etc_passwd |  | median_ns 4.234e+04 | 4.251e+04 |  |
| syscalls | stat_missing |  | median_ns 1.42e+06 | 1.46e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 5812 | 5822 |  |
| syscalls | open_close_etc_passwd |  | median_ns 3.239e+04 | 3.248e+04 |  |
| syscalls | getcwd |  | median_ns 1217 | 1218 |  |
| syscalls | poll_ready |  | median_ns 1193 | 1194 |  |
| syscalls | select_ready |  | median_ns 1486 | 1506 |  |
| syscalls | epoll_wait_ready |  | median_ns 1188 | 1201 |  |
| syscalls | mmap_munmap_4k |  | median_ns 6926 | 6933 |  |
| syscalls | brk_query |  | median_ns 1799 | 1806 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 4.017e+04 | 4.188e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 3.885e+04 | 3.893e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 6170 | 1.355e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 4.109e+04 | 4.189e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 4.168e+04 | 4.248e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 1.501e+04 | 1.51e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 1376 | 1440 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 5.373e+04 | 5.437e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1e+06 | 1e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 1.75e+06 | 2.37e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.11e+07 | 1.23e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 5.82e+07 | 5.89e+07 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 5.77e+07 | 5.86e+07 |  |
| threads | tso_cost |  |  |  | ratio=1.006 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 3.56e+07 | 3.56e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 3.57e+07 | 3.57e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 3.56e+07 | 3.57e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 3.57e+07 | 3.66e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 4.88e+07 | 6.28e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 264.4 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 234.4 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 19.44 | 19.46 | gb_per_s=0.4115 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 19.65 | 19.67 | gb_per_s=0.4071 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 14.34 | 14.38 | gb_per_s=0.5579 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 23.35 | 23.38 | gb_per_s=0.3427 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 17.36 | 17.42 | gb_per_s=0.4608 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 17.79 | 18.3 | gb_per_s=0.8992 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 19.64 | 19.69 | gb_per_s=0.8148 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 12.95 | 12.97 | gb_per_s=1.236 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 22.39 | 22.41 | gb_per_s=0.7145 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 17.3 | 17.37 | gb_per_s=0.9248 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 17.8 | 17.83 | gb_per_s=1.797 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 18.16 | 18.19 | gb_per_s=1.762 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 13 | 13.26 | gb_per_s=2.462 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 27.84 | 27.85 | gb_per_s=1.15 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 26.45 | 26.53 | gb_per_s=1.21 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 25.63 | 25.73 | gb_per_s=2.497 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 25.73 | 26 | gb_per_s=2.488 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 21.54 | 21.81 | gb_per_s=2.971 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 40.64 | 40.67 | gb_per_s=1.575 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 26.42 | 26.46 | gb_per_s=2.422 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 49.76 | 49.82 | gb_per_s=2.572 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 60.27 | 60.28 | gb_per_s=2.124 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 26.78 | 27.21 | gb_per_s=4.779 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 67.63 | 67.76 | gb_per_s=1.893 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 46.89 | 47.02 | gb_per_s=2.73 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 66.75 | 67.04 | gb_per_s=3.835 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 78.12 | 78.66 | gb_per_s=3.277 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 38.97 | 39.52 | gb_per_s=6.57 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 108 | 108.1 | gb_per_s=2.371 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 62.08 | 62.18 | gb_per_s=4.124 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 217.4 | 223.8 | gb_per_s=4.71 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 234 | 234.3 | gb_per_s=4.376 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 128.3 | 128.7 | gb_per_s=7.982 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 375.1 | 375.2 | gb_per_s=2.73 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 174.6 | 175.2 | gb_per_s=5.864 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 755.7 | 794.1 | gb_per_s=5.42 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 803.9 | 804.3 | gb_per_s=5.095 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 142.3 | 143 | gb_per_s=28.78 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 1392 | 1394 | gb_per_s=2.942 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 545.8 | 547.7 | gb_per_s=7.504 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 3424 | 3449 | gb_per_s=4.784 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 3121 | 3162 | gb_per_s=5.25 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 428.2 | 430.6 | gb_per_s=38.26 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 5872 | 5874 | gb_per_s=2.79 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 2047 | 2052 | gb_per_s=8.002 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 1.412e+04 | 1.423e+04 | gb_per_s=4.64 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 1.322e+04 | 1.323e+04 | gb_per_s=4.958 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 1562 | 1569 | gb_per_s=41.97 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 2.401e+04 | 2.402e+04 | gb_per_s=2.73 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 8193 | 8252 | gb_per_s=7.999 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 5.637e+04 | 5.719e+04 | gb_per_s=4.651 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 5.1e+04 | 5.125e+04 | gb_per_s=5.141 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 9500 | 9536 | gb_per_s=27.6 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 9.618e+04 | 9.619e+04 | gb_per_s=2.725 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 3.341e+04 | 3.35e+04 | gb_per_s=7.846 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 2.246e+05 | 2.255e+05 | gb_per_s=4.668 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 1.985e+05 | 2.002e+05 | gb_per_s=5.283 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 4.133e+04 | 4.378e+04 | gb_per_s=25.37 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 3.842e+05 | 3.844e+05 | gb_per_s=2.729 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 1.323e+05 | 1.329e+05 | gb_per_s=7.925 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 9.278e+05 | 9.657e+05 | gb_per_s=4.521 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 8.595e+05 | 8.691e+05 | gb_per_s=4.88 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 1.616e+05 | 1.63e+05 | gb_per_s=25.95 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 1.54e+06 | 1.54e+06 | gb_per_s=2.728 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 6.025e+05 | 6.146e+05 | gb_per_s=6.962 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 3.9e+06 | 3.97e+06 | gb_per_s=4.303 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 3.45e+06 | 3.53e+06 | gb_per_s=4.858 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 6.292e+05 | 6.434e+05 | gb_per_s=26.67 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 6.15e+06 | 6.15e+06 | gb_per_s=2.727 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 2.39e+06 | 2.39e+06 | gb_per_s=7.023 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 1.57e+07 | 1.58e+07 | gb_per_s=4.27 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 1.37e+07 | 1.42e+07 | gb_per_s=4.9 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 2.52e+06 | 2.53e+06 | gb_per_s=26.65 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 2.46e+07 | 2.46e+07 | gb_per_s=2.729 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 9.51e+06 | 9.54e+06 | gb_per_s=7.056 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 20.45 | 20.52 | gb_per_s=0.3911 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 19.95 | 20.47 | gb_per_s=0.4011 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 14.17 | 14.25 | gb_per_s=0.5647 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 23.33 | 23.34 | gb_per_s=0.3429 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 17.52 | 17.54 | gb_per_s=0.4565 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 18.44 | 18.51 | gb_per_s=0.8675 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 19.97 | 20.5 | gb_per_s=0.8014 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 12.29 | 12.53 | gb_per_s=1.301 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 22.45 | 22.48 | gb_per_s=0.7126 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 17.62 | 17.63 | gb_per_s=0.9082 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 18.5 | 18.54 | gb_per_s=1.73 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 17.89 | 17.98 | gb_per_s=1.789 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 12.61 | 13.03 | gb_per_s=2.538 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 28.56 | 28.62 | gb_per_s=1.121 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 25.99 | 26.08 | gb_per_s=1.231 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 26.43 | 26.62 | gb_per_s=2.421 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 25.44 | 26.05 | gb_per_s=2.516 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 21.19 | 21.22 | gb_per_s=3.02 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 42.45 | 42.47 | gb_per_s=1.508 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 47.02 | 47.15 | gb_per_s=1.361 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 54.69 | 54.91 | gb_per_s=2.341 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 58.9 | 58.95 | gb_per_s=2.173 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 26.46 | 26.52 | gb_per_s=4.838 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 70.54 | 70.6 | gb_per_s=1.815 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 55.22 | 55.83 | gb_per_s=2.318 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 83.16 | 84.05 | gb_per_s=3.079 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 86.25 | 86.37 | gb_per_s=2.968 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 45.4 | 46.29 | gb_per_s=5.638 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 128.2 | 128.4 | gb_per_s=1.996 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 68.87 | 69.15 | gb_per_s=3.717 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 253.1 | 264.5 | gb_per_s=4.045 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 241.2 | 241.4 | gb_per_s=4.246 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 134.1 | 134.7 | gb_per_s=7.636 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 397.2 | 397.3 | gb_per_s=2.578 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 182.9 | 183.2 | gb_per_s=5.599 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1018 | 1042 | gb_per_s=4.023 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 925.3 | 931.7 | gb_per_s=4.426 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 150.5 | 151.5 | gb_per_s=27.21 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 1571 | 1571 | gb_per_s=2.607 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 537.9 | 538.5 | gb_per_s=7.615 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 3956 | 3963 | gb_per_s=4.141 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 3251 | 3306 | gb_per_s=5.039 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 437.3 | 440 | gb_per_s=37.46 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 6366 | 6368 | gb_per_s=2.574 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 2072 | 2083 | gb_per_s=7.908 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 1.574e+04 | 1.582e+04 | gb_per_s=4.164 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 1.276e+04 | 1.292e+04 | gb_per_s=5.136 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 1576 | 1584 | gb_per_s=41.59 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 2.559e+04 | 2.56e+04 | gb_per_s=2.561 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 8243 | 8306 | gb_per_s=7.951 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 6.263e+04 | 6.329e+04 | gb_per_s=4.185 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 5.071e+04 | 5.125e+04 | gb_per_s=5.17 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 8615 | 9382 | gb_per_s=30.43 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.023e+05 | 1.023e+05 | gb_per_s=2.563 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 3.342e+04 | 3.36e+04 | gb_per_s=7.845 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 2.493e+05 | 2.522e+05 | gb_per_s=4.206 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 2.02e+05 | 2.055e+05 | gb_per_s=5.19 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 4.133e+04 | 4.44e+04 | gb_per_s=25.37 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 4.085e+05 | 4.086e+05 | gb_per_s=2.567 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 1.324e+05 | 1.33e+05 | gb_per_s=7.922 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.01e+06 | 1.04e+06 | gb_per_s=4.17 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 8.695e+05 | 8.79e+05 | gb_per_s=4.824 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 1.602e+05 | 1.607e+05 | gb_per_s=26.19 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 1.63e+06 | 1.64e+06 | gb_per_s=2.569 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 6.066e+05 | 6.203e+05 | gb_per_s=6.914 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 3.95e+06 | 4.03e+06 | gb_per_s=4.251 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 3.48e+06 | 3.58e+06 | gb_per_s=4.822 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 6.34e+05 | 6.468e+05 | gb_per_s=26.46 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 6.53e+06 | 6.54e+06 | gb_per_s=2.568 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 2.38e+06 | 2.39e+06 | gb_per_s=7.047 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 1.59e+07 | 1.6e+07 | gb_per_s=4.21 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 1.39e+07 | 1.41e+07 | gb_per_s=4.818 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 2.51e+06 | 2.53e+06 | gb_per_s=26.69 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 2.61e+07 | 2.61e+07 | gb_per_s=2.57 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 9.51e+06 | 9.53e+06 | gb_per_s=7.054 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.4e+06 | 1.91e+06 | mb_per_s=2.726, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.57e+06 | 2.61e+06 | mb_per_s=9.736, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.46e+06 | 3.18e+06 | mb_per_s=34.97, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 1.98e+06 | 3.46e+06 | mb_per_s=58.36, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.41e+06 | 2.74e+06 | mb_per_s=106.8, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 3.08e+06 | 5.75e+06 | mb_per_s=136.6, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 6.76e+06 | 8.6e+06 | mb_per_s=156.2, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 8.83e+06 | 1.46e+07 | mb_per_s=214.9, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.14e+07 | 1.72e+07 | mb_per_s=342.1, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.55e+07 | 2.96e+07 | mb_per_s=326.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 2.432e+04 | 1.285e+05 | mb_per_s=93.34, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.156e+05 | 1.96e+05 | mb_per_s=184.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 1.829e+05 | 2.882e+05 | mb_per_s=320.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 2.741e+05 | 4.04e+05 | mb_per_s=447.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 4.684e+05 | 6.269e+05 | mb_per_s=534.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 8.325e+05 | 1.14e+06 | mb_per_s=603.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.01e+06 | 2.16e+06 | mb_per_s=530.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.01e+06 | 2.08e+06 | mb_per_s=530, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.24e+06 | 3.79e+06 | mb_per_s=634.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.54e+06 | 5.72e+06 | mb_per_s=759.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.15e+07 | 1.17e+07 | mb_per_s=744.2, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 2.107e+05 | 3.438e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 2.156e+05 | 4.08e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 70.48 |  | mb_per_s=49564 |
| fs | create_write_4k_close |  | median_ns 1.07e+07 | 1.12e+07 |  |
| fs | stat_hit |  | median_ns 9.853e+04 | 1.744e+05 |  |
| fs | stat_miss |  | median_ns 1.41e+06 | 1.72e+06 |  |
| fs | open_read_4k_close |  | median_ns 2.963e+05 | 5.9e+05 |  |
| fs | rename |  | median_ns 1.8e+06 | 2.36e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.1e+07 | 2.22e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.07e+06 | 3.66e+06 |  |
| fs | chmod |  | median_ns 1.28e+06 | 1.64e+06 |  |
| fs | link_unlink |  | median_ns 2.94e+06 | 3.34e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 2.52e+06 | 2.95e+06 |  |
| fs | unlink |  | median_ns 9.07e+06 | 9.76e+06 |  |
| fs | readdir |  | median_ns 2.44e+06 | 5.34e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 2.778e+04 | 7.405e+04 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.58e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.613e+05 | 3.469e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.41e+06 | 1.67e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.328e+05 | 2.587e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.4e+06 | 1.64e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.43e+06 | 2.14e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 9.41e+06 | 1.1e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.611e+04 | 5.757e+04 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.24e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.45e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 4.406e+05 | 6.988e+05 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.43e+06 | 1.67e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.666e+05 | 5.327e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.41e+06 | 1.74e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.89e+06 | 2.55e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 9.51e+06 | 1.3e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.714e+04 | 5.392e+04 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.78e+06 |  |  |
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
| risky | lock_add_aligned32 |  | median_ns 8.794 | 57.19 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 8.477 | 14 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 764.4 | 768.6 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 6642 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 17.67 | 58.18 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 7.89 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 10.95 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 36.21 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 21.16 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 67.76 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 17.91 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 4.36 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.2118 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 6.013 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 12.9 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 54.14 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 5.417 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 38.94 |  | status=exit 0 |
| workloads | find_usr |  | seconds 13.72 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 8.406 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 22.99 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.2969 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 44.21 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 45.67 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.261 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
