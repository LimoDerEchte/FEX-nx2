// SPDX-License-Identifier: MIT
// The i386 system call layer of the Switch 2 guest runtime (M9). A 32-bit program (or any code running in a 32-bit
// code segment, or 64-bit code that executes `int 0x80`) enters the kernel with the i386 convention: the call number in
// eax and the arguments in ebx, ecx, edx, esi, edi, ebp. This header holds the number table with the kernel's names,
// the rules that turn each routed i386 call into a call of the shared 64-bit handler (which number, which arguments are
// sign- or zero-extended, which 64-bit values arrive split in two registers), and the i386 structure layouts that differ
// from the x86-64 ones. Calls whose layout needs a separate entry are marked Own. Shared handlers also accept an explicit ABI when needed. Compat32Inventory.md lists every number. Host test:
// make check-guest-compat32.
#pragma once

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <utility>

namespace Switch2Guest::Compat32 {
// The i386 table of the kernel headers (asm/unistd_32.h) has numbers 0 through 471; unused numbers have an empty name.
constexpr size_t SyscallCount = 472;
inline constexpr std::array<const char*, SyscallCount> SyscallNames {
  "restart_syscall", "exit", "fork", "read", "write", "open", "close", "waitpid", "creat", "link", "unlink",
  "execve", "chdir", "time", "mknod", "chmod", "lchown", "break", "oldstat", "lseek", "getpid", "mount", "umount",
  "setuid", "getuid", "stime", "ptrace", "alarm", "oldfstat", "pause", "utime", "stty", "gtty", "access", "nice",
  "ftime", "sync", "kill", "rename", "mkdir", "rmdir", "dup", "pipe", "times", "prof", "brk", "setgid", "getgid",
  "signal", "geteuid", "getegid", "acct", "umount2", "lock", "ioctl", "fcntl", "mpx", "setpgid", "ulimit",
  "oldolduname", "umask", "chroot", "ustat", "dup2", "getppid", "getpgrp", "setsid", "sigaction", "sgetmask",
  "ssetmask", "setreuid", "setregid", "sigsuspend", "sigpending", "sethostname", "setrlimit", "getrlimit",
  "getrusage", "gettimeofday", "settimeofday", "getgroups", "setgroups", "select", "symlink", "oldlstat", "readlink",
  "uselib", "swapon", "reboot", "readdir", "mmap", "munmap", "truncate", "ftruncate", "fchmod", "fchown",
  "getpriority", "setpriority", "profil", "statfs", "fstatfs", "ioperm", "socketcall", "syslog", "setitimer",
  "getitimer", "stat", "lstat", "fstat", "olduname", "iopl", "vhangup", "idle", "vm86old", "wait4", "swapoff",
  "sysinfo", "ipc", "fsync", "sigreturn", "clone", "setdomainname", "uname", "modify_ldt", "adjtimex", "mprotect",
  "sigprocmask", "create_module", "init_module", "delete_module", "get_kernel_syms", "quotactl", "getpgid", "fchdir",
  "bdflush", "sysfs", "personality", "afs_syscall", "setfsuid", "setfsgid", "_llseek", "getdents", "_newselect",
  "flock", "msync", "readv", "writev", "getsid", "fdatasync", "_sysctl", "mlock", "munlock", "mlockall",
  "munlockall", "sched_setparam", "sched_getparam", "sched_setscheduler", "sched_getscheduler", "sched_yield",
  "sched_get_priority_max", "sched_get_priority_min", "sched_rr_get_interval", "nanosleep", "mremap", "setresuid",
  "getresuid", "vm86", "query_module", "poll", "nfsservctl", "setresgid", "getresgid", "prctl", "rt_sigreturn",
  "rt_sigaction", "rt_sigprocmask", "rt_sigpending", "rt_sigtimedwait", "rt_sigqueueinfo", "rt_sigsuspend",
  "pread64", "pwrite64", "chown", "getcwd", "capget", "capset", "sigaltstack", "sendfile", "getpmsg", "putpmsg",
  "vfork", "ugetrlimit", "mmap2", "truncate64", "ftruncate64", "stat64", "lstat64", "fstat64", "lchown32",
  "getuid32", "getgid32", "geteuid32", "getegid32", "setreuid32", "setregid32", "getgroups32", "setgroups32",
  "fchown32", "setresuid32", "getresuid32", "setresgid32", "getresgid32", "chown32", "setuid32", "setgid32",
  "setfsuid32", "setfsgid32", "pivot_root", "mincore", "madvise", "getdents64", "fcntl64", "", "", "gettid",
  "readahead", "setxattr", "lsetxattr", "fsetxattr", "getxattr", "lgetxattr", "fgetxattr", "listxattr", "llistxattr",
  "flistxattr", "removexattr", "lremovexattr", "fremovexattr", "tkill", "sendfile64", "futex", "sched_setaffinity",
  "sched_getaffinity", "set_thread_area", "get_thread_area", "io_setup", "io_destroy", "io_getevents", "io_submit",
  "io_cancel", "fadvise64", "", "exit_group", "lookup_dcookie", "epoll_create", "epoll_ctl", "epoll_wait",
  "remap_file_pages", "set_tid_address", "timer_create", "timer_settime", "timer_gettime", "timer_getoverrun",
  "timer_delete", "clock_settime", "clock_gettime", "clock_getres", "clock_nanosleep", "statfs64", "fstatfs64",
  "tgkill", "utimes", "fadvise64_64", "vserver", "mbind", "get_mempolicy", "set_mempolicy", "mq_open", "mq_unlink",
  "mq_timedsend", "mq_timedreceive", "mq_notify", "mq_getsetattr", "kexec_load", "waitid", "", "add_key",
  "request_key", "keyctl", "ioprio_set", "ioprio_get", "inotify_init", "inotify_add_watch", "inotify_rm_watch",
  "migrate_pages", "openat", "mkdirat", "mknodat", "fchownat", "futimesat", "fstatat64", "unlinkat", "renameat",
  "linkat", "symlinkat", "readlinkat", "fchmodat", "faccessat", "pselect6", "ppoll", "unshare", "set_robust_list",
  "get_robust_list", "splice", "sync_file_range", "tee", "vmsplice", "move_pages", "getcpu", "epoll_pwait",
  "utimensat", "signalfd", "timerfd_create", "eventfd", "fallocate", "timerfd_settime", "timerfd_gettime",
  "signalfd4", "eventfd2", "epoll_create1", "dup3", "pipe2", "inotify_init1", "preadv", "pwritev",
  "rt_tgsigqueueinfo", "perf_event_open", "recvmmsg", "fanotify_init", "fanotify_mark", "prlimit64",
  "name_to_handle_at", "open_by_handle_at", "clock_adjtime", "syncfs", "sendmmsg", "setns", "process_vm_readv",
  "process_vm_writev", "kcmp", "finit_module", "sched_setattr", "sched_getattr", "renameat2", "seccomp", "getrandom",
  "memfd_create", "bpf", "execveat", "socket", "socketpair", "bind", "connect", "listen", "accept4", "getsockopt",
  "setsockopt", "getsockname", "getpeername", "sendto", "sendmsg", "recvfrom", "recvmsg", "shutdown", "userfaultfd",
  "membarrier", "mlock2", "copy_file_range", "preadv2", "pwritev2", "pkey_mprotect", "pkey_alloc", "pkey_free",
  "statx", "arch_prctl", "io_pgetevents", "rseq", "", "", "", "", "", "", "semget", "semctl", "shmget", "shmctl",
  "shmat", "shmdt", "msgget", "msgsnd", "msgrcv", "msgctl", "clock_gettime64", "clock_settime64", "clock_adjtime64",
  "clock_getres_time64", "clock_nanosleep_time64", "timer_gettime64", "timer_settime64", "timerfd_gettime64",
  "timerfd_settime64", "utimensat_time64", "pselect6_time64", "ppoll_time64", "", "io_pgetevents_time64",
  "recvmmsg_time64", "mq_timedsend_time64", "mq_timedreceive_time64", "semtimedop_time64", "rt_sigtimedwait_time64",
  "futex_time64", "sched_rr_get_interval_time64", "pidfd_send_signal", "io_uring_setup", "io_uring_enter",
  "io_uring_register", "open_tree", "move_mount", "fsopen", "fsconfig", "fsmount", "fspick", "pidfd_open", "clone3",
  "close_range", "openat2", "pidfd_getfd", "faccessat2", "process_madvise", "epoll_pwait2", "mount_setattr",
  "quotactl_fd", "landlock_create_ruleset", "landlock_add_rule", "landlock_restrict_self", "memfd_secret",
  "process_mrelease", "futex_waitv", "set_mempolicy_home_node", "cachestat", "fchmodat2", "map_shadow_stack",
  "futex_wake", "futex_wait", "futex_requeue", "statmount", "listmount", "lsm_get_self_attr", "lsm_set_self_attr",
  "lsm_list_modules", "mseal", "setxattrat", "getxattrat", "listxattrat", "removexattrat", "open_tree_attr",
  "file_getattr", "file_setattr", "listns", "rseq_slice_yield",
};

constexpr const char* NameOf(uint64_t Number) {
  return Number < SyscallCount && SyscallNames[Number][0] ? SyscallNames[Number] : "unknown";
}

// seccomp_data.arch of an i386 call (AUDIT_ARCH_I386).
constexpr uint32_t AuditArchI386 = 0x40000003;
// The i386 syscall numbers of strict seccomp mode: read, write, exit and sigreturn.
constexpr bool StrictAllows(uint64_t Nr) {
  return Nr == 3 || Nr == 4 || Nr == 1 || Nr == 119;
}

// What the runtime does with a call. Native: run the shared 64-bit handler with translated arguments. Own: the runtime
// implements it (a different structure layout). Unrouted: -ENOSYS.
enum class Handling : uint8_t { Unrouted, Native, Own };

// Number given to the code after the call (hooks, counters, logging) for a call without a 64-bit equivalent.
constexpr uint16_t NoNative = 0x1FF;

struct Route {
  Handling How {};
  uint16_t Native {NoNative};  // the x86-64 number the call maps to (for an Own call: the call it resembles)
  // One letter per register argument: i = int (sign-extended to 64 bits as a `int` or `long` parameter is), u = unsigned
  // or pointer (zero-extended), q = 64-bit register pair, w = legacy uid/gid. Trailing registers are ignored.
  const char* Signature {""};
  int8_t PageUnits {-1};       // index of an argument counted in pages (mmap2 offset): the 64-bit call takes bytes
};

// Numbers Linux x86-64 answers with -ENOSYS for i386 callers too (removed or never implemented there): they stay
// unrouted, and their -ENOSYS is not logged as a gap of this layer.
constexpr bool LinuxEnosys(uint32_t Number) {
  switch (Number) {
  case 17: case 31: case 32: case 35: case 44: case 53: case 56: case 58: case 86: case 98: case 112: case 113:
  case 127: case 130: case 134: case 135: case 137: case 149: case 166: case 167: case 169: case 188: case 189:
  case 253: case 273: return true;
  default: return false;
  }
}

inline constexpr auto Routes = [] {
  std::array<Route, SyscallCount> Table {};
  const auto Native = [&](size_t Number, uint16_t Target, const char* Signature, int8_t Pages = -1) {
    Table[Number] = {Handling::Native, Target, Signature, Pages};
  };
  const auto Own = [&](size_t Number, uint16_t Like, const char* Signature) { Table[Number] = {Handling::Own, Like, Signature, -1}; };
  Native(0, 219, "");                   // restart_syscall
  Native(1, 60, "i");                    // exit
  Native(2, 57, "");                     // fork
  Native(3, 0, "iuu");                   // read
  Native(4, 1, "iuu");                   // write
  Native(5, 2, "uiu");                   // open
  Native(6, 3, "i");                     // close
  Native(7, 61, "iui");                  // waitpid
  Native(8, 85, "uu");                   // creat
  Native(9, 86, "uu");                   // link
  Native(10, 87, "u");                   // unlink
  Native(11, 59, "uuu");                 // execve
  Native(12, 80, "u");                   // chdir
  Own(13, 201, "u");                     // time
  Native(14, 133, "uuu");                // mknod
  Native(15, 90, "uu");                  // chmod
  Native(16, 94, "uww");                 // lchown
  Native(19, 8, "iii");                  // lseek
  Native(20, 39, "");                    // getpid
  Native(21, 165, "uuuuu");              // mount
  Native(22, 166, "u");                  // umount
  Native(23, 105, "w");                  // setuid
  Own(24, 102, "");                      // getuid
  Own(25, NoNative, "u");                // stime
  Native(27, 37, "u");                   // alarm
  Native(29, 34, "");                   // pause
  Own(30, 132, "uu");                    // utime
  Native(33, 21, "ui");                  // access
  Own(34, NoNative, "i");                // nice
  Native(36, 162, "");                   // sync
  Native(37, 62, "ii");                  // kill
  Native(38, 82, "uu");                  // rename
  Native(39, 83, "uu");                  // mkdir
  Native(40, 84, "u");                   // rmdir
  Native(41, 32, "i");                   // dup
  Native(42, 22, "u");                   // pipe
  Own(43, 100, "u");                     // times
  Native(45, 12, "u");                   // brk
  Native(46, 106, "w");                  // setgid
  Own(47, 104, "");                      // getgid
  Own(48, 13, "iu");                    // signal
  Own(49, 107, "");                      // geteuid
  Own(50, 108, "");                      // getegid
  Native(52, 166, "ui");                 // umount2
  Native(54, 16, "iuu");                 // ioctl
  Native(55, 72, "iuu");                 // fcntl
  Native(57, 109, "ii");                 // setpgid
  Own(59, 63, "u");                      // oldolduname
  Native(60, 95, "u");                   // umask
  Native(61, 161, "u");                  // chroot
  Native(63, 33, "ii");                  // dup2
  Native(64, 110, "");                   // getppid
  Native(65, 111, "");                   // getpgrp
  Native(66, 112, "");                   // setsid
  Own(67, 13, "iuu");                   // sigaction
  Own(68, 14, "");                      // sgetmask
  Own(69, 14, "u");                     // ssetmask
  Native(70, 113, "ww");                 // setreuid
  Native(71, 114, "ww");                 // setregid
  Own(72, 130, "uuu");                  // sigsuspend
  Own(73, 127, "u");                    // sigpending
  Native(74, 170, "ui");                 // sethostname
  Own(75, 160, "iu");                    // setrlimit
  Own(76, 97, "iu");                     // getrlimit
  Own(77, 98, "iu");                     // getrusage
  Own(78, 96, "uu");                     // gettimeofday
  Own(79, 164, "uu");                    // settimeofday
  Own(80, 115, "iu");                    // getgroups
  Own(81, 116, "iu");                    // setgroups
  Own(82, 23, "u");                      // select
  Native(83, 88, "uu");                  // symlink
  Native(85, 89, "uui");                 // readlink
  Native(88, 169, "iiiu");               // reboot
  Own(89, 78, "iuu");                    // readdir
  Native(90, 9, "u");                    // mmap
  Native(91, 11, "uu");                  // munmap
  Native(92, 76, "ui");                  // truncate
  Native(93, 77, "ii");                  // ftruncate
  Native(94, 91, "iu");                  // fchmod
  Native(95, 93, "iww");                 // fchown
  Native(96, 140, "ii");                 // getpriority
  Native(97, 141, "iii");                // setpriority
  Own(99, 137, "uu");                    // statfs
  Own(100, 138, "iu");                   // fstatfs
  Native(102, NoNative, "uu");          // socketcall
  Native(103, 103, "iui");               // syslog
  Own(104, 38, "iuu");                   // setitimer
  Own(105, 36, "iu");                    // getitimer
  Own(106, 4, "uu");                     // stat
  Own(107, 6, "uu");                     // lstat
  Own(108, 5, "iu");                     // fstat
  Own(109, 63, "u");                     // olduname
  Own(114, 61, "iuiu");                  // wait4
  Own(116, 99, "u");                     // sysinfo
  Own(117, NoNative, "uuuuuu");         // ipc
  Native(118, 74, "i");                  // fsync
  Native(119, 15, "");                  // sigreturn
  Native(120, 56, "uuuuu");              // clone
  Native(121, 171, "ui");                // setdomainname
  Native(122, 63, "u");                  // uname (newuname)
  Native(123, 154, "iuu");               // modify_ldt
  Own(124, 159, "u");                    // adjtimex
  Native(125, 10, "uui");                // mprotect
  Own(126, 14, "iuu");                  // sigprocmask
  Native(132, 121, "i");                 // getpgid
  Native(133, 81, "i");                  // fchdir
  Native(136, 135, "u");                 // personality
  Native(138, 122, "w");                 // setfsuid
  Native(139, 123, "w");                 // setfsgid
  Own(140, 8, "iuuui");                  // _llseek
  Own(141, 78, "iuu");                   // getdents
  Own(142, 23, "iuuuu");                 // _newselect
  Native(143, 73, "ii");                 // flock
  Native(144, 26, "uui");                // msync
  Native(145, 19, "iuu");                // readv (8-byte iovec entries)
  Native(146, 20, "iuu");                // writev (8-byte iovec entries)
  Native(147, 124, "i");                 // getsid
  Native(148, 75, "i");                  // fdatasync
  Native(150, 149, "uu");                // mlock
  Native(151, 150, "uu");                // munlock
  Native(152, 151, "i");                 // mlockall
  Native(153, 152, "");                  // munlockall
  Native(154, 142, "iu");                // sched_setparam
  Native(155, 143, "iu");                // sched_getparam
  Native(156, 144, "iiu");               // sched_setscheduler
  Native(157, 145, "i");                 // sched_getscheduler
  Native(158, 24, "");                   // sched_yield
  Native(159, 146, "i");                 // sched_get_priority_max
  Native(160, 147, "i");                 // sched_get_priority_min
  Own(161, 148, "iu");                   // sched_rr_get_interval
  Own(162, 35, "uu");                    // nanosleep
  Native(163, 25, "uuuuu");              // mremap
  Native(164, 117, "www");               // setresuid
  Own(165, 118, "uuu");                  // getresuid
  Native(168, 7, "uui");                 // poll
  Native(170, 119, "www");               // setresgid
  Own(171, 120, "uuu");                  // getresgid
  Native(172, 157, "iuuuu");             // prctl
  Native(173, 15, "");                  // rt_sigreturn
  Own(174, 13, "iuuu");                  // rt_sigaction (the 32-bit sigaction layout)
  Native(175, 14, "iuuu");               // rt_sigprocmask
  Native(176, 127, "uu");               // rt_sigpending
  Native(177, 128, "uuuu");             // rt_sigtimedwait
  Native(178, 129, "iiu");              // rt_sigqueueinfo
  Native(179, 130, "uu");               // rt_sigsuspend
  Native(180, 17, "iuuq");               // pread64: the offset is in esi (low) and edi (high)
  Native(181, 18, "iuuq");               // pwrite64
  Native(182, 92, "uww");                // chown
  Native(183, 79, "uu");                 // getcwd
  Native(184, 125, "uu");                // capget
  Native(185, 126, "uu");                // capset
  Native(186, 131, "uu");               // sigaltstack
  Native(187, 40, "iiuu");               // sendfile
  Native(190, 58, "");                   // vfork
  Own(191, 97, "iu");                    // ugetrlimit
  Native(192, 9, "uuuuiu", 5);           // mmap2: the offset counts pages
  Native(193, 76, "uq");                 // truncate64
  Native(194, 77, "iq");                 // ftruncate64
  Own(195, 4, "uu");                     // stat64
  Own(196, 6, "uu");                     // lstat64
  Own(197, 5, "iu");                     // fstat64
  Native(198, 94, "uuu");                // lchown32
  Native(199, 102, "");                  // getuid32
  Native(200, 104, "");                  // getgid32
  Native(201, 107, "");                  // geteuid32
  Native(202, 108, "");                  // getegid32
  Native(203, 113, "uu");                // setreuid32
  Native(204, 114, "uu");                // setregid32
  Native(205, 115, "iu");                // getgroups32
  Native(206, 116, "iu");                // setgroups32
  Native(207, 93, "iuu");                // fchown32
  Native(208, 117, "uuu");               // setresuid32
  Native(209, 118, "uuu");               // getresuid32
  Native(210, 119, "uuu");               // setresgid32
  Native(211, 120, "uuu");               // getresgid32
  Native(212, 92, "uuu");                // chown32
  Native(213, 105, "u");                 // setuid32
  Native(214, 106, "u");                 // setgid32
  Native(215, 122, "u");                 // setfsuid32
  Native(216, 123, "u");                 // setfsgid32
  Native(217, 155, "uu");                // pivot_root
  Native(218, 27, "uuu");                // mincore
  Native(219, 28, "uui");                // madvise
  Native(220, 217, "iuu");               // getdents64
  Native(221, 72, "iuu");                // fcntl64
  Native(224, 186, "");                  // gettid
  Native(225, 187, "iqu");               // readahead
  Native(238, 200, "ii");                // tkill
  Native(239, 40, "iiuu");               // sendfile64
  Native(240, 202, "uiuuuu");           // futex
  Native(241, 203, "iuu");               // sched_setaffinity
  Native(242, 204, "iuu");               // sched_getaffinity
  Own(243, NoNative, "u");               // set_thread_area
  Own(244, NoNative, "u");               // get_thread_area
  Native(250, 221, "iqui");              // fadvise64
  Native(252, 231, "i");                 // exit_group
  Native(254, 213, "i");                 // epoll_create
  Native(255, 233, "iiiu");              // epoll_ctl
  Native(256, 232, "iuii");              // epoll_wait
  Native(258, 218, "u");                 // set_tid_address
  Own(259, 222, "iuu");                  // timer_create
  Own(260, 223, "iiuu");                 // timer_settime
  Own(261, 224, "iu");                   // timer_gettime
  Native(262, 225, "i");                 // timer_getoverrun
  Native(263, 226, "i");                 // timer_delete
  Own(264, 227, "iu");                   // clock_settime
  Own(265, 228, "iu");                   // clock_gettime (a 32-bit timespec)
  Own(266, 229, "iu");                   // clock_getres
  Own(267, 230, "iiuu");                 // clock_nanosleep
  Own(268, 137, "uuu");                  // statfs64
  Own(269, 138, "iuu");                  // fstatfs64
  Native(270, 234, "iii");               // tgkill
  Own(271, 235, "uu");                   // utimes
  Native(272, 221, "iqqi");              // fadvise64_64
  Native(277, 240, "uiuu");             // mq_open
  Native(278, 241, "u");                // mq_unlink
  Native(279, 242, "iuuuu");            // mq_timedsend
  Native(280, 243, "iuuuu");            // mq_timedreceive
  Native(281, 244, "iu");               // mq_notify
  Native(282, 245, "iuu");              // mq_getsetattr
  Own(284, 247, "iiuiu");                // waitid
  Native(289, 251, "iii");               // ioprio_set
  Native(290, 252, "ii");                // ioprio_get
  Native(291, 253, "");                  // inotify_init
  Native(292, 254, "iuu");               // inotify_add_watch
  Native(293, 255, "ii");                // inotify_rm_watch
  Native(295, 257, "iuiu");              // openat
  Native(296, 258, "iuu");               // mkdirat
  Native(297, 259, "iuuu");              // mknodat
  Native(298, 260, "iuuui");             // fchownat
  Own(299, 261, "iuu");                  // futimesat
  Own(300, 262, "iuui");                 // fstatat64
  Native(301, 263, "iui");               // unlinkat
  Native(302, 264, "iuiu");              // renameat
  Native(303, 265, "iuiui");             // linkat
  Native(304, 266, "uiu");               // symlinkat
  Native(305, 267, "iuuu");              // readlinkat
  Native(306, 268, "iuu");               // fchmodat
  Native(307, 269, "iui");               // faccessat
  Native(308, 270, "iuuuuu");            // pselect6
  Own(309, 271, "uuuuu");                // ppoll
  Native(310, 272, "u");                 // unshare
  Native(311, 273, "uu");                // set_robust_list
  Native(312, 274, "iuu");              // get_robust_list
  Native(313, 275, "iuiuuu");            // splice
  Native(314, 277, "iqqu");              // sync_file_range
  Native(315, 276, "iiuu");              // tee
  Native(316, 278, "iuuu");              // vmsplice
  Native(318, 309, "uuu");               // getcpu
  Native(319, 281, "iuiiuu");            // epoll_pwait
  Own(320, 280, "iuui");                 // utimensat
  Native(321, 282, "iuu");              // signalfd
  Native(322, 283, "ii");                // timerfd_create
  Native(323, 284, "u");                 // eventfd
  Native(324, 285, "iiqq");              // fallocate
  Own(325, 286, "iiuu");                 // timerfd_settime
  Own(326, 287, "iu");                   // timerfd_gettime
  Native(327, 289, "iuui");             // signalfd4
  Native(328, 290, "ui");                // eventfd2
  Native(329, 291, "i");                 // epoll_create1
  Native(330, 292, "iii");               // dup3
  Native(331, 293, "ui");                // pipe2
  Native(332, 294, "i");                 // inotify_init1
  Native(333, 295, "iuuq");              // preadv
  Native(334, 296, "iuuq");              // pwritev
  Native(335, 297, "iiiu");             // rt_tgsigqueueinfo
  Native(337, 299, "iuuuu");            // recvmmsg
  Native(340, 302, "iiuu");              // prlimit64
  Native(341, 303, "iuuui");             // name_to_handle_at
  Native(342, 304, "iui");               // open_by_handle_at
  Own(343, 305, "iu");                   // clock_adjtime
  Native(344, 306, "i");                 // syncfs
  Native(345, 307, "iuuu");             // sendmmsg
  Native(346, 308, "ii");                // setns
  Native(347, 310, "iuuuuu");            // process_vm_readv
  Native(348, 311, "iuuuuu");            // process_vm_writev
  Native(349, 312, "iiiuu");             // kcmp
  Native(351, 314, "iui");               // sched_setattr
  Native(352, 315, "iuiu");              // sched_getattr
  Native(353, 316, "iuiuu");             // renameat2
  Native(355, 318, "uuu");               // getrandom
  Native(356, 319, "uu");                // memfd_create
  Native(358, 322, "iuuui");             // execveat
  Native(359, 41, "iii");               // socket
  Native(360, 53, "iiiu");              // socketpair
  Native(361, 49, "iui");               // bind
  Native(362, 42, "iui");               // connect
  Native(363, 50, "ii");                // listen
  Native(364, 288, "iuui");             // accept4
  Native(365, 55, "iiiuu");             // getsockopt
  Native(366, 54, "iiiui");             // setsockopt
  Native(367, 51, "iuu");               // getsockname
  Native(368, 52, "iuu");               // getpeername
  Native(369, 44, "iuuuiu");            // sendto
  Native(370, 46, "iui");               // sendmsg
  Native(371, 45, "iuuuuu");            // recvfrom
  Native(372, 47, "iui");               // recvmsg
  Native(373, 48, "ii");                // shutdown
  Native(375, 324, "iii");               // membarrier
  Native(376, 325, "uuu");               // mlock2
  Native(377, 326, "iuiuuu");            // copy_file_range
  Native(378, 327, "iuuqi");             // preadv2
  Native(379, 328, "iuuqi");             // pwritev2
  Native(383, 332, "iuuuu");             // statx
  Native(386, 334, "uuiu");              // rseq (the 64-bit table answers ENOSYS)
  Native(384, 158, "iu");                // arch_prctl (CPUID only)
  Native(393, 64, "iii");               // semget
  Native(394, 66, "iiiu");              // semctl
  Native(395, 29, "iui");               // shmget
  Native(396, 31, "iiu");               // shmctl
  Native(397, 30, "iui");               // shmat
  Native(398, 67, "u");                 // shmdt
  Native(399, 68, "ii");                // msgget
  Native(400, 69, "iuiu");              // msgsnd
  Native(401, 70, "iuiii");             // msgrcv
  Native(402, 71, "iiu");               // msgctl
  Native(403, 228, "iu");                // clock_gettime64
  Native(404, 227, "iu");                // clock_settime64
  Native(405, 305, "iu");                // clock_adjtime64
  Native(406, 229, "iu");                // clock_getres_time64
  Native(407, 230, "iiuu");              // clock_nanosleep_time64
  Native(408, 224, "iu");                // timer_gettime64
  Native(409, 223, "iiuu");              // timer_settime64
  Native(410, 287, "iu");                // timerfd_gettime64
  Native(411, 286, "iiuu");              // timerfd_settime64
  Native(412, 280, "iuui");              // utimensat_time64
  Native(413, 270, "iuuuuu");            // pselect6_time64
  Native(414, 271, "uuuuu");             // ppoll_time64
  Native(417, 299, "iuuuu");             // recvmmsg_time64
  Native(418, 242, "iuuuu");             // mq_timedsend_time64
  Native(419, 243, "iuuuu");             // mq_timedreceive_time64
  Native(420, 220, "iuuu");              // semtimedop_time64
  Native(421, 128, "uuuu");              // rt_sigtimedwait_time64
  Native(422, 202, "uiuuuu");            // futex_time64
  Native(423, 148, "iu");                // sched_rr_get_interval_time64
  Native(424, 424, "iiuu");              // pidfd_send_signal
  Native(434, 434, "iu");                // pidfd_open
  Native(435, 435, "uu");                // clone3
  Native(436, 436, "uuu");               // close_range
  Native(437, 437, "iuuu");              // openat2
  Native(438, 438, "iiu");               // pidfd_getfd
  Native(439, 439, "iuii");              // faccessat2
  Native(441, 441, "iuiuuu");            // epoll_pwait2
  Native(452, 452, "iuui");              // fchmodat2
  // Calls whose structures have the same layout in both ABIs (only u64 and u32 fields, __kernel_timespec), so widening
  // the register arguments is enough (Milestone 9: i386 coreutils `ls -l` failed on lgetxattr).
  Native(226, 188, "uuuui");             // setxattr
  Native(227, 189, "uuuui");             // lsetxattr
  Native(228, 190, "iuuui");             // fsetxattr
  Native(229, 191, "uuuu");              // getxattr
  Native(230, 192, "uuuu");              // lgetxattr
  Native(231, 193, "iuuu");              // fgetxattr
  Native(232, 194, "uuu");               // listxattr
  Native(233, 195, "uuu");               // llistxattr
  Native(234, 196, "iuu");               // flistxattr
  Native(235, 197, "uu");                // removexattr
  Native(236, 198, "uu");                // lremovexattr
  Native(237, 199, "iu");                // fremovexattr
  Native(374, 323, "i");                 // userfaultfd
  Native(380, 329, "uuui");              // pkey_mprotect
  Native(381, 330, "uu");                // pkey_alloc
  Native(382, 331, "i");                 // pkey_free
  Native(428, 428, "iuu");               // open_tree
  Native(429, 429, "iuiuu");             // move_mount
  Native(430, 430, "uu");                // fsopen
  Native(431, 431, "iuuui");             // fsconfig
  Native(432, 432, "iuu");               // fsmount
  Native(433, 433, "iuu");               // fspick
  Native(442, 442, "iuuuu");             // mount_setattr
  Native(443, 443, "iuiu");              // quotactl_fd
  Native(444, 444, "uuu");               // landlock_create_ruleset
  Native(445, 445, "iuuu");              // landlock_add_rule
  Native(446, 446, "iu");                // landlock_restrict_self
  Native(447, 447, "u");                 // memfd_secret
  Native(448, 448, "iu");                // process_mrelease
  Native(449, 449, "uuuui");             // futex_waitv
  Native(451, 451, "iuuu");              // cachestat
  Native(454, 454, "uuiu");              // futex_wake
  Native(455, 455, "uuuuui");            // futex_wait
  Native(456, 456, "uuii");              // futex_requeue
  Native(457, 457, "uuuu");              // statmount
  Native(458, 458, "uuuu");              // listmount
  Native(459, 459, "uuuu");              // lsm_get_self_attr
  Native(460, 460, "uuuu");              // lsm_set_self_attr
  Native(461, 461, "uuu");               // lsm_list_modules
  Native(462, 462, "uuu");               // mseal
  // The calls the 64-bit runtime answers with EPERM (machine-wide operations) or with ENOSYS (features the emulated
  // kernel is built without): routed, so both ABIs answer alike.
  Native(26, 101, "iiuu");               // ptrace
  Native(51, 163, "u");                  // acct
  Native(87, 167, "ui");                 // swapon
  Native(101, 173, "uui");               // ioperm
  Native(110, 172, "i");                 // iopl
  Native(111, 153, "");                  // vhangup
  Native(115, 168, "u");                 // swapoff
  Native(128, 175, "uuu");               // init_module
  Native(129, 176, "ui");                // delete_module
  Native(131, 179, "uuiu");              // quotactl
  Native(245, 206, "uu");                // io_setup
  Native(246, 207, "u");                 // io_destroy
  Native(247, 208, "uiiuu");             // io_getevents
  Native(248, 209, "uiu");               // io_submit
  Native(249, 210, "uuu");               // io_cancel
  Native(257, 216, "uuuuu");             // remap_file_pages
  Native(283, 246, "uuuu");              // kexec_load
  Native(286, 248, "uuuui");             // add_key
  Native(287, 249, "uuui");              // request_key
  Native(288, 250, "iuuuu");             // keyctl
  Native(336, 298, "uiiiu");             // perf_event_open
  Native(338, 300, "uu");                // fanotify_init
  Native(339, 301, "iuqiu");             // fanotify_mark
  Native(350, 313, "iui");               // finit_module
  Native(357, 321, "iuu");               // bpf
  Native(385, 333, "uiiuuu");            // io_pgetevents
  Native(416, 333, "uiiuuu");            // io_pgetevents_time64
  Native(425, 425, "uu");                // io_uring_setup
  Native(426, 426, "iuuuuu");            // io_uring_enter
  Native(427, 427, "iuuu");              // io_uring_register
  Native(453, 453, "uuu");               // map_shadow_stack
  Native(467, 467, "iuuuu");             // open_tree_attr
  Native(468, 468, "iuuuu");             // file_getattr
  Native(469, 469, "iuuuu");             // file_setattr
  Native(470, 470, "uuuu");              // listns
  Native(471, 471, "");                  // rseq_slice_yield
  // Calls whose 64-bit handlers read the 32-bit layout themselves when called from i386 code (node masks in 32-bit
  // words, arrays of 32-bit pointers, the compat iovec and sock_fprog).
  Native(274, 237, "uuuuuu");            // mbind
  Native(275, 239, "uuuuu");             // get_mempolicy
  Native(276, 238, "iuu");               // set_mempolicy
  Native(294, 256, "iuuu");              // migrate_pages
  Native(317, 279, "iuuuui");            // move_pages
  Native(354, 317, "uuu");               // seccomp
  Native(440, 440, "iuuuu");             // process_madvise
  Native(450, 450, "uuuu");              // set_mempolicy_home_node
  Own(18, 4, "uu");                      // oldstat (struct __old_kernel_stat)
  Own(28, 5, "iu");                      // oldfstat
  Own(84, 6, "uu");                      // oldlstat
  Own(62, 136, "uu");                    // ustat (compat struct ustat)
  Native(463, 463, "iuuuuu");            // setxattrat
  Native(464, 464, "iuuuuu");            // getxattrat
  Native(465, 465, "iuuuu");             // listxattrat
  Native(466, 466, "iuuu");              // removexattrat
  return Table;
}();

constexpr uint64_t SignExtend32(uint64_t Register) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(Register))); }
constexpr uint32_t WidenId(uint16_t Id) { return Id == UINT16_MAX ? UINT32_MAX : Id; }
constexpr uint16_t NarrowId(uint32_t Id) { return Id > UINT16_MAX ? 65534 : static_cast<uint16_t>(Id); }

