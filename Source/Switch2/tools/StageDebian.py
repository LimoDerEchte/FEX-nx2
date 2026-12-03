#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Stage an SD-card smoke-test tree from unpacked Debian 12 amd64 packages."""

import argparse
from pathlib import Path, PurePosixPath
import re
import shutil
import subprocess

# Guest-side shell tools live in tests/guest next to the suites.
GUEST_TESTS = Path(__file__).resolve().parent.parent / "tests" / "guest"


def elf_info(path, *options):
    return subprocess.check_output(["readelf", *options, path], text=True)


def stage(source, output, probe, glibc_probe, process_probe):
    root = output / "fex/rootfs"
    library_dirs = ["lib/x86_64-linux-gnu", "usr/lib/x86_64-linux-gnu"]
    installed = set()

    def install(file, path):
        if path in installed:
            return
        if not file.is_file():
            raise SystemExit(f"Missing Debian file: {file}")
        installed.add(path)
        destination = path
        destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy(file, destination)
        metadata = elf_info(file, "-hWld")
        if "Advanced Micro Devices X86-64" not in metadata:
            raise SystemExit(f"Expected an amd64 ELF: {file}")
        interpreter = re.search(r"Requesting program interpreter: (/[^\]]+)", metadata)
        if interpreter:
            name = PurePosixPath(interpreter[1]).name
            install(source / library_dirs[0] / name, root / interpreter[1].lstrip("/"))
        for library in re.findall(r"Shared library: \[([^\]]+)\]", metadata):
            for directory in library_dirs:
                library_file = source / directory / library
                if library_file.is_file():
                    install(library_file, root / directory / library)
                    break
            else:
                raise SystemExit(f"Missing Debian dependency {library} for {file}")

    for executable in ("ls", "bash"):
        install(source / "bin" / executable, root / "bin" / executable)
    install(source / "bin/true", root / "bin/true")
    # Job-control tools for milestone 2. The sysroot has no dash, so Bash
    # (which runs in POSIX mode as sh) provides /bin/sh.
    install(source / "bin/sleep", root / "bin/sleep")
    install(source / "usr/bin/timeout", root / "usr/bin/timeout")
    install(source / "bin/bash", root / "bin/sh")
    install(probe, output / "fex/games/thread-ipc.elf")
    install(glibc_probe, output / "fex/games/glibc-probe.elf")
    install(process_probe, output / "fex/games/process-probe.elf")
    install(source / library_dirs[0] / "libm.so.6", root / library_dirs[0] / "libm.so.6")

    ansi = Path("lib/terminfo/a/ansi")
    if not (source / ansi).is_file():
        raise SystemExit("Missing Debian ANSI terminfo. Extract the ncurses-base package.")
    (root / ansi).parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source / ansi, root / ansi)

    (root / "bin/ls.args").write_text("-lna\n/bin\n", encoding="utf-8")
    (root / "bin/bash.args").write_text(
        "--noprofile\n--norc\n-c\n"
        "cd /bin && pwd && [[ -x /bin/ls ]] && printf '%s\\n' 'Debian Bash builtins passed' && exit 42; exit 1\n",
        encoding="utf-8",
    )


HOME_SCRATCH = "/home/fex"   # the default user's home folder in the RootFS
ROOT_SCRATCH = "/root"       # root's home folder
PERSIST_DIR = "/home/fex/.fex-persistence-01231"


