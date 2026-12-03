# i386 system call inventory (M9)

One row per i386 syscall number (0-471, the kernel's `asm/unistd_32.h`). The runtime routes a call to this table when the
code segment is 32-bit (`CS.L = 0`) or the thread entered with `int 0x80` (`CPUState::SyscallEntry = 1`), as Linux does.
`runtime/process/GuestCompat32.h` holds the table, the argument widening and the structure layouts; GuestRuntime.cpp
(`HandleSyscall`, `CompatOwn`) runs the call.

- **Routed**: runs a shared 64-bit handler (arguments widened by the rules of the table) or an own handler; complete for
  the i386 ABI. Shared x86-64 behavior and its platform limits still apply.
- **Partial**: runs, with the difference named in the last column.
- **Unrouted**: answers -ENOSYS today; the first call of each number is logged ("Compat32: i386 syscall N (name) is not
  implemented"). Milestone 9 Tasks 2 to 4 route most of them.
- **Unused**: a number the kernel does not define.

Counts: 429 Routed, 7 Partial, 0 Unrouted, 25 Linux ENOSYS, 11 Unused.

## RootFS

The installer registers i386 with guest dpkg, refreshes APT indexes and
installs the i386 runtime libraries alongside amd64, even with optional
extras disabled. The library set includes libc, GCC and C++ runtime, zlib,
lzma, tinfo, ACL, attr, GMP and SELinux. APT resolves transitive dependencies.
An existing RootFS can add the same packages in place using the shell
commands in `.superpowers/sdd/m9-task5-report.md`. The Debian i386 test
executables are staged in `sd/fex/games/i386-tools` and use the RootFS
interpreter `/lib/ld-linux.so.2`. The acceptance fails when any i386 tool writes to stderr (status 19); console 0.22.7
showed `ls -l` printing ENOSYS for lgetxattr while exiting 0.

## AVX and XSAVE

i386 code uses the same AVX128 backend as 64-bit code and can address
XMM0–7 and YMM0–7. CPUID exposes AVX2 and XSAVE, and XGETBV(0) reports 7.
Guest XSAVE instructions use the standard YMM component offset 576.
Compat realtime and legacy signal frames include the 112-byte FSAVE prefix
before the aligned XSAVE area. Both sigreturn routes read the YMM state
from guest memory and reset the upper halves when the frame uses legacy
FXSAVE state. The `avx-suite32.elf` test is built and staged, with native
i386 and console execution pending.

## Known differences

- **One address executed in both modes runs the first mode's translation.** FEXCore's in-memory block lookup is keyed by
  address only, so code at the same address executed once as 32-bit and once as 64-bit code (a mixed-mode process that
  far-jumps into the same bytes) reuses the first translation. The translation cache key of the disk cache includes the
  mode. Real programs keep 32-bit and 64-bit code at different addresses (Milestone 9 plan, Task 1 findings).
- **Compat return values.** A routed call stores its result in `rax` as the 64-bit handler produced it: errors are
  `-errno` sign-extended, an address below 4 GiB is zero-extended. Linux does the same for `int 0x80` (the compat wrapper
  returns a `long`).
- **Segment instructions.** FEXCore handles i386 MOV and PUSH/POP of FS and GS. LFS/LGS decoding,
  full descriptor-load protection checks and long-mode null FS/GS reload semantics remain open. A memory access through
  a null data selector in 32-bit code uses base 0 instead of raising a general protection fault (SIGSEGV on Linux).
- **The i386 vDSO** is mapped below 4 GiB with a low alias of the shared clock page. The auxiliary
  vector includes both `AT_SYSINFO_EHDR` and `AT_SYSINFO`. Restorer trampolines use `int 0x80`.
- **`MAP_SHARED` of an SD-card file** in an i386 process is -ENODEV (those views use identity arena addresses above 4 GiB).
- **Signal frames** follow the ABI that installed the handler. The compat rt_sigreturn and
  sigreturn paths read the context through checked memory at the caller stack pointer.
- **evdev** uses 16-byte events, 32-bit bitmap words and the compat force-feedback upload request.
  Terminal ioctls use the shared fixed-width layouts.
- **Socket interface ioctls** SIOCGIFCONF and ifreq requests are outside the shared runtime's coverage.

| Number | Name | Handler | Status | Differences |
|---:|---|---|---|---|
| 0 | restart_syscall | shared: x86-64 219 | Partial | Uses the shared restart_syscall behavior. Stopped calls do not have a Linux restart block. |
| 1 | exit | shared: exit (x86-64 60) | Routed | Ends the thread (process with its last thread). |
| 2 | fork | shared: fork (x86-64 57) | Routed | |
| 3 | read | shared: read (x86-64 0) | Routed | Uses 16-byte input_event records for compat evdev reads. |
| 4 | write | shared: write (x86-64 1) | Routed | Uses 16-byte input_event records for compat evdev writes. |
| 5 | open | shared: open (x86-64 2) | Routed | O_LARGEFILE (0x8000) is accepted as on x86-64 Linux. |
| 6 | close | shared: close (x86-64 3) | Routed |  |
| 7 | waitpid | shared: wait4 (x86-64 61) | Routed | Uses wait4 with no rusage. |
| 8 | creat | shared: creat (x86-64 85) | Routed | |
| 9 | link | shared: link (x86-64 86) | Routed | |
| 10 | unlink | shared: unlink (x86-64 87) | Routed | |
| 11 | execve | shared: execve (x86-64 59) | Routed | Reads 32-bit argv and envp pointers. |
| 12 | chdir | shared: chdir (x86-64 80) | Routed | |
| 13 | time | own | Routed | Signed seconds and output word, EOVERFLOW outside their range. |
| 14 | mknod | shared: mknod (x86-64 133) | Routed | |
| 15 | chmod | shared: chmod (x86-64 90) | Routed | |
| 16 | lchown | shared: lchown (x86-64 94) | Routed | Legacy 16-bit ownership inputs; 65535 means unchanged. |
| 17 | break | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 18 | oldstat | own | Routed | oldstat: struct __old_kernel_stat, EOVERFLOW for an inode or link count over 16 bits. |
| 19 | lseek | shared: lseek (x86-64 8) | Routed | Signed 32-bit offset and result; EOVERFLOW before updating an unrepresentable result. |
| 20 | getpid | shared: getpid (x86-64 39) | Routed |  |
| 21 | mount | shared: mount (x86-64 165) | Routed | |
| 22 | umount | shared: umount2 (x86-64 166) | Routed | Uses umount2 with flags zero. |
| 23 | setuid | shared: setuid (x86-64 105) | Routed | Legacy 16-bit uid input. |
| 24 | getuid | own | Routed | Returns the legacy 16-bit uid, using overflow ID 65534. |
| 25 | stime | own | Routed | Reads signed 32-bit seconds and uses the guest wall clock permission checks. |
| 26 | ptrace | shared: x86-64 101 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 27 | alarm | shared: alarm (x86-64 37) | Routed | |
| 28 | oldfstat | own | Routed | oldfstat: as oldstat. |
| 29 | pause | shared: x86-64 34 | Routed |  |
| 30 | utime | own | Routed | Reads two signed 32-bit seconds. |
| 31 | stty | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 32 | gtty | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 33 | access | shared: access (x86-64 21) | Routed |  |
| 34 | nice | own | Routed | Uses the runtime priority checks and clamps the incremented nice value. |
| 35 | ftime | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 36 | sync | shared: sync (x86-64 162) | Routed | |
| 37 | kill | shared: kill (x86-64 62) | Routed | |
| 38 | rename | shared: rename (x86-64 82) | Routed | |
| 39 | mkdir | shared: mkdir (x86-64 83) | Routed | |
| 40 | rmdir | shared: rmdir (x86-64 84) | Routed | |
| 41 | dup | shared: dup (x86-64 32) | Routed | |
| 42 | pipe | shared: pipe (x86-64 22) | Routed | |
| 43 | times | own | Routed | Writes four 32-bit clock tick counters; result is clock_t. |
| 44 | prof | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 45 | brk | shared: brk (x86-64 12) | Routed | Heap reservation is 256 MiB (not 1 GiB) below 4 GiB, placed after the image. |
| 46 | setgid | shared: setgid (x86-64 106) | Routed | Legacy 16-bit gid input. |
| 47 | getgid | own | Routed | Returns the legacy 16-bit gid, using overflow ID 65534. |
| 48 | signal | own (like signal) | Routed | Installs a legacy one-shot action with no self-block. |
| 49 | geteuid | own | Routed | Returns the legacy 16-bit effective uid. |
| 50 | getegid | own | Routed | Returns the legacy 16-bit effective gid. |
| 51 | acct | shared: x86-64 163 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 52 | umount2 | shared: umount2 (x86-64 166) | Routed | |
| 53 | lock | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 54 | ioctl | shared: ioctl (x86-64 16) | Routed | Uses shared terminal requests, compat evdev bitmaps and the 44-byte force-feedback upload request. |
| 55 | fcntl | shared: fcntl (x86-64 72) | Routed | Uses the 16-byte flock layout; only fcntl64 accepts the 64-bit lock commands. |
| 56 | mpx | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 57 | setpgid | shared: setpgid (x86-64 109) | Routed | |
| 58 | ulimit | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 59 | oldolduname | own | Routed | Writes five 9-byte UTS fields. |
| 60 | umask | shared: umask (x86-64 95) | Routed | |
| 61 | chroot | shared: chroot (x86-64 161) | Routed | |
| 62 | ustat | own | Routed | ustat: struct compat_ustat (32-bit f_tinode). |
| 63 | dup2 | shared: dup2 (x86-64 33) | Routed | |
| 64 | getppid | shared: getppid (x86-64 110) | Routed | |
| 65 | getpgrp | shared: getpgrp (x86-64 111) | Routed | |
| 66 | setsid | shared: setsid (x86-64 112) | Routed | |
| 67 | sigaction | own (like sigaction) | Routed | Uses the old sigaction layout and a 32-bit mask. |
| 68 | sgetmask | own (like sgetmask) | Routed | Returns the low 32 bits of the blocked signal set. |
| 69 | ssetmask | own (like ssetmask) | Routed | Replaces the legacy blocked signal set and returns its previous low word. |
| 70 | setreuid | shared: setreuid (x86-64 113) | Routed | Legacy 16-bit uid inputs; 65535 means unchanged. |
| 71 | setregid | shared: setregid (x86-64 114) | Routed | Legacy 16-bit gid inputs; 65535 means unchanged. |
| 72 | sigsuspend | own (like sigsuspend) | Routed | The old mask is passed in the third register argument. |
| 73 | sigpending | own (like sigpending) | Routed | Copies a 32-bit pending mask. |
| 74 | sethostname | shared: sethostname (x86-64 170) | Routed | |
| 75 | setrlimit | own | Routed | Two unsigned 32-bit limits with 0xffffffff as infinity. |
| 76 | getrlimit | own | Routed | Two limits clamped to 0x7fffffff. |
| 77 | getrusage | own | Routed | Writes 72-byte rusage. |
| 78 | gettimeofday | own | Routed | Writes 32-bit timeval, plus the same timezone layout as x86-64. |
| 79 | settimeofday | own | Routed | Reads 32-bit timeval and the shared timezone layout. |
| 80 | getgroups | own | Routed | Writes a 16-bit GID array; overflow ID is 65534. |
| 81 | setgroups | own | Routed | Reads a 16-bit GID array. |
| 82 | select | own | Routed | Reads the five-word argument block, 32-bit fd-set words and timeval. |
| 83 | symlink | shared: symlink (x86-64 88) | Routed | |
| 84 | oldlstat | own | Routed | oldlstat: as oldstat. |
| 85 | readlink | shared: readlink (x86-64 89) | Routed |  |
| 86 | uselib | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 87 | swapon | shared: x86-64 167 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 88 | reboot | shared: reboot (x86-64 169) | Partial | Guest machine policy rejects reboot with EPERM. |
| 89 | readdir | own | Routed | One 32-bit record; returns 1 for an entry and 0 at end of directory. |
| 90 | mmap | shared: mmap (x86-64 9) | Routed | Reads the six-word argument block with byte offset, then runs the shared mapping path. |
| 91 | munmap | shared: munmap (x86-64 11) | Routed |  |
| 92 | truncate | shared: truncate (x86-64 76) | Routed | Sign-extends off_t. |
| 93 | ftruncate | shared: ftruncate (x86-64 77) | Routed | Sign-extends off_t. |
| 94 | fchmod | shared: fchmod (x86-64 91) | Routed | |
| 95 | fchown | shared: fchown (x86-64 93) | Routed | Legacy 16-bit ownership inputs; 65535 means unchanged. |
| 96 | getpriority | shared: getpriority (x86-64 140) | Routed | |
| 97 | setpriority | shared: setpriority (x86-64 141) | Routed | |
| 98 | profil | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 99 | statfs | own | Routed | Writes 64-byte statfs; checks narrow block/inode counters. |
| 100 | fstatfs | own | Routed | Writes 64-byte statfs; checks narrow block/inode counters. |
| 101 | ioperm | shared: x86-64 173 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 102 | socketcall | shared socket dispatcher | Routed | Decodes 20 subcalls from checked blocks of 32-bit words. |
| 103 | syslog | shared: syslog (x86-64 103) | Partial | Guest machine policy implements dmesg_restrict and returns EPERM. |
| 104 | setitimer | own | Routed | Converts 32-bit itimerval in both directions. |
| 105 | getitimer | own | Routed | Writes a 32-bit itimerval. |
| 106 | stat | own | Routed | Writes 64-byte i386 stat; EOVERFLOW for unrepresentable size, inode, links or device. |
| 107 | lstat | own | Routed | Writes the i386 stat without following the last symlink. |
| 108 | fstat | own | Routed | Writes the i386 stat for a descriptor. |
| 109 | olduname | own | Routed | Writes five 65-byte UTS fields. |
| 110 | iopl | shared: x86-64 172 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 111 | vhangup | shared: x86-64 153 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 112 | idle | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 113 | vm86old | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 114 | wait4 | own | Routed | Writes 32-bit rusage. |
| 115 | swapoff | shared: x86-64 168 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 116 | sysinfo | own | Routed | Writes 64-byte sysinfo; scales memory counters with mem_unit. |
| 117 | ipc | own | Routed | Decodes SysV IPC operations, old control layouts, the msgrcv kludge and indirect shmat result. |
| 118 | fsync | shared: fsync (x86-64 74) | Routed | |
| 119 | sigreturn | shared: x86-64 15 | Routed | Restores the legacy context, mask and FP state using the active signal frame. |
| 120 | clone | shared: clone (x86-64 56) | Routed | Reorders child_tid and TLS, and installs user_desc in the child GDT with CLONE_SETTLS. |
| 121 | setdomainname | shared: setdomainname (x86-64 171) | Routed | |
| 122 | uname | shared: uname (x86-64 63) | Routed | machine is x86_64 unless personality is PER_LINUX32 (then i686), as on a 64-bit Linux kernel (checked natively with an i386 binary). |
| 123 | modify_ldt | shared: modify_ldt (x86-64 154) | Routed | Process LDT supports read, default read, old write and new write. |
| 124 | adjtimex | own | Routed | Converts the 128-byte timex. |
| 125 | mprotect | shared: mprotect (x86-64 10) | Routed |  |
| 126 | sigprocmask | own (like sigprocmask) | Routed | Accepts a 32-bit mask and preserves the high word on SIG_SETMASK. |
| 127 | create_module | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 128 | init_module | shared: x86-64 175 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 129 | delete_module | shared: x86-64 176 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 130 | get_kernel_syms | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 131 | quotactl | shared: x86-64 179 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 132 | getpgid | shared: getpgid (x86-64 121) | Routed | |
| 133 | fchdir | shared: fchdir (x86-64 81) | Routed | |
| 134 | bdflush | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 135 | sysfs | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 136 | personality | shared: personality (x86-64 135) | Routed | |
| 137 | afs_syscall | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 138 | setfsuid | shared: setfsuid (x86-64 122) | Routed | Legacy 16-bit uid and previous fsuid result. |
| 139 | setfsgid | shared: setfsgid (x86-64 123) | Routed | Legacy 16-bit gid and previous fsgid result. |
| 140 | _llseek | own | Routed | Joins high/low offset in i386 order; writes a 64-bit result through the pointer. |
| 141 | getdents | own | Routed | Uses 32-bit inode and offset, 4-byte alignment and trailing d_type; checks overflow. |
| 142 | _newselect | own | Routed | Uses 32-bit fd-set words and timeval. |
| 143 | flock | shared: flock (x86-64 73) | Routed | |
| 144 | msync | shared: msync (x86-64 26) | Routed | |
| 145 | readv | shared: readv (x86-64 19) | Routed | Widens iovec entries and writes 16-byte records for evdev. |
| 146 | writev | shared: writev (x86-64 20) | Routed | Widens iovec entries and reads 16-byte records for evdev. |
| 147 | getsid | shared: getsid (x86-64 124) | Routed | |
| 148 | fdatasync | shared: fdatasync (x86-64 75) | Routed | |
| 149 | _sysctl | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 150 | mlock | shared: mlock (x86-64 149) | Routed | |
| 151 | munlock | shared: munlock (x86-64 150) | Routed | |
| 152 | mlockall | shared: mlockall (x86-64 151) | Routed | |
| 153 | munlockall | shared: munlockall (x86-64 152) | Routed | |
| 154 | sched_setparam | shared: sched_setparam (x86-64 142) | Routed | |
| 155 | sched_getparam | shared: sched_getparam (x86-64 143) | Routed | |
| 156 | sched_setscheduler | shared: sched_setscheduler (x86-64 144) | Routed | |
| 157 | sched_getscheduler | shared: sched_getscheduler (x86-64 145) | Routed | |
| 158 | sched_yield | shared: sched_yield (x86-64 24) | Routed | |
| 159 | sched_get_priority_max | shared: sched_get_priority_max (x86-64 146) | Routed | |
| 160 | sched_get_priority_min | shared: sched_get_priority_min (x86-64 147) | Routed | |
| 161 | sched_rr_get_interval | own | Routed | Writes a 32-bit timespec. |
| 162 | nanosleep | own | Routed | Reads a 32-bit timespec and uses the same width for the interrupted remainder. |
| 163 | mremap | shared: mremap (x86-64 25) | Partial | Allocations and fixed targets use the 32-bit guest ceiling. Inherits shared mremap mapping-type limits. |
| 164 | setresuid | shared: setresuid (x86-64 117) | Routed | Legacy 16-bit uid inputs; 65535 means unchanged. |
| 165 | getresuid | own | Routed | Writes three 16-bit uid values. |
| 166 | vm86 | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 167 | query_module | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 168 | poll | shared: poll (x86-64 7) | Routed | |
| 169 | nfsservctl | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 170 | setresgid | shared: setresgid (x86-64 119) | Routed | Legacy 16-bit gid inputs; 65535 means unchanged. |
| 171 | getresgid | own | Routed | Writes three 16-bit gid values. |
| 172 | prctl | shared: prctl (x86-64 157) | Routed | |
| 173 | rt_sigreturn | shared: x86-64 15 | Routed | Restores the realtime context, mask, alternate stack and FP state using the active signal frame. |
| 174 | rt_sigaction | own (like rt_sigaction) | Routed | Uses the compat sigaction layout and records the action ABI for signal delivery. |
| 175 | rt_sigprocmask | shared: rt_sigprocmask (x86-64 14) | Routed | sigset size 8, as rt_sigprocmask on i386. |
| 176 | rt_sigpending | shared: x86-64 127 | Routed | Copies a compat realtime signal set. |
| 177 | rt_sigtimedwait | shared: x86-64 128 | Routed | Reads a time32 timeout and returns compat_siginfo. |
| 178 | rt_sigqueueinfo | shared: x86-64 129 | Routed | Converts the i386 siginfo union. |
| 179 | rt_sigsuspend | shared: x86-64 130 | Routed | The compat realtime signal set is 8 bytes. |
| 180 | pread64 | shared: pread64 (x86-64 17) | Routed | Offset in esi (low) and edi (high). |
| 181 | pwrite64 | shared: pwrite64 (x86-64 18) | Routed | Joins the 64-bit offset from two registers. |
| 182 | chown | shared: chown (x86-64 92) | Routed | Legacy 16-bit ownership inputs; 65535 means unchanged. |
| 183 | getcwd | shared: getcwd (x86-64 79) | Routed | |
| 184 | capget | shared: capget (x86-64 125) | Routed | |
| 185 | capset | shared: capset (x86-64 126) | Routed | |
| 186 | sigaltstack | shared: x86-64 131 | Routed | Uses a 12-byte alternate stack descriptor. |
| 187 | sendfile | shared: sendfile (x86-64 40) | Routed | Reads and updates a signed 32-bit offset pointer when present. |
| 188 | getpmsg | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 189 | putpmsg | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 190 | vfork | shared: vfork (x86-64 58) | Routed | |
| 191 | ugetrlimit | own | Routed | Two limits clamped to 0xffffffff. |
| 192 | mmap2 | shared: mmap (x86-64 9) | Partial | Offset counts 4096-byte pages. Placed top-down below 0xF7FFE000; a free hint is taken; MAP_SHARED of a file on the SD card is ENODEV (Partial). |
| 193 | truncate64 | shared: truncate (x86-64 76) | Routed | Joins signed 64-bit length. |
| 194 | ftruncate64 | shared: ftruncate (x86-64 77) | Routed | Joins signed 64-bit length. |
| 195 | stat64 | own (like stat) | Routed | Own: struct stat64 of i386 (96 bytes, packed). |
| 196 | lstat64 | own (like lstat) | Routed | Own: struct stat64 of i386. |
| 197 | fstat64 | own (like fstat) | Routed | Own: struct stat64 of i386. |
| 198 | lchown32 | shared: lchown (x86-64 94) | Routed | |
| 199 | getuid32 | shared: getuid (x86-64 102) | Routed |  |
| 200 | getgid32 | shared: getgid (x86-64 104) | Routed |  |
| 201 | geteuid32 | shared: geteuid (x86-64 107) | Routed |  |
| 202 | getegid32 | shared: getegid (x86-64 108) | Routed |  |
| 203 | setreuid32 | shared: setreuid (x86-64 113) | Routed | |
| 204 | setregid32 | shared: setregid (x86-64 114) | Routed | |
| 205 | getgroups32 | shared: getgroups (x86-64 115) | Routed | |
| 206 | setgroups32 | shared: setgroups (x86-64 116) | Routed | |
| 207 | fchown32 | shared: fchown (x86-64 93) | Routed | |
| 208 | setresuid32 | shared: setresuid (x86-64 117) | Routed | |
| 209 | getresuid32 | shared: getresuid (x86-64 118) | Routed | |
| 210 | setresgid32 | shared: setresgid (x86-64 119) | Routed | |
| 211 | getresgid32 | shared: getresgid (x86-64 120) | Routed | |
| 212 | chown32 | shared: chown (x86-64 92) | Routed | |
| 213 | setuid32 | shared: setuid (x86-64 105) | Routed | |
| 214 | setgid32 | shared: setgid (x86-64 106) | Routed | |
| 215 | setfsuid32 | shared: setfsuid (x86-64 122) | Routed | |
| 216 | setfsgid32 | shared: setfsgid (x86-64 123) | Routed | |
| 217 | pivot_root | shared: pivot_root (x86-64 155) | Routed | |
| 218 | mincore | shared: mincore (x86-64 27) | Routed | |
| 219 | madvise | shared: madvise (x86-64 28) | Routed | |
| 220 | getdents64 | shared: getdents64 (x86-64 217) | Routed | |
| 221 | fcntl64 | shared: fcntl (x86-64 72) | Routed | Translates 16-byte flock and the packed 24-byte flock64 (including OFD lock commands). |
| 222 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 223 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 224 | gettid | shared: gettid (x86-64 186) | Routed |  |
| 225 | readahead | shared: readahead (x86-64 187) | Routed | Joins signed 64-bit offset. |
| 226 | setxattr | shared: x86-64 188 | Routed | Same structure layout in both ABIs. |
| 227 | lsetxattr | shared: x86-64 189 | Routed | Same structure layout in both ABIs. |
| 228 | fsetxattr | shared: x86-64 190 | Routed | Same structure layout in both ABIs. |
| 229 | getxattr | shared: x86-64 191 | Routed | Same structure layout in both ABIs. |
| 230 | lgetxattr | shared: x86-64 192 | Routed | Same structure layout in both ABIs. |
| 231 | fgetxattr | shared: x86-64 193 | Routed | Same structure layout in both ABIs. |
| 232 | listxattr | shared: x86-64 194 | Routed | Same structure layout in both ABIs. |
| 233 | llistxattr | shared: x86-64 195 | Routed | Same structure layout in both ABIs. |
| 234 | flistxattr | shared: x86-64 196 | Routed | Same structure layout in both ABIs. |
| 235 | removexattr | shared: x86-64 197 | Routed | Same structure layout in both ABIs. |
| 236 | lremovexattr | shared: x86-64 198 | Routed | Same structure layout in both ABIs. |
| 237 | fremovexattr | shared: x86-64 199 | Routed | Same structure layout in both ABIs. |
| 238 | tkill | shared: tkill (x86-64 200) | Routed | |
| 239 | sendfile64 | shared: sendfile (x86-64 40) | Routed | |
| 240 | futex | shared: x86-64 202 | Routed | Reads time32 timeouts and shares the futex operation handlers. |
| 241 | sched_setaffinity | shared: sched_setaffinity (x86-64 203) | Routed | |
| 242 | sched_getaffinity | shared: sched_getaffinity (x86-64 204) | Routed | Uses 32-bit cpu-set word sizes. |
| 243 | set_thread_area | own | Routed | Changes the current thread’s TLS entries 12–14 and refreshes matching loaded selectors. |
| 244 | get_thread_area | own | Routed | Returns a user_desc for the current thread’s TLS entry. |
| 245 | io_setup | shared: x86-64 206 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 246 | io_destroy | shared: x86-64 207 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 247 | io_getevents | shared: x86-64 208 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 248 | io_submit | shared: x86-64 209 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 249 | io_cancel | shared: x86-64 210 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 250 | fadvise64 | shared: fadvise64 (x86-64 221) | Routed | Joins signed 64-bit offset and zero-extends the legacy length. |
| 251 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 252 | exit_group | shared: exit_group (x86-64 231) | Routed | Ends every thread of the process. |
| 253 | lookup_dcookie | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 254 | epoll_create | shared: epoll_create (x86-64 213) | Routed | |
| 255 | epoll_ctl | shared: epoll_ctl (x86-64 233) | Routed | |
| 256 | epoll_wait | shared: epoll_wait (x86-64 232) | Routed | |
| 257 | remap_file_pages | shared: x86-64 216 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 258 | set_tid_address | shared: set_tid_address (x86-64 218) | Routed |  |
| 259 | timer_create | own | Partial | Reads 32-bit sigevent. Delivery to an i386 signal handler needs Task 3 signal frames. |
| 260 | timer_settime | own | Routed | Converts 32-bit itimerspec in both directions. |
| 261 | timer_gettime | own | Routed | Writes 32-bit itimerspec. |
| 262 | timer_getoverrun | shared: timer_getoverrun (x86-64 225) | Routed | |
| 263 | timer_delete | shared: timer_delete (x86-64 226) | Routed | |
| 264 | clock_settime | own | Routed | Reads 32-bit timespec. |
| 265 | clock_gettime | own | Routed | Writes a 32-bit timespec; EOVERFLOW if seconds do not fit. |
| 266 | clock_getres | own | Routed | Writes a 32-bit timespec. |
| 267 | clock_nanosleep | own | Routed | Uses a 32-bit timespec for request and relative remainder. |
| 268 | statfs64 | own | Routed | Requires size 84 and writes packed i386 statfs64. |
| 269 | fstatfs64 | own | Routed | Requires size 84 and writes packed i386 statfs64. |
| 270 | tgkill | shared: tgkill (x86-64 234) | Routed | |
| 271 | utimes | own | Routed | Reads a pair of 32-bit timevals. |
| 272 | fadvise64_64 | shared: fadvise64 (x86-64 221) | Routed | Joins two register pairs for offset and length in i386 order. |
| 273 | vserver | - | Linux ENOSYS | Linux x86-64 answers -ENOSYS for i386 callers too; not logged. |
| 274 | mbind | shared: x86-64 237 | Routed | Node mask read in 32-bit words. |
| 275 | get_mempolicy | shared: x86-64 239 | Routed | Node mask written as copy_nodes_to_user does for compat (64-bit aligned). |
| 276 | set_mempolicy | shared: x86-64 238 | Routed | Node mask read in 32-bit words. |
| 277 | mq_open | shared: x86-64 240 | Routed | Reads a compat mq_attr with 32-bit long fields. |
| 278 | mq_unlink | shared: x86-64 241 | Routed |  |
| 279 | mq_timedsend | shared: x86-64 242 | Routed | Reads a time32 absolute timeout. |
| 280 | mq_timedreceive | shared: x86-64 243 | Routed | Reads a time32 absolute timeout. |
| 281 | mq_notify | shared: x86-64 244 | Routed | Reads the compat sigevent offsets. |
| 282 | mq_getsetattr | shared: x86-64 245 | Routed | Reads and writes 32-byte mq_attr records. |
| 283 | kexec_load | shared: x86-64 246 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 284 | waitid | own | Routed | Writes full compat_siginfo and 32-bit rusage. |
| 285 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 286 | add_key | shared: x86-64 248 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 287 | request_key | shared: x86-64 249 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 288 | keyctl | shared: x86-64 250 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 289 | ioprio_set | shared: ioprio_set (x86-64 251) | Routed | |
| 290 | ioprio_get | shared: ioprio_get (x86-64 252) | Routed | |
| 291 | inotify_init | shared: inotify_init (x86-64 253) | Routed | |
| 292 | inotify_add_watch | shared: inotify_add_watch (x86-64 254) | Routed | |
| 293 | inotify_rm_watch | shared: inotify_rm_watch (x86-64 255) | Routed | |
| 294 | migrate_pages | shared: x86-64 256 | Routed | Node masks read in 32-bit words. |
| 295 | openat | shared: openat (x86-64 257) | Routed |  |
| 296 | mkdirat | shared: mkdirat (x86-64 258) | Routed | |
| 297 | mknodat | shared: mknodat (x86-64 259) | Routed | |
| 298 | fchownat | shared: fchownat (x86-64 260) | Routed | |
| 299 | futimesat | own | Routed | Reads a pair of 32-bit timevals. |
| 300 | fstatat64 | own (like newfstatat) | Routed | Own: struct stat64 of i386; AT_EMPTY_PATH works for fstat64 as glibc uses it. |
| 301 | unlinkat | shared: unlinkat (x86-64 263) | Routed | |
| 302 | renameat | shared: renameat (x86-64 264) | Routed | |
| 303 | linkat | shared: linkat (x86-64 265) | Routed | |
| 304 | symlinkat | shared: symlinkat (x86-64 266) | Routed | |
| 305 | readlinkat | shared: readlinkat (x86-64 267) | Routed | |
| 306 | fchmodat | shared: fchmodat (x86-64 268) | Routed | |
| 307 | faccessat | shared: faccessat (x86-64 269) | Routed | |
| 308 | pselect6 | shared: pselect6 (x86-64 270) | Routed | Uses 32-bit fd-set words, sigmask descriptor and timespec. |
| 309 | ppoll | own | Routed | Converts a 32-bit timespec in both directions. |
| 310 | unshare | shared: unshare (x86-64 272) | Routed | |
| 311 | set_robust_list | shared: set_robust_list (x86-64 273) | Routed | Registers a 12-byte robust list head. The exit walker uses 32-bit pointers and offset. |
| 312 | get_robust_list | shared: x86-64 274 | Routed | Writes a 32-bit robust list address and head size. |
| 313 | splice | shared: splice (x86-64 275) | Routed | |
| 314 | sync_file_range | shared: sync_file_range (x86-64 277) | Routed | Joins separate offset and length pairs. |
| 315 | tee | shared: tee (x86-64 276) | Routed | |
| 316 | vmsplice | shared: vmsplice (x86-64 278) | Routed | Reads 8-byte iovec entries. |
| 317 | move_pages | shared: x86-64 279 | Routed | Array of 32-bit page pointers. |
| 318 | getcpu | shared: getcpu (x86-64 309) | Routed | |
| 319 | epoll_pwait | shared: epoll_pwait (x86-64 281) | Routed | |
| 320 | utimensat | own | Routed | Reads two 32-bit timespecs. |
| 321 | signalfd | shared: x86-64 282 | Routed | The signalfd read record is the same as x86-64. |
| 322 | timerfd_create | shared: timerfd_create (x86-64 283) | Routed | |
| 323 | eventfd | shared: eventfd (x86-64 284) | Routed | |
| 324 | fallocate | shared: fallocate (x86-64 285) | Routed | Joins separate offset and length pairs. |
| 325 | timerfd_settime | own | Routed | Converts 32-bit itimerspec in both directions. |
| 326 | timerfd_gettime | own | Routed | Writes 32-bit itimerspec. |
| 327 | signalfd4 | shared: x86-64 289 | Routed | The signalfd read record is the same as x86-64. |
| 328 | eventfd2 | shared: eventfd2 (x86-64 290) | Routed | |
| 329 | epoll_create1 | shared: epoll_create1 (x86-64 291) | Routed | |
| 330 | dup3 | shared: dup3 (x86-64 292) | Routed | |
| 331 | pipe2 | shared: pipe2 (x86-64 293) | Routed | |
| 332 | inotify_init1 | shared: inotify_init1 (x86-64 294) | Routed | |
| 333 | preadv | shared: preadv (x86-64 295) | Routed | Reads 8-byte iovec entries and joins the offset. |
| 334 | pwritev | shared: pwritev (x86-64 296) | Routed | Reads 8-byte iovec entries and joins the offset. |
| 335 | rt_tgsigqueueinfo | shared: x86-64 297 | Routed | Converts the i386 siginfo union. |
| 336 | perf_event_open | shared: x86-64 298 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 337 | recvmmsg | shared: x86-64 299 | Routed | Uses a time32 timeout and 32-bit message, iovec and ancillary headers. |
| 338 | fanotify_init | shared: x86-64 300 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 339 | fanotify_mark | shared: x86-64 301 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 340 | prlimit64 | shared: prlimit64 (x86-64 302) | Routed | struct rlimit64 is the same on both ABIs. |
| 341 | name_to_handle_at | shared: name_to_handle_at (x86-64 303) | Routed | |
| 342 | open_by_handle_at | shared: open_by_handle_at (x86-64 304) | Routed | |
| 343 | clock_adjtime | own | Routed | Converts the 128-byte timex. |
| 344 | syncfs | shared: syncfs (x86-64 306) | Routed | |
| 345 | sendmmsg | shared: x86-64 307 | Routed | Uses 32-byte mmsghdr entries and 4-byte ancillary alignment. |
| 346 | setns | shared: setns (x86-64 308) | Routed | |
| 347 | process_vm_readv | shared: process_vm_readv (x86-64 310) | Routed | Reads 8-byte local and remote iovec entries. |
| 348 | process_vm_writev | shared: process_vm_writev (x86-64 311) | Routed | Reads 8-byte local and remote iovec entries. |
| 349 | kcmp | shared: kcmp (x86-64 312) | Routed | |
| 350 | finit_module | shared: x86-64 313 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 351 | sched_setattr | shared: sched_setattr (x86-64 314) | Routed | |
| 352 | sched_getattr | shared: sched_getattr (x86-64 315) | Routed | |
| 353 | renameat2 | shared: renameat2 (x86-64 316) | Routed | |
| 354 | seccomp | shared: x86-64 317 | Routed | struct compat_sock_fprog; the filter sees AUDIT_ARCH_I386 and i386 numbers. |
| 355 | getrandom | shared: getrandom (x86-64 318) | Routed |  |
| 356 | memfd_create | shared: memfd_create (x86-64 319) | Routed | |
| 357 | bpf | shared: x86-64 321 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 358 | execveat | shared: execveat (x86-64 322) | Routed | Reads 32-bit argv and envp pointers. |
| 359 | socket | shared: x86-64 41 | Routed |  |
| 360 | socketpair | shared: x86-64 53 | Routed |  |
| 361 | bind | shared: x86-64 49 | Routed |  |
| 362 | connect | shared: x86-64 42 | Routed |  |
| 363 | listen | shared: x86-64 50 | Routed |  |
| 364 | accept4 | shared: x86-64 288 | Routed |  |
| 365 | getsockopt | shared: x86-64 55 | Routed | Converts old socket timeouts to timeval32. New timeout options use the shared 64-bit layout. |
| 366 | setsockopt | shared: x86-64 54 | Routed | Converts old socket timeouts from timeval32. New timeout options use the shared 64-bit layout. |
| 367 | getsockname | shared: x86-64 51 | Routed |  |
| 368 | getpeername | shared: x86-64 52 | Routed |  |
| 369 | sendto | shared: x86-64 44 | Routed |  |
| 370 | sendmsg | shared: x86-64 46 | Routed | Uses 28-byte msghdr, 8-byte iovec and 12-byte cmsghdr. |
| 371 | recvfrom | shared: x86-64 45 | Routed |  |
| 372 | recvmsg | shared: x86-64 47 | Routed | Uses 28-byte msghdr, 8-byte iovec and 12-byte cmsghdr. |
| 373 | shutdown | shared: x86-64 48 | Routed |  |
| 374 | userfaultfd | shared: x86-64 323 | Routed | Same structure layout in both ABIs. |
| 375 | membarrier | shared: membarrier (x86-64 324) | Routed | |
| 376 | mlock2 | shared: mlock2 (x86-64 325) | Routed | |
| 377 | copy_file_range | shared: copy_file_range (x86-64 326) | Routed | |
| 378 | preadv2 | shared: preadv2 (x86-64 327) | Routed | Reads 8-byte iovec entries and joins the offset before passing flags. |
| 379 | pwritev2 | shared: pwritev2 (x86-64 328) | Routed | Reads 8-byte iovec entries and joins the offset before passing flags. |
| 380 | pkey_mprotect | shared: x86-64 329 | Routed | Same structure layout in both ABIs. |
| 381 | pkey_alloc | shared: x86-64 330 | Routed | Same structure layout in both ABIs. |
| 382 | pkey_free | shared: x86-64 331 | Routed | Same structure layout in both ABIs. |
| 383 | statx | shared: statx (x86-64 332) | Routed |  |
| 384 | arch_prctl | shared: arch_prctl (x86-64 158) | Routed | Compat routes CPUID controls. CPUID faulting is unavailable. |
| 385 | io_pgetevents | shared: x86-64 333 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 386 | rseq | shared: rseq (x86-64 334) | Partial | The shared 64-bit handler answers ENOSYS (no rseq support). |
| 387 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 388 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 389 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 390 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 391 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 392 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 393 | semget | shared: x86-64 64 | Routed |  |
| 394 | semctl | shared: x86-64 66 | Routed | Translates the 64-byte i386 semid64_ds. |
| 395 | shmget | shared: x86-64 29 | Routed |  |
| 396 | shmctl | shared: x86-64 31 | Routed | Translates i386 shmid64_ds, shminfo64 and shm_info. |
| 397 | shmat | shared: x86-64 30 | Routed | Maps the shared arena backing at a guest address below 4 GiB. |
| 398 | shmdt | shared: x86-64 67 | Routed |  |
| 399 | msgget | shared: x86-64 68 | Routed |  |
| 400 | msgsnd | shared: x86-64 69 | Routed | Reads the leading message type as a signed 32-bit long. |
| 401 | msgrcv | shared: x86-64 70 | Routed | Writes the leading message type as a signed 32-bit long. |
| 402 | msgctl | shared: x86-64 71 | Routed | Translates the 88-byte i386 msqid64_ds. |
| 403 | clock_gettime64 | shared: clock_gettime (x86-64 228) | Routed | 64-bit struct __kernel_timespec. |
| 404 | clock_settime64 | shared: clock_settime (x86-64 227) | Routed | |
| 405 | clock_adjtime64 | shared: clock_adjtime (x86-64 305) | Routed | |
| 406 | clock_getres_time64 | shared: clock_getres (x86-64 229) | Routed | |
| 407 | clock_nanosleep_time64 | shared: clock_nanosleep (x86-64 230) | Routed | |
| 408 | timer_gettime64 | shared: timer_gettime (x86-64 224) | Routed | |
| 409 | timer_settime64 | shared: timer_settime (x86-64 223) | Routed | |
| 410 | timerfd_gettime64 | shared: timerfd_gettime (x86-64 287) | Routed | |
| 411 | timerfd_settime64 | shared: timerfd_settime (x86-64 286) | Routed | |
| 412 | utimensat_time64 | shared: utimensat (x86-64 280) | Routed | |
| 413 | pselect6_time64 | shared: pselect6 (x86-64 270) | Routed | Uses the time64 timespec and 32-bit fd-set words and sigmask descriptor. |
| 414 | ppoll_time64 | shared: ppoll (x86-64 271) | Routed | |
| 415 | (unused) | - | Unused | Number unused by the kernel; -ENOSYS. |
| 416 | io_pgetevents_time64 | shared: x86-64 333 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 417 | recvmmsg_time64 | shared: recvmmsg (x86-64 299) | Routed | Uses a time64 timeout and 32-bit message, iovec and ancillary headers. |
| 418 | mq_timedsend_time64 | shared: mq_timedsend (x86-64 242) | Routed | The time64 timeout has the same layout as x86-64. |
| 419 | mq_timedreceive_time64 | shared: mq_timedreceive (x86-64 243) | Routed | The time64 timeout has the same layout as x86-64. |
| 420 | semtimedop_time64 | shared: semtimedop (x86-64 220) | Routed | The time64 timeout and sembuf entries have the same layouts as x86-64. |
| 421 | rt_sigtimedwait_time64 | shared: rt_sigtimedwait (x86-64 128) | Routed | Reads a time64 timeout and returns compat_siginfo. |
| 422 | futex_time64 | shared: futex (x86-64 202) | Routed | The time64 timeout has the same layout as x86-64. |
| 423 | sched_rr_get_interval_time64 | shared: sched_rr_get_interval (x86-64 148) | Routed | |
| 424 | pidfd_send_signal | shared: pidfd_send_signal (x86-64 424) | Routed | Converts the i386 siginfo union. |
| 425 | io_uring_setup | shared: x86-64 425 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 426 | io_uring_enter | shared: x86-64 426 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 427 | io_uring_register | shared: x86-64 427 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 428 | open_tree | shared: x86-64 428 | Routed | Same structure layout in both ABIs. |
| 429 | move_mount | shared: x86-64 429 | Routed | Same structure layout in both ABIs. |
| 430 | fsopen | shared: x86-64 430 | Routed | Same structure layout in both ABIs. |
| 431 | fsconfig | shared: x86-64 431 | Routed | Same structure layout in both ABIs. |
| 432 | fsmount | shared: x86-64 432 | Routed | Same structure layout in both ABIs. |
| 433 | fspick | shared: x86-64 433 | Routed | Same structure layout in both ABIs. |
| 434 | pidfd_open | shared: pidfd_open (x86-64 434) | Routed | |
| 435 | clone3 | shared: clone3 (x86-64 435) | Routed | Uses fixed-width clone_args and installs user_desc in the child GDT with CLONE_SETTLS. |
| 436 | close_range | shared: close_range (x86-64 436) | Routed | |
| 437 | openat2 | shared: openat2 (x86-64 437) | Routed | |
| 438 | pidfd_getfd | shared: pidfd_getfd (x86-64 438) | Routed | |
| 439 | faccessat2 | shared: faccessat2 (x86-64 439) | Routed | |
| 440 | process_madvise | shared: x86-64 440 | Routed | struct compat_iovec. |
| 441 | epoll_pwait2 | shared: epoll_pwait2 (x86-64 441) | Routed | |
| 442 | mount_setattr | shared: x86-64 442 | Routed | Same structure layout in both ABIs. |
| 443 | quotactl_fd | shared: x86-64 443 | Routed | Same structure layout in both ABIs. |
| 444 | landlock_create_ruleset | shared: x86-64 444 | Routed | Same structure layout in both ABIs. |
| 445 | landlock_add_rule | shared: x86-64 445 | Routed | Same structure layout in both ABIs. |
| 446 | landlock_restrict_self | shared: x86-64 446 | Routed | Same structure layout in both ABIs. |
| 447 | memfd_secret | shared: x86-64 447 | Routed | Same structure layout in both ABIs. |
| 448 | process_mrelease | shared: x86-64 448 | Routed | Same structure layout in both ABIs. |
| 449 | futex_waitv | shared: x86-64 449 | Routed | Same structure layout in both ABIs. |
| 450 | set_mempolicy_home_node | shared: x86-64 450 | Routed | Same arguments in both ABIs. |
| 451 | cachestat | shared: x86-64 451 | Routed | Same structure layout in both ABIs. |
| 452 | fchmodat2 | shared: fchmodat2 (x86-64 452) | Routed | |
| 453 | map_shadow_stack | shared: x86-64 453 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 454 | futex_wake | shared: x86-64 454 | Routed | Same structure layout in both ABIs. |
| 455 | futex_wait | shared: x86-64 455 | Routed | Same structure layout in both ABIs. |
| 456 | futex_requeue | shared: x86-64 456 | Routed | Same structure layout in both ABIs. |
| 457 | statmount | shared: x86-64 457 | Routed | Same structure layout in both ABIs. |
| 458 | listmount | shared: x86-64 458 | Routed | Same structure layout in both ABIs. |
| 459 | lsm_get_self_attr | shared: x86-64 459 | Routed | Same structure layout in both ABIs. |
| 460 | lsm_set_self_attr | shared: x86-64 460 | Routed | Same structure layout in both ABIs. |
| 461 | lsm_list_modules | shared: x86-64 461 | Routed | Same structure layout in both ABIs. |
| 462 | mseal | shared: x86-64 462 | Routed | Same structure layout in both ABIs. |
| 463 | setxattrat | shared: x86-64 463 | Routed | Same structure layout in both ABIs. |
| 464 | getxattrat | shared: x86-64 464 | Routed | Same structure layout in both ABIs. |
| 465 | listxattrat | shared: x86-64 465 | Routed | Same structure layout in both ABIs. |
| 466 | removexattrat | shared: x86-64 466 | Routed | Same structure layout in both ABIs. |
| 467 | open_tree_attr | shared: x86-64 467 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 468 | file_getattr | shared: x86-64 468 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 469 | file_setattr | shared: x86-64 469 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 470 | listns | shared: x86-64 470 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |
| 471 | rseq_slice_yield | shared: x86-64 471 | Routed | Same as the x86-64 call (EPERM or ENOSYS as the 64-bit runtime answers). |

## Known limitations

- Translated blocks are looked up by guest RIP alone (the dispatcher's L1/L2 caches). Only the disk cache key includes
  the code segment mode, so one address run as 32-bit code and as 64-bit code would reuse the block of the first mode.
  It needs the same bytes to be valid code in both modes, which no known program does; mixed-mode code (a 64-bit process
  far-calling into a 32-bit segment, or the reverse) runs separate code at separate addresses.
- A null %fs/%gs selector loaded by i386 code and then used does not fault with SIGSEGV as on Linux.
