#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
# M8 Perf 0: collects one console performance run into docs/perf/<name>/.
#
#   tools/PerfReport.py --name 2026-11-30-baseline --native native.jsonl --log fex-switch2-guest.log
#
# --native: sdmc:/fex/perf/native.jsonl from the native probe NRO (probes/PerfProbe.cpp).
# --log:    launcher logs with the "PERF {json}" lines of perf-suite.elf and perf-workloads.elf.
# Writes native.jsonl, guest.jsonl, workloads.jsonl and report.md (tables, guest/native ratios, crashed steps).
import argparse
import json
import sys
from pathlib import Path

DOCS = Path(__file__).resolve().parent.parent / "docs" / "perf"

# Guest probe -> native probe measuring the same thing, for the ratio table. Probes with a config match on it.
PAIRS = [
    (("cpu", "dependent_add"), ("cpu", "dependent_add")),
    (("memory", "read_sse"), ("memory", "read_bandwidth")),
    (("memory", "pointer_chase"), ("memory", "pointer_chase")),
    (("memory", "rep_movsb"), ("memory", "memcpy_bandwidth")),
    (("libc", "memcpy"), ("libc", "memcpy")),
    (("libc", "memmove_overlap"), ("libc", "memmove_overlap")),
    (("libc", "memset"), ("libc", "memset")),
    (("libc", "memcmp_equal"), ("libc", "memcmp_equal")),
    (("libc", "strlen"), ("libc", "strlen")),
    (("fs", "sequential_write"), ("fs", "sd.sequential_write")),
    (("fs", "sequential_read"), ("fs", "sd.sequential_read")),
    (("fs", "random_read_4k"), ("fs", "sd.random_read_4k")),
    (("fs", "create_write_4k_close"), ("fs", "sd.create_write_4k_close")),
    (("fs", "stat_hit"), ("fs", "sd.entry_type_hit")),
    (("fs", "stat_miss"), ("fs", "sd.entry_type_miss")),
    (("fs", "open_read_4k_close"), ("fs", "sd.open_read_4k_close")),
    (("fs", "rename"), ("fs", "sd.rename")),
    (("fs", "unlink"), ("fs", "sd.delete")),
    (("fs", "pwrite_4k_fsync"), ("fs", "sd.write_4k_flush")),
    (("syscalls", "pthread_create_join"), ("threads", "create_start_join")),
    (("syscalls", "futex_round_trip_threads"), ("threads", "condvar_ping_pong.two_cores")),
    (("threads", "atomic_ping_pong"), ("threads", "atomic_ping_pong.two_cores")),
    (("cpu", "lock_add"), ("cpu", "atomic.ldaddal")),
    (("syscalls", "nanosleep_accuracy"), ("threads", "sleep_accuracy")),
]


def load_jsonl(path):
    records = []
    for number, line in enumerate(Path(path).read_text(encoding="utf-8", errors="replace").splitlines(), 1):
        line = line.strip()
        if not line:
            continue
        try:
            records.append(json.loads(line))
        except json.JSONDecodeError as error:
            print(f"{path}:{number}: skipped: {error}", file=sys.stderr)
    return records


def load_log(path):
    # At Standard logging a program's output is in the log twice: at once as "[out] ..." and again in the buffered
    # runtime trace written when the run ends. A record is kept once.
    records = []
    seen = set()
    for number, line in enumerate(Path(path).read_text(encoding="utf-8", errors="replace").splitlines(), 1):
        start = line.find("PERF {")
        if start < 0:
            continue
        text = line[start + 5:].strip()
        if text in seen:
            continue
        seen.add(text)
        try:
            records.append(json.loads(text))
        except json.JSONDecodeError as error:
            print(f"{path}:{number}: skipped: {error}", file=sys.stderr)
    return records


def config_key(record):
    config = record.get("config")
    if not isinstance(config, dict):
        return ""
    # A read pass and the guest's thread count do not separate the pairs.
    return json.dumps({k: v for k, v in sorted(config.items()) if k not in ("pass", "online_cpus", "total_bytes")})


def headline(record):
    for key in ("median_ns", "ns_per_round_trip", "ns_per_lock", "ns_per_page", "ns_per_name", "seconds", "ns"):
        if isinstance(record.get(key), (int, float)):
            return key, record[key]
    return None, None


