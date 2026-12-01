#!/bin/bash
# M8 Perf 0: baseline workload timings. Each workload prints one "PERF {json}" line that
# tools/PerfReport.py collects from the launcher log, next to the probes of perf-suite.elf.
# Workloads that need a missing tool are reported as skipped. Nothing here writes outside $Scratch: Python's
# bytecode goes there through PYTHONPYCACHEPREFIX, and apt only simulates.
set -u
Scratch="${HOME:-/tmp}/fex-perf-workloads"
Run="w$(date +%s)"
rm -rf "$Scratch"
mkdir -p "$Scratch"

# Prints one result line: name, seconds, status, notes.
Report() {
  printf 'PERF {"kind":"workload","run":"%s","group":"workloads","probe":"%s","seconds":%s,"status":"%s","notes":"%s"}\n' \
    "$Run" "$1" "$2" "$3" "$4"
}

# Times a command; the first argument is the result name, the second the notes.
Time() {
  local Name=$1 Notes=$2
  shift 2
  if ! command -v "$1" >/dev/null 2>&1; then
    Report "$Name" null skipped "$1 is not installed"
    return
  fi
  echo "# perf-workloads: $Name"
  # $EPOCHREALTIME has six decimals; its separator follows the locale, so take the digits only.
  local Start=${EPOCHREALTIME//[.,]/}
  "$@" >/dev/null 2>&1
  local Status=$?
  local End=${EPOCHREALTIME//[.,]/}
  local Micro=$((End - Start))
  Report "$Name" "$(printf '%d.%06d' $((Micro / 1000000)) $((Micro % 1000000)))" "exit $Status" "$Notes"
}

Python=$(ls -d /usr/lib/python3.[0-9]* 2>/dev/null | sort -V | tail -1)
echo "# perf-workloads run $Run, scratch $Scratch, python ${Python:-none}"

Time bash_startup_x50 "50 x bash -c true" bash -c 'for I in $(seq 50); do bash -c true; done'
Time python_startup_x10 "10 x python3 -c pass" bash -c 'for I in $(seq 10); do python3 -c pass; done'
if [ -n "$Python" ]; then
  Time python_compileall "compileall -f of json, email, http, xml and asyncio, bytecode in the scratch folder" \
    env PYTHONPYCACHEPREFIX="$Scratch/pycache" python3 -m compileall -q -f \
      "$Python/json" "$Python/email" "$Python/http" "$Python/xml" "$Python/asyncio"
  Time python_import_heavy "import of asyncio, email, json, http.client, xml.dom.minidom, decimal" \
    env PYTHONPYCACHEPREFIX="$Scratch/pycache" python3 -c 'import asyncio, email, json, http.client, xml.dom.minidom, decimal'
fi

# 16 MiB of mixed binaries as compression input.
cat /usr/bin/* 2>/dev/null | head -c 16777216 > "$Scratch/input"
Time xz_T1_16MiB "xz -6 -T1 of 16 MiB of binaries" xz -6 -T1 -k -c "$Scratch/input"
Time xz_T4_16MiB "xz -6 -T4 of 16 MiB of binaries, 1 MiB blocks" xz -6 -T4 --block-size=1MiB -k -c "$Scratch/input"
Time gzip_16MiB "gzip -6 of 16 MiB" gzip -6 -c "$Scratch/input"
Time sha256sum_16MiB "sha256sum of 16 MiB" sha256sum "$Scratch/input"
Time sort_400k "sort -n of 400,000 shuffled numbers" bash -c "seq 400000 | shuf | sort -n"

# Package-like file trees: archive /usr/share/doc, extract it into the scratch folder, list and remove it.
Time tar_create_usr_share_doc "tar of /usr/share/doc" tar -cf "$Scratch/doc.tar" -C /usr/share doc
Time tar_extract_usr_share_doc "extract of the same archive (many small files)" tar -xf "$Scratch/doc.tar" -C "$Scratch"
Time find_extracted "find over the extracted tree" find "$Scratch/doc" -type f
Time rm_extracted "rm -rf of the extracted tree" rm -rf "$Scratch/doc"
Time find_usr "find /usr -name '*.so*'" find /usr -name '*.so*'
Time grep_usr_share_doc "grep -r of /usr/share/doc" grep -r -l license /usr/share/doc
Time ls_lR_usr_lib "ls -lR /usr/lib" ls -lR /usr/lib

Time dpkg_query "dpkg-query -W" dpkg-query -W
Time apt_cache_policy "apt-cache policy" apt-cache policy
Time apt_simulate_upgrade "apt-get -s upgrade (simulated)" apt-get -s -o Debug::NoLocking=1 upgrade
if command -v gcc >/dev/null 2>&1; then
  printf '#include <stdio.h>\nint main(void){puts("hi");return 0;}\n' > "$Scratch/hello.c"
  Time gcc_hello "gcc -O2 of a hello world" gcc -O2 -o "$Scratch/hello" "$Scratch/hello.c"
else
  Report gcc_hello null skipped "gcc is not installed"
fi

rm -rf "$Scratch"
Report desktop_launch null blocked "timed from the launcher log (Wayland and XWayland start lines), not from a guest script"
echo "# perf-workloads finished"
