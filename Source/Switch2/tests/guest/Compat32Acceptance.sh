#!/bin/bash
# SPDX-License-Identifier: MIT
set -u -o pipefail
export LC_ALL=C

suite=./compat32-suite.elf
tools=./i386-tools
loader=()
if [[ $# == 2 ]]; then
    # Native Linux uses the unpacked sysroot without installing i386 on the host.
    root=$1
    suite=$2
    tools=$root
    loader=("$root/lib/ld-linux.so.2" --library-path "$root/lib/i386-linux-gnu:$root/usr/lib/i386-linux-gnu")
elif [[ $# != 0 ]]; then
    exit 2
fi

tool32() {
    local tool=$1
    shift
    if [[ -x $tools/$tool ]]; then
        printf '%s\n' "$tools/$tool"
    elif [[ -x $tools/bin/$tool ]]; then
        printf '%s\n' "$tools/bin/$tool"
    else
        printf '%s\n' "$tools/usr/bin/$tool"
    fi
}

bash32=$(tool32 bash)
ls32=$(tool32 ls)
cat32=$(tool32 cat)
sha32=$(tool32 sha256sum)
xz32=$(tool32 xz)
scratch=
trap 'if [[ -n $scratch ]]; then rm -rf -- "$scratch"; fi' EXIT

run_tools() {
    local actual expected
    scratch=$(mktemp -d /tmp/compat32-acceptance.XXXXXXXX) || return 10
    printf '%s\n' 'FEX i386 acceptance' > "$scratch/known" || return 10

    actual=$("${loader[@]}" "$bash32" -c 'sum=0; for ((i=1; i<=10; ++i)); do ((sum+=i)); done; echo "$sum"' 2>> "$scratch/errors") &&
        [[ $actual == 55 ]] || return 11
    # A tool can print an error (ENOSYS from an unrouted call) and still exit 0: every i386 tool's stderr goes to
    # $scratch/errors, which must stay empty (status 19).
    "${loader[@]}" "$ls32" -l / > "$scratch/listing" 2>> "$scratch/errors" &&
        [[ -s $scratch/listing ]] &&
        "${loader[@]}" "$ls32" -1a / > "$scratch/names32" 2>> "$scratch/errors" &&
        /usr/bin/ls -1a / > "$scratch/names64" &&
        cmp -s "$scratch/names32" "$scratch/names64" || return 12
    actual=$("${loader[@]}" "$cat32" "$scratch/known" 2>> "$scratch/errors") &&
        [[ $actual == 'FEX i386 acceptance' ]] || return 13
    expected=$(/usr/bin/sha256sum "$scratch/known") &&
        actual=$("${loader[@]}" "$sha32" "$scratch/known" 2>> "$scratch/errors") &&
        [[ $actual == "$expected" ]] || return 14
    dd if=/dev/zero of="$scratch/input" bs=65536 count=16 status=none &&
        "${loader[@]}" "$xz32" -9 -c "$scratch/input" > "$scratch/input.xz" 2>> "$scratch/errors" &&
        "${loader[@]}" "$xz32" -d -c "$scratch/input.xz" > "$scratch/output" 2>> "$scratch/errors" &&
        cmp "$scratch/input" "$scratch/output" || return 15
    actual=$("${loader[@]}" "$cat32" "$scratch/known" | /usr/bin/sha256sum) &&
        [[ ${actual%% *} == "${expected%% *}" ]] || return 16
    actual=$("${loader[@]}" "$bash32" -c 'exec "$@"' bash /usr/bin/sha256sum "$scratch/known") &&
        [[ $actual == "$expected" ]] || return 17
    actual=$(/bin/bash -c 'exec "$@"' bash "${loader[@]}" "$sha32" "$scratch/known" 2>> "$scratch/errors") &&
        [[ $actual == "$expected" ]] || return 18
    if [[ -s $scratch/errors ]]; then
        sed 's/^/# i386 tool error: /' "$scratch/errors"
        return 19
    fi
    return 42
}

"$suite"
suite_status=$?
run_tools
tools_status=$?
printf 'Compat32 acceptance results: suite %d, tools %d\n' "$suite_status" "$tools_status"
# The tool checks are statuses 11 to 19 in order: a failure at status N passed the checks before it and skipped the rest.
if [[ $tools_status == 42 ]]; then
    tools_passed=9 tools_failed=0
elif (( tools_status >= 11 && tools_status <= 19 )); then
    tools_passed=$((tools_status - 11)) tools_failed=1
else
    tools_passed=0 tools_failed=1
fi
tools_skipped=$((9 - tools_passed - tools_failed))
printf '# compat32-acceptance summary: %d/%d/%d (passed/failed/skipped)\n' "$tools_passed" "$tools_failed" "$tools_skipped"
if [[ -n ${FEX_SUITE_RESULTS:-} ]]; then
    printf 'compat32-acceptance %d %d %d\n' "$tools_passed" "$tools_failed" "$tools_skipped" >> "$FEX_SUITE_RESULTS"
fi
if [[ $suite_status == 42 && $tools_status == 42 ]]; then
    exit 42
fi
if [[ $tools_status != 42 ]]; then
    exit "$tools_status"
fi
exit 1