constexpr uint64_t ZeroExtend32(uint64_t Register) { return static_cast<uint32_t>(Register); }
// A 64-bit value passed in two registers (low half first).
constexpr uint64_t Join(uint64_t Low, uint64_t High) { return ZeroExtend32(Low) | (ZeroExtend32(High) << 32); }

// A call the runtime has to run: Native is the x86-64 number the shared handler (and the hooks, counters and log) knows
// the call by; Args are in the x86-64 argument order.
struct Translated {
  Handling How {};
  uint16_t Native {NoNative};
  uint64_t Args[6] {};
};

// Raw are the guest's ebx, ecx, edx, esi, edi and ebp (a 64-bit caller of int 0x80 has garbage above bit 31, which
// the kernel ignores).
constexpr Translated Translate(uint32_t Number, const uint64_t (&Raw)[6]) {
  Translated Out {};
  if (Number >= SyscallCount) return Out;
  const auto& Entry = Routes[Number];
  Out.How = Entry.How;
  Out.Native = Entry.Native;
  size_t Source = 0;
  for (size_t Slot = 0; Slot < 6 && Source < 6; ++Slot) {
    if (Entry.Signature[Slot] == 'q') {
      Out.Args[Slot] = Join(Raw[Source], Source + 1 < 6 ? Raw[Source + 1] : 0);
      Source += 2;
      continue;
    }
    if (!Entry.Signature[Slot]) break;
    Out.Args[Slot] = Entry.Signature[Slot] == 'i' ? SignExtend32(Raw[Source]) :
                     Entry.Signature[Slot] == 'w' ? WidenId(static_cast<uint16_t>(Raw[Source])) : ZeroExtend32(Raw[Source]);
    if (static_cast<int8_t>(Slot) == Entry.PageUnits) Out.Args[Slot] *= 4096;
    ++Source;
  }
  if (Number == 120) {
    const auto TLS = Out.Args[3];
    Out.Args[3] = Out.Args[4];
    Out.Args[4] = TLS;
  }
  if (Number == 378 || Number == 379) {
    Out.Args[5] = Out.Args[4];
    Out.Args[4] = 0;
  }
  return Out;
}

