# Performance run 2026-12-01-perf5a

Commits: FEX-2611-78-ga1a2b11c12c1-dirty. Runs: 00001d5363688f36, g6b0eecfe, w1796140710.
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
| memory.read_sse | memory.read_bandwidth | {"bytes": 16384} | 0.1609 | 0.0939 | 1.714 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 262144} | 0.1623 | 0.09391 | 1.728 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 1048576} | 0.1617 | 0.09394 | 1.721 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 4194304} | 0.1916 | 0.09629 | 1.99 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 16777216} | 0.1911 | 0.09471 | 2.018 |
| memory.read_sse | memory.read_bandwidth | {"bytes": 67108864} | 0.1915 | 0.09398 | 2.037 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16384} | 12.05 | 4.006 | 3.006 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 262144} | 19.6 | 11.58 | 1.692 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 1048576} | 21.05 | 15.67 | 1.343 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 4194304} | 149.7 | 39.85 | 3.757 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 16777216} | 251.7 | 168.3 | 1.496 |
| memory.pointer_chase | memory.pointer_chase | {"bytes": 67108864} | 280.2 | 198.9 | 1.409 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16384} | 0.0869 | 0.06372 | 1.364 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 262144} | 0.1855 | 0.08142 | 2.278 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 1048576} | 0.1429 | 0.1168 | 1.223 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 4194304} | 0.1208 | 0.1186 | 1.019 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 16777216} | 0.1124 | 0.1085 | 1.036 |
| memory.rep_movsb | memory.memcpy_bandwidth | {"bytes": 67108864} | 0.1098 | 0.1058 | 1.038 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 0} | 33.11 | 4.007 | 8.264 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 0} | 30.88 | 3.342 | 9.24 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 0} | 31.06 | 3.339 | 9.301 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 0} | 44.7 | 6.83 | 6.545 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 0} | 83.05 | 9.684 | 8.576 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 0} | 112.8 | 20.04 | 5.631 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 0} | 384.1 | 79 | 4.861 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 0} | 1346 | 308.5 | 4.365 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 0} | 6018 | 1105 | 5.447 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 0} | 2.462e+04 | 4169 | 5.905 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 0} | 9.952e+04 | 2.455e+04 | 4.054 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 0} | 3.943e+05 | 1.23e+05 | 3.207 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 0} | 1.6e+06 | 4.596e+05 | 3.479 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 0} | 6.11e+06 | 1.79e+06 | 3.421 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 0} | 2.44e+07 | 7.15e+06 | 3.417 |
| libc.memcpy | libc.memcpy | {"bytes": 8, "misalign": 1} | 33.46 | 4.007 | 8.351 |
| libc.memcpy | libc.memcpy | {"bytes": 16, "misalign": 1} | 30.49 | 3.339 | 9.13 |
| libc.memcpy | libc.memcpy | {"bytes": 32, "misalign": 1} | 30.52 | 3.382 | 9.024 |
| libc.memcpy | libc.memcpy | {"bytes": 64, "misalign": 1} | 44.55 | 5.722 | 7.786 |
| libc.memcpy | libc.memcpy | {"bytes": 128, "misalign": 1} | 91.09 | 12.04 | 7.568 |
| libc.memcpy | libc.memcpy | {"bytes": 256, "misalign": 1} | 140.8 | 22.18 | 6.346 |
| libc.memcpy | libc.memcpy | {"bytes": 1024, "misalign": 1} | 425.2 | 93.28 | 4.559 |
| libc.memcpy | libc.memcpy | {"bytes": 4096, "misalign": 1} | 1723 | 358.4 | 4.808 |
| libc.memcpy | libc.memcpy | {"bytes": 16384, "misalign": 1} | 6663 | 1356 | 4.915 |
| libc.memcpy | libc.memcpy | {"bytes": 65536, "misalign": 1} | 2.635e+04 | 5186 | 5.08 |
| libc.memcpy | libc.memcpy | {"bytes": 262144, "misalign": 1} | 1.052e+05 | 3.018e+04 | 3.486 |
| libc.memcpy | libc.memcpy | {"bytes": 1048576, "misalign": 1} | 4.185e+05 | 1.276e+05 | 3.28 |
| libc.memcpy | libc.memcpy | {"bytes": 4194304, "misalign": 1} | 1.66e+06 | 4.916e+05 | 3.377 |
| libc.memcpy | libc.memcpy | {"bytes": 16777216, "misalign": 1} | 6.39e+06 | 1.92e+06 | 3.333 |
| libc.memcpy | libc.memcpy | {"bytes": 67108864, "misalign": 1} | 2.55e+07 | 7.63e+06 | 3.34 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 0} | 32.42 | 11.98 | 2.706 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 0} | 32.85 | 12.36 | 2.658 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 0} | 30.27 | 13.96 | 2.167 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 0} | 44.01 | 15.14 | 2.906 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 0} | 105.7 | 23.53 | 4.49 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 0} | 133.9 | 20.98 | 6.383 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 0} | 396 | 93.47 | 4.237 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 0} | 1411 | 380.5 | 3.707 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 0} | 5604 | 1536 | 3.648 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 0} | 2.139e+04 | 6265 | 3.414 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 0} | 8.884e+04 | 3.641e+04 | 2.44 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 0} | 3.559e+05 | 1.449e+05 | 2.456 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 0} | 1.53e+06 | 5.827e+05 | 2.62 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 0} | 6.1e+06 | 2.33e+06 | 2.623 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 0} | 2.42e+07 | 9.3e+06 | 2.605 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 8, "misalign": 1} | 32.59 | 11.98 | 2.721 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16, "misalign": 1} | 33.53 | 11.72 | 2.861 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 32, "misalign": 1} | 30.51 | 14.23 | 2.144 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 64, "misalign": 1} | 45.16 | 17.24 | 2.62 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 128, "misalign": 1} | 102.9 | 23.04 | 4.465 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 256, "misalign": 1} | 150.2 | 22.81 | 6.587 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1024, "misalign": 1} | 411.2 | 95.92 | 4.287 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4096, "misalign": 1} | 1624 | 384 | 4.228 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16384, "misalign": 1} | 5740 | 1544 | 3.718 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 65536, "misalign": 1} | 2.226e+04 | 6279 | 3.545 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 262144, "misalign": 1} | 8.795e+04 | 3.641e+04 | 2.415 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 1048576, "misalign": 1} | 3.541e+05 | 1.449e+05 | 2.443 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 4194304, "misalign": 1} | 1.52e+06 | 5.832e+05 | 2.613 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 16777216, "misalign": 1} | 6.05e+06 | 2.33e+06 | 2.602 |
| libc.memmove_overlap | libc.memmove_overlap | {"bytes": 67108864, "misalign": 1} | 2.4e+07 | 9.29e+06 | 2.584 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 0} | 24.18 | 3.094 | 7.816 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 0} | 21.03 | 4.007 | 5.249 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 0} | 21.04 | 6.01 | 3.502 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 0} | 35.19 | 6.012 | 5.854 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 0} | 45.51 | 7.013 | 6.489 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 0} | 66.22 | 9.02 | 7.341 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 0} | 217.8 | 33.02 | 6.595 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 0} | 241.9 | 129 | 1.874 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 0} | 732.1 | 518.2 | 1.413 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 0} | 2631 | 2082 | 1.264 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 0} | 1.308e+04 | 8328 | 1.571 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 0} | 6.832e+04 | 5.745e+04 | 1.189 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 0} | 2.64e+05 | 2.549e+05 | 1.036 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 0} | 1.06e+06 | 1.05e+06 | 1.016 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 0} | 4.26e+06 | 4.22e+06 | 1.01 |
| libc.memset | libc.memset | {"bytes": 8, "misalign": 1} | 24.73 | 3.166 | 7.809 |
| libc.memset | libc.memset | {"bytes": 16, "misalign": 1} | 20.78 | 4.007 | 5.185 |
| libc.memset | libc.memset | {"bytes": 32, "misalign": 1} | 20.82 | 3.506 | 5.939 |
| libc.memset | libc.memset | {"bytes": 64, "misalign": 1} | 34.87 | 8.076 | 4.317 |
| libc.memset | libc.memset | {"bytes": 128, "misalign": 1} | 45.04 | 9.767 | 4.611 |
| libc.memset | libc.memset | {"bytes": 256, "misalign": 1} | 77.5 | 12.05 | 6.433 |
| libc.memset | libc.memset | {"bytes": 1024, "misalign": 1} | 227.4 | 35.07 | 6.484 |
| libc.memset | libc.memset | {"bytes": 4096, "misalign": 1} | 259.1 | 133.2 | 1.944 |
| libc.memset | libc.memset | {"bytes": 16384, "misalign": 1} | 747.1 | 522 | 1.431 |
| libc.memset | libc.memset | {"bytes": 65536, "misalign": 1} | 2672 | 2086 | 1.281 |
| libc.memset | libc.memset | {"bytes": 262144, "misalign": 1} | 1.344e+04 | 8332 | 1.613 |
| libc.memset | libc.memset | {"bytes": 1048576, "misalign": 1} | 7.053e+04 | 5.712e+04 | 1.235 |
| libc.memset | libc.memset | {"bytes": 4194304, "misalign": 1} | 2.668e+05 | 2.544e+05 | 1.049 |
| libc.memset | libc.memset | {"bytes": 16777216, "misalign": 1} | 1.06e+06 | 1.05e+06 | 1.007 |
| libc.memset | libc.memset | {"bytes": 67108864, "misalign": 1} | 4.25e+06 | 4.22e+06 | 1.007 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 0} | 38.41 | 5.009 | 7.669 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 0} | 37.02 | 4.827 | 7.67 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 0} | 46.3 | 5.74 | 8.065 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 0} | 68.31 | 9.578 | 7.133 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 0} | 112.9 | 17.09 | 6.606 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 0} | 181 | 22.93 | 7.894 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 0} | 632.1 | 83.42 | 7.577 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 0} | 2351 | 312.6 | 7.519 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 0} | 9930 | 1227 | 8.096 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 0} | 4.057e+04 | 6262 | 6.478 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 0} | 1.626e+05 | 3.476e+04 | 4.677 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 0} | 6.499e+05 | 1.563e+05 | 4.157 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 0} | 2.6e+06 | 6.242e+05 | 4.162 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 0} | 1.04e+07 | 2.41e+06 | 4.319 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 0} | 4.16e+07 | 9.56e+06 | 4.35 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 8, "misalign": 1} | 38.47 | 5.009 | 7.681 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16, "misalign": 1} | 37.22 | 5.148 | 7.23 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 32, "misalign": 1} | 48.04 | 6.162 | 7.796 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 64, "misalign": 1} | 71.64 | 10.52 | 6.81 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 128, "misalign": 1} | 117.7 | 19.07 | 6.171 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 256, "misalign": 1} | 216 | 29.75 | 7.262 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1024, "misalign": 1} | 668.8 | 100.5 | 6.658 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4096, "misalign": 1} | 2653 | 412.5 | 6.432 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16384, "misalign": 1} | 1.075e+04 | 1626 | 6.613 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 65536, "misalign": 1} | 4.321e+04 | 9170 | 4.712 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 262144, "misalign": 1} | 1.728e+05 | 3.654e+04 | 4.73 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 1048576, "misalign": 1} | 6.906e+05 | 1.587e+05 | 4.352 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 4194304, "misalign": 1} | 2.76e+06 | 6.457e+05 | 4.273 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 16777216, "misalign": 1} | 1.1e+07 | 2.58e+06 | 4.279 |
| libc.memcmp_equal | libc.memcmp_equal | {"bytes": 67108864, "misalign": 1} | 4.41e+07 | 1.03e+07 | 4.27 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 0} | 28.22 | 5.62 | 5.02 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 0} | 28.18 | 5.619 | 5.015 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 0} | 43.47 | 8.234 | 5.279 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 0} | 43.49 | 10.11 | 4.303 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 0} | 77.83 | 12.99 | 5.99 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 0} | 101.4 | 19.84 | 5.11 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 0} | 287 | 67.15 | 4.274 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 0} | 873.3 | 261.4 | 3.341 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 0} | 3265 | 1062 | 3.074 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 0} | 1.301e+04 | 4159 | 3.129 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 0} | 5.286e+04 | 1.655e+04 | 3.193 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 0} | 2.096e+05 | 7.628e+04 | 2.747 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 0} | 9.544e+05 | 3.19e+05 | 2.992 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 0} | 3.8e+06 | 1.23e+06 | 3.096 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 0} | 1.52e+07 | 4.96e+06 | 3.071 |
| libc.strlen | libc.strlen | {"bytes": 8, "misalign": 1} | 28.38 | 5.706 | 4.973 |
| libc.strlen | libc.strlen | {"bytes": 16, "misalign": 1} | 28.38 | 5.737 | 4.947 |
| libc.strlen | libc.strlen | {"bytes": 32, "misalign": 1} | 44.09 | 8.423 | 5.234 |
| libc.strlen | libc.strlen | {"bytes": 64, "misalign": 1} | 78.76 | 11.26 | 6.991 |
| libc.strlen | libc.strlen | {"bytes": 128, "misalign": 1} | 89.91 | 14.36 | 6.26 |
| libc.strlen | libc.strlen | {"bytes": 256, "misalign": 1} | 113.1 | 21.12 | 5.354 |
| libc.strlen | libc.strlen | {"bytes": 1024, "misalign": 1} | 296.3 | 68.87 | 4.302 |
| libc.strlen | libc.strlen | {"bytes": 4096, "misalign": 1} | 862.7 | 261.3 | 3.301 |
| libc.strlen | libc.strlen | {"bytes": 16384, "misalign": 1} | 3296 | 1064 | 3.098 |
| libc.strlen | libc.strlen | {"bytes": 65536, "misalign": 1} | 1.304e+04 | 4157 | 3.137 |
| libc.strlen | libc.strlen | {"bytes": 262144, "misalign": 1} | 5.291e+04 | 1.653e+04 | 3.2 |
| libc.strlen | libc.strlen | {"bytes": 1048576, "misalign": 1} | 2.097e+05 | 7.829e+04 | 2.679 |
| libc.strlen | libc.strlen | {"bytes": 4194304, "misalign": 1} | 9.519e+05 | 3.206e+05 | 2.969 |
| libc.strlen | libc.strlen | {"bytes": 16777216, "misalign": 1} | 3.81e+06 | 1.22e+06 | 3.109 |
| libc.strlen | libc.strlen | {"bytes": 67108864, "misalign": 1} | 1.52e+07 | 4.93e+06 | 3.081 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4096} | 1.55e+06 | 9.237e+05 | 1.681 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 16384} | 1.67e+06 | 1.44e+06 | 1.158 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 65536} | 1.64e+06 | 1.01e+06 | 1.633 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 131072} | 2.2e+06 | 1.53e+06 | 1.437 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 262144} | 2.62e+06 | 1.85e+06 | 1.418 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 524288} | 3.11e+06 | 2.6e+06 | 1.195 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 1048576} | 4.35e+06 | 3.89e+06 | 1.118 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 2097152} | 7.05e+06 | 6.43e+06 | 1.096 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 4194304} | 1.24e+07 | 1.15e+07 | 1.076 |
| fs.sequential_write | fs.sd.sequential_write | {"transfer_bytes": 8388608} | 2.6e+07 | 2.18e+07 | 1.194 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4096} | 4.17e+04 | 3.395e+04 | 1.228 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 16384} | 1.512e+05 | 1.441e+05 | 1.049 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 65536} | 2.377e+05 | 2.231e+05 | 1.065 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 131072} | 3.361e+05 | 3.272e+05 | 1.027 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 262144} | 5.649e+05 | 5.615e+05 | 1.006 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 524288} | 9.755e+05 | 9.648e+05 | 1.011 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.17e+06 | 2.13e+06 | 1.023 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 1048576} | 2.19e+06 | 2.13e+06 | 1.03 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 2097152} | 3.38e+06 | 3.33e+06 | 1.014 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 4194304} | 5.69e+06 | 5.67e+06 | 1.003 |
| fs.sequential_read | fs.sd.sequential_read | {"transfer_bytes": 8388608} | 1.14e+07 | 1.03e+07 | 1.108 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 0} | 2.546e+05 | 2.514e+05 | 1.012 |
| fs.random_read_4k | fs.sd.random_read_4k | {"misalign": 123} | 2.684e+05 | 2.642e+05 | 1.016 |
| fs.create_write_4k_close | fs.sd.create_write_4k_close |  | 1.24e+07 | 2.83e+06 | 4.401 |
| fs.stat_hit | fs.sd.entry_type_hit |  | 1.528e+05 | 5.098e+04 | 2.997 |
| fs.stat_miss | fs.sd.entry_type_miss |  | 1.52e+06 | 3.904e+05 | 3.895 |
| fs.open_read_4k_close | fs.sd.open_read_4k_close |  | 4.851e+05 | 2.836e+05 | 1.711 |
| fs.rename | fs.sd.rename |  | 2.22e+06 | 1.43e+06 | 1.547 |
| fs.unlink | fs.sd.delete |  | 1.03e+07 | 1.15e+06 | 9.004 |
| fs.pwrite_4k_fsync | fs.sd.write_4k_flush |  | 3.01e+06 | 9.083e+05 | 3.314 |
| syscalls.pthread_create_join | threads.create_start_join |  | 2.02e+06 | 3.709e+04 | 54.58 |
| syscalls.futex_round_trip_threads | threads.condvar_ping_pong.two_cores |  | 1.023e+04 | 5041 | 2.03 |
| threads.atomic_ping_pong | threads.atomic_ping_pong.two_cores |  | 385 | 377.2 | 1.021 |
| cpu.lock_add | cpu.atomic.ldaddal |  | 14.72 | 13.27 | 1.109 |
| syscalls.nanosleep_accuracy | threads.sleep_accuracy | {"requested_ns": 50000} | 5.603e+04 | 5.162e+04 | 1.086 |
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
| cpu | dependent_imul64 |  | median_ns 2.006 | 2.029 |  |
| cpu | div64 |  | median_ns 7.02 | 7.033 |  |
| cpu | add_adc_chain |  | median_ns 3.009 | 3.012 |  |
| cpu | pushf_popf |  | median_ns 29.84 | 31.85 |  |
| cpu | branch_random |  | median_ns 4.025 | 4.028 |  |
| cpu | crc32_sse42 |  | median_ns 0.3903 | 0.6697 | gb_per_s=2.562 |
| cpu | aesenc_latency |  | median_ns 4.007 | 4.014 |  |
| cpu | pclmulqdq_latency |  | median_ns 4.007 | 4.296 |  |
| cpu | sha256rnds2_latency |  | median_ns 16.03 | 16.04 |  |
| cpu | popcnt |  | median_ns 5.445 | 5.517 |  |
| cpu | sse_mulps_throughput |  | median_ns 0.09391 | 0.09409 |  |
| cpu | x87_fmul_roundtrip |  | median_ns 185 | 185 |  |
| cpu | x87_fsqrt |  | median_ns 191.4 | 191.5 |  |
| cpu | x87_fsin |  | median_ns 1515 | 1515 |  |
| cpu | cpuid_leaf0 |  | median_ns 75.83 | 90.67 |  |
| cpu | rdtsc |  | median_ns 25.39 | 28.29 |  |
| cpu | lock_add |  | median_ns 14.72 | 15.06 |  |
| cpu | mfence |  | median_ns 7.262 | 7.59 |  |
| memory | read_scalar | {"bytes": 16384} | median_ns 0.1748 | 0.2075 | gb_per_s=5.722 |
| memory | read_sse | {"bytes": 16384} | median_ns 0.1609 | 0.1817 | gb_per_s=6.213 |
| memory | write_scalar | {"bytes": 16384} | median_ns 0.1921 | 0.1925 | gb_per_s=5.206 |
| memory | rep_movsb | {"bytes": 16384} | median_ns 0.0869 | 0.1279 | gb_per_s=11.51 |
| memory | rep_stosb | {"bytes": 16384} | median_ns 0.02887 | 0.02905 | gb_per_s=34.64 |
| memory | read_scalar | {"bytes": 262144} | median_ns 0.1775 | 0.189 | gb_per_s=5.634 |
| memory | read_sse | {"bytes": 262144} | median_ns 0.1623 | 0.1783 | gb_per_s=6.162 |
| memory | write_scalar | {"bytes": 262144} | median_ns 0.1921 | 0.1923 | gb_per_s=5.206 |
| memory | rep_movsb | {"bytes": 262144} | median_ns 0.1855 | 0.1893 | gb_per_s=5.391 |
| memory | rep_stosb | {"bytes": 262144} | median_ns 0.07928 | 0.08948 | gb_per_s=12.61 |
| memory | read_scalar | {"bytes": 1048576} | median_ns 0.1751 | 0.1828 | gb_per_s=5.712 |
| memory | read_sse | {"bytes": 1048576} | median_ns 0.1617 | 0.1619 | gb_per_s=6.184 |
| memory | write_scalar | {"bytes": 1048576} | median_ns 0.192 | 0.1924 | gb_per_s=5.208 |
| memory | rep_movsb | {"bytes": 1048576} | median_ns 0.1429 | 0.143 | gb_per_s=7 |
| memory | rep_stosb | {"bytes": 1048576} | median_ns 0.07183 | 0.07234 | gb_per_s=13.92 |
| memory | read_scalar | {"bytes": 4194304} | median_ns 0.1871 | 0.2023 | gb_per_s=5.346 |
| memory | read_sse | {"bytes": 4194304} | median_ns 0.1916 | 0.1932 | gb_per_s=5.219 |
| memory | write_scalar | {"bytes": 4194304} | median_ns 0.4374 | 0.4386 | gb_per_s=2.286 |
| memory | rep_movsb | {"bytes": 4194304} | median_ns 0.1208 | 0.1225 | gb_per_s=8.275 |
| memory | rep_stosb | {"bytes": 4194304} | median_ns 0.06491 | 0.06528 | gb_per_s=15.41 |
| memory | read_scalar | {"bytes": 16777216} | median_ns 0.2557 | 0.2758 | gb_per_s=3.91 |
| memory | read_sse | {"bytes": 16777216} | median_ns 0.1911 | 0.1935 | gb_per_s=5.233 |
| memory | write_scalar | {"bytes": 16777216} | median_ns 0.4373 | 0.4596 | gb_per_s=2.287 |
| memory | rep_movsb | {"bytes": 16777216} | median_ns 0.1124 | 0.1226 | gb_per_s=8.895 |
| memory | rep_stosb | {"bytes": 16777216} | median_ns 0.06339 | 0.0859 | gb_per_s=15.78 |
| memory | read_scalar | {"bytes": 67108864} | median_ns 0.2555 | 0.2557 | gb_per_s=3.914 |
| memory | read_sse | {"bytes": 67108864} | median_ns 0.1915 | 0.1997 | gb_per_s=5.223 |
| memory | write_scalar | {"bytes": 67108864} | median_ns 0.4362 | 0.4364 | gb_per_s=2.292 |
| memory | rep_movsb | {"bytes": 67108864} | median_ns 0.1098 | 0.1121 | gb_per_s=9.107 |
| memory | rep_stosb | {"bytes": 67108864} | median_ns 0.06337 | 0.06381 | gb_per_s=15.78 |
| memory | pointer_chase | {"bytes": 16384} | median_ns 12.05 | 12.05 |  |
| memory | pointer_chase | {"bytes": 262144} | median_ns 19.6 | 19.74 |  |
| memory | pointer_chase | {"bytes": 1048576} | median_ns 21.05 | 21.09 |  |
| memory | pointer_chase | {"bytes": 4194304} | median_ns 149.7 | 151 |  |
| memory | pointer_chase | {"bytes": 16777216} | median_ns 251.7 | 251.8 |  |
| memory | pointer_chase | {"bytes": 67108864} | median_ns 280.2 | 280.4 |  |
| memory | load_crossing_page |  | median_ns 113.1 | 114.7 |  |
| memory | load_aligned_strided |  | median_ns 99.33 | 99.39 |  |
| memory | load16_crossing_line |  | median_ns 7.212 | 8.818 |  |
| memory | push_pop_pair2 |  | median_ns 8.265 | 8.372 |  |
| memory | mmap_munmap_64k |  | median_ns 8.048e+04 | 8.384e+04 |  |
| memory | mprotect_64k |  | median_ns 9.678e+04 | 9.958e+04 |  |
| memory | first_touch_page | {"bytes": 16777216} | median_ns 97.6 | 98.89 |  |
| memory | touch_after_madv_dontneed | {"bytes": 16777216} | median_ns 97.42 | 98.02 |  |
| memory | memcpy_from_shared | {"bytes": 16777216} | median_ns 0.3623 | 0.3724 | gb_per_s=2.76 |
| memory | lock_xadd |  | median_ns 15.03 | 15.03 |  |
| memory | lock_cmpxchg |  | median_ns 24.03 | 24.05 |  |
| memory | xchg_mem |  | median_ns 15.03 | 15.03 |  |
| jit | first_call |  | median_ns 4.454e+04 | 6.707e+04 | wrong_results=0 |
| jit | second_call |  | median_ns 145 | 188 |  |
| jit | indirect_call_256 |  | median_ns 579.2 | 599.9 |  |
| jit | indirect_call_same |  | median_ns 15.03 | 16.03 |  |
| jit | first_call_4000_instructions |  | median_ns 1540 | 1696 | wrong_results=0 |
| jit | smc_patch_and_call |  | median_ns 9.193e+04 | 1.006e+05 | wrong_results=0 |
| jit | data_write_on_code_page_and_call |  | median_ns 63.2 | 96.96 |  |
| jit | mprotect_patch_cycle |  | median_ns 6.648e+04 | 7.808e+04 | wrong_results=0 |
| jit | recursion_depth_1000 |  | median_ns 13.41 | 20.7 |  |
| syscalls | getpid |  | median_ns 1454 | 1462 |  |
| syscalls | gettid |  | median_ns 1461 | 1468 |  |
| syscalls | getuid |  | median_ns 1458 | 1459 |  |
| syscalls | clock_gettime_monotonic |  | median_ns 195.2 | 197.6 |  |
| syscalls | clock_gettime_realtime |  | median_ns 192.1 | 206.1 |  |
| syscalls | clock_gettime_raw_syscall |  | median_ns 1713 | 1714 |  |
| syscalls | gettimeofday |  | median_ns 152 | 157.7 |  |
| syscalls | sched_yield |  | median_ns 1672 | 1672 |  |
| syscalls | sigprocmask |  | median_ns 1633 | 1634 |  |
| syscalls | futex_wake_nobody |  | median_ns 1705 | 1714 |  |
| syscalls | futex_wait_value_mismatch |  | median_ns 1659 | 3755 |  |
| syscalls | write_dev_null_1 |  | median_ns 1497 | 1497 |  |
| syscalls | write_dev_null_64k |  | median_ns 1500 | 1518 |  |
| syscalls | read_dev_zero_1 |  | median_ns 2365 | 2367 |  |
| syscalls | read_dev_zero_64k |  | median_ns 3958 | 3969 |  |
| syscalls | fstat |  | median_ns 3824 | 3826 |  |
| syscalls | stat_etc_passwd |  | median_ns 1.506e+05 | 1.513e+05 |  |
| syscalls | stat_missing |  | median_ns 1.87e+06 | 1.89e+06 |  |
| syscalls | open_close_dev_null |  | median_ns 9620 | 9800 |  |
| syscalls | open_close_etc_passwd |  | median_ns 1.319e+05 | 1.321e+05 |  |
| syscalls | getcwd |  | median_ns 2080 | 2081 |  |
| syscalls | poll_ready |  | median_ns 2008 | 2008 |  |
| syscalls | select_ready |  | median_ns 2475 | 2476 |  |
| syscalls | epoll_wait_ready |  | median_ns 1945 | 1960 |  |
| syscalls | mmap_munmap_4k |  | median_ns 1.15e+04 | 1.153e+04 |  |
| syscalls | brk_query |  | median_ns 3088 | 3095 |  |
| syscalls | pipe_round_trip_threads |  | median_ns 6.664e+04 | 6.935e+04 |  |
| syscalls | eventfd_round_trip_threads |  | median_ns 6.499e+04 | 6.518e+04 |  |
| syscalls | futex_round_trip_threads |  | median_ns 1.023e+04 | 2.008e+04 |  |
| syscalls | pipe_round_trip_processes |  | median_ns 6.785e+04 | 7.058e+04 |  |
| syscalls | unix_socket_round_trip_processes |  | median_ns 6.887e+04 | 7.138e+04 |  |
| syscalls | signal_self_round_trip |  | median_ns 2.469e+04 | 2.488e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 0} | median_ns 2240 | 2304 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 50000} | median_ns 5.603e+04 | 5.706e+04 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 1000000} | median_ns 1.01e+06 | 1.01e+06 |  |
| syscalls | nanosleep_accuracy | {"requested_ns": 10000000} | median_ns 1e+07 | 1e+07 |  |
| syscalls | pthread_create_join |  | median_ns 2.02e+06 | 2.85e+06 |  |
| syscalls | fork_exit_wait |  | median_ns 1.6e+07 | 1.69e+07 |  |
| syscalls | vfork_exec_true_wait |  | median_ns 1.46e+08 | 1.53e+08 |  |
| syscalls | posix_spawn_true_wait |  | median_ns 1.41e+08 | 1.43e+08 |  |
| threads | tso_cost |  |  |  | ratio=1.005 |
| threads | core_scaling | {"threads": 1, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 2, "online_cpus": 6} | median_ns 6.06e+07 | 6.06e+07 |  |
| threads | core_scaling | {"threads": 4, "online_cpus": 6} | median_ns 6.02e+07 | 6.02e+07 |  |
| threads | core_scaling | {"threads": 6, "online_cpus": 6} | median_ns 6.02e+07 | 6.28e+07 |  |
| threads | core_scaling | {"threads": 8, "online_cpus": 6} | median_ns 8.2e+07 | 8.9e+07 |  |
| threads | litmus_message_passing |  |  |  | violations=0 |
| threads | mutex_contended | {"threads": 4} | ns_per_lock 413.8 |  | correct=True |
| threads | atomic_ping_pong |  | ns_per_round_trip 385 |  |  |
| libc | memcpy | {"bytes": 8, "misalign": 0} | median_ns 33.11 | 33.19 | gb_per_s=0.2416 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 0} | median_ns 32.42 | 32.48 | gb_per_s=0.2468 |
| libc | memset | {"bytes": 8, "misalign": 0} | median_ns 24.18 | 24.31 | gb_per_s=0.3309 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 0} | median_ns 38.41 | 38.43 | gb_per_s=0.2083 |
| libc | strlen | {"bytes": 8, "misalign": 0} | median_ns 28.22 | 28.22 | gb_per_s=0.2835 |
| libc | memcpy | {"bytes": 16, "misalign": 0} | median_ns 30.88 | 30.9 | gb_per_s=0.5181 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 0} | median_ns 32.85 | 32.92 | gb_per_s=0.487 |
| libc | memset | {"bytes": 16, "misalign": 0} | median_ns 21.03 | 21.28 | gb_per_s=0.7608 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 0} | median_ns 37.02 | 37.03 | gb_per_s=0.4322 |
| libc | strlen | {"bytes": 16, "misalign": 0} | median_ns 28.18 | 28.22 | gb_per_s=0.5678 |
| libc | memcpy | {"bytes": 32, "misalign": 0} | median_ns 31.06 | 31.18 | gb_per_s=1.03 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 0} | median_ns 30.27 | 30.3 | gb_per_s=1.057 |
| libc | memset | {"bytes": 32, "misalign": 0} | median_ns 21.04 | 21.16 | gb_per_s=1.521 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 0} | median_ns 46.3 | 46.37 | gb_per_s=0.6912 |
| libc | strlen | {"bytes": 32, "misalign": 0} | median_ns 43.47 | 43.52 | gb_per_s=0.7361 |
| libc | memcpy | {"bytes": 64, "misalign": 0} | median_ns 44.7 | 44.88 | gb_per_s=1.432 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 0} | median_ns 44.01 | 44.37 | gb_per_s=1.454 |
| libc | memset | {"bytes": 64, "misalign": 0} | median_ns 35.19 | 35.3 | gb_per_s=1.819 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 0} | median_ns 68.31 | 68.34 | gb_per_s=0.9369 |
| libc | strlen | {"bytes": 64, "misalign": 0} | median_ns 43.49 | 43.54 | gb_per_s=1.472 |
| libc | memcpy | {"bytes": 128, "misalign": 0} | median_ns 83.05 | 83.39 | gb_per_s=1.541 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 0} | median_ns 105.7 | 105.7 | gb_per_s=1.212 |
| libc | memset | {"bytes": 128, "misalign": 0} | median_ns 45.51 | 45.56 | gb_per_s=2.813 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 0} | median_ns 112.9 | 113.2 | gb_per_s=1.134 |
| libc | strlen | {"bytes": 128, "misalign": 0} | median_ns 77.83 | 77.88 | gb_per_s=1.645 |
| libc | memcpy | {"bytes": 256, "misalign": 0} | median_ns 112.8 | 113.5 | gb_per_s=2.269 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 0} | median_ns 133.9 | 135.3 | gb_per_s=1.912 |
| libc | memset | {"bytes": 256, "misalign": 0} | median_ns 66.22 | 66.82 | gb_per_s=3.866 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 0} | median_ns 181 | 182 | gb_per_s=1.414 |
| libc | strlen | {"bytes": 256, "misalign": 0} | median_ns 101.4 | 101.5 | gb_per_s=2.526 |
| libc | memcpy | {"bytes": 1024, "misalign": 0} | median_ns 384.1 | 385.1 | gb_per_s=2.666 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 0} | median_ns 396 | 414.5 | gb_per_s=2.586 |
| libc | memset | {"bytes": 1024, "misalign": 0} | median_ns 217.8 | 218.1 | gb_per_s=4.703 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 0} | median_ns 632.1 | 632.5 | gb_per_s=1.62 |
| libc | strlen | {"bytes": 1024, "misalign": 0} | median_ns 287 | 287.2 | gb_per_s=3.568 |
| libc | memcpy | {"bytes": 4096, "misalign": 0} | median_ns 1346 | 1347 | gb_per_s=3.042 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 0} | median_ns 1411 | 1441 | gb_per_s=2.904 |
| libc | memset | {"bytes": 4096, "misalign": 0} | median_ns 241.9 | 242.7 | gb_per_s=16.93 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 0} | median_ns 2351 | 2353 | gb_per_s=1.742 |
| libc | strlen | {"bytes": 4096, "misalign": 0} | median_ns 873.3 | 874.8 | gb_per_s=4.69 |
| libc | memcpy | {"bytes": 16384, "misalign": 0} | median_ns 6018 | 6157 | gb_per_s=2.723 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 0} | median_ns 5604 | 5605 | gb_per_s=2.924 |
| libc | memset | {"bytes": 16384, "misalign": 0} | median_ns 732.1 | 736 | gb_per_s=22.38 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 0} | median_ns 9930 | 9930 | gb_per_s=1.65 |
| libc | strlen | {"bytes": 16384, "misalign": 0} | median_ns 3265 | 3270 | gb_per_s=5.017 |
| libc | memcpy | {"bytes": 65536, "misalign": 0} | median_ns 2.462e+04 | 2.475e+04 | gb_per_s=2.662 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 0} | median_ns 2.139e+04 | 2.235e+04 | gb_per_s=3.064 |
| libc | memset | {"bytes": 65536, "misalign": 0} | median_ns 2631 | 2654 | gb_per_s=24.91 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 0} | median_ns 4.057e+04 | 4.057e+04 | gb_per_s=1.615 |
| libc | strlen | {"bytes": 65536, "misalign": 0} | median_ns 1.301e+04 | 1.303e+04 | gb_per_s=5.036 |
| libc | memcpy | {"bytes": 262144, "misalign": 0} | median_ns 9.952e+04 | 9.985e+04 | gb_per_s=2.634 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 0} | median_ns 8.884e+04 | 8.919e+04 | gb_per_s=2.951 |
| libc | memset | {"bytes": 262144, "misalign": 0} | median_ns 1.308e+04 | 1.53e+04 | gb_per_s=20.04 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 0} | median_ns 1.626e+05 | 1.626e+05 | gb_per_s=1.612 |
| libc | strlen | {"bytes": 262144, "misalign": 0} | median_ns 5.286e+04 | 5.292e+04 | gb_per_s=4.959 |
| libc | memcpy | {"bytes": 1048576, "misalign": 0} | median_ns 3.943e+05 | 3.978e+05 | gb_per_s=2.659 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 0} | median_ns 3.559e+05 | 3.566e+05 | gb_per_s=2.946 |
| libc | memset | {"bytes": 1048576, "misalign": 0} | median_ns 6.832e+04 | 7.035e+04 | gb_per_s=15.35 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 0} | median_ns 6.499e+05 | 6.5e+05 | gb_per_s=1.614 |
| libc | strlen | {"bytes": 1048576, "misalign": 0} | median_ns 2.096e+05 | 2.101e+05 | gb_per_s=5.004 |
| libc | memcpy | {"bytes": 4194304, "misalign": 0} | median_ns 1.6e+06 | 1.6e+06 | gb_per_s=2.623 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 0} | median_ns 1.53e+06 | 1.54e+06 | gb_per_s=2.747 |
| libc | memset | {"bytes": 4194304, "misalign": 0} | median_ns 2.64e+05 | 2.706e+05 | gb_per_s=15.89 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 0} | median_ns 2.6e+06 | 2.6e+06 | gb_per_s=1.615 |
| libc | strlen | {"bytes": 4194304, "misalign": 0} | median_ns 9.544e+05 | 9.572e+05 | gb_per_s=4.395 |
| libc | memcpy | {"bytes": 16777216, "misalign": 0} | median_ns 6.11e+06 | 6.13e+06 | gb_per_s=2.747 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 0} | median_ns 6.1e+06 | 6.15e+06 | gb_per_s=2.75 |
| libc | memset | {"bytes": 16777216, "misalign": 0} | median_ns 1.06e+06 | 1.09e+06 | gb_per_s=15.81 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 0} | median_ns 1.04e+07 | 1.04e+07 | gb_per_s=1.614 |
| libc | strlen | {"bytes": 16777216, "misalign": 0} | median_ns 3.8e+06 | 3.82e+06 | gb_per_s=4.419 |
| libc | memcpy | {"bytes": 67108864, "misalign": 0} | median_ns 2.44e+07 | 2.45e+07 | gb_per_s=2.745 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 0} | median_ns 2.42e+07 | 2.44e+07 | gb_per_s=2.771 |
| libc | memset | {"bytes": 67108864, "misalign": 0} | median_ns 4.26e+06 | 4.27e+06 | gb_per_s=15.75 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 0} | median_ns 4.16e+07 | 4.16e+07 | gb_per_s=1.614 |
| libc | strlen | {"bytes": 67108864, "misalign": 0} | median_ns 1.52e+07 | 1.53e+07 | gb_per_s=4.409 |
| libc | memcpy | {"bytes": 8, "misalign": 1} | median_ns 33.46 | 33.49 | gb_per_s=0.2391 |
| libc | memmove_overlap | {"bytes": 8, "misalign": 1} | median_ns 32.59 | 32.81 | gb_per_s=0.2454 |
| libc | memset | {"bytes": 8, "misalign": 1} | median_ns 24.73 | 24.82 | gb_per_s=0.3235 |
| libc | memcmp_equal | {"bytes": 8, "misalign": 1} | median_ns 38.47 | 38.5 | gb_per_s=0.2079 |
| libc | strlen | {"bytes": 8, "misalign": 1} | median_ns 28.38 | 28.39 | gb_per_s=0.2819 |
| libc | memcpy | {"bytes": 16, "misalign": 1} | median_ns 30.49 | 30.51 | gb_per_s=0.5248 |
| libc | memmove_overlap | {"bytes": 16, "misalign": 1} | median_ns 33.53 | 33.75 | gb_per_s=0.4772 |
| libc | memset | {"bytes": 16, "misalign": 1} | median_ns 20.78 | 20.87 | gb_per_s=0.7701 |
| libc | memcmp_equal | {"bytes": 16, "misalign": 1} | median_ns 37.22 | 37.24 | gb_per_s=0.4299 |
| libc | strlen | {"bytes": 16, "misalign": 1} | median_ns 28.38 | 28.44 | gb_per_s=0.5638 |
| libc | memcpy | {"bytes": 32, "misalign": 1} | median_ns 30.52 | 30.56 | gb_per_s=1.049 |
| libc | memmove_overlap | {"bytes": 32, "misalign": 1} | median_ns 30.51 | 30.54 | gb_per_s=1.049 |
| libc | memset | {"bytes": 32, "misalign": 1} | median_ns 20.82 | 21.65 | gb_per_s=1.537 |
| libc | memcmp_equal | {"bytes": 32, "misalign": 1} | median_ns 48.04 | 48.06 | gb_per_s=0.6661 |
| libc | strlen | {"bytes": 32, "misalign": 1} | median_ns 44.09 | 44.2 | gb_per_s=0.7258 |
| libc | memcpy | {"bytes": 64, "misalign": 1} | median_ns 44.55 | 45.47 | gb_per_s=1.437 |
| libc | memmove_overlap | {"bytes": 64, "misalign": 1} | median_ns 45.16 | 45.95 | gb_per_s=1.417 |
| libc | memset | {"bytes": 64, "misalign": 1} | median_ns 34.87 | 35.08 | gb_per_s=1.835 |
| libc | memcmp_equal | {"bytes": 64, "misalign": 1} | median_ns 71.64 | 71.65 | gb_per_s=0.8934 |
| libc | strlen | {"bytes": 64, "misalign": 1} | median_ns 78.76 | 78.99 | gb_per_s=0.8126 |
| libc | memcpy | {"bytes": 128, "misalign": 1} | median_ns 91.09 | 91.51 | gb_per_s=1.405 |
| libc | memmove_overlap | {"bytes": 128, "misalign": 1} | median_ns 102.9 | 102.9 | gb_per_s=1.244 |
| libc | memset | {"bytes": 128, "misalign": 1} | median_ns 45.04 | 45.5 | gb_per_s=2.842 |
| libc | memcmp_equal | {"bytes": 128, "misalign": 1} | median_ns 117.7 | 117.8 | gb_per_s=1.088 |
| libc | strlen | {"bytes": 128, "misalign": 1} | median_ns 89.91 | 90.08 | gb_per_s=1.424 |
| libc | memcpy | {"bytes": 256, "misalign": 1} | median_ns 140.8 | 145.1 | gb_per_s=1.819 |
| libc | memmove_overlap | {"bytes": 256, "misalign": 1} | median_ns 150.2 | 151.9 | gb_per_s=1.704 |
| libc | memset | {"bytes": 256, "misalign": 1} | median_ns 77.5 | 78.06 | gb_per_s=3.303 |
| libc | memcmp_equal | {"bytes": 256, "misalign": 1} | median_ns 216 | 216.2 | gb_per_s=1.185 |
| libc | strlen | {"bytes": 256, "misalign": 1} | median_ns 113.1 | 113.3 | gb_per_s=2.264 |
| libc | memcpy | {"bytes": 1024, "misalign": 1} | median_ns 425.2 | 426.9 | gb_per_s=2.408 |
| libc | memmove_overlap | {"bytes": 1024, "misalign": 1} | median_ns 411.2 | 426.9 | gb_per_s=2.49 |
| libc | memset | {"bytes": 1024, "misalign": 1} | median_ns 227.4 | 229.5 | gb_per_s=4.503 |
| libc | memcmp_equal | {"bytes": 1024, "misalign": 1} | median_ns 668.8 | 669.2 | gb_per_s=1.531 |
| libc | strlen | {"bytes": 1024, "misalign": 1} | median_ns 296.3 | 297.6 | gb_per_s=3.456 |
| libc | memcpy | {"bytes": 4096, "misalign": 1} | median_ns 1723 | 1732 | gb_per_s=2.377 |
| libc | memmove_overlap | {"bytes": 4096, "misalign": 1} | median_ns 1624 | 1647 | gb_per_s=2.523 |
| libc | memset | {"bytes": 4096, "misalign": 1} | median_ns 259.1 | 259.7 | gb_per_s=15.81 |
| libc | memcmp_equal | {"bytes": 4096, "misalign": 1} | median_ns 2653 | 2654 | gb_per_s=1.544 |
| libc | strlen | {"bytes": 4096, "misalign": 1} | median_ns 862.7 | 864 | gb_per_s=4.748 |
| libc | memcpy | {"bytes": 16384, "misalign": 1} | median_ns 6663 | 6701 | gb_per_s=2.459 |
| libc | memmove_overlap | {"bytes": 16384, "misalign": 1} | median_ns 5740 | 5812 | gb_per_s=2.854 |
| libc | memset | {"bytes": 16384, "misalign": 1} | median_ns 747.1 | 750.6 | gb_per_s=21.93 |
| libc | memcmp_equal | {"bytes": 16384, "misalign": 1} | median_ns 1.075e+04 | 1.076e+04 | gb_per_s=1.523 |
| libc | strlen | {"bytes": 16384, "misalign": 1} | median_ns 3296 | 3299 | gb_per_s=4.97 |
| libc | memcpy | {"bytes": 65536, "misalign": 1} | median_ns 2.635e+04 | 2.641e+04 | gb_per_s=2.487 |
| libc | memmove_overlap | {"bytes": 65536, "misalign": 1} | median_ns 2.226e+04 | 2.24e+04 | gb_per_s=2.944 |
| libc | memset | {"bytes": 65536, "misalign": 1} | median_ns 2672 | 2686 | gb_per_s=24.52 |
| libc | memcmp_equal | {"bytes": 65536, "misalign": 1} | median_ns 4.321e+04 | 4.325e+04 | gb_per_s=1.517 |
| libc | strlen | {"bytes": 65536, "misalign": 1} | median_ns 1.304e+04 | 1.307e+04 | gb_per_s=5.026 |
| libc | memcpy | {"bytes": 262144, "misalign": 1} | median_ns 1.052e+05 | 1.056e+05 | gb_per_s=2.492 |
| libc | memmove_overlap | {"bytes": 262144, "misalign": 1} | median_ns 8.795e+04 | 8.868e+04 | gb_per_s=2.981 |
| libc | memset | {"bytes": 262144, "misalign": 1} | median_ns 1.344e+04 | 1.483e+04 | gb_per_s=19.51 |
| libc | memcmp_equal | {"bytes": 262144, "misalign": 1} | median_ns 1.728e+05 | 1.729e+05 | gb_per_s=1.517 |
| libc | strlen | {"bytes": 262144, "misalign": 1} | median_ns 5.291e+04 | 5.313e+04 | gb_per_s=4.955 |
| libc | memcpy | {"bytes": 1048576, "misalign": 1} | median_ns 4.185e+05 | 4.225e+05 | gb_per_s=2.506 |
| libc | memmove_overlap | {"bytes": 1048576, "misalign": 1} | median_ns 3.541e+05 | 3.562e+05 | gb_per_s=2.962 |
| libc | memset | {"bytes": 1048576, "misalign": 1} | median_ns 7.053e+04 | 7.479e+04 | gb_per_s=14.87 |
| libc | memcmp_equal | {"bytes": 1048576, "misalign": 1} | median_ns 6.906e+05 | 6.909e+05 | gb_per_s=1.518 |
| libc | strlen | {"bytes": 1048576, "misalign": 1} | median_ns 2.097e+05 | 2.1e+05 | gb_per_s=5.001 |
| libc | memcpy | {"bytes": 4194304, "misalign": 1} | median_ns 1.66e+06 | 1.68e+06 | gb_per_s=2.526 |
| libc | memmove_overlap | {"bytes": 4194304, "misalign": 1} | median_ns 1.52e+06 | 1.53e+06 | gb_per_s=2.752 |
| libc | memset | {"bytes": 4194304, "misalign": 1} | median_ns 2.668e+05 | 2.682e+05 | gb_per_s=15.72 |
| libc | memcmp_equal | {"bytes": 4194304, "misalign": 1} | median_ns 2.76e+06 | 2.76e+06 | gb_per_s=1.52 |
| libc | strlen | {"bytes": 4194304, "misalign": 1} | median_ns 9.519e+05 | 9.583e+05 | gb_per_s=4.406 |
| libc | memcpy | {"bytes": 16777216, "misalign": 1} | median_ns 6.39e+06 | 6.42e+06 | gb_per_s=2.627 |
| libc | memmove_overlap | {"bytes": 16777216, "misalign": 1} | median_ns 6.05e+06 | 6.17e+06 | gb_per_s=2.772 |
| libc | memset | {"bytes": 16777216, "misalign": 1} | median_ns 1.06e+06 | 1.08e+06 | gb_per_s=15.86 |
| libc | memcmp_equal | {"bytes": 16777216, "misalign": 1} | median_ns 1.1e+07 | 1.1e+07 | gb_per_s=1.521 |
| libc | strlen | {"bytes": 16777216, "misalign": 1} | median_ns 3.81e+06 | 3.82e+06 | gb_per_s=4.407 |
| libc | memcpy | {"bytes": 67108864, "misalign": 1} | median_ns 2.55e+07 | 2.55e+07 | gb_per_s=2.635 |
| libc | memmove_overlap | {"bytes": 67108864, "misalign": 1} | median_ns 2.4e+07 | 2.42e+07 | gb_per_s=2.794 |
| libc | memset | {"bytes": 67108864, "misalign": 1} | median_ns 4.25e+06 | 4.26e+06 | gb_per_s=15.8 |
| libc | memcmp_equal | {"bytes": 67108864, "misalign": 1} | median_ns 4.41e+07 | 4.42e+07 | gb_per_s=1.521 |
| libc | strlen | {"bytes": 67108864, "misalign": 1} | median_ns 1.52e+07 | 1.52e+07 | gb_per_s=4.418 |
| fs | sequential_write | {"transfer_bytes": 4096, "total_bytes": 8388608} | median_ns 1.55e+06 | 2.11e+06 | mb_per_s=2.486, errors=0 |
| fs | sequential_write | {"transfer_bytes": 16384, "total_bytes": 8388608} | median_ns 1.67e+06 | 2.25e+06 | mb_per_s=9.349, errors=0 |
| fs | sequential_write | {"transfer_bytes": 65536, "total_bytes": 33554432} | median_ns 1.64e+06 | 2.32e+06 | mb_per_s=36.56, errors=0 |
| fs | sequential_write | {"transfer_bytes": 131072, "total_bytes": 33554432} | median_ns 2.2e+06 | 2.78e+06 | mb_per_s=60.84, errors=0 |
| fs | sequential_write | {"transfer_bytes": 262144, "total_bytes": 33554432} | median_ns 2.62e+06 | 3.41e+06 | mb_per_s=94.71, errors=0 |
| fs | sequential_write | {"transfer_bytes": 524288, "total_bytes": 33554432} | median_ns 3.11e+06 | 3.75e+06 | mb_per_s=158.8, errors=0 |
| fs | sequential_write | {"transfer_bytes": 1048576, "total_bytes": 33554432} | median_ns 4.35e+06 | 5.15e+06 | mb_per_s=220.6, errors=0 |
| fs | sequential_write | {"transfer_bytes": 2097152, "total_bytes": 33554432} | median_ns 7.05e+06 | 7.57e+06 | mb_per_s=292.2, errors=0 |
| fs | sequential_write | {"transfer_bytes": 4194304, "total_bytes": 33554432} | median_ns 1.24e+07 | 1.89e+07 | mb_per_s=314.5, errors=0 |
| fs | sequential_write | {"transfer_bytes": 8388608, "total_bytes": 33554432} | median_ns 2.6e+07 | 3.17e+07 | mb_per_s=302.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4096, "total_bytes": 8388608, "pass": 1} | median_ns 4.17e+04 | 1.814e+05 | mb_per_s=57.5, errors=0 |
| fs | sequential_read | {"transfer_bytes": 16384, "total_bytes": 8388608, "pass": 1} | median_ns 1.512e+05 | 2.63e+05 | mb_per_s=122.9, errors=0 |
| fs | sequential_read | {"transfer_bytes": 65536, "total_bytes": 33554432, "pass": 1} | median_ns 2.377e+05 | 4.731e+05 | mb_per_s=235.2, errors=0 |
| fs | sequential_read | {"transfer_bytes": 131072, "total_bytes": 33554432, "pass": 1} | median_ns 3.361e+05 | 5.33e+05 | mb_per_s=356.4, errors=0 |
| fs | sequential_read | {"transfer_bytes": 262144, "total_bytes": 33554432, "pass": 1} | median_ns 5.649e+05 | 7.963e+05 | mb_per_s=446.1, errors=0 |
| fs | sequential_read | {"transfer_bytes": 524288, "total_bytes": 33554432, "pass": 1} | median_ns 9.755e+05 | 1.16e+06 | mb_per_s=518.6, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 1} | median_ns 2.17e+06 | 2.5e+06 | mb_per_s=483, errors=0 |
| fs | sequential_read | {"transfer_bytes": 1048576, "total_bytes": 33554432, "pass": 2} | median_ns 2.19e+06 | 2.49e+06 | mb_per_s=477.3, errors=0 |
| fs | sequential_read | {"transfer_bytes": 2097152, "total_bytes": 33554432, "pass": 1} | median_ns 3.38e+06 | 3.74e+06 | mb_per_s=613.7, errors=0 |
| fs | sequential_read | {"transfer_bytes": 4194304, "total_bytes": 33554432, "pass": 1} | median_ns 5.69e+06 | 5.98e+06 | mb_per_s=742, errors=0 |
| fs | sequential_read | {"transfer_bytes": 8388608, "total_bytes": 33554432, "pass": 1} | median_ns 1.14e+07 | 1.26e+07 | mb_per_s=726, errors=0 |
| fs | random_read_4k | {"misalign": 0} | median_ns 2.546e+05 | 4.775e+05 |  |
| fs | random_read_4k | {"misalign": 123} | median_ns 2.684e+05 | 5.297e+05 |  |
| fs | mmap_file_first_touch |  | ns_per_page 112.1 |  | mb_per_s=3.247e+04 |
| fs | create_write_4k_close |  | median_ns 1.24e+07 | 1.38e+07 |  |
| fs | stat_hit |  | median_ns 1.528e+05 | 3.004e+05 |  |
| fs | stat_miss |  | median_ns 1.52e+06 | 2.07e+06 |  |
| fs | open_read_4k_close |  | median_ns 4.851e+05 | 8.805e+05 |  |
| fs | rename |  | median_ns 2.22e+06 | 3.17e+06 |  |
| fs | mkdir_rmdir |  | median_ns 2.29e+07 | 2.44e+07 |  |
| fs | symlink_readlink_unlink |  | median_ns 3.46e+06 | 4.16e+06 |  |
| fs | chmod |  | median_ns 1.42e+06 | 2.16e+06 |  |
| fs | link_unlink |  | median_ns 3.2e+06 | 4.42e+06 |  |
| fs | pwrite_4k_fsync |  | median_ns 3.01e+06 | 3.75e+06 |  |
| fs | unlink |  | median_ns 1.03e+07 | 1.12e+07 |  |
| fs | readdir |  | median_ns 4.2e+06 | 8.66e+06 |  |
| namespace | build | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  | failed=0 |
| namespace | stat_unrelated_control | {"names": 0, "managed_every": 10, "per_directory": 100} | median_ns 1.071e+05 | 2.789e+05 |  |
| namespace | remove | {"names": 0, "managed_every": 10, "per_directory": 100} | ns_per_name 0 |  |  |
| namespace | build | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.8e+06 |  | failed=0 |
| namespace | stat_native_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.845e+05 | 6.932e+05 |  |
| namespace | stat_native_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.53e+06 | 2.04e+06 |  |
| namespace | stat_managed_hit | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.438e+05 | 4.924e+05 |  |
| namespace | stat_managed_miss | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.51e+06 | 2.04e+06 |  |
| namespace | readdir_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 2.5e+06 | 3.29e+06 |  |
| namespace | rename_folder_100 | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.1e+07 | 1.29e+07 |  |
| namespace | stat_unrelated_control | {"names": 1000, "managed_every": 10, "per_directory": 100} | median_ns 1.042e+05 | 2.183e+05 |  |
| namespace | remove | {"names": 1000, "managed_every": 10, "per_directory": 100} | ns_per_name 9.34e+06 |  |  |
| namespace | build | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1.06e+07 |  | failed=0 |
| namespace | stat_native_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 6.538e+05 | 2.32e+06 |  |
| namespace | stat_native_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.56e+06 | 2.1e+06 |  |
| namespace | stat_managed_hit | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 2.982e+05 | 7.922e+05 |  |
| namespace | stat_managed_miss | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.55e+06 | 2.16e+06 |  |
| namespace | readdir_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 3.02e+06 | 4.25e+06 |  |
| namespace | rename_folder_100 | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.13e+07 | 1.36e+07 |  |
| namespace | stat_unrelated_control | {"names": 10000, "managed_every": 10, "per_directory": 100} | median_ns 1.045e+05 | 2.372e+05 |  |
| namespace | remove | {"names": 10000, "managed_every": 10, "per_directory": 100} | ns_per_name 1e+07 |  |  |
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
| risky | lock_add_aligned32 |  | median_ns 14.62 | 90.67 | correct=True |
| risky | lock_add_misaligned_within_16 |  | median_ns 14.68 | 26.45 | correct=True |
| risky | lock_add_split_cache_line |  | median_ns 1284 | 1285 | correct=True |
| risky | lock_add_split_two_threads |  | ns_per_lock 1.276e+04 |  | correct=True |
| risky | cmpxchg16b |  | median_ns 29.52 | 80.16 |  |

