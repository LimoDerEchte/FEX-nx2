# Performance run 2026-12-01-perf5c

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0f022c, w1796146297.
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
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1612 | 0.0939 | 1.716 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1769 | 0.09391 | 1.884 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1767 | 0.09394 | 1.881 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.2058 | 0.09629 | 2.137 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.2036 | 0.09471 | 2.15 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.2023 | 0.09398 | 2.152 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.04 | 4.006 | 3.006 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 20.36 | 11.58 | 1.758 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 21.63 | 15.67 | 1.381 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 139.4 | 39.85 | 3.499 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 252.2 | 168.3 | 1.499 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 280.3 | 198.9 | 1.409 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.08809 | 0.06372 | 1.382 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1856 | 0.08142 | 2.28 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.1416 | 0.1168 | 1.212 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.122 | 0.1186 | 1.029 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.1124 | 0.1085 | 1.035 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.1092 | 0.1058 | 1.032 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 32.84 | 4.007 | 8.195 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 30.03 | 3.342 | 8.985 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 30.07 | 3.339 | 9.005 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 43.16 | 6.83 | 6.319 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 83.77 | 9.684 | 8.65 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 112.5 | 20.04 | 5.616 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 377.8 | 79 | 4.783 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1287 | 308.5 | 4.173 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 5744 | 1105 | 5.199 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.374e+04 | 4169 | 5.696 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.607e+04 | 2.455e+04 | 3.913 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.833e+05 | 1.23e+05 | 3.117 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.52e+06 | 4.596e+05 | 3.315 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.1e+06 | 1.79e+06 | 3.419 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.43e+07 | 7.15e+06 | 3.403 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 34.42 | 4.007 | 8.591 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 31.14 | 3.339 | 9.325 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 31.23 | 3.382 | 9.236 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 44.56 | 5.722 | 7.788 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 102.2 | 12.04 | 8.493 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 152 | 22.18 | 6.854 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 430.3 | 93.28 | 4.613 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1720 | 358.4 | 4.799 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6729 | 1356 | 4.964 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.68e+04 | 5186 | 5.167 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.064e+05 | 3.018e+04 | 3.526 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.266e+05 | 1.276e+05 | 3.343 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.69e+06 | 4.916e+05 | 3.442 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.25e+06 | 1.92e+06 | 3.263 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.5e+07 | 7.63e+06 | 3.278 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 33.2 | 11.98 | 2.771 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 33.11 | 12.36 | 2.679 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 30.65 | 13.96 | 2.195 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 43.22 | 15.14 | 2.854 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 102.7 | 23.53 | 4.365 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 135.8 | 20.98 | 6.475 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 395.8 | 93.47 | 4.234 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1367 | 380.5 | 3.593 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5465 | 1536 | 3.558 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.241e+04 | 6265 | 3.577 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.83e+04 | 3.641e+04 | 2.425 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.51e+05 | 1.449e+05 | 2.421 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.51e+06 | 5.827e+05 | 2.589 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 5.96e+06 | 2.33e+06 | 2.56 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.35e+07 | 9.3e+06 | 2.524 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 33.68 | 11.98 | 2.811 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 33.72 | 11.72 | 2.877 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 30.15 | 14.23 | 2.118 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 42.93 | 17.24 | 2.49 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 102.7 | 23.04 | 4.457 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 150.1 | 22.81 | 6.583 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 417.8 | 95.92 | 4.356 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1551 | 384 | 4.039 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5684 | 1544 | 3.682 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.244e+04 | 6279 | 3.574 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.722e+04 | 3.641e+04 | 2.395 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.431e+05 | 1.449e+05 | 2.367 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.47e+06 | 5.832e+05 | 2.519 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 5.96e+06 | 2.33e+06 | 2.562 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.39e+07 | 9.29e+06 | 2.573 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 23.18 | 3.094 | 7.493 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 22.08 | 4.007 | 5.509 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 22.05 | 6.01 | 3.669 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 35.41 | 6.012 | 5.89 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 44.83 | 7.013 | 6.393 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 66.13 | 9.02 | 7.331 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 217.6 | 33.02 | 6.591 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 239.3 | 129 | 1.854 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 724.8 | 518.2 | 1.399 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 2633 | 2082 | 1.265 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 1.431e+04 | 8328 | 1.719 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 7.105e+04 | 5.745e+04 | 1.237 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 2.697e+05 | 2.549e+05 | 1.058 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 1.07e+06 | 1.05e+06 | 1.022 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 4.26e+06 | 4.22e+06 | 1.009 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 22.64 | 3.166 | 7.15 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 21.31 | 4.007 | 5.317 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 21.38 | 3.506 | 6.097 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 35.42 | 8.076 | 4.386 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 44.74 | 9.767 | 4.581 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 76.71 | 12.05 | 6.367 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 229 | 35.07 | 6.529 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 257 | 133.2 | 1.929 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 738.8 | 522 | 1.415 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 2657 | 2086 | 1.274 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 1.413e+04 | 8332 | 1.695 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 6.504e+04 | 5.712e+04 | 1.139 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 2.705e+05 | 2.544e+05 | 1.063 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 1.06e+06 | 1.05e+06 | 1.011 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 4.26e+06 | 4.22e+06 | 1.009 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 39.25 | 5.009 | 7.835 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 37.83 | 4.827 | 7.837 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 47.06 | 5.74 | 8.197 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 68.59 | 9.578 | 7.162 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 114 | 17.09 | 6.671 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 182.5 | 22.93 | 7.957 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 632.7 | 83.42 | 7.584 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2351 | 312.6 | 7.519 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9905 | 1227 | 8.076 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.048e+04 | 6262 | 6.464 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.622e+05 | 3.476e+04 | 4.665 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.48e+05 | 1.563e+05 | 4.145 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.59e+06 | 6.242e+05 | 4.153 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.305 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.15e+07 | 9.56e+06 | 4.337 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 39.36 | 5.009 | 7.858 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 37.94 | 5.148 | 7.371 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 48.19 | 6.162 | 7.821 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 71.62 | 10.52 | 6.809 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 119.1 | 19.07 | 6.243 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 216.6 | 29.75 | 7.279 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 670.3 | 100.5 | 6.673 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2643 | 412.5 | 6.407 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.071e+04 | 1626 | 6.586 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.309e+04 | 9170 | 4.699 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.722e+05 | 3.654e+04 | 4.713 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.87e+05 | 1.587e+05 | 4.329 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.75e+06 | 6.457e+05 | 4.252 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.262 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.4e+07 | 1.03e+07 | 4.253 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 29.24 | 5.62 | 5.203 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 29.32 | 5.619 | 5.219 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 44.67 | 8.234 | 5.424 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 44.71 | 10.11 | 4.423 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 79.03 | 12.99 | 6.083 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 104.9 | 19.84 | 5.29 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 295.2 | 67.15 | 4.396 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 921.2 | 261.4 | 3.525 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3458 | 1062 | 3.256 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.378e+04 | 4159 | 3.312 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.62e+04 | 1.655e+04 | 3.395 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.23e+05 | 7.628e+04 | 2.924 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.985e+05 | 3.19e+05 | 3.13 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 4.01e+06 | 1.23e+06 | 3.27 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.6e+07 | 4.96e+06 | 3.234 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 29.59 | 5.706 | 5.187 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 29.73 | 5.737 | 5.183 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 43.88 | 8.423 | 5.209 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 79.37 | 11.26 | 7.046 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 93.42 | 14.36 | 6.504 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 116.6 | 21.12 | 5.52 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 310.5 | 68.87 | 4.508 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 909.6 | 261.3 | 3.481 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3492 | 1064 | 3.282 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.387e+04 | 4157 | 3.337 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.627e+04 | 1.653e+04 | 3.404 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.23e+05 | 7.829e+04 | 2.848 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.987e+05 | 3.206e+05 | 3.115 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.99e+06 | 1.22e+06 | 3.262 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.6e+07 | 4.93e+06 | 3.253 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.58e+06 | 9.237e+05 | 1.71 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.68e+06 | 1.44e+06 | 1.164 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.7e+06 | 1.01e+06 | 1.691 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 2.2e+06 | 1.53e+06 | 1.435 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.71e+06 | 1.85e+06 | 1.468 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 3.32e+06 | 2.6e+06 | 1.274 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 4.73e+06 | 3.89e+06 | 1.216 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 7.41e+06 | 6.43e+06 | 1.153 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.27e+07 | 1.15e+07 | 1.104 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.6e+07 | 2.18e+07 | 1.196 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 4.141e+04 | 3.395e+04 | 1.22 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 1.496e+05 | 1.441e+05 | 1.038 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 2.352e+05 | 2.231e+05 | 1.054 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 3.357e+05 | 3.272e+05 | 1.026 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 5.774e+05 | 5.615e+05 | 1.028 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 9.91e+05 | 9.648e+05 | 1.027 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.23e+06 | 2.13e+06 | 1.048 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.26e+06 | 2.13e+06 | 1.062 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.45e+06 | 3.33e+06 | 1.035 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 5.7e+06 | 5.67e+06 | 1.005 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.15e+07 | 1.03e+07 | 1.118 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 2.539e+05 | 2.514e+05 | 1.01 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 2.668e+05 | 2.642e+05 | 1.01 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.28e+07 | 2.83e+06 | 4.527 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 1.697e+05 | 5.098e+04 | 3.33 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.55e+06 | 3.904e+05 | 3.964 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 2.607e+05 | 2.836e+05 | 0.9194 |
| fs.rename | fs.sd.rename |  | 2.21e+06 | 1.43e+06 | 1.541 |
| fs.unlink | fs.sd.delete |  | 1.06e+07 | 1.15e+06 | 9.185 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 3.14e+06 | 9.083e+05 | 3.452 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.06e+06 | 3.709e+04 | 55.51 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.033e+04 | 5041 | 2.049 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 385.5 | 377.2 | 1.022 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 14.71 | 13.27 | 1.109 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 5.616e+04 | 5.162e+04 | 1.088 |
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
| cpu | dependent_add |  | median_ns 1.003 | 1.011 |  |
| cpu | dependent_imul64 |  | median_ns 2.003 | 2.042 |  |
| cpu | div64 |  | median_ns 7.012 | 7.018 |  |
| cpu | add_adc_chain |  | median_ns 3.005 | 3.006 |  |
| cpu | pushf_popf |  | median_ns 29.84 | 32.01 |  |
| cpu | branch_random |  | median_ns 4.017 | 4.026 |  |
| cpu | crc32_sse42 |  | median_ns 0.3901 | 0.7086 | gb_per_s=2.564 |
| cpu | aesenc_latency |  | median_ns 4.007 | 4.015 |  |
| cpu | pclmulqdq_latency |  | median_ns 4.007 | 4.591 |  |
| cpu | sha256rnds2_latency |  | median_ns 16.03 | 16.03 |  |
| cpu | popcnt |  | median_ns 5.447 | 5.518 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09391 | 0.09413 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 184 | 184.1 |  |
| cpu | x87_fsqrt |  | median_ns 191.5 | 191.6 |  |
| cpu | x87_fsin |  | median_ns 1517 | 1518 |  |
| cpu | cpuid_leaf0 |  | median_ns 75.67 | 93.53 |  |
| cpu | rdtsc |  | median_ns 25.44 | 28.69 |  |
| cpu | lock_add |  | median_ns 14.71 | 15.06 |  |
| cpu | mfence |  | median_ns 7.262 | 7.627 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1898 | 0.2184 | gb_per_s=5.268 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1612 | 0.2014 | gb_per_s=6.204 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1923 | 0.1927 | gb_per_s=5.199 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.08809 | 0.1178 | gb_per_s=11.35 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.02867 | 0.02903 | gb_per_s=34.88 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1906 | 0.2324 | gb_per_s=5.247 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1769 | 0.1949 | gb_per_s=5.653 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1926 | 0.1928 | gb_per_s=5.193 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1856 | 0.1879 | gb_per_s=5.387 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.03058 | 0.03077 | gb_per_s=32.7 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1902 | 0.1906 | gb_per_s=5.257 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1767 | 0.1769 | gb_per_s=5.661 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.1924 | 0.1929 | gb_per_s=5.197 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.1416 | 0.1444 | gb_per_s=7.062 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.071 | 0.07228 | gb_per_s=14.08 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.2023 | 0.2027 | gb_per_s=4.944 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.2058 | 0.2145 | gb_per_s=4.86 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4352 | 0.4367 | gb_per_s=2.298 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.122 | 0.1266 | gb_per_s=8.199 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.06502 | 0.06569 | gb_per_s=15.38 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.236 | 0.2569 | gb_per_s=4.237 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.2036 | 0.2045 | gb_per_s=4.911 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.4349 | 0.4617 | gb_per_s=2.3 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.1124 | 0.1127 | gb_per_s=8.9 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.06485 | 0.09199 | gb_per_s=15.42 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2355 | 0.239 | gb_per_s=4.246 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.2023 | 0.2023 | gb_per_s=4.944 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.4351 | 0.4355 | gb_per_s=2.298 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.1092 | 0.1131 | gb_per_s=9.159 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.06328 | 0.06387 | gb_per_s=15.8 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.04 | 12.05 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 20.36 | 20.36 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 21.63 | 22.38 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 139.4 | 141.4 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 252.2 | 252.4 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 280.3 | 280.4 |  |
| memory | load_crossing_page |  | median_ns 113.5 | 114.6 |  |
| memory | load_aligned_strided |  | median_ns 100.2 | 100.9 |  |
| memory | load16_crossing_line |  | median_ns 7.369 | 8.984 |  |
| memory | push_pop_pair2 |  | median_ns 8.261 | 8.376 |  |
| memory | mmap_munmap_64k |  | median_ns 7.83e+04 | 8.253e+04 |  |
| memory | mprotect_64k |  | median_ns 9.802e+04 | 1.006e+05 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 97.81 | 98.35 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 97.47 | 98.28 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3638 | 0.3736 | gb_per_s=2.749 |
| memory | lock_xadd |  | median_ns 14.93 | 15.03 |  |
| memory | lock_cmpxchg |  | median_ns 22.39 | 22.39 |  |
| memory | xchg_mem |  | median_ns 14.78 | 14.78 |  |
| jit | first_call |  | median_ns 4.928e+04 | 6.772e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 165 | 243 |  |
| jit | indirect_call_256 |  | median_ns 597.7 | 603.6 |  |
| jit | indirect_call_same |  | median_ns 17.05 | 19.14 |  |
| jit | first_call_4000_instructions |  | median_ns 1730 | 1988 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 1.01e+05 | 1.081e+05 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 69.12 | 104 |  |
| jit | mprotect_patch_cycle |  | median_ns 7.553e+04 | 9.081e+04 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 13.47 | 20.83 |  |
| syscalls | getpid |  | median_ns 1457 | 1462 |  |
| syscalls | gettid |  | median_ns 1459 | 1471 |  |
| syscalls | getuid |  | median_ns 1458 | 1458 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 192.7 | 194.9 |  |
| syscalls | clock_gettime_realtime |  | median_ns 191.6 | 208.6 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 1713 | 1713 |  |
| syscalls | gettimeofday |  | median_ns 156.4 | 156.5 |  |
| syscalls | sched_yield |  | median_ns 1670 | 1671 |  |
| syscalls | sigprocmask |  | median_ns 1633 | 1634 |  |
| syscalls | futex_wake_nobody |  | median_ns 1722 | 1723 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 1656 | 3479 |  |
| syscalls | write_dev_null_1 |  | median_ns 1500 | 1501 |  |
| syscalls | write_dev_null_64k |  | median_ns 1500 | 1519 |  |
| syscalls | read_dev_zero_1 |  | median_ns 2382 | 2383 |  |
| syscalls | read_dev_zero_64k |  | median_ns 3999 | 4028 |  |
| syscalls | fstat |  | median_ns 3881 | 3886 |  |
| syscalls | stat_etc_passwd |  | median_ns 7.723e+04 | 7.76e+04 |  |
| syscalls | stat_missing |  | median_ns 1.59e+06 | 1.67e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 9741 | 9778 |  |
| syscalls | open_close_etc_passwd |  | median_ns 5.904e+04 | 5.95e+04 |  |
| syscalls | getcwd |  | median_ns 2070 | 2072 |  |
| syscalls | poll_ready |  | median_ns 2047 | 2047 |  |
| syscalls | select_ready |  | median_ns 2602 | 2614 |  |
| syscalls | epoll_wait_ready |  | median_ns 2010 | 2037 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.16e+04 | 1.162e+04 |  |
| syscalls | brk_query |  | median_ns 3040 | 3050 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 6.654e+04 | 6.824e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 6.463e+04 | 6.477e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.033e+04 | 2.374e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 6.746e+04 | 6.894e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 6.84e+04 | 6.997e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.463e+04 | 2.524e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 2336 | 2432 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 5.616e+04 | 5.702e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.01e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.06e+06 | 2.65e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.62e+07 | 1.78e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 8.3e+07 | 8.71e+07 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 8.49e+07 | 8.55e+07 |  |
| threads | tso_cost |  |  |  | ratio=1.004 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.03e+07 | 6.03e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.02e+07 | 6.03e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.02e+07 | 6.48e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 7.91e+07 | 1.01e+08 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 428 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 385.5 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 32.84 | 32.89 | gb_per_s=0.2436 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 33.2 | 33.28 | gb_per_s=0.241 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 23.18 | 23.27 | gb_per_s=0.3451 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 39.25 | 39.29 | gb_per_s=0.2038 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 29.24 | 29.39 | gb_per_s=0.2736 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 30.03 | 30.88 | gb_per_s=0.5328 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 33.11 | 33.14 | gb_per_s=0.4832 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 22.08 | 22.47 | gb_per_s=0.7248 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 37.83 | 37.85 | gb_per_s=0.423 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 29.32 | 29.45 | gb_per_s=0.5456 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 30.07 | 30.08 | gb_per_s=1.064 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 30.65 | 30.67 | gb_per_s=1.044 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 22.05 | 22.08 | gb_per_s=1.451 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 47.06 | 47.1 | gb_per_s=0.68 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 44.67 | 44.7 | gb_per_s=0.7164 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 43.16 | 43.49 | gb_per_s=1.483 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 43.22 | 43.41 | gb_per_s=1.481 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 35.41 | 35.64 | gb_per_s=1.807 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 68.59 | 68.6 | gb_per_s=0.9331 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 44.71 | 44.96 | gb_per_s=1.432 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 83.77 | 83.94 | gb_per_s=1.528 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 102.7 | 103.6 | gb_per_s=1.246 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 44.83 | 44.96 | gb_per_s=2.855 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 114 | 114 | gb_per_s=1.123 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 79.03 | 79.26 | gb_per_s=1.62 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 112.5 | 114.2 | gb_per_s=2.275 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 135.8 | 137.6 | gb_per_s=1.884 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 66.13 | 67.11 | gb_per_s=3.871 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 182.5 | 182.6 | gb_per_s=1.403 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 104.9 | 105.5 | gb_per_s=2.44 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 377.8 | 391.9 | gb_per_s=2.71 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 395.8 | 407 | gb_per_s=2.587 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 217.6 | 218.2 | gb_per_s=4.706 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 632.7 | 632.8 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 295.2 | 295.8 | gb_per_s=3.469 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1287 | 1351 | gb_per_s=3.182 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1367 | 1422 | gb_per_s=2.996 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 239.3 | 239.7 | gb_per_s=17.12 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2351 | 2352 | gb_per_s=1.742 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 921.2 | 929.3 | gb_per_s=4.447 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 5744 | 5798 | gb_per_s=2.852 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5465 | 5619 | gb_per_s=2.998 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 724.8 | 726.9 | gb_per_s=22.6 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9905 | 9910 | gb_per_s=1.654 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3458 | 3465 | gb_per_s=4.738 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.374e+04 | 2.381e+04 | gb_per_s=2.76 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.241e+04 | 2.322e+04 | gb_per_s=2.924 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 2633 | 2644 | gb_per_s=24.89 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.048e+04 | 4.05e+04 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.378e+04 | 1.391e+04 | gb_per_s=4.757 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.607e+04 | 9.644e+04 | gb_per_s=2.729 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.83e+04 | 9.226e+04 | gb_per_s=2.969 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 1.431e+04 | 1.94e+04 | gb_per_s=18.31 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.622e+05 | 1.622e+05 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.62e+04 | 5.643e+04 | gb_per_s=4.664 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.833e+05 | 3.853e+05 | gb_per_s=2.736 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.51e+05 | 3.569e+05 | gb_per_s=2.988 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 7.105e+04 | 7.152e+04 | gb_per_s=14.76 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.48e+05 | 6.482e+05 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.23e+05 | 2.234e+05 | gb_per_s=4.701 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.52e+06 | 1.56e+06 | gb_per_s=2.753 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.51e+06 | 1.56e+06 | gb_per_s=2.78 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 2.697e+05 | 2.715e+05 | gb_per_s=15.55 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.59e+06 | 2.59e+06 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.985e+05 | 1e+06 | gb_per_s=4.201 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.1e+06 | 6.12e+06 | gb_per_s=2.749 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 5.96e+06 | 6.18e+06 | gb_per_s=2.817 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 1.07e+06 | 1.09e+06 | gb_per_s=15.7 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 4.01e+06 | 4.01e+06 | gb_per_s=4.184 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.43e+07 | 2.44e+07 | gb_per_s=2.757 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.35e+07 | 2.36e+07 | gb_per_s=2.86 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 4.26e+06 | 4.26e+06 | gb_per_s=15.76 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.15e+07 | 4.15e+07 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.6e+07 | 1.6e+07 | gb_per_s=4.187 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 34.42 | 34.51 | gb_per_s=0.2324 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 33.68 | 34.61 | gb_per_s=0.2376 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 22.64 | 22.91 | gb_per_s=0.3533 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 39.36 | 39.37 | gb_per_s=0.2032 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 29.59 | 29.65 | gb_per_s=0.2703 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 31.14 | 31.19 | gb_per_s=0.5138 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 33.72 | 33.78 | gb_per_s=0.4745 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 21.31 | 21.4 | gb_per_s=0.751 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 37.94 | 38.01 | gb_per_s=0.4217 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 29.73 | 29.74 | gb_per_s=0.5381 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 31.23 | 31.25 | gb_per_s=1.025 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 30.15 | 30.26 | gb_per_s=1.061 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 21.38 | 21.47 | gb_per_s=1.497 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 48.19 | 48.38 | gb_per_s=0.664 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 43.88 | 43.96 | gb_per_s=0.7293 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 44.56 | 45.22 | gb_per_s=1.436 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 42.93 | 43.74 | gb_per_s=1.491 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 35.42 | 35.51 | gb_per_s=1.807 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 71.62 | 71.67 | gb_per_s=0.8935 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 79.37 | 79.66 | gb_per_s=0.8063 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 102.2 | 104 | gb_per_s=1.252 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 102.7 | 102.7 | gb_per_s=1.246 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 44.74 | 44.79 | gb_per_s=2.861 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 119.1 | 119.1 | gb_per_s=1.075 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 93.42 | 93.63 | gb_per_s=1.37 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 152 | 153.4 | gb_per_s=1.684 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 150.1 | 151.2 | gb_per_s=1.705 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 76.71 | 76.81 | gb_per_s=3.337 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 216.6 | 216.7 | gb_per_s=1.182 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 116.6 | 116.8 | gb_per_s=2.196 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 430.3 | 449.7 | gb_per_s=2.38 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 417.8 | 430 | gb_per_s=2.451 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 229 | 231.7 | gb_per_s=4.472 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 670.3 | 670.8 | gb_per_s=1.528 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 310.5 | 310.6 | gb_per_s=3.298 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1720 | 1741 | gb_per_s=2.381 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1551 | 1571 | gb_per_s=2.641 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 257 | 257.6 | gb_per_s=15.94 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2643 | 2644 | gb_per_s=1.55 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 909.6 | 911.8 | gb_per_s=4.503 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6729 | 6740 | gb_per_s=2.435 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5684 | 5819 | gb_per_s=2.882 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 738.8 | 739.5 | gb_per_s=22.18 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.071e+04 | 1.072e+04 | gb_per_s=1.53 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3492 | 3500 | gb_per_s=4.692 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.68e+04 | 2.69e+04 | gb_per_s=2.446 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.244e+04 | 2.272e+04 | gb_per_s=2.92 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 2657 | 2660 | gb_per_s=24.66 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.309e+04 | 4.31e+04 | gb_per_s=1.521 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.387e+04 | 1.392e+04 | gb_per_s=4.723 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.064e+05 | 1.068e+05 | gb_per_s=2.464 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.722e+04 | 8.762e+04 | gb_per_s=3.006 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 1.413e+04 | 1.521e+04 | gb_per_s=18.56 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.722e+05 | 1.723e+05 | gb_per_s=1.522 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.627e+04 | 5.657e+04 | gb_per_s=4.658 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.266e+05 | 4.304e+05 | gb_per_s=2.458 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.431e+05 | 3.578e+05 | gb_per_s=3.056 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 6.504e+04 | 7.169e+04 | gb_per_s=16.12 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.87e+05 | 6.873e+05 | gb_per_s=1.526 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.23e+05 | 2.247e+05 | gb_per_s=4.703 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.69e+06 | 1.69e+06 | gb_per_s=2.479 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.47e+06 | 1.49e+06 | gb_per_s=2.855 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 2.705e+05 | 2.766e+05 | gb_per_s=15.5 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.75e+06 | 2.75e+06 | gb_per_s=1.528 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.987e+05 | 9.991e+05 | gb_per_s=4.2 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.25e+06 | 6.3e+06 | gb_per_s=2.684 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 5.96e+06 | 6.17e+06 | gb_per_s=2.816 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 1.06e+06 | 1.06e+06 | gb_per_s=15.8 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.527 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.99e+06 | 4.01e+06 | gb_per_s=4.2 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.5e+07 | 2.5e+07 | gb_per_s=2.684 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.39e+07 | 2.46e+07 | gb_per_s=2.806 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 4.26e+06 | 4.26e+06 | gb_per_s=15.76 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.4e+07 | 4.4e+07 | gb_per_s=1.527 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.6e+07 | 1.61e+07 | gb_per_s=4.184 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.58e+06 | 2.14e+06 | mb_per_s=2.471, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.68e+06 | 2.25e+06 | mb_per_s=9.304, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.7e+06 | 2.51e+06 | mb_per_s=35.17, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 2.2e+06 | 2.85e+06 | mb_per_s=60.37, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.71e+06 | 3.35e+06 | mb_per_s=92.43, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 3.32e+06 | 4.06e+06 | mb_per_s=150.7, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 4.73e+06 | 5.37e+06 | mb_per_s=216.8, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 7.41e+06 | 8.27e+06 | mb_per_s=260.7, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.27e+07 | 1.83e+07 | mb_per_s=313.5, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.6e+07 | 2.63e+07 | mb_per_s=317.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 4.141e+04 | 1.848e+05 | mb_per_s=57.77, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.496e+05 | 2.948e+05 | mb_per_s=120.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 2.352e+05 | 4.567e+05 | mb_per_s=238.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 3.357e+05 | 5.501e+05 | mb_per_s=352.8, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 5.774e+05 | 8.62e+05 | mb_per_s=424, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 9.91e+05 | 1.38e+06 | mb_per_s=504.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.23e+06 | 2.71e+06 | mb_per_s=467.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.26e+06 | 2.7e+06 | mb_per_s=462.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.45e+06 | 3.81e+06 | mb_per_s=609.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.7e+06 | 6.7e+06 | mb_per_s=728.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.15e+07 | 1.3e+07 | mb_per_s=719.4, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 2.539e+05 | 4.848e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 2.668e+05 | 5.558e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 114.1 |  | mb_per_s=3.16e+04 |
| fs | create_write_4k_close |  | median_ns 1.28e+07 | 1.38e+07 |  |
| fs | stat_hit |  | median_ns 1.697e+05 | 3.742e+05 |  |
| fs | stat_miss |  | median_ns 1.55e+06 | 2.09e+06 |  |
| fs | open_read_4k_close |  | median_ns 2.607e+05 | 5.564e+05 |  |
| fs | rename |  | median_ns 2.21e+06 | 2.73e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.38e+07 | 2.53e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.76e+06 | 4.51e+06 |  |
| fs | chmod |  | median_ns 1.43e+06 | 1.92e+06 |  |
| fs | link_unlink |  | median_ns 3.35e+06 | 4.03e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 3.14e+06 | 3.91e+06 |  |
| fs | unlink |  | median_ns 1.06e+07 | 1.14e+07 |  |
| fs | readdir |  | median_ns 3.93e+06 | 7.01e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 4.563e+04 | 1.295e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.02e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.774e+05 | 5.452e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.54e+06 | 2.03e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.85e+05 | 5.545e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.53e+06 | 1.95e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.54e+06 | 4.26e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.17e+07 | 1.32e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 4.397e+04 | 1.24e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.53e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.12e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.271e+05 | 1.17e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.55e+06 | 2.03e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 4.369e+05 | 1.04e+06 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.56e+06 | 2.11e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.98e+06 | 4.69e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.19e+07 | 1.49e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 4.576e+04 | 1.095e+05 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.02e+07 |  |  |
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
| risky | lock_add_aligned32 |  | median_ns 14.56 | 76.7 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 14.81 | 23.23 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 1247 | 1248 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 1.039e+04 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 29.62 | 86.78 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 16.38 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 16.96 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 54.79 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 32.22 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 108.8 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 29.48 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 7.329 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.3419 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 9.612 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 20.59 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 66.74 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 9.482 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 49.06 |  | status=exit 0 |
| workloads | find_usr |  | seconds 23.77 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 14.1 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 29.9 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.4928 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 66.68 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 73.3 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.4089 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