// old_mmap stores the registers in memory and already expresses its offset in bytes.
constexpr void DecodeOldMmap(const uint32_t (&Block)[6], uint64_t (&Args)[6]) {
  for (size_t I = 0; I < 6; ++I) Args[I] = I == 4 ? SignExtend32(Block[I]) : Block[I];
}

// ---- Structure layouts that differ from x86-64 -----------------------------------------------------------------------

// struct stat64 of i386 (arch/x86/include/uapi/asm/stat.h): packed, 96 bytes, the inode number twice.
struct [[gnu::packed]] Stat64 {
  uint64_t Device;
  uint8_t Pad0[4];
  uint32_t ShortInode;
  uint32_t Mode;
  uint32_t Links;
  uint32_t Uid;
  uint32_t Gid;
  uint64_t Rdev;
  uint8_t Pad3[4];
  int64_t Size;
  uint32_t BlockSize;
  uint64_t Blocks;
  uint32_t AccessSeconds, AccessNanoseconds;
  uint32_t ModifySeconds, ModifyNanoseconds;
  uint32_t ChangeSeconds, ChangeNanoseconds;
  uint64_t Inode;
};
static_assert(sizeof(Stat64) == 96);
static_assert(offsetof(Stat64, Device) == 0 && offsetof(Stat64, ShortInode) == 12 && offsetof(Stat64, Mode) == 16 &&
              offsetof(Stat64, Links) == 20 && offsetof(Stat64, Uid) == 24 && offsetof(Stat64, Gid) == 28 &&
              offsetof(Stat64, Rdev) == 32 && offsetof(Stat64, Size) == 44 && offsetof(Stat64, BlockSize) == 52 &&
              offsetof(Stat64, Blocks) == 56 && offsetof(Stat64, AccessSeconds) == 64 &&
              offsetof(Stat64, ModifySeconds) == 72 && offsetof(Stat64, ChangeSeconds) == 80 && offsetof(Stat64, Inode) == 88);
