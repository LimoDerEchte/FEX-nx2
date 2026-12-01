# 0.20.77 console run: M8 final (CPU clock 1702 MHz requested, reads 1689 MHz), Detailed logging

Compared with the M8 baseline 0.20.43 (`../2026-11-30-baseline`, 998 MHz). Raw logs
`.superpowers/sdd/console-0.20.77.log` (perf) and `console-0.20.77-finalpass.log`.

Workloads (seconds, baseline -> now): bash startup x50 22.1 -> 7.8; python startup x10 26.5 -> 10.9; compileall
64.8 -> 33.8; heavy imports 39.3 -> 19.2; xz -T1 109 -> 66; xz -T4 38.5 -> 17.8; gzip 8.8 -> 4.4; sha256sum 0.75 ->
0.21; sort 11.7 -> 6.0; tar create 22.2 -> 12.9; tar extract 76.1 -> 52.9; rm -rf 101 -> 38.9; find /usr 24.9 ->
13.7; grep -r 15.0 -> 8.4; ls -lR 33.4 -> 23.0; dpkg-query 0.66 -> 0.30; gcc hello 0.76 -> 0.25.
apt_cache_policy 13.7 -> 36.2 and apt_simulate_upgrade 17.7 -> 44.7 are not comparable: the RootFS gained Ubuntu,
Steam and PPA lists before 0.20.59 (perf5a); on that RootFS they went 65.8 -> 36.2 and 73.0 -> 44.7.

Probes: rep movsb 21.8 -> 0.09 ns/B; lock add 87 -> 8.7 ns; getpid 2.3 -> 0.87 us; stat of a missing name
1.95 ms -> 6.6 us; open+close /dev/null 49 -> 5.8 us; fork+exit+wait 16.1 -> 11.0 ms; pthread create+join 2.8 ->
1.8 ms; unlink 21.6 -> 8.8 ms; namespace stat miss 1.6 ms -> 24-28 us (1k/10k names). CPU probes alone scale
0.59x with the clock (998/1689).

Final Pass (full scope): 1267/0/12, 17/17 suites clean, 127 s.