## Workloads

| group | probe | config | value | p95 | other |
|---|---|---|---|---|---|
| workloads | bash_startup_x50 |  | seconds 20.74 |  | status=exit 0 |
| workloads | python_startup_x10 |  | seconds 25.99 |  | status=exit 0 |
| workloads | python_compileall |  | seconds 56.87 |  | status=exit 0 |
| workloads | python_import_heavy |  | seconds 37.91 |  | status=exit 0 |
| workloads | xz_T1_16MiB |  | seconds 103.2 |  | status=exit 0 |
| workloads | xz_T4_16MiB |  | seconds 27.77 |  | status=exit 0 |
| workloads | gzip_16MiB |  | seconds 7.871 |  | status=exit 0 |
| workloads | sha256sum_16MiB |  | seconds 0.4131 |  | status=exit 0 |
| workloads | sort_400k |  | seconds 9.454 |  | status=exit 0 |
| workloads | tar_create_usr_share_doc |  | seconds 20.53 |  | status=exit 0 |
| workloads | tar_extract_usr_share_doc |  | seconds 65.47 |  | status=exit 0 |
| workloads | find_extracted |  | seconds 9.39 |  | status=exit 0 |
| workloads | rm_extracted |  | seconds 48.99 |  | status=exit 0 |
| workloads | find_usr |  | seconds 23.31 |  | status=exit 0 |
| workloads | grep_usr_share_doc |  | seconds 14.05 |  | status=exit 0 |
| workloads | ls_lR_usr_lib |  | seconds 30.97 |  | status=exit 0 |
| workloads | dpkg_query |  | seconds 0.5944 |  | status=exit 0 |
| workloads | apt_cache_policy |  | seconds 65.84 |  | status=exit 0 |
| workloads | apt_simulate_upgrade |  | seconds 73.01 |  | status=exit 0 |
| workloads | gcc_hello |  | seconds 0.4839 |  | status=exit 1 |
| workloads | desktop_launch |  |  |  | status=blocked |