static_assert(std::is_trivially_copyable_v<Stat64>);

// Fills a Stat64 from the runtime's 64-bit stat (any type with the runtime's LinuxStat field names).
template<typename Info>
constexpr Stat64 MakeStat64(const Info& Source) {
  Stat64 Out {};
  Out.Device = Source.Device;
  Out.ShortInode = static_cast<uint32_t>(Source.Inode);
  Out.Mode = Source.Mode;
  Out.Links = static_cast<uint32_t>(Source.Links);
  Out.Uid = Source.Uid;
  Out.Gid = Source.Gid;
  Out.Rdev = Source.Rdev;
  Out.Size = Source.Size;
  Out.BlockSize = static_cast<uint32_t>(Source.BlockSize);
  Out.Blocks = static_cast<uint64_t>(Source.Blocks);
  Out.AccessSeconds = static_cast<uint32_t>(Source.Times.Access.Seconds);
  Out.AccessNanoseconds = static_cast<uint32_t>(Source.Times.Access.Nanoseconds);
  Out.ModifySeconds = static_cast<uint32_t>(Source.Times.Modify.Seconds);
  Out.ModifyNanoseconds = static_cast<uint32_t>(Source.Times.Modify.Nanoseconds);
  Out.ChangeSeconds = static_cast<uint32_t>(Source.Times.Change.Seconds);
  Out.ChangeNanoseconds = static_cast<uint32_t>(Source.Times.Change.Nanoseconds);
  Out.Inode = Source.Inode;
  return Out;
}

