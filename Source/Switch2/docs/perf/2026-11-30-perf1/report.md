# Performance run 2026-11-30-perf1

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0dd14c, w1796068288.
Records: 336 native, 338 guest, 21 workloads.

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
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1611 | 0.0939 | 1.716 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1649 | 0.09391 | 1.756 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1654 | 0.09394 | 1.761 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1934 | 0.09629 | 2.008 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.1891 | 0.09471 | 1.997 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1888 | 0.09398 | 2.009 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.04 | 4.006 | 3.006 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 20.04 | 11.58 | 1.73 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 23.35 | 15.67 | 1.491 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 150.4 | 39.85 | 3.775 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 253.6 | 168.3 | 1.507 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 281.7 | 198.9 | 1.416 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 21.71 | 0.06372 | 340.7 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 21.72 | 0.08142 | 266.8 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 21.75 | 0.1168 | 186.2 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 21.75 | 0.1186 | 183.4 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 21.81 | 0.1085 | 201 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 21.82 | 0.1058 | 206.1 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 46.06 | 4.007 | 11.49 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 33.06 | 3.342 | 9.893 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 31.68 | 3.339 | 9.487 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 43.55 | 6.83 | 6.376 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 84.9 | 9.684 | 8.767 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 115.7 | 20.04 | 5.775 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 384.7 | 79 | 4.87 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1348 | 308.5 | 4.371 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 5910 | 1105 | 5.35 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.428e+04 | 4169 | 5.823 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.775e+04 | 2.455e+04 | 3.982 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.933e+05 | 1.23e+05 | 3.198 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.56e+06 | 4.596e+05 | 3.398 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.08e+06 | 1.79e+06 | 3.409 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.43e+07 | 7.15e+06 | 3.39 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 37.78 | 4.007 | 9.429 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 37.46 | 3.339 | 11.22 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 37.02 | 3.382 | 10.95 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 47.22 | 5.722 | 8.252 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 93.88 | 12.04 | 7.799 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 142.2 | 22.18 | 6.412 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 426.1 | 93.28 | 4.568 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1658 | 358.4 | 4.624 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6560 | 1356 | 4.839 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.614e+04 | 5186 | 5.04 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.037e+05 | 3.018e+04 | 3.438 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.14e+05 | 1.276e+05 | 3.245 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.66e+06 | 4.916e+05 | 3.386 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.34e+06 | 1.92e+06 | 3.308 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.53e+07 | 7.63e+06 | 3.319 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 47.91 | 11.98 | 3.999 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 48.54 | 12.36 | 3.927 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 35.9 | 13.96 | 2.571 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 43.79 | 15.14 | 2.892 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 103.9 | 23.53 | 4.415 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 134.3 | 20.98 | 6.404 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 404.5 | 93.47 | 4.327 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1373 | 380.5 | 3.608 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5534 | 1536 | 3.602 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.239e+04 | 6265 | 3.573 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.773e+04 | 3.641e+04 | 2.409 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.505e+05 | 1.449e+05 | 2.418 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.53e+06 | 5.827e+05 | 2.62 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 6.09e+06 | 2.33e+06 | 2.62 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.43e+07 | 9.3e+06 | 2.613 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 45.65 | 11.98 | 3.811 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 37.4 | 11.72 | 3.19 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 35.25 | 14.23 | 2.477 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 45.78 | 17.24 | 2.656 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 103.7 | 23.04 | 4.502 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 151.5 | 22.81 | 6.644 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 426.5 | 95.92 | 4.447 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1637 | 384 | 4.264 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5679 | 1544 | 3.678 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.248e+04 | 6279 | 3.58 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.944e+04 | 3.641e+04 | 2.456 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.594e+05 | 1.449e+05 | 2.48 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.53e+06 | 5.832e+05 | 2.617 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 6.04e+06 | 2.33e+06 | 2.595 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.43e+07 | 9.29e+06 | 2.613 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 41.73 | 3.094 | 13.49 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 25.8 | 4.007 | 6.438 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 25.8 | 6.01 | 4.294 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 35.52 | 6.012 | 5.908 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 44.78 | 7.013 | 6.386 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 64.67 | 9.02 | 7.17 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 203.2 | 33.02 | 6.153 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 1.237e+04 | 129 | 95.82 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 4.946e+04 | 518.2 | 95.46 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 1.978e+05 | 2082 | 95.03 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 7.903e+05 | 8328 | 94.89 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 3.16e+06 | 5.745e+04 | 55.06 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 1.28e+07 | 2.549e+05 | 50.06 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 5.11e+07 | 1.05e+06 | 48.9 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 2.04e+08 | 4.22e+06 | 48.45 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 29.31 | 3.166 | 9.257 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 28.98 | 4.007 | 7.233 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 30.93 | 3.506 | 8.823 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 39.03 | 8.076 | 4.832 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 46.75 | 9.767 | 4.786 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 85.02 | 12.05 | 7.057 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 219.3 | 35.07 | 6.251 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 1.238e+04 | 133.2 | 92.94 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 4.94e+04 | 522 | 94.62 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 1.975e+05 | 2086 | 94.67 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 7.903e+05 | 8332 | 94.84 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 3.16e+06 | 5.712e+04 | 55.4 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 1.28e+07 | 2.544e+05 | 50.39 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 5.13e+07 | 1.05e+06 | 48.84 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 2.05e+08 | 4.22e+06 | 48.64 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 39.06 | 5.009 | 7.798 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 38.14 | 4.827 | 7.903 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 48.31 | 5.74 | 8.415 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 71.21 | 9.578 | 7.435 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 114.4 | 17.09 | 6.693 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 183 | 22.93 | 7.981 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 635.4 | 83.42 | 7.617 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2352 | 312.6 | 7.522 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9926 | 1227 | 8.093 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.048e+04 | 6262 | 6.464 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.621e+05 | 3.476e+04 | 4.663 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.483e+05 | 1.563e+05 | 4.147 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.59e+06 | 6.242e+05 | 4.153 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.305 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.15e+07 | 9.56e+06 | 4.34 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 39 | 5.009 | 7.787 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 38.13 | 5.148 | 7.408 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 49.65 | 6.162 | 8.057 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 73.34 | 10.52 | 6.972 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 118.9 | 19.07 | 6.237 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 219.1 | 29.75 | 7.365 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 672.3 | 100.5 | 6.692 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2658 | 412.5 | 6.444 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.075e+04 | 1626 | 6.612 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.309e+04 | 9170 | 4.699 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.721e+05 | 3.654e+04 | 4.711 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.88e+05 | 1.587e+05 | 4.335 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.75e+06 | 6.457e+05 | 4.26 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.262 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.4e+07 | 1.03e+07 | 4.257 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 30.62 | 5.62 | 5.449 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 31.05 | 5.619 | 5.525 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 45.99 | 8.234 | 5.586 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 46.15 | 10.11 | 4.565 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 79.04 | 12.99 | 6.083 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 104.5 | 19.84 | 5.269 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 289.8 | 67.15 | 4.316 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 882.3 | 261.4 | 3.376 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3290 | 1062 | 3.098 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.313e+04 | 4159 | 3.156 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.284e+04 | 1.655e+04 | 3.192 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.129e+05 | 7.628e+04 | 2.791 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.53e+05 | 3.19e+05 | 2.988 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 3.8e+06 | 1.23e+06 | 3.098 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.52e+07 | 4.96e+06 | 3.073 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 31.27 | 5.706 | 5.48 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 31.26 | 5.737 | 5.449 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 45.33 | 8.423 | 5.381 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 79.87 | 11.26 | 7.09 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 90.69 | 14.36 | 6.314 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 114.6 | 21.12 | 5.425 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 300 | 68.87 | 4.356 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 866 | 261.3 | 3.314 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3323 | 1064 | 3.123 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.32e+04 | 4157 | 3.176 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.304e+04 | 1.653e+04 | 3.208 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.129e+05 | 7.829e+04 | 2.72 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.539e+05 | 3.206e+05 | 2.976 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.81e+06 | 1.22e+06 | 3.107 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.52e+07 | 4.93e+06 | 3.083 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.62e+06 | 9.237e+05 | 1.759 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.72e+06 | 1.44e+06 | 1.194 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.71e+06 | 1.01e+06 | 1.698 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 3.14e+06 | 1.53e+06 | 2.051 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 5.43e+06 | 1.85e+06 | 2.939 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 1.04e+07 | 2.6e+06 | 3.998 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 2.2e+07 | 3.89e+06 | 5.662 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 4.22e+07 | 6.43e+06 | 6.564 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 8.37e+07 | 1.15e+07 | 7.29 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 1.61e+08 | 2.18e+07 | 7.38 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 1.82e+05 | 3.395e+04 | 5.359 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 2.891e+05 | 1.441e+05 | 2.006 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 3.995e+05 | 2.231e+05 | 1.79 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 6.454e+05 | 3.272e+05 | 1.972 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 1.16e+06 | 5.615e+05 | 2.068 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 2.22e+06 | 9.648e+05 | 2.302 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 4.38e+06 | 2.13e+06 | 2.062 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 4.28e+06 | 2.13e+06 | 2.015 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 8.92e+06 | 3.33e+06 | 2.679 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 1.71e+07 | 5.67e+06 | 3.013 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 3.71e+07 | 1.03e+07 | 3.606 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 4.178e+05 | 2.514e+05 | 1.662 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 4.299e+05 | 2.642e+05 | 1.627 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.35e+07 | 2.83e+06 | 4.777 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 2.019e+05 | 5.098e+04 | 3.96 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.59e+06 | 3.904e+05 | 4.074 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 6.368e+05 | 2.836e+05 | 2.246 |
| fs.rename | fs.sd.rename |  | 2.36e+06 | 1.43e+06 | 1.649 |
| fs.unlink | fs.sd.delete |  | 2e+07 | 1.15e+06 | 17.43 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 3.34e+06 | 9.083e+05 | 3.682 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.73e+06 | 3.709e+04 | 73.48 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.157e+04 | 5041 | 2.296 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 640.9 | 377.2 | 1.699 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 91.01 | 13.27 | 6.857 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 6.086e+04 | 5.162e+04 | 1.179 |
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
| cpu | dependent_add |  | median_ns 1.002 | 1.011 |  |
| cpu | dependent_imul64 |  | median_ns 2.004 | 2.023 |  |
| cpu | div64 |  | median_ns 7.032 | 7.049 |  |
| cpu | add_adc_chain |  | median_ns 3.006 | 3.007 |  |
| cpu | pushf_popf |  | median_ns 36.08 | 38.71 |  |
| cpu | branch_random |  | median_ns 4.061 | 4.067 |  |
| cpu | crc32_sse42 |  | median_ns 0.4195 | 0.4326 | gb_per_s=2.384 |
| cpu | aesenc_latency |  | median_ns 0.00349 | 0.7284 |  |
| cpu | pclmulqdq_latency |  | median_ns 0.00352 | 0.00899 |  |
| cpu | sha256rnds2_latency |  | median_ns 0.00342 | 0.01069 |  |
| cpu | popcnt |  | median_ns 5.645 | 7.484 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09404 | 0.1026 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 501.3 | 501.5 |  |
| cpu | x87_fsqrt |  | median_ns 398.9 | 399 |  |
| cpu | x87_fsin |  | median_ns 1767 | 1768 |  |
| cpu | cpuid_leaf0 |  | median_ns 74.84 | 89.51 |  |
| cpu | rdtsc |  | median_ns 25.43 | 28.4 |  |
| cpu | lock_add |  | median_ns 91.01 | 91.19 |  |
| cpu | mfence |  | median_ns 7.266 | 7.605 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 6.309 | 6.36 | gb_per_s=0.1585 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1611 | 0.2002 | gb_per_s=6.206 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1767 | 0.1914 | gb_per_s=5.658 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 21.71 | 21.75 | gb_per_s=0.04607 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 3.42 | 3.465 | gb_per_s=0.2924 |
| memory | read_scalar | {"bytes": 262144} | median_ns 6.199 | 6.207 | gb_per_s=0.1613 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1649 | 0.1837 | gb_per_s=6.065 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1928 | 0.1963 | gb_per_s=5.187 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 21.72 | 21.74 | gb_per_s=0.04604 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 3.949 | 3.995 | gb_per_s=0.2532 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 6.133 | 6.135 | gb_per_s=0.163 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1654 | 0.1786 | gb_per_s=6.046 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.2041 | 0.2082 | gb_per_s=4.899 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 21.75 | 21.75 | gb_per_s=0.04599 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 4.012 | 4.013 | gb_per_s=0.2492 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 6.101 | 6.106 | gb_per_s=0.1639 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1934 | 0.2045 | gb_per_s=5.171 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4414 | 0.4449 | gb_per_s=2.266 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 21.75 | 21.75 | gb_per_s=0.04598 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 4.047 | 4.047 | gb_per_s=0.2471 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.2233 | 0.2462 | gb_per_s=4.478 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.1891 | 0.1965 | gb_per_s=5.287 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.4354 | 0.456 | gb_per_s=2.297 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 21.81 | 21.82 | gb_per_s=0.04585 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 4.045 | 4.071 | gb_per_s=0.2472 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2225 | 0.2234 | gb_per_s=4.495 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1888 | 0.1933 | gb_per_s=5.296 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.4355 | 0.4367 | gb_per_s=2.296 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 21.82 | 21.82 | gb_per_s=0.04584 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 4.044 | 4.044 | gb_per_s=0.2473 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.04 | 12.13 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 20.04 | 20.07 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 23.35 | 23.55 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 150.4 | 152.1 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 253.6 | 253.7 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 281.7 | 281.8 |  |
| memory | load_crossing_page |  | median_ns 114 | 114.9 |  |
| memory | load_aligned_strided |  | median_ns 99.98 | 100.7 |  |
| memory | load16_crossing_line |  | median_ns 6.654 | 10.11 |  |
| memory | push_pop_pair2 |  | median_ns 20 | 20.17 |  |
| memory | mmap_munmap_64k |  | median_ns 8.166e+04 | 8.624e+04 |  |
| memory | mprotect_64k |  | median_ns 9.779e+04 | 1.002e+05 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 98.09 | 99.19 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 97.71 | 98.73 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3628 | 0.3633 | gb_per_s=2.756 |
| memory | lock_xadd |  | median_ns 96.36 | 96.42 |  |
| memory | lock_cmpxchg |  | median_ns 100.4 | 100.4 |  |
| memory | xchg_mem |  | median_ns 96.17 | 96.22 |  |
| jit | first_call |  | median_ns 4.369e+04 | 6.631e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 265 | 323 |  |
| jit | indirect_call_256 |  | median_ns 524.1 | 531.7 |  |
| jit | indirect_call_same |  | median_ns 22.28 | 22.67 |  |
| jit | first_call_4000_instructions |  | median_ns 1514 | 1762 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 3.996e+05 | 4.105e+05 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 79.84 | 180.8 |  |
| jit | mprotect_patch_cycle |  | median_ns 3.762e+05 | 3.847e+05 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 19.33 | 27.23 |  |
| syscalls | getpid |  | median_ns 2405 | 2409 |  |
| syscalls | gettid |  | median_ns 2407 | 2414 |  |
| syscalls | getuid |  | median_ns 2413 | 2415 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 2932 | 2947 |  |
| syscalls | clock_gettime_realtime |  | median_ns 2935 | 2965 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 2716 | 2717 |  |
| syscalls | gettimeofday |  | median_ns 2704 | 2710 |  |
| syscalls | sched_yield |  | median_ns 2678 | 2679 |  |
| syscalls | sigprocmask |  | median_ns 2863 | 2874 |  |
| syscalls | futex_wake_nobody |  | median_ns 2545 | 2552 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 2817 | 4435 |  |
| syscalls | write_dev_null_1 |  | median_ns 2586 | 2588 |  |
| syscalls | write_dev_null_64k |  | median_ns 2583 | 2627 |  |
| syscalls | read_dev_zero_1 |  | median_ns 3347 | 3378 |  |
| syscalls | read_dev_zero_64k |  | median_ns 4905 | 4941 |  |
| syscalls | fstat |  | median_ns 4803 | 4805 |  |
| syscalls | stat_etc_passwd |  | median_ns 2.111e+05 | 2.115e+05 |  |
| syscalls | stat_missing |  | median_ns 1.94e+06 | 2.07e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 4.913e+04 | 4.933e+04 |  |
| syscalls | open_close_etc_passwd |  | median_ns 1.919e+05 | 1.923e+05 |  |
| syscalls | getcwd |  | median_ns 3394 | 3397 |  |
| syscalls | poll_ready |  | median_ns 3297 | 3301 |  |
| syscalls | select_ready |  | median_ns 4123 | 4148 |  |
| syscalls | epoll_wait_ready |  | median_ns 3076 | 3097 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.211e+04 | 1.212e+04 |  |
| syscalls | brk_query |  | median_ns 4108 | 4161 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 7.923e+04 | 8.278e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 7.712e+04 | 7.719e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.157e+04 | 1.29e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 8.074e+04 | 8.326e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 8.151e+04 | 8.397e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.811e+04 | 2.813e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 7136 | 7232 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 6.086e+04 | 6.224e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.01e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.73e+06 | 3.33e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.62e+07 | 1.66e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 1.63e+08 | 1.66e+08 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 1.52e+08 | 1.54e+08 |  |
| threads | tso_cost |  |  |  | ratio=1.98 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.26e+07 | 6.26e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.03e+07 | 6.03e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.01e+07 | 7.19e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 8.33e+07 | 8.81e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 1641 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 640.9 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 46.06 | 46.14 | gb_per_s=0.1737 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 47.91 | 48.35 | gb_per_s=0.167 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 41.73 | 42.88 | gb_per_s=0.1917 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 39.06 | 39.07 | gb_per_s=0.2048 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 30.62 | 30.63 | gb_per_s=0.2612 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 33.06 | 33.07 | gb_per_s=0.4839 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 48.54 | 48.66 | gb_per_s=0.3297 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 25.8 | 26.12 | gb_per_s=0.6202 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 38.14 | 38.15 | gb_per_s=0.4195 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 31.05 | 31.05 | gb_per_s=0.5153 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 31.68 | 31.69 | gb_per_s=1.01 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 35.9 | 36.02 | gb_per_s=0.8914 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 25.8 | 26.26 | gb_per_s=1.24 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 48.31 | 48.38 | gb_per_s=0.6624 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 45.99 | 46.19 | gb_per_s=0.6957 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 43.55 | 43.58 | gb_per_s=1.47 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 43.79 | 43.98 | gb_per_s=1.461 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 35.52 | 35.53 | gb_per_s=1.802 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 71.21 | 71.24 | gb_per_s=0.8988 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 46.15 | 46.19 | gb_per_s=1.387 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 84.9 | 85.45 | gb_per_s=1.508 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 103.9 | 103.9 | gb_per_s=1.232 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 44.78 | 46.69 | gb_per_s=2.858 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 114.4 | 114.4 | gb_per_s=1.119 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 79.04 | 79.29 | gb_per_s=1.619 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 115.7 | 117.6 | gb_per_s=2.213 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 134.3 | 136.5 | gb_per_s=1.905 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 64.67 | 65.47 | gb_per_s=3.958 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 183 | 183.5 | gb_per_s=1.399 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 104.5 | 104.6 | gb_per_s=2.449 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 384.7 | 385.7 | gb_per_s=2.662 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 404.5 | 410.2 | gb_per_s=2.532 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 203.2 | 204.1 | gb_per_s=5.04 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 635.4 | 635.7 | gb_per_s=1.611 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 289.8 | 290.2 | gb_per_s=3.533 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1348 | 1351 | gb_per_s=3.038 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1373 | 1438 | gb_per_s=2.984 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 1.237e+04 | 1.237e+04 | gb_per_s=0.3312 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2352 | 2353 | gb_per_s=1.742 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 882.3 | 882.6 | gb_per_s=4.642 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 5910 | 5950 | gb_per_s=2.772 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5534 | 5602 | gb_per_s=2.961 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 4.946e+04 | 4.947e+04 | gb_per_s=0.3312 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9926 | 9931 | gb_per_s=1.651 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3290 | 3304 | gb_per_s=4.98 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.428e+04 | 2.439e+04 | gb_per_s=2.7 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.239e+04 | 2.241e+04 | gb_per_s=2.927 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 1.978e+05 | 1.978e+05 | gb_per_s=0.3313 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.048e+04 | 4.053e+04 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.313e+04 | 1.316e+04 | gb_per_s=4.993 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.775e+04 | 9.839e+04 | gb_per_s=2.682 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.773e+04 | 8.909e+04 | gb_per_s=2.988 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 7.903e+05 | 7.904e+05 | gb_per_s=0.3317 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.621e+05 | 1.622e+05 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.284e+04 | 5.286e+04 | gb_per_s=4.961 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.933e+05 | 3.959e+05 | gb_per_s=2.666 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.505e+05 | 3.591e+05 | gb_per_s=2.992 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 3.16e+06 | 3.16e+06 | gb_per_s=0.3315 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.483e+05 | 6.493e+05 | gb_per_s=1.617 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.129e+05 | 2.135e+05 | gb_per_s=4.924 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.56e+06 | 1.57e+06 | gb_per_s=2.686 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.53e+06 | 1.55e+06 | gb_per_s=2.747 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 1.28e+07 | 1.28e+07 | gb_per_s=0.3287 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.59e+06 | 2.6e+06 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.53e+05 | 9.558e+05 | gb_per_s=4.401 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.08e+06 | 6.11e+06 | gb_per_s=2.757 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 6.09e+06 | 6.24e+06 | gb_per_s=2.753 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 5.11e+07 | 5.11e+07 | gb_per_s=0.3283 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.619 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 3.8e+06 | 3.81e+06 | gb_per_s=4.418 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.43e+07 | 2.43e+07 | gb_per_s=2.767 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.43e+07 | 2.45e+07 | gb_per_s=2.762 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 2.04e+08 | 2.05e+08 | gb_per_s=0.3283 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.15e+07 | 4.15e+07 | gb_per_s=1.618 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.52e+07 | 1.53e+07 | gb_per_s=4.406 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 37.78 | 37.96 | gb_per_s=0.2118 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 45.65 | 45.73 | gb_per_s=0.1752 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 29.31 | 30.54 | gb_per_s=0.2729 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 39 | 39.01 | gb_per_s=0.2051 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 31.27 | 31.28 | gb_per_s=0.2559 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 37.46 | 37.51 | gb_per_s=0.4271 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 37.4 | 38.02 | gb_per_s=0.4278 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 28.98 | 29.05 | gb_per_s=0.5521 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 38.13 | 38.16 | gb_per_s=0.4196 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 31.26 | 31.28 | gb_per_s=0.5119 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 37.02 | 37.1 | gb_per_s=0.8643 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 35.25 | 35.48 | gb_per_s=0.9078 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 30.93 | 31.11 | gb_per_s=1.034 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 49.65 | 49.67 | gb_per_s=0.6445 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 45.33 | 45.35 | gb_per_s=0.706 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 47.22 | 47.69 | gb_per_s=1.355 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 45.78 | 46.22 | gb_per_s=1.398 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 39.03 | 39.1 | gb_per_s=1.64 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 73.34 | 73.35 | gb_per_s=0.8726 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 79.87 | 80.54 | gb_per_s=0.8013 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 93.88 | 94.68 | gb_per_s=1.363 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 103.7 | 103.9 | gb_per_s=1.234 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 46.75 | 47.59 | gb_per_s=2.738 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 118.9 | 119.6 | gb_per_s=1.076 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 90.69 | 91.05 | gb_per_s=1.411 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 142.2 | 143.1 | gb_per_s=1.8 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 151.5 | 151.9 | gb_per_s=1.689 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 85.02 | 85.49 | gb_per_s=3.011 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 219.1 | 219.5 | gb_per_s=1.168 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 114.6 | 115 | gb_per_s=2.234 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 426.1 | 426.4 | gb_per_s=2.403 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 426.5 | 428.9 | gb_per_s=2.401 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 219.3 | 220.2 | gb_per_s=4.67 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 672.3 | 673.4 | gb_per_s=1.523 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 300 | 301.2 | gb_per_s=3.413 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1658 | 1739 | gb_per_s=2.471 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1637 | 1639 | gb_per_s=2.502 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 1.238e+04 | 1.239e+04 | gb_per_s=0.3308 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2658 | 2660 | gb_per_s=1.541 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 866 | 869.5 | gb_per_s=4.73 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6560 | 6712 | gb_per_s=2.498 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5679 | 5726 | gb_per_s=2.885 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 4.94e+04 | 4.94e+04 | gb_per_s=0.3317 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.075e+04 | 1.076e+04 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3323 | 3338 | gb_per_s=4.931 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.614e+04 | 2.638e+04 | gb_per_s=2.507 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.248e+04 | 2.27e+04 | gb_per_s=2.915 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 1.975e+05 | 1.975e+05 | gb_per_s=0.3318 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.309e+04 | 4.313e+04 | gb_per_s=1.521 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.32e+04 | 1.33e+04 | gb_per_s=4.963 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.037e+05 | 1.044e+05 | gb_per_s=2.527 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.944e+04 | 9.016e+04 | gb_per_s=2.931 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 7.903e+05 | 7.905e+05 | gb_per_s=0.3317 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.721e+05 | 1.722e+05 | gb_per_s=1.523 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.304e+04 | 5.306e+04 | gb_per_s=4.943 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.14e+05 | 4.176e+05 | gb_per_s=2.533 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.594e+05 | 3.598e+05 | gb_per_s=2.918 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 3.16e+06 | 3.16e+06 | gb_per_s=0.3314 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.88e+05 | 6.884e+05 | gb_per_s=1.524 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.129e+05 | 2.132e+05 | gb_per_s=4.924 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.66e+06 | 1.68e+06 | gb_per_s=2.519 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.53e+06 | 1.54e+06 | gb_per_s=2.749 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 1.28e+07 | 1.28e+07 | gb_per_s=0.3272 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.75e+06 | 2.75e+06 | gb_per_s=1.525 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.539e+05 | 9.557e+05 | gb_per_s=4.397 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.34e+06 | 6.35e+06 | gb_per_s=2.647 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 6.04e+06 | 6.18e+06 | gb_per_s=2.779 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 5.13e+07 | 5.13e+07 | gb_per_s=0.327 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.527 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.81e+06 | 3.82e+06 | gb_per_s=4.409 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.53e+07 | 2.54e+07 | gb_per_s=2.651 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.43e+07 | 2.44e+07 | gb_per_s=2.763 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 2.05e+08 | 2.05e+08 | gb_per_s=0.3269 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.4e+07 | 4.4e+07 | gb_per_s=1.525 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.52e+07 | 1.52e+07 | gb_per_s=4.414 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.62e+06 | 2.15e+06 | mb_per_s=2.392, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.72e+06 | 2.27e+06 | mb_per_s=9.06, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.71e+06 | 2.53e+06 | mb_per_s=34.58, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 3.14e+06 | 3.78e+06 | mb_per_s=41.86, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 5.43e+06 | 5.97e+06 | mb_per_s=47.41, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 1.04e+07 | 1.09e+07 | mb_per_s=49.78, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 2.2e+07 | 2.28e+07 | mb_per_s=47.82, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 4.22e+07 | 4.34e+07 | mb_per_s=49.23, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 8.37e+07 | 8.78e+07 | mb_per_s=49.92, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 1.61e+08 | 1.7e+08 | mb_per_s=52.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 1.82e+05 | 4.085e+05 | mb_per_s=17.54, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 2.891e+05 | 5.232e+05 | mb_per_s=53.33, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 3.995e+05 | 6.978e+05 | mb_per_s=144.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 6.454e+05 | 9.889e+05 | mb_per_s=181.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 1.16e+06 | 1.97e+06 | mb_per_s=205.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 2.22e+06 | 3.05e+06 | mb_per_s=226.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 4.38e+06 | 5.32e+06 | mb_per_s=234.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 4.28e+06 | 5.49e+06 | mb_per_s=233.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 8.92e+06 | 9.71e+06 | mb_per_s=239.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 1.71e+07 | 1.82e+07 | mb_per_s=244, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 3.71e+07 | 3.95e+07 | mb_per_s=223.2, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 4.178e+05 | 6.934e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 4.299e+05 | 7.98e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 119.3 |  | mb_per_s=2.334e+04 |
| fs | create_write_4k_close |  | median_ns 1.35e+07 | 1.44e+07 |  |
| fs | stat_hit |  | median_ns 2.019e+05 | 3.858e+05 |  |
| fs | stat_miss |  | median_ns 1.59e+06 | 2.02e+06 |  |
| fs | open_read_4k_close |  | median_ns 6.368e+05 | 1.18e+06 |  |
| fs | rename |  | median_ns 2.36e+06 | 3.25e+06 |  |
| fs | mkdir_rmdir |  | median_ns 3.57e+07 | 3.74e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.84e+06 | 4.74e+06 |  |
| fs | chmod |  | median_ns 1.45e+06 | 1.97e+06 |  |
| fs | link_unlink |  | median_ns 3.66e+06 | 4.9e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 3.34e+06 | 4.18e+06 |  |
| fs | unlink |  | median_ns 2e+07 | 2.26e+07 |  |
| fs | readdir |  | median_ns 4.22e+06 | 8.34e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.62e+05 | 3.682e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.06e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 3.48e+05 | 7.844e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.08e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 4.264e+05 | 7.538e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.59e+06 | 2.09e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.72e+06 | 4.11e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.24e+07 | 2.44e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.647e+05 | 3.384e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.83e+07 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.17e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.866e+05 | 2.54e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.24e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 5.024e+05 | 1e+06 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.6e+06 | 2.1e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.38e+06 | 4.27e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.23e+07 | 2.6e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.639e+05 | 3.647e+05 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 2e+07 |  |  |
| risky | lock_add_aligned32 |  | median_ns 87.6 | 138.9 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 87.26 | 98.29 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 1602 | 1607 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 1.302e+04 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 109.3 | 160.1 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 21.9 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 26.62 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 61.19 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 39.01 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 106.6 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 36.8 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 8.777 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.4867 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 9.801 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 22.22 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 74.97 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 9.827 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 100.1 |  | status=exit 0 |
| workloads | find_usr |  | seconds 25.03 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 15.08 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 33.42 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.5767 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 13.99 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 16.7 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.7503 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