def stage_compat32_acceptance(source, games, launcher):
    tools = {}
    for name in ("bash", "ls", "cat", "sha256sum", "xz"):
        candidates = (source / "bin" / name, source / "usr/bin" / name)
        file = next((path for path in candidates if path.is_file()), None)
        if file is None:
            raise SystemExit(f"Missing Debian i386 tool {name}; run make debian-sysroot-i386")
        info = elf_info(file, "-h", "-l")
        if "Intel 80386" not in info or "Requesting program interpreter: /lib/ld-linux.so.2]" not in info:
            raise SystemExit(f"Expected a Debian i386 ELF using /lib/ld-linux.so.2: {file}")
        tools[name] = file
    (games / "i386-tools").mkdir(parents=True, exist_ok=True)
    for name, file in tools.items():
        shutil.copy(file, games / "i386-tools" / name)
    shutil.copyfile(GUEST_TESTS / "Compat32Acceptance.sh", games / "compat32-acceptance.sh")
    shutil.copy(launcher, games / "compat32-acceptance.elf")
    (games / "compat32-acceptance.elf.user").write_text("1000 1000\n", encoding="utf-8")


def stage_games(source, output, programs):
    """Stage the test programs into output/fex/games.

    `programs` maps a role (thread_ipc, filesystem_probe, ...) to a built ELF.
    The RootFS provides every interpreter, library and tool: only Debian's bash
    binary is copied, as the ELF the wrapper programs run, without libraries.
    """
    games = output / "fex/games"
    games.mkdir(parents=True, exist_ok=True)

    def elf(role, name, args=None, user=None):
        file = programs.get(role)
        if not file:
            return
        shutil.copy(file, games / name)
        sidecars(name, args, user)

    def sidecars(name, args=None, user=None):
        if args:
            (games / (name + ".args")).write_text("".join(a + "\n" for a in args), encoding="utf-8")
        if user:
            (games / (name + ".user")).write_text(user + "\n", encoding="utf-8")

    def script(name, file):
        shutil.copyfile(GUEST_TESTS / file, games / name)

    def bash(name, args):
        file = source / "bin/bash"
        if not file.is_file():
            raise SystemExit(f"Missing Debian file: {file}")
        shutil.copy(file, games / name)
        sidecars(name, args)

    for role, name in (("thread_ipc", "thread-ipc.elf"), ("glibc_probe", "glibc-probe.elf"),
                       ("process_probe", "process-probe.elf")):
        elf(role, name)

    if programs.get("filesystem_probe"):
        elf("filesystem_probe", "filesystem-probe.elf", ["-d", HOME_SCRATCH])
        elf("filesystem_probe", "filesystem-persist-write.elf", ["--persist-write", PERSIST_DIR])
        elf("filesystem_probe", "filesystem-persist-read.elf", ["--persist-read", PERSIST_DIR])
        # The runtime interrupts the journaled move in /.fex-recovery-test, a
        # root-owned folder, so these probes run as root. The .recovery-test
        # sidecar opts the write launch into the interruption.
        for phase, label in (("before-checkpoint", "rollback"), ("after-checkpoint", "commit")):
            for action in ("write", "read"):
                name = f"filesystem-recover-{label}-{action}.elf"
                elf("filesystem_probe", name, [f"--recover-{action}", phase], "0 0")
                if action == "write":
                    (games / (name + ".recovery-test")).write_text("", encoding="utf-8")
        script("filesystem-coreutils.sh", "CoreutilsFilesystemProbe.sh")
        bash("filesystem-coreutils.elf",
             ["--noprofile", "--norc", "./filesystem-coreutils.sh", "-d", HOME_SCRATCH])
        acceptance = ["--noprofile", "--norc", "./filesystem-coreutils.sh", "-d", HOME_SCRATCH,
                      "./filesystem-probe.elf"]
        if programs.get("fs_suite"):
            acceptance.append("./fs-suite.elf")
        bash("filesystem-acceptance.elf", acceptance)

    # Each suite runs as the default user and, through the .user sidecar, as
    # root so the cross-identity cases execute. Scratch goes to the home
    # folder of the identity. Filters name every group so a stale filter on
    # the SD card is replaced.
    proc_groups = [f"{group}/" for group in (
        "proc", "signal", "session", "cred", "clock", "timer", "event", "poll", "epoll", "inotify")]
    for role, base, groups in (("fs_suite", "fs-suite", []), ("proc_suite", "proc-suite", proc_groups),
                               ("comm_suite", "comm-suite", []), ("container_suite", "container-suite", []),
                               ("pty_suite", "pty-suite", ["pty/"])):
        elf(role, base + ".elf", ["-d", HOME_SCRATCH, *groups])
        elf(role, base + "-root.elf", ["-d", ROOT_SCRATCH, *groups], "0 0")

    elf("kernel_files_suite", "kernel-files-suite.elf", ["-d", HOME_SCRATCH], "1000 1000")
    elf("kernel_files_suite", "kernel-files-suite-root.elf", ["-d", ROOT_SCRATCH], "0 0")
    elf("non_pie_suite", "non-pie-suite.elf", ["--python"], "1000 1000")
    elf("non_pie_suite_static", "non-pie-suite-static.elf", user="1000 1000")
    elf("display_suite", "display-suite.elf", ["--suite"], "1000 1000")
    elf("display_suite", "display-suite-root.elf", ["--suite"], "0 0")

    # The multithreading suite, and the same program under the .single-thread sidecar (one guest thread of the
    # process in guest code at a time) to compare.
    elf("thread_suite", "thread-suite.elf", ["-d", HOME_SCRATCH])
    elf("thread_suite", "thread-suite-single.elf", ["-d", HOME_SCRATCH])
    if programs.get("thread_suite"):
        (games / "thread-suite-single.elf.single-thread").write_text("", encoding="utf-8")
        # EXPERIMENT: xz with 1 and 4 threads, with and without x86 memory ordering (TSO).
        script("xz-scaling.sh", "XzScaling.sh")
        bash("xz-scaling.elf", ["--noprofile", "--norc", "./xz-scaling.sh"])
        bash("xz-scaling-no-tso.elf", ["--noprofile", "--norc", "./xz-scaling.sh"])
        (games / "xz-scaling-no-tso.elf.no-tso").write_text("", encoding="utf-8")
        bash("xz-scaling-profile.elf", ["--noprofile", "--norc", "./xz-scaling.sh"])
        elf("op_bench", "op-bench.elf")
        elf("op_bench", "op-bench-4.elf", ["4"])
        script("xz-scaling2.sh", "XzScaling2.sh")
        bash("xz-scaling2.elf", ["--noprofile", "--norc", "./xz-scaling2.sh"])
        (games / "xz-scaling-profile.elf.profile").write_text("", encoding="utf-8")

    # M8 Perf 0: guest performance probes and workload timings (docs/perf/README.md). The probes
    # resume after a launcher crash; perf-suite-big.elf adds the 30,000 and 100,000 name datasets.
    if programs.get("perf_suite"):
        elf("perf_suite", "perf-suite.elf", ["-d", HOME_SCRATCH], "1000 1000")
        elf("perf_suite", "perf-suite-big.elf", ["-d", HOME_SCRATCH, "-g", "namespace", "--big"], "1000 1000")
        # Only the system call group, for a run with Standard logging (the runtime-lock timing skip acts only there).
        elf("perf_suite", "perf-suite-syscalls.elf", ["-d", HOME_SCRATCH, "-g", "syscalls"], "1000 1000")
        elf("perf_suite", "perf-suite-avx.elf", ["-d", HOME_SCRATCH, "-g", "avx"], "1000 1000")
        # Their PERF lines reach the launcher log at Standard logging as well.
        for name in ("perf-suite.elf", "perf-suite-big.elf", "perf-suite-syscalls.elf", "perf-suite-avx.elf", "perf-workloads.elf"):
            (games / f"{name}.log-output").write_text("", encoding="utf-8")
        script("perf-workloads.sh", "PerfWorkloads.sh")
        bash("perf-workloads.elf", ["--noprofile", "--norc", "./perf-workloads.sh"])
        (games / "perf-workloads.elf.user").write_text("1000 1000\n", encoding="utf-8")

    if programs.get("compat32_acceptance"):
        stage_compat32_acceptance(programs["i386_sysroot"], games, programs["compat32_acceptance"])
    elf("compat32_suite", "compat32-suite.elf", user="1000 1000")
    elf("mixed_mode", "mixed-mode.elf", user="1000 1000")
    elf("avx_suite", "avx-suite.elf", user="1000 1000")
    elf("avx_suite32", "avx-suite32.elf", user="1000 1000")


    # The final pass of a milestone: every suite above that runs under a plain launch, in one program run as root (it
    # starts each suite as the user of the suite's own .user file). Add a milestone's new suites here.
    if programs.get("final_pass_suite"):
        FINAL_PASS_SUITES = [name for base in ("proc-suite", "comm-suite", "fs-suite", "pty-suite",
                                             "container-suite", "kernel-files-suite", "display-suite")
                             for name in (base + ".elf", base + "-root.elf")] + [
                                 "thread-suite.elf", "non-pie-suite-static.elf", "non-pie-suite.elf",
                                 # compat32-acceptance runs compat32-suite (its counts reach $FEX_SUITE_RESULTS) and then
                                 # the i386 tool checks; without the i386 tools staged only the suite runs.
                                 "compat32-acceptance.elf" if (games / "compat32-acceptance.elf").is_file() else "compat32-suite.elf",
                                 "mixed-mode.elf", "avx-suite.elf", "avx-suite32.elf"]
        elf("final_pass_suite", "final-pass-suite.elf",
            [name for name in FINAL_PASS_SUITES if (games / name).is_file()], "0 0")
        # M8 Perf 5: the user half with every shared translation cache hit compiled again and compared;
        # a difference logs "DiskCache: validate".
        elf("final_pass_suite", "final-pass-suite-jitcheck.elf",
            [name for name in FINAL_PASS_SUITES if (games / name).is_file() and not name.endswith("-root.elf")], "0 0")
        (games / "final-pass-suite-jitcheck.elf.jit-cache").write_text("validate\n", encoding="utf-8")

    if programs.get("process_acceptance"):
        script("process-tools.sh", "ProcessTools.sh")
        elf("process_acceptance", "process-acceptance.elf")
    if programs.get("comm_acceptance"):
        script("comm-tools.sh", "CommTools.sh")
        elf("comm_acceptance", "comm-acceptance.elf")
    if programs.get("container_acceptance"):
        script("container-tools.sh", "ContainerTools.sh")
        elf("container_acceptance", "container-acceptance.elf")
    elf("name_limit_probe", "name-limit-probe.elf", ["-d", HOME_SCRATCH])


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("source", type=Path, help="Directory containing the unpacked Debian packages")
    parser.add_argument("output", type=Path, help="Directory in which to create fex/")
    parser.add_argument("probe", type=Path, nargs="?")
    parser.add_argument("glibc_probe", type=Path, nargs="?")
    parser.add_argument("process_probe", type=Path, nargs="?")
    parser.add_argument("--games", action="store_true",
                        help="Stage only the test programs into fex/games (no RootFS files)")
    parser.add_argument("--filesystem-probe", type=Path, help="Include filesystem and coreutils tests (--games only)")
    parser.add_argument("--fs-suite", type=Path, help="Include the filesystem compatibility suite (--games only)")
    parser.add_argument("--name-limit-probe", type=Path, help="Include the name length probe (--games only)")
    parser.add_argument("--proc-suite", type=Path, help="Include the process and event compatibility suite (--games only)")
    parser.add_argument("--kernel-files-suite", type=Path, help="Include the kernel files compatibility suite (--games only)")
    parser.add_argument("--non-pie-suite", type=Path, help="Include the dynamic non-PIE suite (--games only)")
    parser.add_argument("--non-pie-suite-static", type=Path, help="Include the static non-PIE suite (--games only)")
    parser.add_argument("--display-suite", type=Path, help="Include the Wayland display suite (--games only)")
    parser.add_argument("--process-acceptance", type=Path, help="Include the process acceptance wrapper and tools (--games only)")
    parser.add_argument("--comm-suite", type=Path, help="Include the memory and communication compatibility suite (--games only)")
    parser.add_argument("--comm-acceptance", type=Path, help="Include the communication acceptance wrapper and tools (--games only)")
    parser.add_argument("--container-suite", type=Path, help="Include the container and scheduling compatibility suite (--games only)")
    parser.add_argument("--thread-suite", type=Path, help="Include the multithreading suite (--games only)")
    parser.add_argument("--avx-suite", type=Path, help="Include the static x86-64 AVX suite (--games only)")
    parser.add_argument("--avx-suite32", type=Path, help="Include the static i386 AVX suite (--games only)")
    parser.add_argument("--mixed-mode", type=Path, help="Include the mixed-mode syscall suite (--games only)")
    parser.add_argument("--compat32-acceptance", type=Path, help="Include the compat32 acceptance launcher (--games only)")
    parser.add_argument("--i386-sysroot", type=Path, help="Debian i386 sysroot for the compat32 acceptance tools")
    parser.add_argument("--compat32-suite", type=Path, help="Include the static i386 core syscall suite (--games only)")
    parser.add_argument("--final-pass-suite", type=Path, help="Include the final-pass runner of every suite (--games only)")
    parser.add_argument("--perf-suite", type=Path, help="M8 Perf 0: guest performance probes (--games only)")
    parser.add_argument("--op-bench", type=Path, help="EXPERIMENT: include the operation microbenchmark (--games only)")
    parser.add_argument("--pty-suite", type=Path, help="Include the pseudo-terminal compatibility suite (--games only)")
    parser.add_argument("--container-acceptance", type=Path, help="Include the container acceptance wrapper and tools (--games only)")
    args = parser.parse_args()
    if args.compat32_acceptance and not (args.games and args.i386_sysroot and args.compat32_suite):
        parser.error("--compat32-acceptance requires --games, --i386-sysroot and --compat32-suite")
    if args.games:
        programs = {"thread_ipc": args.probe, "glibc_probe": args.glibc_probe, "process_probe": args.process_probe}
        programs["filesystem_probe"] = args.filesystem_probe
        programs["fs_suite"] = args.fs_suite
        programs["name_limit_probe"] = args.name_limit_probe
        programs["proc_suite"] = args.proc_suite
        programs["kernel_files_suite"] = args.kernel_files_suite
        programs["non_pie_suite"] = args.non_pie_suite
        programs["non_pie_suite_static"] = args.non_pie_suite_static
        programs["display_suite"] = args.display_suite
        programs["process_acceptance"] = args.process_acceptance
        programs["comm_suite"] = args.comm_suite
        programs["comm_acceptance"] = args.comm_acceptance
        programs["container_suite"] = args.container_suite
        programs["pty_suite"] = args.pty_suite
        programs["thread_suite"] = args.thread_suite
        programs["op_bench"] = args.op_bench
        programs["perf_suite"] = args.perf_suite
        programs["final_pass_suite"] = args.final_pass_suite
        programs["compat32_suite"] = args.compat32_suite
        programs["compat32_acceptance"] = args.compat32_acceptance
        programs["i386_sysroot"] = args.i386_sysroot
        programs["mixed_mode"] = args.mixed_mode
        programs["avx_suite"] = args.avx_suite
        programs["avx_suite32"] = args.avx_suite32
        programs["container_acceptance"] = args.container_acceptance
        programs = {role: file.resolve() for role, file in programs.items() if file}
        stage_games(args.source.resolve(), args.output.resolve(), programs)
    else:
        if not (args.probe and args.glibc_probe and args.process_probe):
            parser.error("probe, glibc_probe and process_probe are required without --games")
        stage(args.source.resolve(), args.output.resolve(), args.probe.resolve(),
              args.glibc_probe.resolve(), args.process_probe.resolve())