template<typename... T>
constexpr bool FitsSigned32(T... Values) {
  return (std::in_range<int32_t>(Values) && ...);
}

struct Stat32 {
  uint32_t Device, Inode;
  uint16_t Mode, Links, Uid, Gid;
  uint32_t Rdev, Size, BlockSize, Blocks;
  uint32_t AccessSeconds, AccessNanoseconds, ModifySeconds, ModifyNanoseconds, ChangeSeconds, ChangeNanoseconds;
  uint32_t Unused[2];
};
static_assert(sizeof(Stat32) == 64 && offsetof(Stat32, Size) == 20 && offsetof(Stat32, AccessSeconds) == 32);

template<typename Info>
constexpr bool MakeStat32(const Info& S, Stat32& Out) {
  if (!std::in_range<uint32_t>(S.Device) || !std::in_range<uint32_t>(S.Rdev) ||
      !std::in_range<uint32_t>(S.Inode) || !std::in_range<uint16_t>(S.Links) ||
      !FitsSigned32(S.Size) || !std::in_range<uint32_t>(S.BlockSize) || !std::in_range<uint32_t>(S.Blocks)) return false;
  const auto Wide = MakeStat64(S);
  Out = {static_cast<uint32_t>(Wide.Device), Wide.ShortInode, static_cast<uint16_t>(Wide.Mode),
         static_cast<uint16_t>(Wide.Links), NarrowId(Wide.Uid), NarrowId(Wide.Gid), static_cast<uint32_t>(Wide.Rdev),
         static_cast<uint32_t>(Wide.Size), Wide.BlockSize, static_cast<uint32_t>(Wide.Blocks),
         Wide.AccessSeconds, Wide.AccessNanoseconds, Wide.ModifySeconds, Wide.ModifyNanoseconds,
         Wide.ChangeSeconds, Wide.ChangeNanoseconds, {}};
  return true;
}

