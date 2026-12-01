# Performance run 2026-12-01-perf4b

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0def4b, w1796075764.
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
| cpu.dependent_add | cpu.dependent_add |  | 1.002 | 1.002 | 1.001 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1612 | 0.0939 | 1.717 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1626 | 0.09391 | 1.731 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1623 | 0.09394 | 1.728 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1918 | 0.09629 | 1.992 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.1912 | 0.09471 | 2.019 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1886 | 0.09398 | 2.007 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.05 | 4.006 | 3.007 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 20.15 | 11.58 | 1.74 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 22.55 | 15.67 | 1.439 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 146.4 | 39.85 | 3.674 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 250.2 | 168.3 | 1.487 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 279.9 | 198.9 | 1.407 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.0877 | 0.06372 | 1.376 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1866 | 0.08142 | 2.292 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.1426 | 0.1168 | 1.221 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.1228 | 0.1186 | 1.036 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.1135 | 0.1085 | 1.046 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.1097 | 0.1058 | 1.037 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 33.1 | 4.007 | 8.26 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 29.84 | 3.342 | 8.927 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 29.9 | 3.339 | 8.955 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 43.49 | 6.83 | 6.367 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 82.92 | 9.684 | 8.562 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 112.8 | 20.04 | 5.632 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 377.7 | 79 | 4.781 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1340 | 308.5 | 4.344 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 5973 | 1105 | 5.407 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.462e+04 | 4169 | 5.906 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.816e+04 | 2.455e+04 | 3.999 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.982e+05 | 1.23e+05 | 3.238 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.6e+06 | 4.596e+05 | 3.474 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.07e+06 | 1.79e+06 | 3.403 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.43e+07 | 7.15e+06 | 3.393 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 32.67 | 4.007 | 8.154 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 29.85 | 3.339 | 8.939 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 29.87 | 3.382 | 8.833 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 42.51 | 5.722 | 7.43 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 91.49 | 12.04 | 7.6 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 139.6 | 22.18 | 6.293 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 427.4 | 93.28 | 4.582 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1654 | 358.4 | 4.614 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6507 | 1356 | 4.8 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.6e+04 | 5186 | 5.013 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.034e+05 | 3.018e+04 | 3.427 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.144e+05 | 1.276e+05 | 3.248 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.66e+06 | 4.916e+05 | 3.373 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.31e+06 | 1.92e+06 | 3.293 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.53e+07 | 7.63e+06 | 3.315 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 32.01 | 11.98 | 2.672 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 32.03 | 12.36 | 2.591 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 29.7 | 13.96 | 2.127 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 43.37 | 15.14 | 2.864 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 103.8 | 23.53 | 4.411 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 136 | 20.98 | 6.483 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 404.3 | 93.47 | 4.325 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1379 | 380.5 | 3.625 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5304 | 1536 | 3.453 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.137e+04 | 6265 | 3.411 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.84e+04 | 3.641e+04 | 2.428 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.405e+05 | 1.449e+05 | 2.349 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.51e+06 | 5.827e+05 | 2.585 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 5.9e+06 | 2.33e+06 | 2.538 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.37e+07 | 9.3e+06 | 2.548 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 32.24 | 11.98 | 2.691 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 32.91 | 11.72 | 2.808 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 29.87 | 14.23 | 2.098 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 43.12 | 17.24 | 2.501 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 89.64 | 23.04 | 3.891 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 146.6 | 22.81 | 6.426 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 418.1 | 95.92 | 4.358 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1639 | 384 | 4.268 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5704 | 1544 | 3.695 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.243e+04 | 6279 | 3.573 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.841e+04 | 3.641e+04 | 2.428 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.554e+05 | 1.449e+05 | 2.453 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.5e+06 | 5.832e+05 | 2.576 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 6.04e+06 | 2.33e+06 | 2.595 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.36e+07 | 9.29e+06 | 2.542 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 25.05 | 3.094 | 8.098 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 20.87 | 4.007 | 5.208 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 20.95 | 6.01 | 3.486 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 34.16 | 6.012 | 5.682 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 43.55 | 7.013 | 6.21 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 62.32 | 9.02 | 6.909 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 199.5 | 33.02 | 6.043 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 242.4 | 129 | 1.879 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 730.8 | 518.2 | 1.41 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 2650 | 2082 | 1.273 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 1.322e+04 | 8328 | 1.587 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 7.035e+04 | 5.745e+04 | 1.225 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 2.739e+05 | 2.549e+05 | 1.074 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 1.07e+06 | 1.05e+06 | 1.024 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 4.25e+06 | 4.22e+06 | 1.006 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 23.02 | 3.166 | 7.269 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 20.34 | 4.007 | 5.076 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 20.24 | 3.506 | 5.773 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 34.22 | 8.076 | 4.237 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 42.53 | 9.767 | 4.354 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 71.73 | 12.05 | 5.953 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 207.9 | 35.07 | 5.927 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 256.1 | 133.2 | 1.922 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 746.2 | 522 | 1.43 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 2690 | 2086 | 1.289 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 1.357e+04 | 8332 | 1.629 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 7.053e+04 | 5.712e+04 | 1.235 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 2.703e+05 | 2.544e+05 | 1.063 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 1.07e+06 | 1.05e+06 | 1.02 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 4.26e+06 | 4.22e+06 | 1.01 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 38.33 | 5.009 | 7.652 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 37.13 | 4.827 | 7.692 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 46.6 | 5.74 | 8.118 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 68.75 | 9.578 | 7.178 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 112.9 | 17.09 | 6.609 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 182.8 | 22.93 | 7.97 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 632.1 | 83.42 | 7.577 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2351 | 312.6 | 7.521 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9947 | 1227 | 8.11 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.045e+04 | 6262 | 6.46 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.621e+05 | 3.476e+04 | 4.663 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.483e+05 | 1.563e+05 | 4.147 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.59e+06 | 6.242e+05 | 4.153 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.308 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.15e+07 | 9.56e+06 | 4.337 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 38.32 | 5.009 | 7.651 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 37.19 | 5.148 | 7.224 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 48.08 | 6.162 | 7.802 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 71.28 | 10.52 | 6.776 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 117.7 | 19.07 | 6.169 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 212.1 | 29.75 | 7.13 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 668.3 | 100.5 | 6.653 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2640 | 412.5 | 6.399 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.074e+04 | 1626 | 6.601 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.305e+04 | 9170 | 4.695 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.718e+05 | 3.654e+04 | 4.701 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.872e+05 | 1.587e+05 | 4.33 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.75e+06 | 6.457e+05 | 4.254 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.259 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.39e+07 | 1.03e+07 | 4.25 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 27.53 | 5.62 | 4.898 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 27.54 | 5.619 | 4.9 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 42.77 | 8.234 | 5.194 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 42.78 | 10.11 | 4.233 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 78.23 | 12.99 | 6.021 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 101.4 | 19.84 | 5.112 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 287.8 | 67.15 | 4.286 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 875.6 | 261.4 | 3.35 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3285 | 1062 | 3.093 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.305e+04 | 4159 | 3.138 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.248e+04 | 1.655e+04 | 3.171 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.1e+05 | 7.628e+04 | 2.753 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.492e+05 | 3.19e+05 | 2.976 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 3.79e+06 | 1.23e+06 | 3.087 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.51e+07 | 4.96e+06 | 3.053 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 28.31 | 5.706 | 4.962 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 28.3 | 5.737 | 4.933 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 43.23 | 8.423 | 5.132 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 79.62 | 11.26 | 7.068 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 93.65 | 14.36 | 6.52 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 114.2 | 21.12 | 5.407 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 302.6 | 68.87 | 4.393 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 865.5 | 261.3 | 3.312 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3319 | 1064 | 3.119 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.31e+04 | 4157 | 3.15 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.251e+04 | 1.653e+04 | 3.176 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.103e+05 | 7.829e+04 | 2.687 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.496e+05 | 3.206e+05 | 2.962 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.79e+06 | 1.22e+06 | 3.092 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.51e+07 | 4.93e+06 | 3.067 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.57e+06 | 9.237e+05 | 1.702 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.71e+06 | 1.44e+06 | 1.187 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.67e+06 | 1.01e+06 | 1.662 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 2.13e+06 | 1.53e+06 | 1.389 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.42e+06 | 1.85e+06 | 1.309 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 2.87e+06 | 2.6e+06 | 1.102 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 4.19e+06 | 3.89e+06 | 1.077 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 6.87e+06 | 6.43e+06 | 1.069 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.24e+07 | 1.15e+07 | 1.083 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.63e+07 | 2.18e+07 | 1.21 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 5.12e+04 | 3.395e+04 | 1.508 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 1.6e+05 | 1.441e+05 | 1.111 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 2.459e+05 | 2.231e+05 | 1.102 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 3.414e+05 | 3.272e+05 | 1.043 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 5.657e+05 | 5.615e+05 | 1.008 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 9.824e+05 | 9.648e+05 | 1.018 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.19e+06 | 2.13e+06 | 1.03 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.17e+06 | 2.13e+06 | 1.023 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.33e+06 | 3.33e+06 | 1 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 5.71e+06 | 5.67e+06 | 1.006 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.16e+07 | 1.03e+07 | 1.131 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 2.653e+05 | 2.514e+05 | 1.055 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 2.78e+05 | 2.642e+05 | 1.052 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.26e+07 | 2.83e+06 | 4.459 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 1.584e+05 | 5.098e+04 | 3.108 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.54e+06 | 3.904e+05 | 3.95 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 4.994e+05 | 2.836e+05 | 1.761 |
| fs.rename | fs.sd.rename |  | 2.24e+06 | 1.43e+06 | 1.564 |
| fs.unlink | fs.sd.delete |  | 1.02e+07 | 1.15e+06 | 8.899 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 3.04e+06 | 9.083e+05 | 3.347 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.01e+06 | 3.709e+04 | 54.27 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.511e+04 | 5041 | 2.998 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 385.4 | 377.2 | 1.022 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 14.74 | 13.27 | 1.111 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 6.448e+04 | 5.162e+04 | 1.249 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 1000000} | 1.01e+06 | 1e+06 | 1.013 |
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
| cpu | dependent_add |  | median_ns 1.002 | 1.022 |  |
| cpu | dependent_imul64 |  | median_ns 2.005 | 2.051 |  |
| cpu | div64 |  | median_ns 7.032 | 7.851 |  |
| cpu | add_adc_chain |  | median_ns 3.007 | 3.009 |  |
| cpu | pushf_popf |  | median_ns 29.88 | 31.91 |  |
| cpu | branch_random |  | median_ns 4.028 | 4.045 |  |
| cpu | crc32_sse42 |  | median_ns 0.3982 | 0.7191 | gb_per_s=2.511 |
| cpu | aesenc_latency |  | median_ns 4.015 | 4.024 |  |
| cpu | pclmulqdq_latency |  | median_ns 4.015 | 4.462 |  |
| cpu | sha256rnds2_latency |  | median_ns 16.04 | 16.05 |  |
| cpu | popcnt |  | median_ns 5.509 | 5.599 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09416 | 0.09476 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 172.1 | 172.2 |  |
| cpu | x87_fsqrt |  | median_ns 186.4 | 186.6 |  |
| cpu | x87_fsin |  | median_ns 1510 | 1511 |  |
| cpu | cpuid_leaf0 |  | median_ns 76.01 | 92.84 |  |
| cpu | rdtsc |  | median_ns 25.48 | 28.57 |  |
| cpu | lock_add |  | median_ns 14.74 | 15.04 |  |
| cpu | mfence |  | median_ns 7.27 | 7.608 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1752 | 0.2079 | gb_per_s=5.706 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1612 | 0.1874 | gb_per_s=6.204 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1926 | 0.1934 | gb_per_s=5.193 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.0877 | 0.1131 | gb_per_s=11.4 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.02938 | 0.02986 | gb_per_s=34.04 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1759 | 0.1917 | gb_per_s=5.684 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1626 | 0.1787 | gb_per_s=6.151 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1925 | 0.193 | gb_per_s=5.194 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1866 | 0.1889 | gb_per_s=5.358 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.03262 | 0.03268 | gb_per_s=30.65 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1754 | 0.19 | gb_per_s=5.701 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1623 | 0.1769 | gb_per_s=6.16 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.1926 | 0.1934 | gb_per_s=5.193 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.1426 | 0.145 | gb_per_s=7.012 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.06938 | 0.07492 | gb_per_s=14.41 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.1879 | 0.2035 | gb_per_s=5.321 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1918 | 0.1933 | gb_per_s=5.214 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4248 | 0.4355 | gb_per_s=2.354 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.1228 | 0.1271 | gb_per_s=8.142 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.06548 | 0.06636 | gb_per_s=15.27 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.2562 | 0.2766 | gb_per_s=3.903 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.1912 | 0.1951 | gb_per_s=5.229 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.4349 | 0.4592 | gb_per_s=2.3 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.1135 | 0.1261 | gb_per_s=8.81 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.06404 | 0.08477 | gb_per_s=15.62 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2551 | 0.2554 | gb_per_s=3.919 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1886 | 0.1975 | gb_per_s=5.302 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.436 | 0.4367 | gb_per_s=2.294 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.1097 | 0.1125 | gb_per_s=9.114 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.06339 | 0.06428 | gb_per_s=15.78 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.05 | 12.06 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 20.15 | 20.17 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 22.55 | 22.61 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 146.4 | 150.6 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 250.2 | 250.6 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 279.9 | 280.1 |  |
| memory | load_crossing_page |  | median_ns 113.4 | 114.8 |  |
| memory | load_aligned_strided |  | median_ns 99.18 | 99.79 |  |
| memory | load16_crossing_line |  | median_ns 6.562 | 10.71 |  |
| memory | push_pop_pair2 |  | median_ns 8.261 | 8.354 |  |
| memory | mmap_munmap_64k |  | median_ns 8.976e+04 | 9.264e+04 |  |
| memory | mprotect_64k |  | median_ns 1.021e+05 | 1.043e+05 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 100.7 | 102.5 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 98.92 | 99.84 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3631 | 0.3888 | gb_per_s=2.754 |
| memory | lock_xadd |  | median_ns 14.78 | 14.9 |  |
| memory | lock_cmpxchg |  | median_ns 22.45 | 22.49 |  |
| memory | xchg_mem |  | median_ns 14.78 | 14.79 |  |
| jit | first_call |  | median_ns 4.454e+04 | 6.589e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 402 | 464 |  |
| jit | indirect_call_256 |  | median_ns 524.4 | 532.9 |  |
| jit | indirect_call_same |  | median_ns 13.16 | 13.36 |  |
| jit | first_call_4000_instructions |  | median_ns 1526 | 1674 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 9.327e+04 | 1.043e+05 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 103.4 | 169.4 |  |
| jit | mprotect_patch_cycle |  | median_ns 6.983e+04 | 8.094e+04 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 22.88 | 35.81 |  |
| syscalls | getpid |  | median_ns 1875 | 1887 |  |
| syscalls | gettid |  | median_ns 1879 | 1885 |  |
| syscalls | getuid |  | median_ns 1871 | 1874 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 7452 | 7476 |  |
| syscalls | clock_gettime_realtime |  | median_ns 7617 | 7632 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 2126 | 2129 |  |
| syscalls | gettimeofday |  | median_ns 7214 | 7218 |  |
| syscalls | sched_yield |  | median_ns 2089 | 2091 |  |
| syscalls | sigprocmask |  | median_ns 2044 | 2047 |  |
| syscalls | futex_wake_nobody |  | median_ns 2121 | 2121 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 2108 | 3844 |  |
| syscalls | write_dev_null_1 |  | median_ns 1912 | 1913 |  |
| syscalls | write_dev_null_64k |  | median_ns 1914 | 1932 |  |
| syscalls | read_dev_zero_1 |  | median_ns 2757 | 2761 |  |
| syscalls | read_dev_zero_64k |  | median_ns 4352 | 4378 |  |
| syscalls | fstat |  | median_ns 4224 | 4225 |  |
| syscalls | stat_etc_passwd |  | median_ns 1.503e+05 | 1.506e+05 |  |
| syscalls | stat_missing |  | median_ns 1.86e+06 | 1.89e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 1.077e+04 | 1.079e+04 |  |
| syscalls | open_close_etc_passwd |  | median_ns 1.325e+05 | 1.33e+05 |  |
| syscalls | getcwd |  | median_ns 2540 | 2542 |  |
| syscalls | poll_ready |  | median_ns 2419 | 2420 |  |
| syscalls | select_ready |  | median_ns 2879 | 2881 |  |
| syscalls | epoll_wait_ready |  | median_ns 2407 | 2413 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.256e+04 | 1.257e+04 |  |
| syscalls | brk_query |  | median_ns 3571 | 3595 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 7.684e+04 | 7.957e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 7.509e+04 | 7.535e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.511e+04 | 2.705e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 7.848e+04 | 8.094e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 7.951e+04 | 8.234e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.942e+04 | 2.948e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 1.066e+04 | 1.094e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 6.448e+04 | 6.653e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.02e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.01e+06 | 2.58e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.6e+07 | 1.68e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 1.46e+08 | 1.5e+08 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 1.4e+08 | 1.43e+08 |  |
| threads | tso_cost |  |  |  | ratio=1.005 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.04e+07 | 6.04e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.02e+07 | 6.43e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 8.15e+07 | 8.88e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 419.6 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 385.4 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 33.1 | 33.17 | gb_per_s=0.2417 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 32.01 | 32.12 | gb_per_s=0.25 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 25.05 | 25.06 | gb_per_s=0.3193 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 38.33 | 38.35 | gb_per_s=0.2087 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 27.53 | 27.56 | gb_per_s=0.2906 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 29.84 | 29.86 | gb_per_s=0.5363 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 32.03 | 32.07 | gb_per_s=0.4996 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 20.87 | 20.96 | gb_per_s=0.7668 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 37.13 | 37.19 | gb_per_s=0.4309 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 27.54 | 27.54 | gb_per_s=0.5811 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 29.9 | 29.93 | gb_per_s=1.07 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 29.7 | 29.85 | gb_per_s=1.077 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 20.95 | 21.28 | gb_per_s=1.528 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 46.6 | 46.63 | gb_per_s=0.6867 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 42.77 | 42.81 | gb_per_s=0.7482 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 43.49 | 43.79 | gb_per_s=1.472 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 43.37 | 43.65 | gb_per_s=1.476 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 34.16 | 34.23 | gb_per_s=1.874 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 68.75 | 68.78 | gb_per_s=0.931 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 42.78 | 42.83 | gb_per_s=1.496 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 82.92 | 82.99 | gb_per_s=1.544 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 103.8 | 103.9 | gb_per_s=1.233 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 43.55 | 43.56 | gb_per_s=2.939 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 112.9 | 113 | gb_per_s=1.134 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 78.23 | 78.42 | gb_per_s=1.636 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 112.8 | 113.4 | gb_per_s=2.269 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 136 | 136.8 | gb_per_s=1.882 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 62.32 | 62.64 | gb_per_s=4.108 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 182.8 | 184.5 | gb_per_s=1.401 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 101.4 | 101.5 | gb_per_s=2.525 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 377.7 | 383.9 | gb_per_s=2.711 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 404.3 | 415.8 | gb_per_s=2.533 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 199.5 | 204.5 | gb_per_s=5.133 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 632.1 | 632.9 | gb_per_s=1.62 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 287.8 | 295.7 | gb_per_s=3.558 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1340 | 1342 | gb_per_s=3.057 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1379 | 1442 | gb_per_s=2.97 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 242.4 | 244 | gb_per_s=16.9 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2351 | 2352 | gb_per_s=1.742 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 875.6 | 876.8 | gb_per_s=4.678 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 5973 | 6048 | gb_per_s=2.743 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5304 | 5947 | gb_per_s=3.089 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 730.8 | 734.8 | gb_per_s=22.42 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9947 | 9953 | gb_per_s=1.647 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3285 | 3290 | gb_per_s=4.988 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.462e+04 | 2.471e+04 | gb_per_s=2.662 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.137e+04 | 2.236e+04 | gb_per_s=3.066 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 2650 | 2682 | gb_per_s=24.73 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.045e+04 | 4.05e+04 | gb_per_s=1.62 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.305e+04 | 1.318e+04 | gb_per_s=5.021 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.816e+04 | 9.977e+04 | gb_per_s=2.67 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.84e+04 | 9.03e+04 | gb_per_s=2.965 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 1.322e+04 | 1.567e+04 | gb_per_s=19.83 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.621e+05 | 1.623e+05 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.248e+04 | 5.268e+04 | gb_per_s=4.995 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.982e+05 | 4.022e+05 | gb_per_s=2.634 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.405e+05 | 3.57e+05 | gb_per_s=3.079 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 7.035e+04 | 7.375e+04 | gb_per_s=14.9 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.483e+05 | 6.493e+05 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.1e+05 | 2.106e+05 | gb_per_s=4.994 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.6e+06 | 1.63e+06 | gb_per_s=2.627 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.51e+06 | 1.52e+06 | gb_per_s=2.785 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 2.739e+05 | 2.766e+05 | gb_per_s=15.31 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.59e+06 | 2.6e+06 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.492e+05 | 9.51e+05 | gb_per_s=4.419 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.07e+06 | 6.11e+06 | gb_per_s=2.762 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 5.9e+06 | 5.94e+06 | gb_per_s=2.842 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 1.07e+06 | 1.1e+06 | gb_per_s=15.68 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 3.79e+06 | 3.8e+06 | gb_per_s=4.432 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.43e+07 | 2.43e+07 | gb_per_s=2.765 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.37e+07 | 2.38e+07 | gb_per_s=2.832 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 4.25e+06 | 4.26e+06 | gb_per_s=15.8 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.15e+07 | 4.15e+07 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.51e+07 | 1.52e+07 | gb_per_s=4.435 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 32.67 | 33.34 | gb_per_s=0.2449 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 32.24 | 32.35 | gb_per_s=0.2481 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 23.02 | 23.08 | gb_per_s=0.3476 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 38.32 | 38.38 | gb_per_s=0.2088 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 28.31 | 28.33 | gb_per_s=0.2826 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 29.85 | 29.92 | gb_per_s=0.536 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 32.91 | 32.98 | gb_per_s=0.4862 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 20.34 | 20.54 | gb_per_s=0.7867 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 37.19 | 37.24 | gb_per_s=0.4303 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 28.3 | 28.31 | gb_per_s=0.5654 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 29.87 | 29.91 | gb_per_s=1.071 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 29.87 | 30.01 | gb_per_s=1.071 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 20.24 | 20.25 | gb_per_s=1.581 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 48.08 | 48.13 | gb_per_s=0.6656 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 43.23 | 43.25 | gb_per_s=0.7403 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 42.51 | 43.04 | gb_per_s=1.505 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 43.12 | 43.35 | gb_per_s=1.484 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 34.22 | 34.55 | gb_per_s=1.87 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 71.28 | 71.39 | gb_per_s=0.8978 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 79.62 | 79.78 | gb_per_s=0.8038 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 91.49 | 91.65 | gb_per_s=1.399 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 89.64 | 89.91 | gb_per_s=1.428 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 42.53 | 42.7 | gb_per_s=3.01 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 117.7 | 117.9 | gb_per_s=1.088 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 93.65 | 94.52 | gb_per_s=1.367 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 139.6 | 139.9 | gb_per_s=1.834 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 146.6 | 149.6 | gb_per_s=1.747 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 71.73 | 71.9 | gb_per_s=3.569 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 212.1 | 214.1 | gb_per_s=1.207 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 114.2 | 115.9 | gb_per_s=2.242 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 427.4 | 428.1 | gb_per_s=2.396 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 418.1 | 429.2 | gb_per_s=2.449 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 207.9 | 210.6 | gb_per_s=4.926 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 668.3 | 668.9 | gb_per_s=1.532 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 302.6 | 303.9 | gb_per_s=3.384 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1654 | 1657 | gb_per_s=2.477 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1639 | 1645 | gb_per_s=2.499 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 256.1 | 257.8 | gb_per_s=16 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2640 | 2643 | gb_per_s=1.552 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 865.5 | 867.1 | gb_per_s=4.733 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6507 | 6543 | gb_per_s=2.518 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5704 | 5740 | gb_per_s=2.872 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 746.2 | 751.2 | gb_per_s=21.96 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.074e+04 | 1.074e+04 | gb_per_s=1.526 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3319 | 3345 | gb_per_s=4.937 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.6e+04 | 2.606e+04 | gb_per_s=2.521 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.243e+04 | 2.293e+04 | gb_per_s=2.921 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 2690 | 2709 | gb_per_s=24.37 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.305e+04 | 4.306e+04 | gb_per_s=1.522 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.31e+04 | 1.313e+04 | gb_per_s=5.004 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.034e+05 | 1.046e+05 | gb_per_s=2.535 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.841e+04 | 8.904e+04 | gb_per_s=2.965 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 1.357e+04 | 1.711e+04 | gb_per_s=19.31 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.718e+05 | 1.72e+05 | gb_per_s=1.526 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.251e+04 | 5.268e+04 | gb_per_s=4.993 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.144e+05 | 4.216e+05 | gb_per_s=2.53 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.554e+05 | 3.629e+05 | gb_per_s=2.95 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 7.053e+04 | 7.297e+04 | gb_per_s=14.87 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.872e+05 | 6.877e+05 | gb_per_s=1.526 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.103e+05 | 2.11e+05 | gb_per_s=4.985 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.66e+06 | 1.68e+06 | gb_per_s=2.529 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.5e+06 | 1.52e+06 | gb_per_s=2.792 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 2.703e+05 | 2.775e+05 | gb_per_s=15.52 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.75e+06 | 2.75e+06 | gb_per_s=1.527 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.496e+05 | 9.521e+05 | gb_per_s=4.417 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.31e+06 | 6.32e+06 | gb_per_s=2.66 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 6.04e+06 | 6.08e+06 | gb_per_s=2.779 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 1.07e+06 | 1.09e+06 | gb_per_s=15.66 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.528 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.79e+06 | 3.79e+06 | gb_per_s=4.431 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.53e+07 | 2.54e+07 | gb_per_s=2.655 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.36e+07 | 2.42e+07 | gb_per_s=2.84 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 4.26e+06 | 4.27e+06 | gb_per_s=15.75 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.39e+07 | 4.39e+07 | gb_per_s=1.528 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.51e+07 | 1.51e+07 | gb_per_s=4.437 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.57e+06 | 2.14e+06 | mb_per_s=2.45, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.71e+06 | 2.32e+06 | mb_per_s=9.063, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.67e+06 | 2.42e+06 | mb_per_s=35.5, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 2.13e+06 | 2.66e+06 | mb_per_s=60.96, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.42e+06 | 3.17e+06 | mb_per_s=101.1, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 2.87e+06 | 3.48e+06 | mb_per_s=173.7, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 4.19e+06 | 4.92e+06 | mb_per_s=228.8, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 6.87e+06 | 7.89e+06 | mb_per_s=279.1, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.24e+07 | 1.3e+07 | mb_per_s=331.3, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.63e+07 | 2.69e+07 | mb_per_s=310, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 5.12e+04 | 1.958e+05 | mb_per_s=45.44, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.6e+05 | 3.032e+05 | mb_per_s=109.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 2.459e+05 | 4.345e+05 | mb_per_s=226.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 3.414e+05 | 5.501e+05 | mb_per_s=344.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 5.657e+05 | 8.193e+05 | mb_per_s=427.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 9.824e+05 | 1.44e+06 | mb_per_s=504.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.19e+06 | 2.87e+06 | mb_per_s=476.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.17e+06 | 2.4e+06 | mb_per_s=493.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.33e+06 | 3.45e+06 | mb_per_s=625.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.71e+06 | 6.41e+06 | mb_per_s=726, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.16e+07 | 1.24e+07 | mb_per_s=712.3, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 2.653e+05 | 4.836e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 2.78e+05 | 5.469e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 115.9 |  | mb_per_s=3.108e+04 |
| fs | create_write_4k_close |  | median_ns 1.26e+07 | 1.36e+07 |  |
| fs | stat_hit |  | median_ns 1.584e+05 | 2.822e+05 |  |
| fs | stat_miss |  | median_ns 1.54e+06 | 2.11e+06 |  |
| fs | open_read_4k_close |  | median_ns 4.994e+05 | 1.06e+06 |  |
| fs | rename |  | median_ns 2.24e+06 | 2.94e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.32e+07 | 2.46e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.58e+06 | 4.3e+06 |  |
| fs | chmod |  | median_ns 1.43e+06 | 2.01e+06 |  |
| fs | link_unlink |  | median_ns 3.27e+06 | 4.1e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 3.04e+06 | 3.76e+06 |  |
| fs | unlink |  | median_ns 1.02e+07 | 1.1e+07 |  |
| fs | readdir |  | median_ns 4.09e+06 | 9.02e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.203e+05 | 2.874e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.89e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 3.017e+05 | 6.592e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.54e+06 | 2.05e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.917e+05 | 5.728e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.53e+06 | 2.06e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.64e+06 | 3.6e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.16e+07 | 1.36e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.166e+05 | 2.573e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.63e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.12e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.584e+05 | 2.37e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.56e+06 | 2.16e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.516e+05 | 8.631e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.54e+06 | 2.21e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.04e+06 | 4.03e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.18e+07 | 1.5e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.169e+05 | 2.254e+05 |  |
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
| risky | lock_add_aligned32 |  | median_ns 15.4 | 148.8 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 15.48 | 33.65 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 1463 | 1463 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 1.308e+04 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 30.04 | 104.2 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 20.69 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 25.94 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 57.34 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 38.04 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 103.9 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 29.4 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 7.173 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.4101 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 9.352 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 20.46 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 65.02 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 9.356 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 48.79 |  | status=exit 0 |
| workloads | find_usr |  | seconds 23.37 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 13.97 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 30.99 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.5599 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 11.54 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 14.68 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.7198 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
