# Performance run 2026-11-30-baseline

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0dac3f, g6b0daeba, w1796064707.
Records: 336 native, 370 guest, 21 workloads.

## Crashed or failed steps

- native jit.publish: jit.publish status=crashed
- native cpu.cntvct: cpu.cntvct status=crashed
- native cpu.id_registers_probe: cpu.id_registers_probe status=crashed
- native feature.jscvt: feature.jscvt status=crashed
- native feature.fcma: feature.fcma status=crashed
- guest risky: group_failed 

## Guest against native

Same measurement through FEX and natively; ratio = guest / native time (1.0 = native speed).

| guest probe | native probe | config | guest ns | native ns | ratio |
|---|---|---|---|---|---|
| cpu.dependent_add | cpu.dependent_add |  | 1.004 | 1.002 | 1.002 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1612 | 0.0939 | 1.717 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1627 | 0.09391 | 1.733 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1636 | 0.09394 | 1.741 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1895 | 0.09629 | 1.968 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.2014 | 0.09471 | 2.127 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1936 | 0.09398 | 2.06 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.05 | 4.006 | 3.009 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 19.86 | 11.58 | 1.715 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 23.48 | 15.67 | 1.499 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 153.8 | 39.85 | 3.861 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 253.1 | 168.3 | 1.504 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 281.9 | 198.9 | 1.417 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 21.75 | 0.06372 | 341.4 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 21.82 | 0.08142 | 267.9 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 21.81 | 0.1168 | 186.7 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 21.79 | 0.1186 | 183.8 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 21.81 | 0.1085 | 200.9 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 21.81 | 0.1058 | 206.1 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 45.74 | 4.007 | 11.41 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 33.93 | 3.342 | 10.15 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 32.61 | 3.339 | 9.766 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 41.95 | 6.83 | 6.143 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 85.4 | 9.684 | 8.819 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 115.7 | 20.04 | 5.776 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 379.2 | 79 | 4.8 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1341 | 308.5 | 4.349 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 5894 | 1105 | 5.335 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.432e+04 | 4169 | 5.833 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.899e+04 | 2.455e+04 | 4.032 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.914e+05 | 1.23e+05 | 3.183 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.59e+06 | 4.596e+05 | 3.458 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.07e+06 | 1.79e+06 | 3.402 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.43e+07 | 7.15e+06 | 3.399 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 38 | 4.007 | 9.483 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 37.47 | 3.339 | 11.22 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 37.02 | 3.382 | 10.95 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 44.8 | 5.722 | 7.83 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 94.65 | 12.04 | 7.863 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 142.7 | 22.18 | 6.433 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 425.2 | 93.28 | 4.558 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1671 | 358.4 | 4.661 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6543 | 1356 | 4.827 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.608e+04 | 5186 | 5.028 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.037e+05 | 3.018e+04 | 3.437 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.141e+05 | 1.276e+05 | 3.245 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.65e+06 | 4.916e+05 | 3.36 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.35e+06 | 1.92e+06 | 3.315 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.54e+07 | 7.63e+06 | 3.329 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 48.56 | 11.98 | 4.053 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 49.21 | 12.36 | 3.982 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 36.65 | 13.96 | 2.625 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 42.61 | 15.14 | 2.814 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 101.1 | 23.53 | 4.298 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 129.9 | 20.98 | 6.194 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 401.4 | 93.47 | 4.295 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1423 | 380.5 | 3.739 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5495 | 1536 | 3.577 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.228e+04 | 6265 | 3.555 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.812e+04 | 3.641e+04 | 2.42 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.563e+05 | 1.449e+05 | 2.458 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.49e+06 | 5.827e+05 | 2.559 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 5.94e+06 | 2.33e+06 | 2.554 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.39e+07 | 9.3e+06 | 2.572 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 46.5 | 11.98 | 3.881 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 37.97 | 11.72 | 3.239 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 35.97 | 14.23 | 2.527 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 44.41 | 17.24 | 2.576 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 100.4 | 23.04 | 4.359 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 146.5 | 22.81 | 6.424 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 422.7 | 95.92 | 4.407 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1623 | 384 | 4.225 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5778 | 1544 | 3.742 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.23e+04 | 6279 | 3.551 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.89e+04 | 3.641e+04 | 2.441 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.549e+05 | 1.449e+05 | 2.449 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.48e+06 | 5.832e+05 | 2.543 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 6.02e+06 | 2.33e+06 | 2.586 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.38e+07 | 9.29e+06 | 2.56 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 42.31 | 3.094 | 13.68 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 25.85 | 4.007 | 6.451 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 25.64 | 6.01 | 4.266 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 35.61 | 6.012 | 5.924 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 44.06 | 7.013 | 6.283 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 64.84 | 9.02 | 7.188 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 201.3 | 33.02 | 6.097 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 1.239e+04 | 129 | 96.01 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 4.939e+04 | 518.2 | 95.32 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 1.975e+05 | 2082 | 94.88 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 7.903e+05 | 8328 | 94.89 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 3.16e+06 | 5.745e+04 | 55.05 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 1.28e+07 | 2.549e+05 | 50.13 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 5.11e+07 | 1.05e+06 | 48.92 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 2.04e+08 | 4.22e+06 | 48.39 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 29.95 | 3.166 | 9.458 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 28.71 | 4.007 | 7.165 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 30.27 | 3.506 | 8.632 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 38.82 | 8.076 | 4.807 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 46.52 | 9.767 | 4.763 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 83.08 | 12.05 | 6.896 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 220.6 | 35.07 | 6.289 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 1.239e+04 | 133.2 | 92.98 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 4.944e+04 | 522 | 94.7 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 1.976e+05 | 2086 | 94.69 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 7.903e+05 | 8332 | 94.85 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 3.16e+06 | 5.712e+04 | 55.38 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 1.28e+07 | 2.544e+05 | 50.18 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 5.13e+07 | 1.05e+06 | 48.81 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 2.05e+08 | 4.22e+06 | 48.58 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 39.16 | 5.009 | 7.818 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 37.99 | 4.827 | 7.871 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 48.38 | 5.74 | 8.428 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 71.19 | 9.578 | 7.433 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 114.3 | 17.09 | 6.692 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 182.7 | 22.93 | 7.966 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 634.9 | 83.42 | 7.61 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2354 | 312.6 | 7.531 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9931 | 1227 | 8.097 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.05e+04 | 6262 | 6.468 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.622e+05 | 3.476e+04 | 4.666 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.492e+05 | 1.563e+05 | 4.153 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.6e+06 | 6.242e+05 | 4.158 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.313 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.15e+07 | 9.56e+06 | 4.342 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 39.15 | 5.009 | 7.815 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 37.97 | 5.148 | 7.377 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 49.71 | 6.162 | 8.067 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 73.1 | 10.52 | 6.949 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 119.5 | 19.07 | 6.265 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 217.8 | 29.75 | 7.32 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 672.1 | 100.5 | 6.691 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2642 | 412.5 | 6.406 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.072e+04 | 1626 | 6.594 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.309e+04 | 9170 | 4.699 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.724e+05 | 3.654e+04 | 4.718 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.889e+05 | 1.587e+05 | 4.341 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.75e+06 | 6.457e+05 | 4.263 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.27 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.4e+07 | 1.03e+07 | 4.26 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 30.75 | 5.62 | 5.471 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 30.74 | 5.619 | 5.47 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 46.3 | 8.234 | 5.623 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 46.3 | 10.11 | 4.58 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 78.27 | 12.99 | 6.024 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 102.2 | 19.84 | 5.153 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 286.3 | 67.15 | 4.264 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 873.3 | 261.4 | 3.342 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3274 | 1062 | 3.082 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.309e+04 | 4159 | 3.149 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.242e+04 | 1.655e+04 | 3.167 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.111e+05 | 7.628e+04 | 2.768 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.496e+05 | 3.19e+05 | 2.977 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 3.79e+06 | 1.23e+06 | 3.089 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.51e+07 | 4.96e+06 | 3.051 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 31.39 | 5.706 | 5.501 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 31.4 | 5.737 | 5.473 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 46.81 | 8.423 | 5.558 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 79.63 | 11.26 | 7.069 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 89.89 | 14.36 | 6.259 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 114.1 | 21.12 | 5.402 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 296.9 | 68.87 | 4.31 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 864.2 | 261.3 | 3.307 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3304 | 1064 | 3.106 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.309e+04 | 4157 | 3.148 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.268e+04 | 1.653e+04 | 3.186 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.117e+05 | 7.829e+04 | 2.704 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.517e+05 | 3.206e+05 | 2.969 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.79e+06 | 1.22e+06 | 3.093 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.51e+07 | 4.93e+06 | 3.068 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.63e+06 | 9.237e+05 | 1.763 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.77e+06 | 1.44e+06 | 1.23 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.75e+06 | 1.01e+06 | 1.743 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 3.16e+06 | 1.53e+06 | 2.063 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 5.52e+06 | 1.85e+06 | 2.988 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 1.05e+07 | 2.6e+06 | 4.027 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 2.19e+07 | 3.89e+06 | 5.616 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 4.23e+07 | 6.43e+06 | 6.583 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 8.4e+07 | 1.15e+07 | 7.316 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 1.63e+08 | 2.18e+07 | 7.485 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 1.881e+05 | 3.395e+04 | 5.541 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 3.013e+05 | 1.441e+05 | 2.091 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 3.988e+05 | 2.231e+05 | 1.787 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 6.458e+05 | 3.272e+05 | 1.974 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 1.18e+06 | 5.615e+05 | 2.103 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 2.28e+06 | 9.648e+05 | 2.368 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 4.37e+06 | 2.13e+06 | 2.056 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 4.42e+06 | 2.13e+06 | 2.082 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 9.1e+06 | 3.33e+06 | 2.731 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 1.78e+07 | 5.67e+06 | 3.138 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 3.77e+07 | 1.03e+07 | 3.664 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 4.18e+05 | 2.514e+05 | 1.663 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 4.397e+05 | 2.642e+05 | 1.664 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.34e+07 | 2.83e+06 | 4.742 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 2.055e+05 | 5.098e+04 | 4.031 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.6e+06 | 3.904e+05 | 4.092 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 6.655e+05 | 2.836e+05 | 2.347 |
| fs.rename | fs.sd.rename |  | 2.37e+06 | 1.43e+06 | 1.654 |
| fs.unlink | fs.sd.delete |  | 2.16e+07 | 1.15e+06 | 18.83 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 3.29e+06 | 9.083e+05 | 3.621 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.78e+06 | 3.709e+04 | 74.87 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.166e+04 | 5041 | 2.314 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 650.8 | 377.2 | 1.725 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 86.74 | 13.27 | 6.536 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 6.09e+04 | 5.162e+04 | 1.18 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 1000000} | 1.01e+06 | 1e+06 | 1.009 |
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
| cpu | dependent_add |  | median_ns 1.004 | 1.013 |  |
| cpu | dependent_imul64 |  | median_ns 2.007 | 2.025 |  |
| cpu | div64 |  | median_ns 7.016 | 7.034 |  |
| cpu | add_adc_chain |  | median_ns 5.009 | 5.01 |  |
| cpu | pushf_popf |  | median_ns 37.94 | 39.94 |  |
| cpu | branch_random |  | median_ns 4.078 | 4.08 |  |
| cpu | popcnt |  | median_ns 5.636 | 7.628 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09405 | 0.1027 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 503.6 | 503.7 |  |
| cpu | x87_fsqrt |  | median_ns 399 | 399.3 |  |
| cpu | x87_fsin |  | median_ns 1767 | 1768 |  |
| cpu | cpuid_leaf0 |  | median_ns 74.12 | 107.3 |  |
| cpu | rdtsc |  | median_ns 25.41 | 28.75 |  |
| cpu | lock_add |  | median_ns 86.74 | 86.89 |  |
| cpu | mfence |  | median_ns 7.266 | 7.606 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 6.273 | 6.306 | gb_per_s=0.1594 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1612 | 0.1962 | gb_per_s=6.203 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1771 | 0.1921 | gb_per_s=5.647 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 21.75 | 21.8 | gb_per_s=0.04597 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 3.51 | 3.511 | gb_per_s=0.2849 |
| memory | read_scalar | {"bytes": 262144} | median_ns 6.178 | 6.27 | gb_per_s=0.1619 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1627 | 0.182 | gb_per_s=6.146 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1625 | 0.1899 | gb_per_s=6.155 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 21.82 | 21.84 | gb_per_s=0.04584 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 2.678 | 2.702 | gb_per_s=0.3734 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 6.185 | 6.195 | gb_per_s=0.1617 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1636 | 0.1638 | gb_per_s=6.114 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.1726 | 0.1796 | gb_per_s=5.795 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 21.81 | 21.82 | gb_per_s=0.04584 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 2.68 | 2.683 | gb_per_s=0.3731 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 6.184 | 6.195 | gb_per_s=0.1617 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1895 | 0.1918 | gb_per_s=5.277 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4325 | 0.4405 | gb_per_s=2.312 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 21.79 | 21.79 | gb_per_s=0.0459 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 2.71 | 2.72 | gb_per_s=0.369 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.2244 | 0.2499 | gb_per_s=4.457 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.2014 | 0.2031 | gb_per_s=4.965 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.4378 | 0.4628 | gb_per_s=2.284 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 21.81 | 21.81 | gb_per_s=0.04586 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 4.042 | 4.065 | gb_per_s=0.2474 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2233 | 0.2242 | gb_per_s=4.478 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1936 | 0.1977 | gb_per_s=5.165 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.4372 | 0.4381 | gb_per_s=2.287 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 21.81 | 21.81 | gb_per_s=0.04584 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 4.047 | 4.047 | gb_per_s=0.2471 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.05 | 12.08 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 19.86 | 19.89 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 23.48 | 23.59 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 153.8 | 154.4 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 253.1 | 253.4 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 281.9 | 281.9 |  |
| memory | load_crossing_page |  | median_ns 117.8 | 120 |  |
| memory | load_aligned_strided |  | median_ns 103 | 103.5 |  |
| memory | load16_crossing_line |  | median_ns 6.684 | 9.051 |  |
| memory | push_pop_pair2 |  | median_ns 19.99 | 20.16 |  |
| memory | mmap_munmap_64k |  | median_ns 8.237e+04 | 8.563e+04 |  |
| memory | mprotect_64k |  | median_ns 9.861e+04 | 1.008e+05 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 98.39 | 99.53 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 99.61 | 101.4 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3638 | 0.365 | gb_per_s=2.749 |
| memory | lock_xadd |  | median_ns 94.92 | 94.94 |  |
| memory | lock_cmpxchg |  | median_ns 98.04 | 98.17 |  |
| memory | xchg_mem |  | median_ns 94.71 | 95.05 |  |
| jit | first_call |  | median_ns 4.424e+04 | 6.214e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 259 | 332 |  |
| jit | indirect_call_256 |  | median_ns 529.8 | 536.8 |  |
| jit | indirect_call_same |  | median_ns 22.34 | 22.46 |  |
| jit | first_call_4000_instructions |  | median_ns 1478 | 1701 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 4.013e+05 | 4.159e+05 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 85.28 | 163 |  |
| jit | mprotect_patch_cycle |  | median_ns 3.746e+05 | 3.805e+05 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 18.37 | 27.14 |  |
| syscalls | getpid |  | median_ns 2323 | 2330 |  |
| syscalls | gettid |  | median_ns 2320 | 2329 |  |
| syscalls | getuid |  | median_ns 2346 | 2349 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 2890 | 2942 |  |
| syscalls | clock_gettime_realtime |  | median_ns 2882 | 2933 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 2633 | 2635 |  |
| syscalls | gettimeofday |  | median_ns 2640 | 2644 |  |
| syscalls | sched_yield |  | median_ns 2537 | 2546 |  |
| syscalls | sigprocmask |  | median_ns 2835 | 2838 |  |
| syscalls | futex_wake_nobody |  | median_ns 2578 | 2580 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 2695 | 4344 |  |
| syscalls | write_dev_null_1 |  | median_ns 2574 | 2580 |  |
| syscalls | write_dev_null_64k |  | median_ns 2583 | 2621 |  |
| syscalls | read_dev_zero_1 |  | median_ns 3340 | 3349 |  |
| syscalls | read_dev_zero_64k |  | median_ns 4929 | 4977 |  |
| syscalls | fstat |  | median_ns 4760 | 4782 |  |
| syscalls | stat_etc_passwd |  | median_ns 2.108e+05 | 2.11e+05 |  |
| syscalls | stat_missing |  | median_ns 1.95e+06 | 1.98e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 4.912e+04 | 4.964e+04 |  |
| syscalls | open_close_etc_passwd |  | median_ns 1.919e+05 | 1.925e+05 |  |
| syscalls | getcwd |  | median_ns 3385 | 3388 |  |
| syscalls | poll_ready |  | median_ns 3301 | 3303 |  |
| syscalls | select_ready |  | median_ns 4101 | 4105 |  |
| syscalls | epoll_wait_ready |  | median_ns 3069 | 3086 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.24e+04 | 1.24e+04 |  |
| syscalls | brk_query |  | median_ns 4068 | 4074 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 7.851e+04 | 8.2e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 7.673e+04 | 7.712e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.166e+04 | 1.171e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 8.032e+04 | 8.283e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 8.105e+04 | 8.346e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.792e+04 | 2.799e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 7136 | 7232 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 6.09e+04 | 6.176e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.01e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.78e+06 | 3.37e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.61e+07 | 1.71e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 1.62e+08 | 1.66e+08 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 1.55e+08 | 1.58e+08 |  |
| threads | tso_cost |  |  |  | ratio=1.965 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.24e+07 | 6.24e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.03e+07 | 6.03e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.02e+07 | 7.31e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 8.23e+07 | 9.07e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 1629 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 650.8 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 45.74 | 45.77 | gb_per_s=0.1749 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 48.56 | 48.66 | gb_per_s=0.1648 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 42.31 | 42.93 | gb_per_s=0.1891 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 39.16 | 39.17 | gb_per_s=0.2043 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 30.75 | 30.8 | gb_per_s=0.2602 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 33.93 | 34.16 | gb_per_s=0.4716 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 49.21 | 49.39 | gb_per_s=0.3251 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 25.85 | 26.01 | gb_per_s=0.619 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 37.99 | 38.08 | gb_per_s=0.4212 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 30.74 | 30.81 | gb_per_s=0.5205 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 32.61 | 32.87 | gb_per_s=0.9812 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 36.65 | 36.73 | gb_per_s=0.8731 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 25.64 | 26.26 | gb_per_s=1.248 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 48.38 | 48.41 | gb_per_s=0.6614 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 46.3 | 46.33 | gb_per_s=0.6911 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 41.95 | 42.01 | gb_per_s=1.526 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 42.61 | 43.05 | gb_per_s=1.502 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 35.61 | 35.8 | gb_per_s=1.797 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 71.19 | 71.2 | gb_per_s=0.899 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 46.3 | 46.34 | gb_per_s=1.382 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 85.4 | 85.53 | gb_per_s=1.499 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 101.1 | 101.1 | gb_per_s=1.266 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 44.06 | 44.27 | gb_per_s=2.905 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 114.3 | 114.4 | gb_per_s=1.119 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 78.27 | 78.38 | gb_per_s=1.635 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 115.7 | 118.1 | gb_per_s=2.212 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 129.9 | 131.6 | gb_per_s=1.97 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 64.84 | 65.66 | gb_per_s=3.948 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 182.7 | 182.9 | gb_per_s=1.401 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 102.2 | 102.6 | gb_per_s=2.504 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 379.2 | 379.4 | gb_per_s=2.7 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 401.4 | 410.5 | gb_per_s=2.551 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 201.3 | 204 | gb_per_s=5.087 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 634.9 | 635.4 | gb_per_s=1.613 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 286.3 | 287.3 | gb_per_s=3.577 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1341 | 1342 | gb_per_s=3.054 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1423 | 1436 | gb_per_s=2.879 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 1.239e+04 | 1.239e+04 | gb_per_s=0.3306 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2354 | 2354 | gb_per_s=1.74 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 873.3 | 875 | gb_per_s=4.69 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 5894 | 5941 | gb_per_s=2.78 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5495 | 5610 | gb_per_s=2.982 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 4.939e+04 | 4.942e+04 | gb_per_s=0.3317 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9931 | 9936 | gb_per_s=1.65 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3274 | 3279 | gb_per_s=5.004 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.432e+04 | 2.448e+04 | gb_per_s=2.695 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.228e+04 | 2.239e+04 | gb_per_s=2.942 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 1.975e+05 | 1.975e+05 | gb_per_s=0.3318 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.05e+04 | 4.055e+04 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.309e+04 | 1.311e+04 | gb_per_s=5.005 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.899e+04 | 9.93e+04 | gb_per_s=2.648 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.812e+04 | 8.905e+04 | gb_per_s=2.975 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 7.903e+05 | 7.903e+05 | gb_per_s=0.3317 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.622e+05 | 1.624e+05 | gb_per_s=1.616 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.242e+04 | 5.254e+04 | gb_per_s=5.001 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.914e+05 | 3.971e+05 | gb_per_s=2.679 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.563e+05 | 3.589e+05 | gb_per_s=2.943 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 3.16e+06 | 3.16e+06 | gb_per_s=0.3315 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.492e+05 | 6.499e+05 | gb_per_s=1.615 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.111e+05 | 2.116e+05 | gb_per_s=4.967 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.59e+06 | 1.6e+06 | gb_per_s=2.639 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.49e+06 | 1.54e+06 | gb_per_s=2.813 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 1.28e+07 | 1.3e+07 | gb_per_s=0.3282 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.6e+06 | 2.6e+06 | gb_per_s=1.616 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.496e+05 | 9.538e+05 | gb_per_s=4.417 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.07e+06 | 6.1e+06 | gb_per_s=2.763 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 5.94e+06 | 6.09e+06 | gb_per_s=2.824 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 5.11e+07 | 5.11e+07 | gb_per_s=0.3281 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.616 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 3.79e+06 | 3.79e+06 | gb_per_s=4.43 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.43e+07 | 2.43e+07 | gb_per_s=2.76 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.39e+07 | 2.42e+07 | gb_per_s=2.806 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 2.04e+08 | 2.04e+08 | gb_per_s=0.3286 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.15e+07 | 4.15e+07 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.51e+07 | 1.51e+07 | gb_per_s=4.438 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 38 | 38.64 | gb_per_s=0.2105 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 46.5 | 46.56 | gb_per_s=0.172 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 29.95 | 32.21 | gb_per_s=0.2671 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 39.15 | 39.17 | gb_per_s=0.2044 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 31.39 | 31.41 | gb_per_s=0.2549 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 37.47 | 37.78 | gb_per_s=0.427 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 37.97 | 38.9 | gb_per_s=0.4214 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 28.71 | 29.26 | gb_per_s=0.5573 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 37.97 | 38.01 | gb_per_s=0.4214 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 31.4 | 31.41 | gb_per_s=0.5096 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 37.02 | 37.08 | gb_per_s=0.8644 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 35.97 | 36.25 | gb_per_s=0.8896 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 30.27 | 30.75 | gb_per_s=1.057 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 49.71 | 49.78 | gb_per_s=0.6437 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 46.81 | 46.86 | gb_per_s=0.6836 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 44.8 | 44.94 | gb_per_s=1.428 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 44.41 | 44.5 | gb_per_s=1.441 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 38.82 | 38.85 | gb_per_s=1.649 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 73.1 | 73.1 | gb_per_s=0.8755 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 79.63 | 79.66 | gb_per_s=0.8037 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 94.65 | 95.03 | gb_per_s=1.352 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 100.4 | 101.2 | gb_per_s=1.275 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 46.52 | 47 | gb_per_s=2.752 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 119.5 | 119.7 | gb_per_s=1.071 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 89.89 | 90.45 | gb_per_s=1.424 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 142.7 | 143.3 | gb_per_s=1.794 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 146.5 | 148.2 | gb_per_s=1.748 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 83.08 | 84.05 | gb_per_s=3.081 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 217.8 | 218.3 | gb_per_s=1.175 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 114.1 | 114.2 | gb_per_s=2.244 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 425.2 | 429.7 | gb_per_s=2.408 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 422.7 | 428.1 | gb_per_s=2.422 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 220.6 | 226.4 | gb_per_s=4.642 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 672.1 | 672.8 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 296.9 | 299.2 | gb_per_s=3.449 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1671 | 1680 | gb_per_s=2.452 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1623 | 1639 | gb_per_s=2.524 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 1.239e+04 | 1.239e+04 | gb_per_s=0.3306 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2642 | 2644 | gb_per_s=1.55 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 864.2 | 865.6 | gb_per_s=4.739 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6543 | 6572 | gb_per_s=2.504 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5778 | 5811 | gb_per_s=2.836 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 4.944e+04 | 4.944e+04 | gb_per_s=0.3314 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.072e+04 | 1.073e+04 | gb_per_s=1.528 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3304 | 3306 | gb_per_s=4.958 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.608e+04 | 2.611e+04 | gb_per_s=2.513 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.23e+04 | 2.286e+04 | gb_per_s=2.939 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 1.976e+05 | 1.976e+05 | gb_per_s=0.3317 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.309e+04 | 4.311e+04 | gb_per_s=1.521 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.309e+04 | 1.311e+04 | gb_per_s=5.008 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.037e+05 | 1.043e+05 | gb_per_s=2.528 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.89e+04 | 9.025e+04 | gb_per_s=2.949 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 7.903e+05 | 7.903e+05 | gb_per_s=0.3317 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.724e+05 | 1.726e+05 | gb_per_s=1.52 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.268e+04 | 5.282e+04 | gb_per_s=4.976 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.141e+05 | 4.153e+05 | gb_per_s=2.532 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.549e+05 | 3.553e+05 | gb_per_s=2.954 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 3.16e+06 | 3.16e+06 | gb_per_s=0.3315 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.889e+05 | 6.897e+05 | gb_per_s=1.522 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.117e+05 | 2.125e+05 | gb_per_s=4.953 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.65e+06 | 1.66e+06 | gb_per_s=2.539 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.48e+06 | 1.5e+06 | gb_per_s=2.828 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 1.28e+07 | 1.28e+07 | gb_per_s=0.3286 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.75e+06 | 2.75e+06 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.517e+05 | 9.522e+05 | gb_per_s=4.407 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.35e+06 | 6.37e+06 | gb_per_s=2.642 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 6.02e+06 | 6.09e+06 | gb_per_s=2.789 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 5.13e+07 | 5.13e+07 | gb_per_s=0.3272 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.79e+06 | 3.79e+06 | gb_per_s=4.43 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.54e+07 | 2.55e+07 | gb_per_s=2.643 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.38e+07 | 2.44e+07 | gb_per_s=2.821 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 2.05e+08 | 2.05e+08 | gb_per_s=0.3273 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.4e+07 | 4.41e+07 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.51e+07 | 1.52e+07 | gb_per_s=4.437 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.63e+06 | 2.18e+06 | mb_per_s=2.382, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.77e+06 | 2.41e+06 | mb_per_s=8.803, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.75e+06 | 2.47e+06 | mb_per_s=34.37, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 3.16e+06 | 3.81e+06 | mb_per_s=41.9, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 5.52e+06 | 6.16e+06 | mb_per_s=46.23, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 1.05e+07 | 1.1e+07 | mb_per_s=49.51, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 2.19e+07 | 2.31e+07 | mb_per_s=47.87, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 4.23e+07 | 4.85e+07 | mb_per_s=48.59, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 8.4e+07 | 8.93e+07 | mb_per_s=49.58, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 1.63e+08 | 1.67e+08 | mb_per_s=52.34, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 1.881e+05 | 4.065e+05 | mb_per_s=17.33, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 3.013e+05 | 5.251e+05 | mb_per_s=51.95, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 3.988e+05 | 6.655e+05 | mb_per_s=144.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 6.458e+05 | 1.12e+06 | mb_per_s=179.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 1.18e+06 | 1.79e+06 | mb_per_s=205.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 2.28e+06 | 3.02e+06 | mb_per_s=219.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 4.37e+06 | 5.46e+06 | mb_per_s=229.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 4.42e+06 | 5.54e+06 | mb_per_s=228.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 9.1e+06 | 9.6e+06 | mb_per_s=234.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 1.78e+07 | 1.84e+07 | mb_per_s=236.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 3.77e+07 | 3.8e+07 | mb_per_s=223.1, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 4.18e+05 | 6.725e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 4.397e+05 | 8.308e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 112.8 |  | mb_per_s=3.208e+04 |
| fs | create_write_4k_close |  | median_ns 1.34e+07 | 1.46e+07 |  |
| fs | stat_hit |  | median_ns 2.055e+05 | 3.58e+05 |  |
| fs | stat_miss |  | median_ns 1.6e+06 | 2.15e+06 |  |
| fs | open_read_4k_close |  | median_ns 6.655e+05 | 1.25e+06 |  |
| fs | rename |  | median_ns 2.37e+06 | 3.3e+06 |  |
| fs | mkdir_rmdir |  | median_ns 3.58e+07 | 3.75e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.81e+06 | 4.65e+06 |  |
| fs | chmod |  | median_ns 1.47e+06 | 2.22e+06 |  |
| fs | link_unlink |  | median_ns 3.54e+06 | 4.61e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 3.29e+06 | 3.95e+06 |  |
| fs | unlink |  | median_ns 2.16e+07 | 2.28e+07 |  |
| fs | readdir |  | median_ns 4.4e+06 | 8.8e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.653e+05 | 3.42e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.07e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 3.412e+05 | 7.391e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.11e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 3.378e+05 | 6.21e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.58e+06 | 2.12e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.7e+06 | 3.89e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.24e+07 | 2.43e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.607e+05 | 3.454e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.83e+07 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.21e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.911e+05 | 2.38e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.63e+06 | 2.2e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 4.084e+05 | 8.756e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.61e+06 | 2.16e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.25e+06 | 4.32e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.28e+07 | 2.65e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.607e+05 | 3.304e+05 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 2e+07 |  |  |
| risky | lock_add_aligned32 |  | median_ns 81.44 | 133.7 | correct=True |
| risky | group_failed |  |  |  |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.62e+05 | 3.373e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.06e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 3.403e+05 | 9.268e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.62e+06 | 2.09e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 3.612e+05 | 6.457e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.58e+06 | 2.08e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.6e+06 | 3.66e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.03e+07 | 2.25e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.617e+05 | 3.095e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.83e+07 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.12e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.763e+05 | 2.49e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.61e+06 | 2.2e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 4.966e+05 | 1.09e+06 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.15e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.16e+06 | 4.15e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.28e+07 | 2.75e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.605e+05 | 3.38e+05 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 2.01e+07 |  |  |
| namespace | build | {"names": 30000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.19e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 2.06e+06 | 3.17e+06 |  |
| namespace | stat_native_miss | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 1.72e+06 | 3.01e+06 |  |
| namespace | stat_managed_hit | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 7.382e+05 | 1.24e+06 |  |
| namespace | stat_managed_miss | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.1e+06 |  |
| namespace | readdir_100 | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 3.61e+06 | 4.97e+06 |  |
| namespace | rename_folder_100 | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 2.69e+07 | 4.9e+07 |  |
| namespace | stat_unrelated_control | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 1.622e+05 | 3.353e+05 |  |
| namespace | remove | {"names": 30000, "managed_every": 10, "per_directory": 100} | ns_per_name 2.22e+07 |  |  |
| namespace | build | {"names": 100000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.28e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 100000, "managed_every": 10, "per_directory": 100} | median_ns 3.5e+06 | 5.06e+06 |  |
| namespace | stat_native_miss | {"names": 100000, "managed_every": 10, "per_directory": 100} | median_ns 2.82e+06 | 3.94e+06 |  |
| namespace | stat_managed_hit | {"names": 100000, "managed_every": 10, "per_directory": 100} | median_ns 8.341e+05 | 1.31e+06 |  |
| namespace | stat_managed_miss | {"names": 100000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.05e+06 |  |
| namespace | readdir_100 | {"names": 100000, "managed_every": 10, "per_directory": 100} | median_ns 5.67e+06 | 7.77e+06 |  |
| namespace | rename_folder_100 | {"names": 100000, "managed_every": 10, "per_directory": 100} | median_ns 4.15e+07 | 6.53e+07 |  |
| namespace | stat_unrelated_control | {"names": 100000, "managed_every": 10, "per_directory": 100} | median_ns 1.645e+05 | 3.492e+05 |  |
| namespace | remove | {"names": 100000, "managed_every": 10, "per_directory": 100} | ns_per_name 2.91e+07 |  |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 22.05 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 26.48 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 64.79 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 39.35 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 109.3 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 38.45 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 8.755 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.7474 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 11.68 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 22.2 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 76.09 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 9.822 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 100.6 |  | status=exit 0 |
| workloads | find_usr |  | seconds 24.92 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 15.03 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 33.38 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.6553 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 13.67 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 17.71 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.7583 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