// struct __old_kernel_stat (oldstat, oldfstat, oldlstat). cp_old_stat: an inode or link count that does not fit is
// EOVERFLOW; on an x86-64 kernel the size is not checked (BITS_PER_LONG is 64) and keeps its low 32 bits.
struct OldStat {
  uint16_t Device, Inode, Mode, Links, Uid, Gid, Rdev;
  uint32_t Size, AccessSeconds, ModifySeconds, ChangeSeconds;
};
static_assert(sizeof(OldStat) == 32 && offsetof(OldStat, Size) == 16);

// old_encode_dev ((MAJOR & 0xff) << 8 | (MINOR & 0xff)) of a device number in the stat encoding (new_encode_dev).
constexpr uint16_t OldEncodeDevice(uint64_t Device) {
  const auto Major = static_cast<uint32_t>(((Device >> 8) & 0xfff) | ((Device >> 32) & ~uint64_t {0xfff}));
  const auto Minor = static_cast<uint32_t>((Device & 0xff) | ((Device >> 12) & ~uint64_t {0xff}));
  return static_cast<uint16_t>(((Major & 0xff) << 8) | (Minor & 0xff));
}

template<typename Info>
constexpr bool MakeOldStat(const Info& S, OldStat& Out) {
  if (!std::in_range<uint16_t>(S.Inode) || !std::in_range<uint16_t>(S.Links)) return false;
  Out = {OldEncodeDevice(S.Device), static_cast<uint16_t>(S.Inode), static_cast<uint16_t>(S.Mode),
         static_cast<uint16_t>(S.Links), NarrowId(static_cast<uint32_t>(S.Uid)), NarrowId(static_cast<uint32_t>(S.Gid)),
         OldEncodeDevice(S.Rdev), static_cast<uint32_t>(S.Size), static_cast<uint32_t>(S.Times.Access.Seconds),
         static_cast<uint32_t>(S.Times.Modify.Seconds), static_cast<uint32_t>(S.Times.Change.Seconds)};
  return true;
}

template<typename Count>
struct [[gnu::packed, gnu::aligned(4)]] StatFs {
  uint32_t Type, BlockSize;
  Count Blocks, Free, Available, Files, FreeFiles;
  int32_t Id[2];
  uint32_t NameLength, FragmentSize, Flags, Spare[4];
};
using StatFs32 = StatFs<uint32_t>;
using StatFs64 = StatFs<uint64_t>;
static_assert(sizeof(StatFs32) == 64 && offsetof(StatFs32, Id) == 28);
static_assert(sizeof(StatFs64) == 84 && offsetof(StatFs64, Id) == 48);

