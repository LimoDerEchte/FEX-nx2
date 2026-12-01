# Performance run 2026-12-01-perf7

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0f240f, g6b0f2a22, w1796157099.
Records: 336 native, 380 guest, 21 workloads.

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
| cpu.dependent_add | cpu.dependent_add |  | 0.5929 | 1.002 | 0.5919 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.09547 | 0.0939 | 1.017 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1049 | 0.09391 | 1.117 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1048 | 0.09394 | 1.115 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1274 | 0.09629 | 1.323 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.1213 | 0.09471 | 1.281 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1208 | 0.09398 | 1.286 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 7.128 | 4.006 | 1.779 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 12.13 | 11.58 | 1.047 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 12.42 | 15.67 | 0.7929 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 87.09 | 39.85 | 2.185 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 206.1 | 168.3 | 1.225 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 230.3 | 198.9 | 1.158 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.05052 | 0.06372 | 0.7928 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1157 | 0.08142 | 1.42 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.08691 | 0.1168 | 0.744 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.08475 | 0.1186 | 0.7147 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.087 | 0.1085 | 0.8016 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.08837 | 0.1058 | 0.835 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 19.44 | 4.007 | 4.851 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 17.67 | 3.342 | 5.287 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 17.73 | 3.339 | 5.308 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 24.65 | 6.83 | 3.609 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 54.96 | 9.684 | 5.676 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 66.55 | 20.04 | 3.321 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 222.9 | 79 | 2.821 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 756.4 | 308.5 | 2.452 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 3377 | 1105 | 3.057 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 1.402e+04 | 4169 | 3.364 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 5.622e+04 | 2.455e+04 | 2.29 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 2.251e+05 | 1.23e+05 | 1.83 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 9.402e+05 | 4.596e+05 | 2.046 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 3.86e+06 | 1.79e+06 | 2.163 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 1.58e+07 | 7.15e+06 | 2.203 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 20.21 | 4.007 | 5.044 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 17.83 | 3.339 | 5.34 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 17.94 | 3.382 | 5.307 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 24.83 | 5.722 | 4.339 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 54.18 | 12.04 | 4.501 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 83.96 | 22.18 | 3.785 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 251.3 | 93.28 | 2.694 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 998.8 | 358.4 | 2.787 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 3937 | 1356 | 2.904 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 1.573e+04 | 5186 | 3.032 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 6.256e+04 | 3.018e+04 | 2.073 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 2.498e+05 | 1.276e+05 | 1.958 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.02e+06 | 4.916e+05 | 2.068 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 3.93e+06 | 1.92e+06 | 2.049 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 1.6e+07 | 7.63e+06 | 2.099 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 20.12 | 11.98 | 1.68 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 19.81 | 12.36 | 1.603 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 17.77 | 13.96 | 1.273 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 24.88 | 15.14 | 1.643 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 61.51 | 23.53 | 2.614 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 80.97 | 20.98 | 3.859 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 236.9 | 93.47 | 2.534 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 806.7 | 380.5 | 2.12 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 3120 | 1536 | 2.031 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 1.268e+04 | 6265 | 2.023 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 4.95e+04 | 3.641e+04 | 1.359 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 2.022e+05 | 1.449e+05 | 1.395 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 8.773e+05 | 5.827e+05 | 1.506 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 3.47e+06 | 2.33e+06 | 1.493 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 1.37e+07 | 9.3e+06 | 1.477 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 20.14 | 11.98 | 1.681 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 20.08 | 11.72 | 1.713 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 17.85 | 14.23 | 1.254 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 24.83 | 17.24 | 1.44 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 63.19 | 23.04 | 2.743 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 89.35 | 22.81 | 3.918 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 243.2 | 95.92 | 2.535 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 921.1 | 384 | 2.399 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 3306 | 1544 | 2.141 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 1.303e+04 | 6279 | 2.075 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 5.042e+04 | 3.641e+04 | 1.385 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 2.012e+05 | 1.449e+05 | 1.388 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 8.714e+05 | 5.832e+05 | 1.494 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 3.42e+06 | 2.33e+06 | 1.468 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 1.37e+07 | 9.29e+06 | 1.478 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 14.24 | 3.094 | 4.603 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 13.44 | 4.007 | 3.353 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 14.24 | 6.01 | 2.37 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 21.21 | 6.012 | 3.528 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 26.93 | 7.013 | 3.84 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 39.27 | 9.02 | 4.354 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 128.3 | 33.02 | 3.885 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 142.5 | 129 | 1.104 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 428.3 | 518.2 | 0.8266 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 1546 | 2082 | 0.7427 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 6996 | 8328 | 0.8399 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 4.205e+04 | 5.745e+04 | 0.7319 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 1.586e+05 | 2.549e+05 | 0.6221 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 6.265e+05 | 1.05e+06 | 0.5995 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 2.52e+06 | 4.22e+06 | 0.5968 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 13.34 | 3.166 | 4.213 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 12.57 | 4.007 | 3.137 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 12.57 | 3.506 | 3.584 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 20.96 | 8.076 | 2.595 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 26.37 | 9.767 | 2.7 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 45.46 | 12.05 | 3.773 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 134.9 | 35.07 | 3.847 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 151.6 | 133.2 | 1.137 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 439.1 | 522 | 0.8412 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 1562 | 2086 | 0.7485 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 8226 | 8332 | 0.9872 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 3.915e+04 | 5.712e+04 | 0.6854 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 1.6e+05 | 2.544e+05 | 0.629 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 6.28e+05 | 1.05e+06 | 0.5979 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 2.53e+06 | 4.22e+06 | 0.5991 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 23.31 | 5.009 | 4.654 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 22.39 | 4.827 | 4.638 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 27.55 | 5.74 | 4.8 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 40.64 | 9.578 | 4.243 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 67.54 | 17.09 | 3.953 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 108.1 | 22.93 | 4.714 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 375.2 | 83.42 | 4.497 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 1394 | 312.6 | 4.457 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 5889 | 1227 | 4.801 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 2.403e+04 | 6262 | 3.838 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 9.605e+04 | 3.476e+04 | 2.763 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 3.848e+05 | 1.563e+05 | 2.461 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 1.54e+06 | 6.242e+05 | 2.466 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 6.15e+06 | 2.41e+06 | 2.555 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 2.46e+07 | 9.56e+06 | 2.576 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 23.4 | 5.009 | 4.672 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 22.44 | 5.148 | 4.359 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 28.59 | 6.162 | 4.64 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 42.47 | 10.52 | 4.037 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 70.57 | 19.07 | 3.7 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 128.3 | 29.75 | 4.312 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 397.3 | 100.5 | 3.955 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 1572 | 412.5 | 3.81 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 6344 | 1626 | 3.901 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 2.55e+04 | 9170 | 2.78 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.019e+05 | 3.654e+04 | 2.788 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 4.073e+05 | 1.587e+05 | 2.566 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 1.63e+06 | 6.457e+05 | 2.522 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 6.52e+06 | 2.58e+06 | 2.529 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 2.61e+07 | 1.03e+07 | 2.522 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 16.8 | 5.62 | 2.989 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 16.85 | 5.619 | 2.998 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 25.42 | 8.234 | 3.087 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 25.42 | 10.11 | 2.515 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 46.64 | 12.99 | 3.59 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 63.03 | 19.84 | 3.178 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 179.7 | 67.15 | 2.676 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 553.3 | 261.4 | 2.117 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 2086 | 1062 | 1.964 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 8312 | 4159 | 1.999 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 3.352e+04 | 1.655e+04 | 2.025 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 1.34e+05 | 7.628e+04 | 1.757 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 6.093e+05 | 3.19e+05 | 1.91 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 2.41e+06 | 1.23e+06 | 1.966 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 9.61e+06 | 4.96e+06 | 1.938 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 17.28 | 5.706 | 3.029 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 17.37 | 5.737 | 3.027 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 25.64 | 8.423 | 3.044 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 47.31 | 11.26 | 4.2 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 55.83 | 14.36 | 3.887 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 70.12 | 21.12 | 3.32 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 187.4 | 68.87 | 2.721 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 548.9 | 261.3 | 2.101 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 2106 | 1064 | 1.979 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 8336 | 4157 | 2.005 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 3.349e+04 | 1.653e+04 | 2.026 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 1.337e+05 | 7.829e+04 | 1.708 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 6.058e+05 | 3.206e+05 | 1.89 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 2.41e+06 | 1.22e+06 | 1.967 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 9.65e+06 | 4.93e+06 | 1.956 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.37e+06 | 9.237e+05 | 1.484 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.5e+06 | 1.44e+06 | 1.039 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.47e+06 | 1.01e+06 | 1.466 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 1.9e+06 | 1.53e+06 | 1.241 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.22e+06 | 1.85e+06 | 1.203 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 2.73e+06 | 2.6e+06 | 1.049 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 3.84e+06 | 3.89e+06 | 0.9867 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 7.18e+06 | 6.43e+06 | 1.116 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.09e+07 | 1.15e+07 | 0.9513 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.56e+07 | 2.18e+07 | 1.177 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 2.467e+04 | 3.395e+04 | 0.7267 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 1.158e+05 | 1.441e+05 | 0.8037 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 1.814e+05 | 2.231e+05 | 0.8128 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 2.721e+05 | 3.272e+05 | 0.8315 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 4.679e+05 | 5.615e+05 | 0.8332 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 9.533e+05 | 9.648e+05 | 0.988 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2e+06 | 2.13e+06 | 0.9404 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.01e+06 | 2.13e+06 | 0.9464 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.2e+06 | 3.33e+06 | 0.9597 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 5.54e+06 | 5.67e+06 | 0.9768 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.11e+07 | 1.03e+07 | 1.081 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 2.096e+05 | 2.514e+05 | 0.8335 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 2.165e+05 | 2.642e+05 | 0.8194 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.04e+07 | 2.83e+06 | 3.683 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 8.694e+04 | 5.098e+04 | 1.706 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.789e+04 | 3.904e+05 | 0.04582 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 1.845e+05 | 2.836e+05 | 0.6508 |
| fs.rename | fs.sd.rename |  | 1.8e+06 | 1.43e+06 | 1.252 |
| fs.unlink | fs.sd.delete |  | 8.83e+06 | 1.15e+06 | 7.679 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 2.53e+06 | 9.083e+05 | 2.784 |
| syscalls.pthread_create_join | threads.create_start_join |  | 1.78e+06 | 3.709e+04 | 47.92 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 6156 | 5041 | 1.221 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 235.3 | 377.2 | 0.6237 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 8.707 | 13.27 | 0.6561 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 5.376e+04 | 5.162e+04 | 1.042 |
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
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 2.656e+04 | 7.376e+04 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.56e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.605e+05 | 3.577e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.253e+04 | 2.458e+04 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.462e+05 | 2.896e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.125e+04 | 2.266e+04 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.48e+06 | 2.43e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 9.53e+06 | 1.09e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.579e+04 | 5.216e+04 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.27e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.99e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 4.504e+05 | 6.948e+05 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.752e+04 | 3.232e+04 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.741e+05 | 5.939e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.47e+04 | 2.915e+04 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.82e+06 | 2.34e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 9.76e+06 | 3e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.669e+04 | 5.443e+04 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.92e+06 |  |  |
| namespace | build | {"names": 30000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.27e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 7.274e+05 | 1.68e+06 |  |
| namespace | stat_native_miss | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 1.13e+06 | 1.81e+06 |  |
| namespace | stat_managed_hit | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 5.279e+05 | 8.044e+05 |  |
| namespace | stat_managed_miss | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 2.861e+04 | 3.178e+04 |  |
| namespace | readdir_100 | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 2.21e+06 | 3.12e+06 |  |
| namespace | rename_folder_100 | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 1.04e+07 | 1.26e+07 |  |
| namespace | stat_unrelated_control | {"names": 30000, "managed_every": 10, "per_directory": 100} | median_ns 2.643e+04 | 5.907e+04 |  |
| namespace | remove | {"names": 30000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.68e+06 |  |  |
| cpu | cpuid |  |  |  |  |
| cpu | dependent_add |  | median_ns 0.5929 | 0.5976 |  |
| cpu | dependent_imul64 |  | median_ns 1.186 | 1.196 |  |
| cpu | div64 |  | median_ns 4.151 | 4.155 |  |
| cpu | add_adc_chain |  | median_ns 1.779 | 1.78 |  |
| cpu | pushf_popf |  | median_ns 17.67 | 18.99 |  |
| cpu | branch_random |  | median_ns 2.68 | 2.972 |  |
| cpu | crc32_sse42 |  | median_ns 0.2384 | 0.4615 | gb_per_s=4.195 |
| cpu | aesenc_latency |  | median_ns 2.372 | 2.377 |  |
| cpu | pclmulqdq_latency |  | median_ns 2.372 | 2.576 |  |
| cpu | sha256rnds2_latency |  | median_ns 9.486 | 9.49 |  |
| cpu | popcnt |  | median_ns 3.24 | 3.277 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.05558 | 0.05572 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 109.4 | 109.4 |  |
| cpu | x87_fsqrt |  | median_ns 113.7 | 113.8 |  |
| cpu | x87_fsin |  | median_ns 898.6 | 899.4 |  |
| cpu | cpuid_leaf0 |  | median_ns 45.37 | 56.18 |  |
| cpu | rdtsc |  | median_ns 15.34 | 17.73 |  |
| cpu | lock_add |  | median_ns 8.707 | 9.173 |  |
| cpu | mfence |  | median_ns 4.297 | 4.624 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1125 | 0.1264 | gb_per_s=8.886 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.09547 | 0.1188 | gb_per_s=10.47 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1139 | 0.114 | gb_per_s=8.779 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.05052 | 0.07149 | gb_per_s=19.8 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.01698 | 0.01708 | gb_per_s=58.88 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1041 | 0.1183 | gb_per_s=9.61 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1049 | 0.1179 | gb_per_s=9.529 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1138 | 0.1141 | gb_per_s=8.784 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1157 | 0.1159 | gb_per_s=8.646 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.0306 | 0.04751 | gb_per_s=32.68 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1038 | 0.1123 | gb_per_s=9.636 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1048 | 0.105 | gb_per_s=9.546 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.114 | 0.1143 | gb_per_s=8.775 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.08691 | 0.08912 | gb_per_s=11.51 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.04041 | 0.0433 | gb_per_s=24.74 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.1159 | 0.1206 | gb_per_s=8.629 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1274 | 0.1287 | gb_per_s=7.852 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.251 | 0.2582 | gb_per_s=3.984 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.08475 | 0.09124 | gb_per_s=11.8 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.03843 | 0.03892 | gb_per_s=26.02 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.1411 | 0.1649 | gb_per_s=7.085 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.1213 | 0.122 | gb_per_s=8.241 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.2347 | 0.2506 | gb_per_s=4.261 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.087 | 0.08741 | gb_per_s=11.49 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.03791 | 0.09246 | gb_per_s=26.38 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.1409 | 0.1478 | gb_per_s=7.1 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1208 | 0.1213 | gb_per_s=8.276 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.2054 | 0.2179 | gb_per_s=4.87 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.08837 | 0.09199 | gb_per_s=11.32 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.03754 | 0.03788 | gb_per_s=26.64 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 7.128 | 7.134 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 12.13 | 12.63 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 12.42 | 14.11 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 87.09 | 90.74 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 206.1 | 207.6 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 230.3 | 230.3 |  |
| memory | load_crossing_page |  | median_ns 69.01 | 79.58 |  |
| memory | load_aligned_strided |  | median_ns 59.83 | 60.1 |  |
| memory | load16_crossing_line |  | median_ns 4.402 | 5.569 |  |
| memory | push_pop_pair2 |  | median_ns 4.893 | 4.942 |  |
| memory | mmap_munmap_64k |  | median_ns 4.701e+04 | 4.97e+04 |  |
| memory | mprotect_64k |  | median_ns 5.722e+04 | 5.856e+04 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 58.67 | 60.06 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 58.58 | 59.86 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.2332 | 0.2347 | gb_per_s=4.289 |
| memory | lock_xadd |  | median_ns 8.893 | 8.898 |  |
| memory | lock_cmpxchg |  | median_ns 14.23 | 14.23 |  |
| memory | xchg_mem |  | median_ns 8.836 | 9.036 |  |
| jit | first_call |  | median_ns 3.245e+04 | 4.796e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 161 | 230 |  |
| jit | indirect_call_256 |  | median_ns 347.1 | 364.7 |  |
| jit | indirect_call_same |  | median_ns 10.68 | 10.88 |  |
| jit | first_call_4000_instructions |  | median_ns 437.6 | 597 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 5.933e+04 | 6.774e+04 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 40.96 | 70.56 |  |
| jit | mprotect_patch_cycle |  | median_ns 3.219e+04 | 4.05e+04 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 9.152 | 13.15 |  |
| syscalls | getpid |  | median_ns 865.1 | 868 |  |
| syscalls | gettid |  | median_ns 885.3 | 889.2 |  |
| syscalls | getuid |  | median_ns 888.3 | 889.4 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 114.5 | 115.5 |  |
| syscalls | clock_gettime_realtime |  | median_ns 112.1 | 113.2 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 1035 | 1036 |  |
| syscalls | gettimeofday |  | median_ns 90.94 | 93.24 |  |
| syscalls | sched_yield |  | median_ns 997.2 | 1006 |  |
| syscalls | sigprocmask |  | median_ns 983.1 | 992.7 |  |
| syscalls | futex_wake_nobody |  | median_ns 1037 | 1072 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 1009 | 1026 |  |
| syscalls | write_dev_null_1 |  | median_ns 891.3 | 891.9 |  |
| syscalls | write_dev_null_64k |  | median_ns 891.7 | 892.3 |  |
| syscalls | read_dev_zero_1 |  | median_ns 1427 | 1449 |  |
| syscalls | read_dev_zero_64k |  | median_ns 2423 | 2436 |  |
| syscalls | fstat |  | median_ns 2390 | 2391 |  |
| syscalls | stat_etc_passwd |  | median_ns 4.247e+04 | 4.259e+04 |  |
| syscalls | stat_missing |  | median_ns 6640 | 6768 |  |
| syscalls | open_close_dev_null |  | median_ns 5837 | 5844 |  |
| syscalls | open_close_etc_passwd |  | median_ns 3.239e+04 | 3.252e+04 |  |
| syscalls | getcwd |  | median_ns 1225 | 1226 |  |
| syscalls | poll_ready |  | median_ns 1212 | 1212 |  |
| syscalls | select_ready |  | median_ns 1531 | 1541 |  |
| syscalls | epoll_wait_ready |  | median_ns 1213 | 1224 |  |
| syscalls | mmap_munmap_4k |  | median_ns 6970 | 6979 |  |
| syscalls | brk_query |  | median_ns 1833 | 1845 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 4.015e+04 | 4.22e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 3.901e+04 | 3.91e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 6156 | 1.068e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 4.101e+04 | 4.19e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 4.152e+04 | 4.239e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 1.531e+04 | 1.541e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 1344 | 1408 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 5.376e+04 | 5.478e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1e+06 | 1e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 1.78e+06 | 2.11e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.1e+07 | 1.18e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 5.56e+07 | 5.96e+07 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 5.59e+07 | 5.69e+07 |  |
| threads | tso_cost |  |  |  | ratio=1.003 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 3.56e+07 | 3.56e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 4.06e+07 | 4.06e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 3.56e+07 | 3.56e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 3.56e+07 | 3.68e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 4.76e+07 | 5.85e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 268.2 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 235.3 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 19.44 | 19.48 | gb_per_s=0.4116 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 20.12 | 20.23 | gb_per_s=0.3976 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 14.24 | 14.24 | gb_per_s=0.5618 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 23.31 | 23.42 | gb_per_s=0.3432 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 16.8 | 16.82 | gb_per_s=0.4762 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 17.67 | 17.69 | gb_per_s=0.9055 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 19.81 | 19.85 | gb_per_s=0.8078 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 13.44 | 13.74 | gb_per_s=1.191 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 22.39 | 22.42 | gb_per_s=0.7147 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 16.85 | 16.85 | gb_per_s=0.9496 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 17.73 | 17.95 | gb_per_s=1.805 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 17.77 | 17.9 | gb_per_s=1.8 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 14.24 | 14.71 | gb_per_s=2.247 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 27.55 | 27.62 | gb_per_s=1.161 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 25.42 | 25.48 | gb_per_s=1.259 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 24.65 | 24.71 | gb_per_s=2.597 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 24.88 | 25.11 | gb_per_s=2.572 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 21.21 | 21.31 | gb_per_s=3.017 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 40.64 | 40.68 | gb_per_s=1.575 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 25.42 | 25.44 | gb_per_s=2.518 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 54.96 | 55.18 | gb_per_s=2.329 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 61.51 | 61.52 | gb_per_s=2.081 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 26.93 | 26.99 | gb_per_s=4.754 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 67.54 | 67.61 | gb_per_s=1.895 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 46.64 | 47.01 | gb_per_s=2.744 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 66.55 | 67.3 | gb_per_s=3.847 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 80.97 | 81.4 | gb_per_s=3.162 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 39.27 | 39.42 | gb_per_s=6.519 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 108.1 | 108.2 | gb_per_s=2.368 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 63.03 | 63.36 | gb_per_s=4.061 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 222.9 | 224.2 | gb_per_s=4.594 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 236.9 | 240.8 | gb_per_s=4.323 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 128.3 | 130.3 | gb_per_s=7.983 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 375.2 | 375.4 | gb_per_s=2.729 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 179.7 | 180.5 | gb_per_s=5.699 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 756.4 | 761.4 | gb_per_s=5.415 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 806.7 | 806.9 | gb_per_s=5.077 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 142.5 | 143 | gb_per_s=28.75 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 1394 | 1395 | gb_per_s=2.939 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 553.3 | 557.9 | gb_per_s=7.402 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 3377 | 3434 | gb_per_s=4.852 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 3120 | 3282 | gb_per_s=5.251 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 428.3 | 430.2 | gb_per_s=38.25 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 5889 | 5890 | gb_per_s=2.782 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 2086 | 2092 | gb_per_s=7.856 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 1.402e+04 | 1.407e+04 | gb_per_s=4.673 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 1.268e+04 | 1.319e+04 | gb_per_s=5.17 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 1546 | 1584 | gb_per_s=42.39 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 2.403e+04 | 2.405e+04 | gb_per_s=2.727 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 8312 | 8359 | gb_per_s=7.884 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 5.622e+04 | 5.661e+04 | gb_per_s=4.663 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 4.95e+04 | 5.244e+04 | gb_per_s=5.296 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 6996 | 7865 | gb_per_s=37.47 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 9.605e+04 | 9.607e+04 | gb_per_s=2.729 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 3.352e+04 | 3.361e+04 | gb_per_s=7.82 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 2.251e+05 | 2.269e+05 | gb_per_s=4.659 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 2.022e+05 | 2.041e+05 | gb_per_s=5.187 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 4.205e+04 | 4.257e+04 | gb_per_s=24.94 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 3.848e+05 | 3.849e+05 | gb_per_s=2.725 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 1.34e+05 | 1.341e+05 | gb_per_s=7.825 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 9.402e+05 | 9.65e+05 | gb_per_s=4.461 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 8.773e+05 | 8.847e+05 | gb_per_s=4.781 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 1.586e+05 | 1.595e+05 | gb_per_s=26.45 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 1.54e+06 | 1.54e+06 | gb_per_s=2.725 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 6.093e+05 | 6.238e+05 | gb_per_s=6.883 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 3.86e+06 | 3.98e+06 | gb_per_s=4.344 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 3.47e+06 | 3.57e+06 | gb_per_s=4.832 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 6.265e+05 | 6.389e+05 | gb_per_s=26.78 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 6.15e+06 | 6.15e+06 | gb_per_s=2.728 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 2.41e+06 | 2.42e+06 | gb_per_s=6.96 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 1.58e+07 | 1.58e+07 | gb_per_s=4.259 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 1.37e+07 | 1.41e+07 | gb_per_s=4.885 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 2.52e+06 | 2.53e+06 | gb_per_s=26.65 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 2.46e+07 | 2.46e+07 | gb_per_s=2.726 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 9.61e+06 | 9.65e+06 | gb_per_s=6.985 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 20.21 | 20.32 | gb_per_s=0.3959 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 20.14 | 21.05 | gb_per_s=0.3973 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 13.34 | 13.49 | gb_per_s=0.5997 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 23.4 | 23.44 | gb_per_s=0.3419 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 17.28 | 17.3 | gb_per_s=0.4628 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 17.83 | 17.9 | gb_per_s=0.8973 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 20.08 | 20.09 | gb_per_s=0.7968 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 12.57 | 12.59 | gb_per_s=1.273 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 22.44 | 22.47 | gb_per_s=0.713 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 17.37 | 17.37 | gb_per_s=0.9213 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 17.94 | 17.98 | gb_per_s=1.783 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 17.85 | 17.95 | gb_per_s=1.792 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 12.57 | 13.05 | gb_per_s=2.547 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 28.59 | 28.64 | gb_per_s=1.119 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 25.64 | 25.69 | gb_per_s=1.248 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 24.83 | 24.89 | gb_per_s=2.578 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 24.83 | 24.86 | gb_per_s=2.578 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 20.96 | 20.98 | gb_per_s=3.053 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 42.47 | 42.5 | gb_per_s=1.507 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 47.31 | 47.57 | gb_per_s=1.353 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 54.18 | 54.28 | gb_per_s=2.362 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 63.19 | 63.38 | gb_per_s=2.026 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 26.37 | 26.43 | gb_per_s=4.854 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 70.57 | 70.58 | gb_per_s=1.814 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 55.83 | 55.97 | gb_per_s=2.293 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 83.96 | 84.97 | gb_per_s=3.049 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 89.35 | 90.17 | gb_per_s=2.865 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 45.46 | 46.2 | gb_per_s=5.632 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 128.3 | 128.5 | gb_per_s=1.995 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 70.12 | 70.32 | gb_per_s=3.651 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 251.3 | 263.1 | gb_per_s=4.074 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 243.2 | 243.6 | gb_per_s=4.211 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 134.9 | 135.6 | gb_per_s=7.589 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 397.3 | 397.9 | gb_per_s=2.577 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 187.4 | 187.8 | gb_per_s=5.464 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 998.8 | 1031 | gb_per_s=4.101 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 921.1 | 969.5 | gb_per_s=4.447 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 151.6 | 151.7 | gb_per_s=27.03 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 1572 | 1572 | gb_per_s=2.606 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 548.9 | 550.4 | gb_per_s=7.462 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 3937 | 3943 | gb_per_s=4.162 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 3306 | 3308 | gb_per_s=4.956 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 439.1 | 441.2 | gb_per_s=37.31 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 6344 | 6346 | gb_per_s=2.582 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 2106 | 2111 | gb_per_s=7.782 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 1.573e+04 | 1.587e+04 | gb_per_s=4.167 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 1.303e+04 | 1.315e+04 | gb_per_s=5.031 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 1562 | 1573 | gb_per_s=41.96 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 2.55e+04 | 2.551e+04 | gb_per_s=2.57 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 8336 | 8354 | gb_per_s=7.862 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 6.256e+04 | 6.285e+04 | gb_per_s=4.19 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 5.042e+04 | 5.118e+04 | gb_per_s=5.2 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 8226 | 8696 | gb_per_s=31.87 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.019e+05 | 1.019e+05 | gb_per_s=2.573 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 3.349e+04 | 3.367e+04 | gb_per_s=7.827 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 2.498e+05 | 2.514e+05 | gb_per_s=4.197 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 2.012e+05 | 2.03e+05 | gb_per_s=5.211 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 3.915e+04 | 4.245e+04 | gb_per_s=26.78 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 4.073e+05 | 4.077e+05 | gb_per_s=2.575 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 1.337e+05 | 1.344e+05 | gb_per_s=7.84 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.02e+06 | 1.02e+06 | gb_per_s=4.125 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 8.714e+05 | 8.837e+05 | gb_per_s=4.813 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 1.6e+05 | 1.659e+05 | gb_per_s=26.21 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 1.63e+06 | 1.63e+06 | gb_per_s=2.576 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 6.058e+05 | 6.186e+05 | gb_per_s=6.923 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 3.93e+06 | 4.04e+06 | gb_per_s=4.274 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 3.42e+06 | 3.54e+06 | gb_per_s=4.912 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 6.28e+05 | 6.437e+05 | gb_per_s=26.72 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 6.52e+06 | 6.52e+06 | gb_per_s=2.574 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 2.41e+06 | 2.42e+06 | gb_per_s=6.965 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 1.6e+07 | 1.6e+07 | gb_per_s=4.192 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 1.37e+07 | 1.38e+07 | gb_per_s=4.885 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 2.53e+06 | 2.54e+06 | gb_per_s=26.54 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 2.61e+07 | 2.61e+07 | gb_per_s=2.574 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 9.65e+06 | 9.66e+06 | gb_per_s=6.957 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.37e+06 | 1.98e+06 | mb_per_s=2.793, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.5e+06 | 1.85e+06 | mb_per_s=10.7, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.47e+06 | 3.07e+06 | mb_per_s=35.69, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 1.9e+06 | 2.39e+06 | mb_per_s=69.46, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.22e+06 | 2.57e+06 | mb_per_s=113.2, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 2.73e+06 | 4.21e+06 | mb_per_s=166.5, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 3.84e+06 | 4.56e+06 | mb_per_s=250, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 7.18e+06 | 7.35e+06 | mb_per_s=305, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.09e+07 | 1.72e+07 | mb_per_s=344.8, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.56e+07 | 3.09e+07 | mb_per_s=317.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 2.467e+04 | 1.299e+05 | mb_per_s=92.57, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.158e+05 | 2.001e+05 | mb_per_s=180, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 1.814e+05 | 3.113e+05 | mb_per_s=326.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 2.721e+05 | 3.774e+05 | mb_per_s=460.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 4.679e+05 | 6.709e+05 | mb_per_s=530, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 9.533e+05 | 1.22e+06 | mb_per_s=551.5, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2e+06 | 2.32e+06 | mb_per_s=529.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.01e+06 | 2.18e+06 | mb_per_s=528.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.2e+06 | 3.46e+06 | mb_per_s=653.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.54e+06 | 5.9e+06 | mb_per_s=756.8, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.11e+07 | 1.33e+07 | mb_per_s=730.9, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 2.096e+05 | 3.438e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 2.165e+05 | 4.045e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 69.33 |  | mb_per_s=5.009e+04 |
| fs | create_write_4k_close |  | median_ns 1.04e+07 | 1.11e+07 |  |
| fs | stat_hit |  | median_ns 8.694e+04 | 2.12e+05 |  |
| fs | stat_miss |  | median_ns 1.789e+04 | 1.821e+04 |  |
| fs | open_read_4k_close |  | median_ns 1.845e+05 | 3.148e+05 |  |
| fs | rename |  | median_ns 1.8e+06 | 2.32e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.01e+07 | 2.09e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.09e+06 | 3.64e+06 |  |
| fs | chmod |  | median_ns 1.29e+06 | 1.6e+06 |  |
| fs | link_unlink |  | median_ns 2.92e+06 | 3.57e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 2.53e+06 | 3.12e+06 |  |
| fs | unlink |  | median_ns 8.83e+06 | 9.53e+06 |  |
| fs | readdir |  | median_ns 2.48e+06 | 6.35e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 2.845e+04 | 7.456e+04 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.45e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.627e+05 | 3.376e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.432e+04 | 2.659e+04 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.452e+05 | 2.887e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.269e+04 | 2.467e+04 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.5e+06 | 2.06e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 9.77e+06 | 1.15e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.704e+04 | 5.939e+04 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.11e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.38e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 4.317e+05 | 6.981e+05 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.774e+04 | 3.299e+04 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.722e+05 | 5.512e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.48e+04 | 2.954e+04 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.81e+06 | 2.44e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 9.86e+06 | 3.01e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.813e+04 | 6.288e+04 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 8.97e+06 |  |  |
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
| risky | lock_add_aligned32 |  | median_ns 8.64 | 52.62 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 8.758 | 13.54 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 738.2 | 738.7 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 7839 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 17.52 | 63.48 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 7.843 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 10.95 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 33.78 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 19.22 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 66.03 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 17.77 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 4.359 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.2103 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 5.997 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 12.9 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 52.88 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 5.377 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 38.86 |  | status=exit 0 |
| workloads | find_usr |  | seconds 13.71 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 8.423 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 22.97 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.2963 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 36.19 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 44.73 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.2532 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
