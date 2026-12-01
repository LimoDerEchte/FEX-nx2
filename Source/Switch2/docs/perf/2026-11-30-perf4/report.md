# Performance run 2026-11-30-perf4

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0de9e9.
Records: 336 native, 350 guest, 0 workloads.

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
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1615 | 0.0939 | 1.72 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1626 | 0.09391 | 1.731 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.162 | 0.09394 | 1.724 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1913 | 0.09629 | 1.986 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.1949 | 0.09471 | 2.058 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1966 | 0.09398 | 2.092 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.05 | 4.006 | 3.007 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 20.11 | 11.58 | 1.737 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 22.69 | 15.67 | 1.448 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 144 | 39.85 | 3.613 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 250.7 | 168.3 | 1.49 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 280.1 | 198.9 | 1.408 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.08767 | 0.06372 | 1.376 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1861 | 0.08142 | 2.286 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.1411 | 0.1168 | 1.208 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.122 | 0.1186 | 1.029 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.1119 | 0.1085 | 1.031 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.1091 | 0.1058 | 1.031 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 32.92 | 4.007 | 8.216 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 29.58 | 3.342 | 8.85 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 29.63 | 3.339 | 8.873 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 42.93 | 6.83 | 6.285 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 82.78 | 9.684 | 8.548 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 112.7 | 20.04 | 5.627 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 374.4 | 79 | 4.739 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1339 | 308.5 | 4.342 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 5918 | 1105 | 5.357 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.435e+04 | 4169 | 5.84 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.802e+04 | 2.455e+04 | 3.993 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.892e+05 | 1.23e+05 | 3.165 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.57e+06 | 4.596e+05 | 3.426 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.11e+06 | 1.79e+06 | 3.421 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.44e+07 | 7.15e+06 | 3.418 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 32.89 | 4.007 | 8.209 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 29.93 | 3.339 | 8.964 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 29.96 | 3.382 | 8.859 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 43.3 | 5.722 | 7.567 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 100.7 | 12.04 | 8.363 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 140.9 | 22.18 | 6.354 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 429 | 93.28 | 4.599 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1684 | 358.4 | 4.697 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6708 | 1356 | 4.948 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.641e+04 | 5186 | 5.092 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.048e+05 | 3.018e+04 | 3.473 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.165e+05 | 1.276e+05 | 3.264 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.68e+06 | 4.916e+05 | 3.422 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.38e+06 | 1.92e+06 | 3.331 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.55e+07 | 7.63e+06 | 3.341 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 32.6 | 11.98 | 2.721 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 32.69 | 12.36 | 2.645 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 30.1 | 13.96 | 2.156 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 43.25 | 15.14 | 2.856 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 102.4 | 23.53 | 4.352 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 135.6 | 20.98 | 6.465 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 398.1 | 93.47 | 4.259 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1397 | 380.5 | 3.673 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5437 | 1536 | 3.539 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.151e+04 | 6265 | 3.433 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.899e+04 | 3.641e+04 | 2.444 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.537e+05 | 1.449e+05 | 2.441 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.53e+06 | 5.827e+05 | 2.618 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 6.25e+06 | 2.33e+06 | 2.686 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.45e+07 | 9.3e+06 | 2.634 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 32.68 | 11.98 | 2.728 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 33.08 | 11.72 | 2.822 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 30.2 | 14.23 | 2.122 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 43.84 | 17.24 | 2.543 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 99.26 | 23.04 | 4.308 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 167.5 | 22.81 | 7.346 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 427.2 | 95.92 | 4.454 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1599 | 384 | 4.162 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5801 | 1544 | 3.757 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.266e+04 | 6279 | 3.609 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.576e+04 | 3.641e+04 | 2.355 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.587e+05 | 1.449e+05 | 2.475 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.52e+06 | 5.832e+05 | 2.614 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 6.09e+06 | 2.33e+06 | 2.618 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.45e+07 | 9.29e+06 | 2.634 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 24.05 | 3.094 | 7.775 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 21.21 | 4.007 | 5.294 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 23.05 | 6.01 | 3.835 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 34.17 | 6.012 | 5.685 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 42.96 | 7.013 | 6.127 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 61.86 | 9.02 | 6.858 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 201.5 | 33.02 | 6.103 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 240.3 | 129 | 1.862 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 724.4 | 518.2 | 1.398 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 2633 | 2082 | 1.265 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 1.402e+04 | 8328 | 1.683 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 6.895e+04 | 5.745e+04 | 1.2 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 2.719e+05 | 2.549e+05 | 1.066 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 1.06e+06 | 1.05e+06 | 1.015 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 4.25e+06 | 4.22e+06 | 1.007 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 23.12 | 3.166 | 7.303 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 23.05 | 4.007 | 5.752 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 20.28 | 3.506 | 5.785 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 34.09 | 8.076 | 4.221 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 42.38 | 9.767 | 4.34 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 71.27 | 12.05 | 5.916 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 206.5 | 35.07 | 5.888 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 254.2 | 133.2 | 1.908 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 740.2 | 522 | 1.418 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 2637 | 2086 | 1.264 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 1.207e+04 | 8332 | 1.449 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 6.857e+04 | 5.712e+04 | 1.2 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 2.682e+05 | 2.544e+05 | 1.054 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 1.07e+06 | 1.05e+06 | 1.016 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 4.26e+06 | 4.22e+06 | 1.009 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 38.24 | 5.009 | 7.634 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 37.3 | 4.827 | 7.729 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 46.59 | 5.74 | 8.115 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 68.99 | 9.578 | 7.203 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 112.6 | 17.09 | 6.591 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 182.6 | 22.93 | 7.963 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 635.2 | 83.42 | 7.614 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2353 | 312.6 | 7.526 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9927 | 1227 | 8.094 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.047e+04 | 6262 | 6.463 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.621e+05 | 3.476e+04 | 4.662 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.49e+05 | 1.563e+05 | 4.151 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.59e+06 | 6.242e+05 | 4.157 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.311 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.15e+07 | 9.56e+06 | 4.342 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 38.27 | 5.009 | 7.639 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 37.34 | 5.148 | 7.255 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 48.03 | 6.162 | 7.793 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 71.67 | 10.52 | 6.813 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 117.5 | 19.07 | 6.163 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 214 | 29.75 | 7.193 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 669.6 | 100.5 | 6.666 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2645 | 412.5 | 6.413 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.071e+04 | 1626 | 6.586 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.31e+04 | 9170 | 4.7 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.721e+05 | 3.654e+04 | 4.71 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.887e+05 | 1.587e+05 | 4.34 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.75e+06 | 6.457e+05 | 4.262 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.271 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.4e+07 | 1.03e+07 | 4.261 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 27.45 | 5.62 | 4.885 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 27.46 | 5.619 | 4.887 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 42.65 | 8.234 | 5.179 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 42.66 | 10.11 | 4.22 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 78.43 | 12.99 | 6.037 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 102.9 | 19.84 | 5.19 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 288.8 | 67.15 | 4.301 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 882.1 | 261.4 | 3.375 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3284 | 1062 | 3.092 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.309e+04 | 4159 | 3.148 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.286e+04 | 1.655e+04 | 3.193 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.111e+05 | 7.628e+04 | 2.768 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.562e+05 | 3.19e+05 | 2.998 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 3.81e+06 | 1.23e+06 | 3.111 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.53e+07 | 4.96e+06 | 3.078 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 28.26 | 5.706 | 4.953 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 28.26 | 5.737 | 4.926 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 43.84 | 8.423 | 5.204 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 79.42 | 11.26 | 7.051 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 90.19 | 14.36 | 6.279 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 114.3 | 21.12 | 5.414 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 298.3 | 68.87 | 4.331 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 868.3 | 261.3 | 3.323 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3316 | 1064 | 3.117 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.317e+04 | 4157 | 3.167 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.287e+04 | 1.653e+04 | 3.198 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.12e+05 | 7.829e+04 | 2.708 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.573e+05 | 3.206e+05 | 2.986 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.81e+06 | 1.22e+06 | 3.11 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.52e+07 | 4.93e+06 | 3.089 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.55e+06 | 9.237e+05 | 1.681 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.67e+06 | 1.44e+06 | 1.16 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.66e+06 | 1.01e+06 | 1.654 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 2.24e+06 | 1.53e+06 | 1.462 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.76e+06 | 1.85e+06 | 1.493 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 3.36e+06 | 2.6e+06 | 1.29 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 4.75e+06 | 3.89e+06 | 1.22 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 7.37e+06 | 6.43e+06 | 1.146 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.26e+07 | 1.15e+07 | 1.102 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.72e+07 | 2.18e+07 | 1.251 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 4.435e+04 | 3.395e+04 | 1.306 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 1.523e+05 | 1.441e+05 | 1.057 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 2.344e+05 | 2.231e+05 | 1.05 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 3.401e+05 | 3.272e+05 | 1.039 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 5.753e+05 | 5.615e+05 | 1.025 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 9.744e+05 | 9.648e+05 | 1.01 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.15e+06 | 2.13e+06 | 1.011 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.14e+06 | 2.13e+06 | 1.007 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.33e+06 | 3.33e+06 | 1 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 5.74e+06 | 5.67e+06 | 1.012 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.14e+07 | 1.03e+07 | 1.106 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 2.568e+05 | 2.514e+05 | 1.021 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 2.682e+05 | 2.642e+05 | 1.015 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.28e+07 | 2.83e+06 | 4.53 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 1.561e+05 | 5.098e+04 | 3.063 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.53e+06 | 3.904e+05 | 3.924 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 5.416e+05 | 2.836e+05 | 1.91 |
| fs.rename | fs.sd.rename |  | 2.16e+06 | 1.43e+06 | 1.505 |
| fs.unlink | fs.sd.delete |  | 1.06e+07 | 1.15e+06 | 9.216 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 2.99e+06 | 9.083e+05 | 3.288 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.02e+06 | 3.709e+04 | 54.5 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.586e+04 | 5041 | 3.147 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 394.3 | 377.2 | 1.045 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 14.72 | 13.27 | 1.109 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 5.83e+04 | 5.162e+04 | 1.13 |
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
| cpu | dependent_add |  | median_ns 1.003 | 1.012 |  |
| cpu | dependent_imul64 |  | median_ns 2.007 | 2.026 |  |
| cpu | div64 |  | median_ns 7.024 | 7.036 |  |
| cpu | add_adc_chain |  | median_ns 3.009 | 3.015 |  |
| cpu | pushf_popf |  | median_ns 29.85 | 31.88 |  |
| cpu | branch_random |  | median_ns 4.024 | 4.035 |  |
| cpu | crc32_sse42 |  | median_ns 0.4034 | 0.7318 | gb_per_s=2.479 |
| cpu | aesenc_latency |  | median_ns 4.01 | 4.017 |  |
| cpu | pclmulqdq_latency |  | median_ns 4.009 | 4.325 |  |
| cpu | sha256rnds2_latency |  | median_ns 16.03 | 16.04 |  |
| cpu | popcnt |  | median_ns 5.328 | 5.416 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09399 | 0.0942 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 172.8 | 172.9 |  |
| cpu | x87_fsqrt |  | median_ns 185.6 | 185.7 |  |
| cpu | x87_fsin |  | median_ns 1511 | 1512 |  |
| cpu | cpuid_leaf0 |  | median_ns 75.87 | 91.72 |  |
| cpu | rdtsc |  | median_ns 25.45 | 28.71 |  |
| cpu | lock_add |  | median_ns 14.72 | 15.07 |  |
| cpu | mfence |  | median_ns 7.265 | 7.604 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1753 | 0.1965 | gb_per_s=5.705 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1615 | 0.1806 | gb_per_s=6.192 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.193 | 0.1946 | gb_per_s=5.182 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.08767 | 0.1126 | gb_per_s=11.41 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.02898 | 0.02941 | gb_per_s=34.51 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1754 | 0.1898 | gb_per_s=5.703 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1626 | 0.1786 | gb_per_s=6.152 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1925 | 0.1927 | gb_per_s=5.195 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1861 | 0.1874 | gb_per_s=5.372 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.07579 | 0.08937 | gb_per_s=13.19 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1751 | 0.1786 | gb_per_s=5.712 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.162 | 0.1763 | gb_per_s=6.174 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.1923 | 0.1925 | gb_per_s=5.201 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.1411 | 0.142 | gb_per_s=7.086 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.07035 | 0.07342 | gb_per_s=14.21 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.188 | 0.1993 | gb_per_s=5.318 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1913 | 0.1927 | gb_per_s=5.229 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4364 | 0.4392 | gb_per_s=2.292 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.122 | 0.1243 | gb_per_s=8.194 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.06581 | 0.06767 | gb_per_s=15.2 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.2239 | 0.2433 | gb_per_s=4.466 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.1949 | 0.1989 | gb_per_s=5.131 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.4369 | 0.4599 | gb_per_s=2.289 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.1119 | 0.1127 | gb_per_s=8.934 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.06371 | 0.08693 | gb_per_s=15.7 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2225 | 0.2233 | gb_per_s=4.494 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1966 | 0.1989 | gb_per_s=5.087 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.4362 | 0.4376 | gb_per_s=2.292 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.1091 | 0.1141 | gb_per_s=9.166 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.06344 | 0.06365 | gb_per_s=15.76 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.05 | 12.07 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 20.11 | 21.02 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 22.69 | 23.49 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 144 | 148.9 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 250.7 | 250.9 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 280.1 | 280.1 |  |
| memory | load_crossing_page |  | median_ns 112.8 | 113.1 |  |
| memory | load_aligned_strided |  | median_ns 99.24 | 99.92 |  |
| memory | load16_crossing_line |  | median_ns 7.203 | 8.976 |  |
| memory | push_pop_pair2 |  | median_ns 8.182 | 8.263 |  |
| memory | mmap_munmap_64k |  | median_ns 8.221e+04 | 8.47e+04 |  |
| memory | mprotect_64k |  | median_ns 9.776e+04 | 9.966e+04 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 98.17 | 99.12 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 97.33 | 98.11 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3631 | 0.374 | gb_per_s=2.754 |
| memory | lock_xadd |  | median_ns 14.78 | 14.84 |  |
| memory | lock_cmpxchg |  | median_ns 22.44 | 22.47 |  |
| memory | xchg_mem |  | median_ns 14.78 | 14.78 |  |
| jit | first_call |  | median_ns 4.333e+04 | 6.301e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 215 | 274 |  |
| jit | indirect_call_256 |  | median_ns 525.5 | 532.7 |  |
| jit | indirect_call_same |  | median_ns 13.09 | 13.49 |  |
| jit | first_call_4000_instructions |  | median_ns 1554 | 1724 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 9.091e+04 | 9.981e+04 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 72.64 | 136.6 |  |
| jit | mprotect_patch_cycle |  | median_ns 6.966e+04 | 7.269e+04 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 15.17 | 25.28 |  |
| syscalls | getpid |  | median_ns 1877 | 1885 |  |
| syscalls | gettid |  | median_ns 1875 | 1882 |  |
| syscalls | getuid |  | median_ns 1876 | 1876 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 2142 | 2144 |  |
| syscalls | clock_gettime_realtime |  | median_ns 2144 | 2162 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 2130 | 2130 |  |
| syscalls | gettimeofday |  | median_ns 2131 | 2132 |  |
| syscalls | sched_yield |  | median_ns 2089 | 2090 |  |
| syscalls | sigprocmask |  | median_ns 2052 | 2052 |  |
| syscalls | futex_wake_nobody |  | median_ns 2114 | 2118 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 2087 | 3731 |  |
| syscalls | write_dev_null_1 |  | median_ns 1914 | 1916 |  |
| syscalls | write_dev_null_64k |  | median_ns 1915 | 1933 |  |
| syscalls | read_dev_zero_1 |  | median_ns 2760 | 2761 |  |
| syscalls | read_dev_zero_64k |  | median_ns 4352 | 4386 |  |
| syscalls | fstat |  | median_ns 4209 | 4211 |  |
| syscalls | stat_etc_passwd |  | median_ns 1.5e+05 | 1.504e+05 |  |
| syscalls | stat_missing |  | median_ns 1.86e+06 | 1.9e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 1.067e+04 | 1.07e+04 |  |
| syscalls | open_close_etc_passwd |  | median_ns 1.323e+05 | 1.327e+05 |  |
| syscalls | getcwd |  | median_ns 2504 | 2506 |  |
| syscalls | poll_ready |  | median_ns 2429 | 2429 |  |
| syscalls | select_ready |  | median_ns 2892 | 2893 |  |
| syscalls | epoll_wait_ready |  | median_ns 2342 | 2393 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.249e+04 | 1.25e+04 |  |
| syscalls | brk_query |  | median_ns 3571 | 3575 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 7.61e+04 | 7.898e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 7.449e+04 | 7.482e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.586e+04 | 2.583e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 7.788e+04 | 8.042e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 7.895e+04 | 8.188e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.905e+04 | 2.909e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 4640 | 4768 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 5.83e+04 | 5.926e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.01e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.02e+06 | 2.92e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.59e+07 | 1.65e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 1.46e+08 | 1.49e+08 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 1.4e+08 | 1.41e+08 |  |
| threads | tso_cost |  |  |  | ratio=1.015 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.24e+07 | 6.24e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.02e+07 | 6.03e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.02e+07 | 6.97e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 7.81e+07 | 9.04e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 419.4 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 394.3 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 32.92 | 33.06 | gb_per_s=0.243 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 32.6 | 32.72 | gb_per_s=0.2454 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 24.05 | 24.07 | gb_per_s=0.3326 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 38.24 | 38.25 | gb_per_s=0.2092 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 27.45 | 27.48 | gb_per_s=0.2914 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 29.58 | 29.85 | gb_per_s=0.541 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 32.69 | 32.79 | gb_per_s=0.4895 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 21.21 | 21.32 | gb_per_s=0.7543 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 37.3 | 37.32 | gb_per_s=0.4289 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 27.46 | 27.48 | gb_per_s=0.5826 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 29.63 | 29.65 | gb_per_s=1.08 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 30.1 | 30.11 | gb_per_s=1.063 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 23.05 | 23.06 | gb_per_s=1.388 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 46.59 | 46.66 | gb_per_s=0.6869 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 42.65 | 42.68 | gb_per_s=0.7503 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 42.93 | 43.34 | gb_per_s=1.491 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 43.25 | 43.52 | gb_per_s=1.48 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 34.17 | 34.26 | gb_per_s=1.873 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 68.99 | 69.02 | gb_per_s=0.9277 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 42.66 | 42.75 | gb_per_s=1.5 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 82.78 | 83.01 | gb_per_s=1.546 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 102.4 | 102.5 | gb_per_s=1.25 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 42.96 | 43.07 | gb_per_s=2.979 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 112.6 | 112.7 | gb_per_s=1.137 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 78.43 | 78.61 | gb_per_s=1.632 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 112.7 | 112.8 | gb_per_s=2.271 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 135.6 | 136.5 | gb_per_s=1.887 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 61.86 | 62.8 | gb_per_s=4.139 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 182.6 | 182.8 | gb_per_s=1.402 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 102.9 | 103.2 | gb_per_s=2.487 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 374.4 | 374.8 | gb_per_s=2.735 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 398.1 | 417 | gb_per_s=2.572 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 201.5 | 203.3 | gb_per_s=5.082 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 635.2 | 635.4 | gb_per_s=1.612 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 288.8 | 290.4 | gb_per_s=3.546 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1339 | 1340 | gb_per_s=3.058 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1397 | 1441 | gb_per_s=2.931 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 240.3 | 241.9 | gb_per_s=17.04 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2353 | 2353 | gb_per_s=1.741 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 882.1 | 887.8 | gb_per_s=4.644 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 5918 | 5956 | gb_per_s=2.768 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5437 | 5864 | gb_per_s=3.014 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 724.4 | 731.8 | gb_per_s=22.62 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9927 | 9931 | gb_per_s=1.65 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3284 | 3311 | gb_per_s=4.989 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.435e+04 | 2.444e+04 | gb_per_s=2.692 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.151e+04 | 2.234e+04 | gb_per_s=3.047 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 2633 | 2657 | gb_per_s=24.89 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.047e+04 | 4.05e+04 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.309e+04 | 1.327e+04 | gb_per_s=5.006 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.802e+04 | 9.851e+04 | gb_per_s=2.674 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.899e+04 | 9.135e+04 | gb_per_s=2.946 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 1.402e+04 | 1.467e+04 | gb_per_s=18.7 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.621e+05 | 1.622e+05 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.286e+04 | 5.305e+04 | gb_per_s=4.96 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.892e+05 | 3.916e+05 | gb_per_s=2.694 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.537e+05 | 3.639e+05 | gb_per_s=2.964 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 6.895e+04 | 6.914e+04 | gb_per_s=15.21 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.49e+05 | 6.492e+05 | gb_per_s=1.616 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.111e+05 | 2.121e+05 | gb_per_s=4.966 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.57e+06 | 1.59e+06 | gb_per_s=2.664 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.53e+06 | 1.54e+06 | gb_per_s=2.749 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 2.719e+05 | 2.774e+05 | gb_per_s=15.43 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.59e+06 | 2.6e+06 | gb_per_s=1.616 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.562e+05 | 9.61e+05 | gb_per_s=4.386 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.11e+06 | 6.13e+06 | gb_per_s=2.747 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 6.25e+06 | 6.28e+06 | gb_per_s=2.686 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 1.06e+06 | 1.09e+06 | gb_per_s=15.82 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 3.81e+06 | 3.83e+06 | gb_per_s=4.399 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.44e+07 | 2.45e+07 | gb_per_s=2.745 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.45e+07 | 2.46e+07 | gb_per_s=2.74 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 4.25e+06 | 4.29e+06 | gb_per_s=15.8 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.15e+07 | 4.15e+07 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.53e+07 | 1.53e+07 | gb_per_s=4.399 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 32.89 | 33.06 | gb_per_s=0.2432 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 32.68 | 32.83 | gb_per_s=0.2448 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 23.12 | 23.16 | gb_per_s=0.346 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 38.27 | 38.31 | gb_per_s=0.2091 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 28.26 | 28.26 | gb_per_s=0.2831 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 29.93 | 29.96 | gb_per_s=0.5345 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 33.08 | 33.1 | gb_per_s=0.4837 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 23.05 | 23.05 | gb_per_s=0.6943 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 37.34 | 37.44 | gb_per_s=0.4284 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 28.26 | 28.27 | gb_per_s=0.5663 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 29.96 | 29.99 | gb_per_s=1.068 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 30.2 | 30.32 | gb_per_s=1.06 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 20.28 | 20.32 | gb_per_s=1.578 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 48.03 | 48.04 | gb_per_s=0.6663 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 43.84 | 43.86 | gb_per_s=0.73 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 43.3 | 43.59 | gb_per_s=1.478 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 43.84 | 45.37 | gb_per_s=1.46 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 34.09 | 34.17 | gb_per_s=1.877 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 71.67 | 71.69 | gb_per_s=0.893 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 79.42 | 79.54 | gb_per_s=0.8058 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 100.7 | 100.7 | gb_per_s=1.272 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 99.26 | 99.26 | gb_per_s=1.29 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 42.38 | 42.44 | gb_per_s=3.02 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 117.5 | 117.6 | gb_per_s=1.089 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 90.19 | 90.33 | gb_per_s=1.419 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 140.9 | 143.1 | gb_per_s=1.816 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 167.5 | 169.6 | gb_per_s=1.528 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 71.27 | 71.96 | gb_per_s=3.592 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 214 | 216.6 | gb_per_s=1.196 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 114.3 | 114.4 | gb_per_s=2.239 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 429 | 429.8 | gb_per_s=2.387 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 427.2 | 446 | gb_per_s=2.397 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 206.5 | 209.7 | gb_per_s=4.958 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 669.6 | 671.3 | gb_per_s=1.529 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 298.3 | 302.2 | gb_per_s=3.433 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1684 | 1734 | gb_per_s=2.433 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1599 | 1637 | gb_per_s=2.562 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 254.2 | 256.2 | gb_per_s=16.11 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2645 | 2647 | gb_per_s=1.548 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 868.3 | 871.1 | gb_per_s=4.717 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6708 | 6732 | gb_per_s=2.442 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5801 | 5823 | gb_per_s=2.824 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 740.2 | 746.2 | gb_per_s=22.13 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.071e+04 | 1.072e+04 | gb_per_s=1.53 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3316 | 3338 | gb_per_s=4.941 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.641e+04 | 2.652e+04 | gb_per_s=2.481 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.266e+04 | 2.276e+04 | gb_per_s=2.892 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 2637 | 2662 | gb_per_s=24.85 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.31e+04 | 4.311e+04 | gb_per_s=1.52 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.317e+04 | 1.319e+04 | gb_per_s=4.977 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.048e+05 | 1.057e+05 | gb_per_s=2.501 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.576e+04 | 9.329e+04 | gb_per_s=3.057 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 1.207e+04 | 1.253e+04 | gb_per_s=21.72 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.721e+05 | 1.723e+05 | gb_per_s=1.523 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.287e+04 | 5.301e+04 | gb_per_s=4.958 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.165e+05 | 4.237e+05 | gb_per_s=2.517 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.587e+05 | 3.679e+05 | gb_per_s=2.923 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 6.857e+04 | 7.007e+04 | gb_per_s=15.29 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.887e+05 | 6.89e+05 | gb_per_s=1.523 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.12e+05 | 2.128e+05 | gb_per_s=4.947 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.68e+06 | 1.72e+06 | gb_per_s=2.493 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.52e+06 | 1.56e+06 | gb_per_s=2.752 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 2.682e+05 | 2.708e+05 | gb_per_s=15.64 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.75e+06 | 2.75e+06 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.573e+05 | 9.594e+05 | gb_per_s=4.381 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.38e+06 | 6.4e+06 | gb_per_s=2.629 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 6.09e+06 | 6.17e+06 | gb_per_s=2.755 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 1.07e+06 | 1.08e+06 | gb_per_s=15.72 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.81e+06 | 3.82e+06 | gb_per_s=4.405 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.55e+07 | 2.55e+07 | gb_per_s=2.634 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.45e+07 | 2.5e+07 | gb_per_s=2.742 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 4.26e+06 | 4.27e+06 | gb_per_s=15.75 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.4e+07 | 4.41e+07 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.52e+07 | 1.53e+07 | gb_per_s=4.406 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.55e+06 | 2.09e+06 | mb_per_s=2.487, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.67e+06 | 2.25e+06 | mb_per_s=9.283, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.66e+06 | 2.45e+06 | mb_per_s=35.67, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 2.24e+06 | 2.83e+06 | mb_per_s=59.54, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.76e+06 | 3.46e+06 | mb_per_s=90.8, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 3.36e+06 | 4.07e+06 | mb_per_s=148.3, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 4.75e+06 | 5.51e+06 | mb_per_s=206.7, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 7.37e+06 | 8.55e+06 | mb_per_s=272.3, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.26e+07 | 2.43e+07 | mb_per_s=294.5, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.72e+07 | 3.22e+07 | mb_per_s=298.5, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 4.435e+04 | 1.854e+05 | mb_per_s=54.13, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.523e+05 | 2.845e+05 | mb_per_s=122, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 2.344e+05 | 4.316e+05 | mb_per_s=240.5, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 3.401e+05 | 5.124e+05 | mb_per_s=353.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 5.753e+05 | 8.08e+05 | mb_per_s=429.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 9.744e+05 | 1.39e+06 | mb_per_s=505.5, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.15e+06 | 2.42e+06 | mb_per_s=491.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.14e+06 | 2.65e+06 | mb_per_s=488.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.33e+06 | 3.75e+06 | mb_per_s=619.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.74e+06 | 6.53e+06 | mb_per_s=722.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.14e+07 | 1.22e+07 | mb_per_s=732, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 2.568e+05 | 5.094e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 2.682e+05 | 5.352e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 113 |  | mb_per_s=3.205e+04 |
| fs | create_write_4k_close |  | median_ns 1.28e+07 | 1.39e+07 |  |
| fs | stat_hit |  | median_ns 1.561e+05 | 3.162e+05 |  |
| fs | stat_miss |  | median_ns 1.53e+06 | 2.04e+06 |  |
| fs | open_read_4k_close |  | median_ns 5.416e+05 | 1.08e+06 |  |
| fs | rename |  | median_ns 2.16e+06 | 2.73e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.39e+07 | 2.54e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.56e+06 | 4.14e+06 |  |
| fs | chmod |  | median_ns 1.41e+06 | 1.8e+06 |  |
| fs | link_unlink |  | median_ns 3.29e+06 | 4.08e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 2.99e+06 | 3.63e+06 |  |
| fs | unlink |  | median_ns 1.06e+07 | 1.14e+07 |  |
| fs | readdir |  | median_ns 4.41e+06 | 8.19e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.078e+05 | 2.729e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.01e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.801e+05 | 6.602e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.54e+06 | 2.01e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.547e+05 | 4.94e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.53e+06 | 2.01e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.55e+06 | 3.5e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.15e+07 | 1.37e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.075e+05 | 2.262e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.57e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.12e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.401e+05 | 2.38e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.56e+06 | 2.26e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.124e+05 | 8.399e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.58e+06 | 2.23e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.09e+06 | 4.01e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.19e+07 | 1.53e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.061e+05 | 2.352e+05 |  |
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
| risky | lock_add_aligned32 |  | median_ns 14.83 | 77.55 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 14.9 | 23.11 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 1462 | 1463 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 1.191e+04 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 29.71 | 111 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