template<typename Count, typename Info>
constexpr bool MakeStatFs(const Info& S, StatFs<Count>& Out) {
  const auto FitsFiles = [](uint64_t Value) { return Value == UINT64_MAX || std::in_range<Count>(Value); };
  if (!std::in_range<Count>(S.Blocks) || !std::in_range<Count>(S.Free) || !std::in_range<Count>(S.Available) ||
      !FitsFiles(S.Files) || !FitsFiles(S.FreeFiles)) return false;
  Out = {static_cast<uint32_t>(S.Type), static_cast<uint32_t>(S.BlockSize), static_cast<Count>(S.Blocks),
         static_cast<Count>(S.Free), static_cast<Count>(S.Available), static_cast<Count>(S.Files), static_cast<Count>(S.FreeFiles),
         {S.ID[0], S.ID[1]}, static_cast<uint32_t>(S.NameLength), static_cast<uint32_t>(S.FragmentSize),
         static_cast<uint32_t>(S.Flags), {}};
  return true;
}

template<typename Offset>
struct [[gnu::packed, gnu::aligned(4)]] Flock {
  int16_t Type, Whence;
  Offset Start, Length;
  int32_t PID;
};
using Flock32 = Flock<int32_t>;
using Flock64 = Flock<int64_t>;
static_assert(sizeof(Flock32) == 16 && offsetof(Flock32, PID) == 12);
static_assert(sizeof(Flock64) == 24 && offsetof(Flock64, Start) == 4 && offsetof(Flock64, PID) == 20);

struct [[gnu::packed]] Dirent32 {
  uint32_t Inode, Offset;
  uint16_t Length;
};
static_assert(sizeof(Dirent32) == 10 && offsetof(Dirent32, Length) == 8);

struct Sysinfo32 {
  int32_t Uptime;
  uint32_t Loads[3], TotalRAM, FreeRAM, SharedRAM, BufferRAM, TotalSwap, FreeSwap;
  uint16_t Processes, Padding;
  uint32_t TotalHigh, FreeHigh, MemUnit;
  uint8_t Reserved[8];
};
static_assert(sizeof(Sysinfo32) == 64 && offsetof(Sysinfo32, MemUnit) == 52);

struct Rlimit32 { uint32_t Current, Maximum; };
constexpr Rlimit32 NarrowRlimit(uint64_t Current, uint64_t Maximum, uint32_t Infinity) {
  return {static_cast<uint32_t>(Current > Infinity ? Infinity : Current),
          static_cast<uint32_t>(Maximum > Infinity ? Infinity : Maximum)};
}
constexpr uint64_t WidenRlimit(uint32_t Value) { return Value == UINT32_MAX ? UINT64_MAX : Value; }
struct Tms32 { int32_t User, System, ChildUser, ChildSystem; };
struct Rusage32 { int32_t Fields[18]; };
struct SigInfo32 { int32_t Signo, Errno, Code; uint32_t Payload[29]; };
static_assert(sizeof(SigInfo32) == 128 && offsetof(SigInfo32, Payload) == 12);
struct Sigevent32 { uint32_t Value; int32_t Signal, Notify, Tid; uint8_t Reserved[48]; };
static_assert(sizeof(Rlimit32) == 8 && sizeof(Tms32) == 16 && sizeof(Rusage32) == 72);
static_assert(sizeof(Sigevent32) == 64 && offsetof(Sigevent32, Tid) == 12);

struct Timex32 {
  uint32_t Modes;
  int32_t Offset, Frequency, MaxError, EstError, Status, Constant, Precision, Tolerance, TimeSeconds, TimeSub;
  int32_t Tick, PpsFrequency, Jitter, Shift, Stability, JitterCount, CalibrationCount, ErrorCount, StabilityCount, Tai;
  int32_t Padding[11];
};
static_assert(sizeof(Timex32) == 128 && offsetof(Timex32, TimeSeconds) == 36 && offsetof(Timex32, Tai) == 80);

// struct old_timespec32 of the i386 clock_gettime.
struct InputEvent32 {
  int32_t Seconds, Microseconds;
  uint16_t Type, Code;
  int32_t Value;
};
static_assert(sizeof(InputEvent32) == 16);
struct Message32 { uint32_t Name, NameLength, Vectors, VectorCount, Control, ControlLength, Flags; };
struct Cmsg32 { uint32_t Length; int32_t Level, Type; };
static_assert(sizeof(Message32) == 28 && sizeof(Cmsg32) == 12);

struct IpcPerm32 { int32_t Key; uint16_t Uid, Gid, Cuid, Cgid, Mode, Seq; };
struct IpcPerm64 { int32_t Key; uint32_t Uid, Gid, Cuid, Cgid, Mode; uint16_t Seq, Pad; uint32_t Unused[2]; };
struct Semid32 { IpcPerm32 Perm; uint32_t Otime, Ctime, Pointers[4]; uint16_t Nsems, Pad; };
struct Semid64 { IpcPerm64 Perm; std::array<uint32_t, 2> Otime, Ctime; uint32_t Nsems, Unused[2]; };
struct Shmid32 { IpcPerm32 Perm; uint32_t Size, Atime, Dtime, Ctime; uint16_t Cpid, Lpid, Nattch, Pad; uint32_t Unused[2]; };
struct Shmid64 { IpcPerm64 Perm; uint32_t Size; std::array<uint32_t, 2> Atime, Dtime, Ctime; uint32_t Cpid, Lpid, Nattch, Unused[2]; };
struct Msqid32 {
  IpcPerm32 Perm;
  uint32_t First, Last, Stime, Rtime, Ctime, LongBytes, LongLimit;
  uint16_t Bytes, Count, Limit, Lspid, Lrpid, Pad;
};
struct Msqid64 { IpcPerm64 Perm; std::array<uint32_t, 2> Stime, Rtime, Ctime; uint32_t Bytes, Count, Limit, Lspid, Lrpid, Unused[2]; };
struct MqAttr32 { int32_t Words[8]; };
static_assert(sizeof(IpcPerm32) == 16 && sizeof(IpcPerm64) == 36);
static_assert(sizeof(Semid32) == 44 && sizeof(Semid64) == 64);
static_assert(sizeof(Shmid32) == 48 && sizeof(Shmid64) == 84);
static_assert(sizeof(Msqid32) == 56 && sizeof(Msqid64) == 88 && sizeof(MqAttr32) == 32);

constexpr std::array<uint32_t, 2> SplitIpcTime(uint64_t Time) {
  return {static_cast<uint32_t>(Time), static_cast<uint32_t>(Time >> 32)};
}

struct RobustListHead32 {
  uint32_t Next;
  int32_t FutexOffset;
  uint32_t Pending;
};
static_assert(sizeof(RobustListHead32) == 12);

struct SocketSubcall {
  uint16_t Native;
  uint8_t Words;
};

constexpr SocketSubcall DecodeSocketSubcall(uint32_t Number) {
  constexpr SocketSubcall Calls[] {
    {}, {41, 3}, {49, 3}, {42, 3}, {50, 2}, {43, 3}, {51, 3}, {52, 3}, {53, 4},
    {44, 4}, {45, 4}, {44, 6}, {45, 6}, {48, 2}, {54, 5}, {55, 5},
    {46, 3}, {47, 3}, {288, 4}, {299, 5}, {307, 4},
  };
  return Number < std::size(Calls) ? Calls[Number] : SocketSubcall {};
}

struct Timespec32 {
  int32_t Seconds;
  int32_t Nanoseconds;
};
using Timeval32 = Timespec32;
struct Itimerspec32 { Timespec32 Interval, Value; };
using Itimerval32 = Itimerspec32;
static_assert(sizeof(Timespec32) == 8 && offsetof(Timespec32, Nanoseconds) == 4);
static_assert(sizeof(Itimerspec32) == 16 && offsetof(Itimerspec32, Value) == 8);
static_assert(sizeof(Itimerval32) == 16);