def number(value):
    if not isinstance(value, (int, float)):
        return ""
    if value == 0 or 0.01 <= abs(value) < 1e6:
        return f"{value:.4g}"
    return f"{value:.3g}"


def extras(record):
    keep = ("gb_per_s", "mb_per_s", "total_mb_per_s", "total_gb_per_s", "correct", "violations", "wrong_results", "result",
            "read_result", "write_result", "status", "opened", "stopped_by", "executed", "present", "estimated_ghz",
            "ratio", "errors", "failed")
    parts = []
    for key in keep:
        if key in record:
            value = record[key]
            parts.append(f"{key}={number(value) if isinstance(value, float) else value}")
    return ", ".join(parts)


def table(records, title):
    lines = [f"## {title}", "", "| group | probe | config | value | p95 | other |", "|---|---|---|---|---|---|"]
    for r in records:
        key, value = headline(r)
        config = json.dumps(r["config"]) if isinstance(r.get("config"), dict) else ""
        lines.append(f"| {r.get('group', '')} | {r.get('probe', '')} | {config} | "
                     f"{key + ' ' + number(value) if key else ''} | {number(r.get('p95_ns'))} | {extras(r)} |")
    return lines + [""]


def comparisons(guest, native):
    index = {}
    for r in native:
        index[(r.get("group"), r.get("probe"), config_key(r))] = r
    lines = ["## Guest against native", "",
             "Same measurement through FEX and natively; ratio = guest / native time (1.0 = native speed).", "",
             "| guest probe | native probe | config | guest ns | native ns | ratio |", "|---|---|---|---|---|---|"]
    for (gg, gp), (ng, np) in PAIRS:
        for r in guest:
            if r.get("group") != gg or r.get("probe") != gp:
                continue
            n = index.get((ng, np, config_key(r)))
            if not n:
                continue
            gk, gv = headline(r)
            nk, nv = headline(n)
            if gv is None or nv is None:
                continue
            ratio = gv / nv if nv else None
            lines.append(f"| {gg}.{gp} | {ng}.{np} | {config_key(r)} | {number(gv)} | {number(nv)} | {number(ratio)} |")
    return lines + [""]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--name", required=True, help="folder under docs/perf, e.g. 2026-11-30-baseline")
    parser.add_argument("--native", type=Path, help="native.jsonl of the native probe")
    parser.add_argument("--log", type=Path, action="append", default=[], help="launcher log with PERF lines")
    parser.add_argument("--out", type=Path, help="output folder (default docs/perf/NAME)")
    args = parser.parse_args()

    native = load_jsonl(args.native) if args.native else []
    logged = [r for path in args.log for r in load_log(path)]
    guest = [r for r in logged if r.get("kind") == "guest"]
    workloads = [r for r in logged if r.get("kind") == "workload"]

    out = args.out or DOCS / args.name
    out.mkdir(parents=True, exist_ok=True)
    for name, records in (("native.jsonl", native), ("guest.jsonl", guest), ("workloads.jsonl", workloads)):
        (out / name).write_text("".join(json.dumps(r, sort_keys=True) + "\n" for r in records), encoding="utf-8")

    commits = sorted({r.get("commit", "") for r in native + guest} - {""})
    runs = sorted({r.get("run", "") for r in native + guest + workloads} - {""})
    crashed = [r for r in native + guest if r.get("status") == "crashed" or r.get("probe") == "group_failed"]
    lines = [f"# Performance run {args.name}", "",
             f"Commits: {', '.join(commits) or 'unknown'}. Runs: {', '.join(runs) or 'none'}.",
             f"Records: {len(native)} native, {len(guest)} guest, {len(workloads)} workloads.", ""]
    if crashed:
        lines += ["## Crashed or failed steps", ""]
        lines += [f"- {r.get('kind')} {r.get('step') or r.get('group')}: {r.get('probe')} {extras(r)}" for r in crashed]
        lines.append("")
    lines += comparisons(guest, native)
    lines += table(native, "Native (AArch64, no FEX)")
    lines += table(guest, "Guest (x86-64 through FEX)")
    lines += table(workloads, "Workloads")
    (out / "report.md").write_text("\n".join(lines), encoding="utf-8")
    print(f"Wrote {out}: {len(native)} native, {len(guest)} guest, {len(workloads)} workload records")


if __name__ == "__main__":
    main()