// struct compat_iovec: both fields are 32 bits wide.
struct Iovec32 {
  uint32_t Base;
  uint32_t Length;
};
static_assert(sizeof(Iovec32) == 8 && offsetof(Iovec32, Length) == 4);

// struct old_sigaction-free rt_sigaction layout of i386: struct compat_sigaction of the kernel (handler, flags, restorer, mask).
struct LegacySigAction32 { uint32_t Handler, Mask, Flags, Restorer; };
struct SignalStack32 { uint32_t Pointer, Flags, Size; };
struct SignalContext32 {
  uint16_t GS, GSHigh, FS, FSHigh, ES, ESHigh, DS, DSHigh;
  uint32_t DI, SI, BP, SP, BX, DX, CX, AX, Trap, Error, IP;
  uint16_t CS, CSHigh;
  uint32_t Flags, SignalSP;
  uint16_t SS, SSHigh;
  uint32_t FP, Mask, CR2;
};
struct SignalFP32 {
  uint32_t Control, Status, Tag, IP, CS, DP, DS;
  uint8_t ST[8][10];
  uint16_t SavedStatus, Magic;
  uint32_t FXEnv[6], MXCSR, Reserved;
  uint8_t FXST[8][16], XMM[8][16], Padding[224];
};
struct UContext32 {
  uint32_t Flags, Link;
  SignalStack32 Stack;
  SignalContext32 Machine;
  uint32_t Mask[2];
};
struct SignalFrame32 {
  uint32_t Restorer, Signal;
  SignalContext32 Machine;
  SignalFP32 UnusedFP;
  uint32_t ExtraMask;
  uint8_t Code[8];
};
struct RtSignalFrame32 {
  uint32_t Restorer, Signal, InfoPointer, ContextPointer;
  SigInfo32 Info;
  UContext32 Context;
  uint8_t Code[8];
};
static_assert(sizeof(SignalContext32) == 88 && sizeof(SignalFP32) == 624);
static_assert(offsetof(SignalFP32, MXCSR) == 136 && offsetof(SignalFP32, XMM) == 272);
static_assert(sizeof(SignalStack32) == 12 && sizeof(UContext32) == 116);
static_assert(offsetof(RtSignalFrame32, Info) == 16 && offsetof(RtSignalFrame32, Context) == 144);
static_assert(offsetof(RtSignalFrame32, Code) == 260 && offsetof(SignalFrame32, Code) == 724);

struct [[gnu::packed]] SigAction32 {
  uint32_t Handler;
  uint32_t Flags;
  uint32_t Restorer;
  uint64_t Mask;
};
static_assert(sizeof(SigAction32) == 20);

// struct user_desc (set_thread_area, modify_ldt).
struct UserDesc {
  uint32_t EntryNumber;
  uint32_t BaseAddress;
  uint32_t Limit;
  uint32_t Flags; // seg_32bit:1, contents:2, read_exec_only:1, limit_in_pages:1, seg_not_present:1, useable:1
};
static_assert(sizeof(UserDesc) == 16);

// The GDT layout of Linux on x86-64: selectors of the 64-bit code segment, the 32-bit code segment, the data segment and
// the first TLS entry (all with RPL 3).
constexpr uint16_t SelectorUser64Code = 0x33;
constexpr uint16_t SelectorUser32Code = 0x23;
constexpr uint16_t SelectorUserData = 0x2b;
constexpr uint32_t GdtUser32Code = 4, GdtUserData = 5, GdtUser64Code = 6, GdtTlsFirst = 12, GdtTlsCount = 3;

constexpr size_t SegmentCount = 8192; // The selector has 13 index bits.
constexpr uint32_t Desc32 = 1, DescContents = 6, DescReadOnly = 8, DescPages = 16,
                   DescNotPresent = 32, DescUseable = 64, DescLong = 128;

inline bool EmptyUserDesc(const UserDesc& Desc) {
  return !Desc.BaseAddress && !Desc.Limit && (Desc.Flags & 0x7f) == (DescReadOnly | DescNotPresent);
}

inline bool EmptyTLSDesc(const UserDesc& Desc) {
  return EmptyUserDesc(Desc) || (!Desc.BaseAddress && !Desc.Limit && !(Desc.Flags & 0x7f));
}

inline bool ValidTLSDesc(const UserDesc& Desc) {
  return EmptyTLSDesc(Desc) ||
         ((Desc.Flags & Desc32) && !(Desc.Flags & (DescNotPresent | 4)));
}

inline bool ValidTLSEntry(uint32_t Entry) {
  return Entry >= GdtTlsFirst && Entry < GdtTlsFirst + GdtTlsCount;
}

template<typename Segment>
int FreeTLSEntry(const Segment* TLS) {
  for (uint32_t Index = 0; Index < GdtTlsCount; ++Index) {
    if (std::bit_cast<uint64_t>(TLS[Index]) == 0) return GdtTlsFirst + Index;
  }
  return -3; // ESRCH
}

template<typename Segment>
Segment EncodeUserDesc(const UserDesc& Desc, bool OldMode = false) {
  const uint64_t Base = Desc.BaseAddress, Limit = Desc.Limit, Flags = Desc.Flags;
  // Linux always sets Accessed, S and DPL=3 and ignores the input lm bit.
  const uint64_t Bits = (Limit & 0xffff) | ((Base & 0xffffff) << 16) | (Base >> 24 << 56) |
                        (Limit & 0xf0000) << 32 | (Flags & DescContents) << 41 |
                        uint64_t(!(Flags & DescReadOnly)) << 41 | uint64_t(!(Flags & DescNotPresent)) << 47 |
                        uint64_t(!OldMode && (Flags & DescUseable)) << 52 |
                        (Flags & Desc32) << 54 | (Flags & DescPages) << 51 | (0x71ULL << 40);
  return std::bit_cast<Segment>(Bits);
}

template<typename Segment>
UserDesc DecodeUserDesc(uint32_t Entry, Segment Descriptor) {
  const uint64_t Bits = std::bit_cast<uint64_t>(Descriptor);
  return {Entry, uint32_t(((Bits >> 16) & 0xffffff) | ((Bits >> 56) << 24)),
          uint32_t((Bits & 0xffff) | ((Bits >> 32) & 0xf0000)),
          uint32_t(((Bits >> 54) & Desc32) | ((Bits >> 41) & DescContents) |
                   ((~Bits >> 38) & DescReadOnly) | ((Bits >> 51) & DescPages) |
                   ((~Bits >> 42) & DescNotPresent) | ((Bits >> 46) & DescUseable) |
                   ((Bits >> 46) & DescLong))};
}

inline bool ValidLDTWrite(uint32_t Function, uint64_t Size) {
  return (Function == 1 || Function == 0x11) && Size == sizeof(UserDesc);
}

template<typename Segment>
bool DecodeLDTWrite(uint32_t Function, const UserDesc& Desc, Segment& Value) {
  const bool OldMode = Function == 1;
  if (Desc.EntryNumber >= SegmentCount ||
      ((Desc.Flags & DescContents) == DescContents && (OldMode || !(Desc.Flags & DescNotPresent)))) return false;
  Value = (EmptyUserDesc(Desc) || (OldMode && !Desc.BaseAddress && !Desc.Limit)) ?
          Segment {} : EncodeUserDesc<Segment>(Desc, OldMode);
  return true;
}

inline size_t LDTReadSize(uint32_t Function, uint64_t Requested, bool Allocated) {
  const size_t Limit = Function == 2 ? 128 : Allocated ? SegmentCount * sizeof(uint64_t) : 0;
  return Requested < Limit ? Requested : Limit;
}

} // namespace Switch2Guest::Compat32
