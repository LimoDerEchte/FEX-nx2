// SPDX-License-Identifier: MIT
#define _GNU_SOURCE
#include <asm/unistd.h>
#include <asm/ldt.h>
#include <asm/prctl.h>
#include <errno.h>
#include <fcntl.h>
#include <elf.h>
#include <limits.h>
#include <poll.h>
#include <pthread.h>
#include <linux/filter.h>
#include <linux/futex.h>
#include <linux/seccomp.h>
#include <stddef.h>
#include <sys/prctl.h>
#include <mqueue.h>
#include <stdatomic.h>
#include <sys/auxv.h>
#include <sys/ioctl.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/signalfd.h>
#include <sys/socket.h>
#include <ucontext.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/epoll.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

// Debian 12's kernel headers (6.1) predate these numbers.
#ifndef __NR_fchmodat2
#define __NR_fchmodat2 452
#endif

#ifndef SS_AUTODISARM
#define SS_AUTODISARM (1U << 31)
#endif

#ifndef __NR_arch_prctl
#define __NR_arch_prctl 384
#endif

static unsigned passed, failed, skipped;

static void check(const char *name, int okay) {
  if (okay) ++passed;
  else ++failed;
  printf("%s %u - %s\n", okay ? "ok" : "not ok", passed + failed + skipped, name);
  if (!okay) printf("# failed: %s (errno %d)\n", name, errno);
}

static void optional(const char *name, long result, int okay) {
  if (result == -1 && errno == ENOSYS) {
    ++skipped;
    printf("ok %u - %s # SKIP kernel omitted syscall\n", passed + failed + skipped, name);
  } else {
    check(name, okay);
  }
}

#define CALL(name, ...) syscall(__NR_##name, ##__VA_ARGS__)
#define CHECK(name, ...) check(#name, (__VA_ARGS__))
#define ERROR(name, error, ...) CHECK(name, CALL(name, __VA_ARGS__) == -1 && errno == (error))

struct time32 { int32_t sec, sub; };
struct time64 { int64_t sec, sub; };
struct timer32 { struct time32 period, value; };
struct timer64 { struct time64 period, value; };
struct vector32 { void *base; uint32_t len; };
struct flock32 { int16_t type, whence; int32_t start, length, pid; };
struct __attribute__((packed)) flock64_abi { int16_t type, whence; int64_t start, length; int32_t pid; };
struct dirent32 { uint32_t ino, off; uint16_t len; char name[]; } __attribute__((packed));
static const void *const bad = (void *)1;
static const char *const missing = "/compat32-suite-path-does-not-exist";

static void files(void) {
  char name[] = "/tmp/fex-compat32-suite-XXXXXX";
  const int initial = mkstemp(name);
  CHECK(mkstemp, initial >= 0);
  if (initial < 0) return;
  close(initial);
  const int fd = CALL(openat, AT_FDCWD, name, O_RDWR | O_LARGEFILE, 0);
  CHECK(openat, fd >= 0);
  if (fd < 0) {
    unlink(name);
    return;
  }
  CHECK(write, CALL(write, fd, "abc", 3) == 3);
  CHECK(lseek, CALL(lseek, fd, -1, SEEK_CUR) == 2);
  char data[8] = {};
  CHECK(read, CALL(read, fd, data, 1) == 1 && data[0] == 'c');
  // Extended attributes (coreutils `ls -l` reads ACLs and labels with lgetxattr and getxattr).
  char xattr[16] = {};
  CHECK(setxattr, CALL(setxattr, name, "user.compat32", "v1", 2, 0) == 0);
  CHECK(getxattr, CALL(getxattr, name, "user.compat32", xattr, sizeof(xattr)) == 2 && !memcmp(xattr, "v1", 2));
  CHECK(lgetxattr, CALL(lgetxattr, name, "user.compat32", xattr, 0) == 2);
  CHECK(fsetxattr, CALL(fsetxattr, fd, "user.compat32", "v2", 2, 0) == 0);
  CHECK(fgetxattr, CALL(fgetxattr, fd, "user.compat32", xattr, sizeof(xattr)) == 2 && !memcmp(xattr, "v2", 2));
  CHECK(listxattr, CALL(listxattr, name, xattr, sizeof(xattr)) == 14 && !strcmp(xattr, "user.compat32"));
  CHECK(llistxattr, CALL(llistxattr, name, NULL, 0) == 14);
  CHECK(flistxattr, CALL(flistxattr, fd, NULL, 0) == 14);
  ERROR(lgetxattr, ENODATA, name, "user.missing", xattr, sizeof(xattr));
  CHECK(removexattr, CALL(removexattr, name, "user.compat32") == 0);
  ERROR(fremovexattr, ENODATA, fd, "user.compat32");
  CHECK(pwrite64, CALL(pwrite64, fd, "d", 1, 0, 1) == 1);
  CHECK(pread64, CALL(pread64, fd, data, 1, 0, 1) == 1 && data[0] == 'd');
  struct vector32 vec[2] = {{data, 1}, {data + 1, 2}};
  CHECK(preadv, CALL(preadv, fd, vec, 2, 0, 0) == 3 && !memcmp(data, "abc", 3));
  CHECK(pwritev, CALL(pwritev, fd, vec, 2, 0, 0) == 3);
  CHECK(preadv2, CALL(preadv2, fd, vec, 2, 0, 0, 0) == 3);
  CHECK(pwritev2, CALL(pwritev2, fd, vec, 2, 0, 0, 0) == 3);
  CHECK(lseek, CALL(lseek, fd, 0, SEEK_SET) == 0);
  CHECK(readv, CALL(readv, fd, vec, 2) == 3);
  CHECK(writev, CALL(writev, fd, vec, 2) == 3);
  int64_t pos = 0;
  CHECK(_llseek, CALL(_llseek, fd, 1, 0, &pos, SEEK_SET) == 0 && pos == INT64_C(0x100000000));
  // compat lseek on a 64-bit kernel returns the 64-bit offset; a 32-bit caller sees its low word.
  CHECK(lseek, CALL(lseek, fd, 0, SEEK_CUR) == 0);
  ERROR(_llseek, EFAULT, fd, 0, 0, bad, SEEK_SET);
  int32_t stat32[16];
  ERROR(fstat, EOVERFLOW, fd, stat32);
  CHECK(ftruncate64, CALL(ftruncate64, fd, 4096, 0) == 0);
  CHECK(truncate64, CALL(truncate64, name, 8192, 0) == 0);
  CHECK(ftruncate, CALL(ftruncate, fd, 4096) == 0);
  CHECK(truncate, CALL(truncate, name, 4096) == 0);
  CHECK(fadvise64, CALL(fadvise64, fd, 0, 1, 0, POSIX_FADV_NORMAL) == 0);
  CHECK(fadvise64_64, CALL(fadvise64_64, fd, 0, 1, 0, 1, POSIX_FADV_NORMAL) == 0);
  CHECK(sync_file_range, CALL(sync_file_range, fd, 0, 1, 0, 1, 0) == 0);
  CHECK(fallocate, CALL(fallocate, fd, 0, 0, 0, 4096, 0) == 0);
  CHECK(readahead, CALL(readahead, fd, 0, 1, 4096) == 0);
  struct flock32 lock = {F_WRLCK, SEEK_SET, 0, 1, 0};
  CHECK(fcntl, CALL(fcntl, fd, 5, &lock) == 0 && lock.type == F_UNLCK);
  struct flock64_abi wide = {F_WRLCK, SEEK_SET, INT64_C(1) << 32, 1, 0};
  CHECK(fcntl64, CALL(fcntl64, fd, 12, &wide) == 0 && wide.type == F_UNLCK);
  ERROR(fcntl64, EFAULT, fd, 12, bad);
  unsigned char stat64[96], fs32[64], fs64[84], statx[256];
  CHECK(fstat64, CALL(fstat64, fd, stat64) == 0);
  CHECK(stat64, CALL(stat64, name, stat64) == 0);
  CHECK(lstat64, CALL(lstat64, name, stat64) == 0);
  CHECK(fstatat64, CALL(fstatat64, AT_FDCWD, name, stat64, 0) == 0);
  CHECK(statx, CALL(statx, AT_FDCWD, name, 0, 0x7ff, statx) == 0);
  ERROR(fstat64, EFAULT, fd, bad);
  long result = CALL(stat, name, stat32);
  CHECK(stat, result == 0 || (result == -1 && errno == EOVERFLOW));
  result = CALL(lstat, name, stat32);
  CHECK(lstat, result == 0 || (result == -1 && errno == EOVERFLOW));
  result = CALL(statfs, name, fs32);
  CHECK(statfs, result == 0 || (result == -1 && errno == EOVERFLOW));
  result = CALL(fstatfs, fd, fs32);
  CHECK(fstatfs, result == 0 || (result == -1 && errno == EOVERFLOW));
  CHECK(statfs64, CALL(statfs64, name, sizeof(fs64), fs64) == 0);
  CHECK(fstatfs64, CALL(fstatfs64, fd, sizeof(fs64), fs64) == 0);
  ERROR(statfs64, EINVAL, name, sizeof(fs64) - 1, fs64);
  ERROR(fstatfs64, EFAULT, fd, sizeof(fs64), bad);
  const int buf = CALL(memfd_create, "compat32-suite", 0);
  CHECK(memfd_create, buf >= 0);
  if (buf >= 0) {
    int32_t off = 0;
    CHECK(sendfile, CALL(sendfile, buf, fd, &off, 1) == 1 && off == 1);
    pos = 1;
    CHECK(sendfile64, CALL(sendfile64, buf, fd, &pos, 2) == 2 && pos == 3);
    result = CALL(copy_file_range, fd, NULL, buf, NULL, 1, 0);
    CHECK(copy_file_range, result >= 0 || (result == -1 && (errno == EXDEV || errno == EOPNOTSUPP)));
    close(buf);
  }
  struct time32 times[2] = {{12345, 0}, {12346, 1}};
  int32_t seconds[2] = {12345, 12346};
  struct time64 wide_times[2] = {{12345, 1}, {12347, 2}};
  CHECK(utime, CALL(utime, name, seconds) == 0);
  CHECK(utimes, CALL(utimes, name, times) == 0);
  CHECK(futimesat, CALL(futimesat, AT_FDCWD, name, times) == 0);
  CHECK(utimensat, CALL(utimensat, AT_FDCWD, name, times, 0) == 0);
  CHECK(utimensat_time64, CALL(utimensat_time64, AT_FDCWD, name, wide_times, 0) == 0);
  ERROR(utimensat, EFAULT, AT_FDCWD, name, bad, 0);
  CHECK(close, CALL(close, fd) == 0);
  CHECK(unlink, CALL(unlink, name) == 0);

  const int dir = open("/proc", O_RDONLY | O_DIRECTORY);
  CHECK(proc_directory, dir >= 0);
  if (dir >= 0) {
    char entries[1024];
    result = CALL(getdents, dir, entries, sizeof(entries));
    CHECK(getdents, (result > 0 && ((const struct dirent32 *)entries)->len >= 12) || (result == -1 && errno == EOVERFLOW));
    lseek(dir, 0, SEEK_SET);
    result = CALL(readdir, dir, entries, 1);
    optional("old_readdir", result, result == 1 || (result == -1 && errno == EOVERFLOW));
    lseek(dir, 0, SEEK_SET);
    CHECK(getdents64, CALL(getdents64, dir, entries, sizeof(entries)) > 0);
    close(dir);
  }
}

static void memory(void) {
  uint32_t args[6] = {0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, UINT32_MAX, 0};
  void *p = (void *)CALL(mmap, args);
  CHECK(old_mmap, p != MAP_FAILED);
  if (p != MAP_FAILED) {
    *(char *)p = 42;
    void *next = (void *)CALL(mremap, p, 4096, 8192, MREMAP_MAYMOVE);
    CHECK(mremap, next != MAP_FAILED && *(char *)next == 42);
    CHECK(munmap, CALL(munmap, next == MAP_FAILED ? p : next, next == MAP_FAILED ? 4096 : 8192) == 0);
  }
  ERROR(mmap, EFAULT, bad);
  p = (void *)CALL(mmap2, 0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  CHECK(mmap2, p != MAP_FAILED);
  if (p != MAP_FAILED) {
    unsigned char resident;
    CHECK(mprotect, CALL(mprotect, p, 4096, PROT_READ | PROT_WRITE) == 0);
    CHECK(mincore, CALL(mincore, p, 4096, &resident) == 0);
    CHECK(madvise, CALL(madvise, p, 4096, MADV_NORMAL) == 0);
    CHECK(msync, CALL(msync, p, 4096, MS_SYNC) == 0);
    CHECK(munlock, CALL(munlock, p, 4096) == 0);
    const long locked = CALL(mlock, p, 4096);
    CHECK(mlock, locked == 0 || (locked == -1 && (errno == EPERM || errno == ENOMEM)));
    const long locked2 = CALL(mlock2, p, 4096, 0);
    optional("mlock2", locked2, locked2 == 0 || (locked2 == -1 && (errno == EPERM || errno == ENOMEM)));
    munmap(p, 4096);
  }
  CHECK(brk, CALL(brk, 0) != 0);
  CHECK(membarrier, CALL(membarrier, 0, 0, 0) >= 0);
  char input = 42, output = 0;
  const struct vector32 in = {&input, 1}, out = {&output, 1};
  CHECK(process_vm_readv, CALL(process_vm_readv, getpid(), &out, 1, &in, 1, 0) == 1 && output == input);
  output = 0;
  CHECK(process_vm_writev, CALL(process_vm_writev, getpid(), &in, 1, &out, 1, 0) == 1 && output == input);
}

static void polling(void) {
  int pipefd[2];
  const long pipe2_result = CALL(pipe2, pipefd, O_NONBLOCK);
  CHECK(pipe2, pipe2_result == 0);
  if (pipe2_result == 0) {
    close(pipefd[0]);
    close(pipefd[1]);
  }
  if (CALL(pipe, pipefd) != 0) {
    CHECK(pipe, 0);
    return;
  }
  CHECK(pipe, 1);
  int available = -1;
  CHECK(ioctl, CALL(ioctl, pipefd[0], 0x541b, &available) == 0 && available == 0);
  struct pollfd pollfd = {pipefd[0], POLLIN, 0};
  struct time32 t = {0, 0};
  struct time64 wide = {0, 0};
  CHECK(poll, CALL(poll, &pollfd, 1, 0) == 0);
  CHECK(ppoll, CALL(ppoll, &pollfd, 1, &t, NULL, 8) == 0);
  CHECK(ppoll_time64, CALL(ppoll_time64, &pollfd, 1, &wide, NULL, 8) == 0);
  ERROR(ppoll, EFAULT, &pollfd, 1, bad, NULL, 8);
  uint32_t old_select[5] = {0, 0, 0, 0, (uintptr_t)&t};
  CHECK(select, CALL(select, old_select) == 0);
  ERROR(select, EFAULT, bad);
  CHECK(_newselect, CALL(_newselect, 0, NULL, NULL, NULL, &t) == 0);
  uint64_t sigset = 0;
  uint32_t sigarg[2] = {(uintptr_t)&sigset, sizeof(sigset)};
  CHECK(pselect6, CALL(pselect6, 0, NULL, NULL, NULL, &t, sigarg) == 0);
  CHECK(pselect6_time64, CALL(pselect6_time64, 0, NULL, NULL, NULL, &wide, sigarg) == 0);
  int fd = CALL(epoll_create, 1);
  CHECK(epoll_create, fd >= 0);
  if (fd >= 0) close(fd);
  fd = CALL(epoll_create1, 0);
  CHECK(epoll_create1, fd >= 0);
  if (fd >= 0) {
    struct epoll_event event = {.events = EPOLLIN, .data.u64 = UINT64_C(0x8765432112345678)};
    CHECK(epoll_ctl, CALL(epoll_ctl, fd, EPOLL_CTL_ADD, pipefd[0], &event) == 0);
    CHECK(epoll_wait, CALL(epoll_wait, fd, &event, 1, 0) == 0);
    CHECK(epoll_pwait, CALL(epoll_pwait, fd, &event, 1, 0, &sigset, 8) == 0);
    CHECK(epoll_pwait2, CALL(epoll_pwait2, fd, &event, 1, &wide, &sigset, 8) == 0);
    char byte = 42;
    const struct vector32 iov = {&byte, 1};
    CHECK(vmsplice, CALL(vmsplice, pipefd[1], &iov, 1, 0) == 1);
    CHECK(epoll_event, CALL(epoll_wait, fd, &event, 1, 0) == 1 && event.data.u64 == UINT64_C(0x8765432112345678));
    close(fd);
  }
  close(pipefd[0]);
  close(pipefd[1]);
}

static void time_calls(void) {
  struct time32 t = {0, 0}, rem;
  struct time64 wide = {0, 0};
  int32_t now;
  const long result = CALL(time, &now);
  CHECK(time, result > 0 && result == now);
  CHECK(gettimeofday, CALL(gettimeofday, &t, NULL) == 0 && t.sec >= now && t.sub >= 0 && t.sub < 1000000);
  ERROR(settimeofday, EPERM, NULL, NULL);
  CHECK(clock_gettime, CALL(clock_gettime, CLOCK_MONOTONIC, &t) == 0);
  CHECK(clock_gettime64, CALL(clock_gettime64, CLOCK_MONOTONIC, &wide) == 0 && wide.sec >= t.sec);
  ERROR(clock_gettime, EFAULT, CLOCK_MONOTONIC, bad);
  CHECK(clock_getres, CALL(clock_getres, CLOCK_MONOTONIC, &t) == 0 && t.sub > 0);
  CHECK(clock_getres_time64, CALL(clock_getres_time64, CLOCK_MONOTONIC, &wide) == 0 && wide.sub > 0);
  ERROR(clock_settime, EINVAL, CLOCK_MONOTONIC, &t);
  ERROR(clock_settime64, EINVAL, CLOCK_MONOTONIC, &wide);
  t = (struct time32){0, 0};
  wide = (struct time64){0, 0};
  CHECK(nanosleep, CALL(nanosleep, &t, &rem) == 0);
  CHECK(clock_nanosleep, CALL(clock_nanosleep, CLOCK_MONOTONIC, 0, &t, &rem) == 0);
  CHECK(clock_nanosleep_time64, CALL(clock_nanosleep_time64, CLOCK_MONOTONIC, 0, &wide, NULL) == 0);
  ERROR(nanosleep, EFAULT, bad, NULL);
  char *pages = mmap(NULL, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  CHECK(time_guard_mapping, pages != MAP_FAILED);
  if (pages != MAP_FAILED) {
    CHECK(time_guard_protection, mprotect(pages + 4096, 4096, PROT_NONE) == 0);
    struct time32 *edge = (struct time32 *)(pages + 4096 - sizeof(*edge));
    *edge = (struct time32){0, 0};
    CHECK(time32_guard_input, CALL(nanosleep, edge, NULL) == 0);
    CHECK(time32_guard_output, CALL(clock_gettime, CLOCK_MONOTONIC, edge) == 0);
    ERROR(clock_gettime64, EFAULT, CLOCK_MONOTONIC, edge);
    munmap(pages, 8192);
  }
  int32_t k = 0;
  const long old_set = CALL(stime, &k);
  optional("stime", old_set, old_set == -1 && errno == EPERM);
  struct timer32 timer = {};
  struct timer64 timer_wide = {};
  CHECK(getitimer, CALL(getitimer, 0, &timer) == 0);
  CHECK(setitimer, CALL(setitimer, 0, &timer, &timer) == 0);
  CHECK(alarm, CALL(alarm, 0) == 0);
  int32_t ticks[4];
  CHECK(times, CALL(times, ticks) != -1);
  sigevent_t event = {.sigev_notify = SIGEV_NONE};
  int timerid = -1;
  CHECK(timer_create, CALL(timer_create, CLOCK_MONOTONIC, &event, &timerid) == 0);
  if (timerid >= 0) {
    CHECK(timer_gettime, CALL(timer_gettime, timerid, &timer) == 0);
    CHECK(timer_settime, CALL(timer_settime, timerid, 0, &timer, NULL) == 0);
    CHECK(timer_gettime64, CALL(timer_gettime64, timerid, &timer_wide) == 0);
    CHECK(timer_settime64, CALL(timer_settime64, timerid, 0, &timer_wide, NULL) == 0);
    CHECK(timer_getoverrun, CALL(timer_getoverrun, timerid) == 0);
    CHECK(timer_delete, CALL(timer_delete, timerid) == 0);
  }
  int fd = CALL(timerfd_create, CLOCK_MONOTONIC, 0);
  CHECK(timerfd_create, fd >= 0);
  if (fd >= 0) {
    CHECK(timerfd_settime, CALL(timerfd_settime, fd, 0, &timer, NULL) == 0);
    CHECK(timerfd_gettime, CALL(timerfd_gettime, fd, &timer) == 0);
    CHECK(timerfd_settime64, CALL(timerfd_settime64, fd, 0, &timer_wide, NULL) == 0);
    CHECK(timerfd_gettime64, CALL(timerfd_gettime64, fd, &timer_wide) == 0);
    close(fd);
  }
  int32_t tx[32] = {};
  int64_t tx64[26] = {};
  CHECK(adjtimex, CALL(adjtimex, tx) >= 0);
  memset(tx, 0, sizeof(tx));
  CHECK(clock_adjtime, CALL(clock_adjtime, CLOCK_REALTIME, tx) >= 0);
  CHECK(clock_adjtime64, CALL(clock_adjtime64, CLOCK_REALTIME, tx64) >= 0);
  CHECK(sched_rr_get_interval, CALL(sched_rr_get_interval, 0, &t) == 0);
  CHECK(sched_rr_get_interval_time64, CALL(sched_rr_get_interval_time64, 0, &wide) == 0);
  ERROR(futex_time64, EAGAIN, &k, 0x80, 1, &wide, NULL, 0);
  wide = (struct time64){0, 0};
  uint64_t signals = UINT64_C(1) << (SIGUSR1 - 1);
  ERROR(rt_sigtimedwait_time64, EAGAIN, &signals, NULL, &wide, sizeof(signals));
  uint64_t previous_mask = 0;
  CHECK(rt_sigprocmask, CALL(rt_sigprocmask, SIG_BLOCK, &signals, &previous_mask, sizeof(signals)) == 0);
  uint32_t previous_action[5];
  CHECK(rt_sigaction, CALL(rt_sigaction, SIGUSR1, NULL, previous_action, sizeof(signals)) == 0);
  const long queued = CALL(tkill, getpid(), SIGUSR1);
  int32_t info[32] = {};
  CHECK(rt_sigtimedwait_info, queued == 0 &&
        CALL(rt_sigtimedwait_time64, &signals, info, &wide, sizeof(signals)) == SIGUSR1 &&
        info[0] == SIGUSR1 && info[2] == SI_TKILL && info[3] == getpid());
  CHECK(restore_mask, CALL(rt_sigprocmask, SIG_SETMASK, &previous_mask, NULL, sizeof(signals)) == 0);
}

static int wait_status(long child, int expected) {
  int status = 0;
  return child > 0 && waitpid(child, &status, 0) == child && WIFEXITED(status) && WEXITSTATUS(status) == expected;
}

static void process(const char *self) {
  CHECK(getpid, CALL(getpid) == getpid());
  CHECK(getppid, CALL(getppid) == getppid());
  CHECK(gettid, CALL(gettid) == getpid());
  CHECK(getpgid, CALL(getpgid, 0) == getpgrp());
  CHECK(getpgrp, CALL(getpgrp) == getpgrp());
  CHECK(getsid, CALL(getsid, 0) == getsid(0));
  CHECK(getuid32, CALL(getuid32) == (long)getuid());
  CHECK(getgid32, CALL(getgid32) == (long)getgid());
  const uid_t uid = getuid(), gid = getgid();
  CHECK(getuid, CALL(getuid) == (uid > UINT16_MAX ? 65534 : (long)uid));
  CHECK(getgid, CALL(getgid) == (gid > UINT16_MAX ? 65534 : (long)gid));
  CHECK(geteuid, CALL(geteuid) == CALL(geteuid32));
  CHECK(getegid, CALL(getegid) == CALL(getegid32));
  uint16_t ids[3];
  uint32_t ids32[3];
  CHECK(getresuid, CALL(getresuid, &ids[0], &ids[1], &ids[2]) == 0 && ids[0] == (uid > UINT16_MAX ? 65534 : uid));
  CHECK(getresgid, CALL(getresgid, &ids[0], &ids[1], &ids[2]) == 0 && ids[0] == (gid > UINT16_MAX ? 65534 : gid));
  CHECK(getresuid32, CALL(getresuid32, &ids32[0], &ids32[1], &ids32[2]) == 0 && ids32[0] == uid);
  CHECK(getresgid32, CALL(getresgid32, &ids32[0], &ids32[1], &ids32[2]) == 0 && ids32[0] == gid);
  ERROR(getresuid, EFAULT, bad, &ids[1], &ids[2]);
  CHECK(setresuid, CALL(setresuid, 65535, 65535, 65535) == 0);
  CHECK(setresgid, CALL(setresgid, 65535, 65535, 65535) == 0);
  const long groups = CALL(getgroups, 0, NULL);
  CHECK(getgroups, groups >= 0);
  if (groups >= 0 && groups < 65537) {
    uint16_t *old = calloc(groups + 1, sizeof(*old));
    uint32_t *modern = calloc(groups + 1, sizeof(*modern));
    CHECK(getgroups16_array, old && CALL(getgroups, groups, old) == groups);
    CHECK(getgroups32_array, modern && CALL(getgroups32, groups, modern) == groups);
    for (long i = 0; old && modern && i < groups; ++i) {
      CHECK(group_id, old[i] == (modern[i] > UINT16_MAX ? 65534 : modern[i]));
    }
    free(old);
    free(modern);
  }
  uint32_t limits[2];
  uint64_t limits64[2];
  CHECK(getrlimit, CALL(getrlimit, 4, limits) == 0 && limits[0] <= INT32_MAX && limits[1] <= INT32_MAX);
  CHECK(ugetrlimit, CALL(ugetrlimit, 4, limits) == 0);
  CHECK(setrlimit, CALL(setrlimit, 4, limits) == 0);
  CHECK(prlimit64, CALL(prlimit64, 0, 4, NULL, limits64) == 0);
  ERROR(getrlimit, EFAULT, 4, bad);
  int32_t usage[18], info[32];
  CHECK(getrusage, CALL(getrusage, 0, usage) == 0);
  CHECK(sysinfo, CALL(sysinfo, info) == 0 && info[13] != 0);
  ERROR(sysinfo, EFAULT, bad);
  char names[6][65];
  CHECK(uname, CALL(uname, names) == 0 && !strcmp(names[0], "Linux"));
  long old = CALL(olduname, names);
  optional("olduname", old, old == 0 && !strcmp(names[0], "Linux"));
  old = CALL(oldolduname, names);
  optional("oldolduname", old, old == 0 && !strcmp(names[0], "Linux"));
  long child = CALL(fork);
  if (child == 0) CALL(exit, 42);
  CHECK(fork_exit, wait_status(child, 42));
  child = CALL(clone, SIGCHLD, 0, 0, 0, 0);
  if (child == 0) CALL(exit_group, 42);
  int status = 0;
  CHECK(clone_waitpid, child > 0 && CALL(waitpid, child, &status, 0) == child && WEXITSTATUS(status) == 42);
  child = CALL(fork);
  if (child == 0) CALL(exit, 42);
  CHECK(wait4, child > 0 && CALL(wait4, child, &status, 0, usage) == child && WEXITSTATUS(status) == 42);
  child = CALL(fork);
  if (child == 0) CALL(exit, 42);
  CHECK(waitid, child > 0 && CALL(waitid, P_PID, child, info, WEXITED, usage) == 0 &&
        info[0] == SIGCHLD && info[3] == child && info[5] == 42);
  for (int at = 0; at < 2; ++at) {
    child = CALL(fork);
    if (child == 0) {
      const char *args[] = {self, "--child", NULL};
      const char *env[] = {"COMPAT32_EXEC=verified", NULL};
      if (at) CALL(execveat, AT_FDCWD, self, args, env, 0);
      else CALL(execve, self, args, env);
      CALL(exit_group, 127);
    }
    CHECK(exec, wait_status(child, 42));
  }
  ERROR(execve, EFAULT, self, bad, NULL);
  ERROR(access, ENOENT, missing, F_OK);
}

static void path_calls(void) {
  char dir[] = "/tmp/fex-compat32-dir-XXXXXX";
  char cwd[PATH_MAX];
  const long cwd_bytes = CALL(getcwd, cwd, sizeof(cwd));
  CHECK(getcwd, cwd_bytes > 0);
  if (cwd_bytes <= 0) return;
  CHECK(mkdtemp, mkdtemp(dir) != NULL);
  const int at = CALL(open, dir, O_RDONLY | O_DIRECTORY);
  CHECK(open, at >= 0);
  if (at < 0) return;
  CHECK(chdir, CALL(chdir, dir) == 0);
  CHECK(fchdir, CALL(fchdir, at) == 0);
  const int fd = CALL(creat, "file", 0600);
  CHECK(creat, fd >= 0);
  if (fd < 0) {
    chdir(cwd);
    close(at);
    rmdir(dir);
    return;
  }
  CHECK(chmod, CALL(chmod, "file", 0600) == 0);
  CHECK(fchmod, CALL(fchmod, fd, 0600) == 0);
  CHECK(fchmodat, CALL(fchmodat, at, "file", 0600) == 0);
  long result = CALL(fchmodat2, at, "file", 0600, 0);
  optional("fchmodat2", result, result == 0);
  CHECK(chown, CALL(chown, "file", 65535, 65535) == 0);
  CHECK(chown32, CALL(chown32, "file", -1, -1) == 0);
  CHECK(fchown, CALL(fchown, fd, 65535, 65535) == 0);
  CHECK(fchown32, CALL(fchown32, fd, -1, -1) == 0);
  CHECK(fchownat, CALL(fchownat, at, "file", -1, -1, 0) == 0);
  CHECK(faccessat, CALL(faccessat, at, "file", F_OK) == 0);
  result = CALL(faccessat2, at, "file", F_OK, 0);
  optional("faccessat2", result, result == 0);
  CHECK(link, CALL(link, "file", "link") == 0);
  CHECK(rename, CALL(rename, "link", "renamed") == 0);
  CHECK(renameat, CALL(renameat, at, "renamed", at, "link") == 0);
  CHECK(renameat2, CALL(renameat2, at, "link", at, "renamed", 0) == 0);
  CHECK(unlinkat, CALL(unlinkat, at, "renamed", 0) == 0);
  CHECK(linkat, CALL(linkat, at, "file", at, "link", 0) == 0);
  CHECK(unlinkat, CALL(unlinkat, at, "link", 0) == 0);
  CHECK(mkdir, CALL(mkdir, "sub", 0700) == 0);
  CHECK(rmdir, CALL(rmdir, "sub") == 0);
  CHECK(mkdirat, CALL(mkdirat, at, "sub", 0700) == 0);
  CHECK(unlinkat_dir, CALL(unlinkat, at, "sub", AT_REMOVEDIR) == 0);
  CHECK(symlink, CALL(symlink, "file", "link") == 0);
  char link[8] = {};
  CHECK(readlink, CALL(readlink, "link", link, sizeof(link)) == 4 && !memcmp(link, "file", 4));
  CHECK(lchown, CALL(lchown, "link", 65535, 65535) == 0);
  CHECK(lchown32, CALL(lchown32, "link", -1, -1) == 0);
  unlink("link");
  CHECK(symlinkat, CALL(symlinkat, "file", at, "link") == 0);
  CHECK(readlinkat, CALL(readlinkat, at, "link", link, sizeof(link)) == 4 && !memcmp(link, "file", 4));
  unlink("link");
  CHECK(mknod, CALL(mknod, "fifo", S_IFIFO | 0600, 0) == 0);
  unlink("fifo");
  CHECK(mknodat, CALL(mknodat, at, "fifo", S_IFIFO | 0600, 0) == 0);
  unlink("fifo");

  const long copy = CALL(dup, fd);
  CHECK(dup, copy >= 0);
  if (copy >= 0) {
    CHECK(dup2, CALL(dup2, fd, copy) == copy);
    CHECK(dup3, CALL(dup3, fd, copy, O_CLOEXEC) == copy);
    result = CALL(close_range, copy, copy, 0);
    optional("close_range", result, result == 0 && fcntl(copy, F_GETFD) == -1 && errno == EBADF);
    if (result < 0) close(copy);
  }
  CHECK(flock, CALL(flock, fd, 6) == 0 && CALL(flock, fd, 8) == 0);
  CHECK(fsync, CALL(fsync, fd) == 0);
  CHECK(fdatasync, CALL(fdatasync, fd) == 0);
  CHECK(syncfs, CALL(syncfs, fd) == 0);
  CHECK(sync, CALL(sync) == 0);
  uint64_t how[3] = {O_RDONLY, 0, 0};
  result = CALL(openat2, at, "file", how, sizeof(how));
  optional("openat2", result, result >= 0);
  if (result >= 0) close(result);
  uint32_t handle[10] = {32}, mount_id;
  result = CALL(name_to_handle_at, at, "file", handle, &mount_id, 0);
  CHECK(name_to_handle_at, result == 0 || (result == -1 && (errno == EOPNOTSUPP || errno == EOVERFLOW)));
  result = CALL(open_by_handle_at, -1, handle, O_RDONLY);
  CHECK(open_by_handle_at, result == -1 && (errno == EPERM || errno == EBADF || errno == EINVAL));

  unlink("file");
  close(fd);
  close(at);
  CHECK(restore_cwd, chdir(cwd) == 0);
  CHECK(remove_fixture, rmdir(dir) == 0);
}

static void descriptor_calls(void) {
  int fd = CALL(eventfd, 17);
  uint64_t value = 0;
  CHECK(eventfd, fd >= 0 && read(fd, &value, sizeof(value)) == sizeof(value) && value == 17);
  if (fd >= 0) close(fd);
  fd = CALL(eventfd2, 0, O_NONBLOCK);
  CHECK(eventfd2, fd >= 0 && read(fd, &value, sizeof(value)) == -1 && errno == EAGAIN);
  if (fd >= 0) close(fd);
  fd = CALL(inotify_init);
  CHECK(inotify_init, fd >= 0);
  if (fd >= 0) close(fd);
  fd = CALL(inotify_init1, O_NONBLOCK);
  CHECK(inotify_init1, fd >= 0);
  if (fd >= 0) {
    int watch = CALL(inotify_add_watch, fd, "/tmp", 0x100);
    CHECK(inotify_add_watch, watch >= 0);
    if (watch >= 0) CHECK(inotify_rm_watch, CALL(inotify_rm_watch, fd, watch) == 0);
    close(fd);
  }
  int source[2], target[2];
  if (pipe(source) == 0 && pipe(target) == 0) {
    char value8 = 'a';
    CHECK(tee, write(source[1], &value8, 1) == 1 && CALL(tee, source[0], target[1], 1, 0) == 1);
    CHECK(splice, CALL(splice, source[0], NULL, target[1], NULL, 1, 0) == 1);
    close(source[0]);
    close(source[1]);
    close(target[0]);
    close(target[1]);
  } else CHECK(pipe_fixture, 0);
  struct time64 zero = {};
  ERROR(recvmmsg_time64, EBADF, -1, NULL, 0, 0, &zero);
  ERROR(mq_timedsend_time64, EBADF, -1, NULL, 0, 0, &zero);
  ERROR(mq_timedreceive_time64, EBADF, -1, NULL, 0, NULL, &zero);
  ERROR(semtimedop_time64, EINVAL, -1, NULL, 0, &zero);
}

static void process_controls(void) {
  const pid_t self = getpid();
  const uid_t uid = getuid();
  const gid_t gid = getgid();
  if (uid < UINT16_MAX) CHECK(setuid, CALL(setuid, uid) == 0);
  if (gid < UINT16_MAX) CHECK(setgid, CALL(setgid, gid) == 0);
  CHECK(setuid32, CALL(setuid32, uid) == 0);
  CHECK(setgid32, CALL(setgid32, gid) == 0);
  CHECK(setreuid, CALL(setreuid, 65535, 65535) == 0);
  CHECK(setregid, CALL(setregid, 65535, 65535) == 0);
  CHECK(setreuid32, CALL(setreuid32, -1, -1) == 0);
  CHECK(setregid32, CALL(setregid32, -1, -1) == 0);
  CHECK(setresuid32, CALL(setresuid32, -1, -1, -1) == 0);
  CHECK(setresgid32, CALL(setresgid32, -1, -1, -1) == 0);
  CHECK(setfsuid, CALL(setfsuid, 65535) == (geteuid() > UINT16_MAX ? 65534 : (long)geteuid()));
  CHECK(setfsgid, CALL(setfsgid, 65535) == (getegid() > UINT16_MAX ? 65534 : (long)getegid()));
  CHECK(setfsuid32, CALL(setfsuid32, -1) == (long)geteuid());
  CHECK(setfsgid32, CALL(setfsgid32, -1) == (long)getegid());
  // Clearing the supplementary groups needs CAP_SETGID: EPERM for a user, success for (namespace) root.
  if (geteuid()) {
    ERROR(setgroups, EPERM, 0, NULL);
    ERROR(setgroups32, EPERM, 0, NULL);
  } else {
    CHECK(setgroups, CALL(setgroups, 0, NULL) == 0);
    CHECK(setgroups32, CALL(setgroups32, 0, NULL) == 0);
  }
  CHECK(kill, CALL(kill, self, 0) == 0);
  CHECK(tkill, CALL(tkill, self, 0) == 0);
  CHECK(tgkill, CALL(tgkill, self, self, 0) == 0);
  const long priority = CALL(getpriority, 0, 0);
  CHECK(getpriority, priority > 0 && priority <= 40);
  CHECK(setpriority, CALL(setpriority, 0, 0, 20 - priority) == 0);
  CHECK(nice, CALL(nice, 0) == 0);
  const long mask = CALL(umask, 077);
  CHECK(umask, mask >= 0 && mask <= 0777 && CALL(umask, mask) == 077);
  // Linux looks the path up before it checks the capability.
  ERROR(chroot, ENOENT, missing);
  ERROR(pivot_root, ENOENT, missing, missing);
  ERROR(mount, ENOENT, "none", missing, "tmpfs", 0, NULL);
  long result = CALL(umount, missing);
  optional("umount", result, result == -1 && errno == ENOENT);
  ERROR(umount2, ENOENT, missing, 0);
  ERROR(reboot, EPERM, 0, 0, 0, NULL);
  result = CALL(syslog, 10, NULL, 0);
  CHECK(syslog, result >= 0 || (result == -1 && errno == EPERM));
  ERROR(sethostname, EPERM, "", 0);
  ERROR(setdomainname, EPERM, "", 0);
  ERROR(setns, EBADF, -1, 0);
  result = CALL(unshare, UINT32_MAX);
  CHECK(unshare, result == -1 && (errno == EINVAL || errno == EPERM));
  CHECK(personality, CALL(personality, UINT32_MAX) >= 0);
  char name[16] = {};
  CHECK(prctl, CALL(prctl, 16, name, 0, 0, 0) == 0 && name[0]);
  uint32_t caps[2] = {0x20080522, 0}, capdata[6] = {};
  CHECK(capget, CALL(capget, caps, capdata) == 0);
  CHECK(capset, CALL(capset, caps, capdata) == 0);
  unsigned cpu = UINT32_MAX, node = UINT32_MAX;
  CHECK(getcpu, CALL(getcpu, &cpu, &node, NULL) == 0 && cpu < UINT32_MAX);
  unsigned char random[8];
  CHECK(getrandom, CALL(getrandom, random, sizeof(random), 0) == sizeof(random));
  const long io_priority = CALL(ioprio_get, 1, 0);
  CHECK(ioprio_get, io_priority >= 0);
  CHECK(ioprio_set, CALL(ioprio_set, 1, 0, io_priority) == 0);
  uint32_t cpu_set[128];
  const long bytes = CALL(sched_getaffinity, 0, sizeof(cpu_set), cpu_set);
  CHECK(sched_getaffinity, bytes > 0 && !(bytes & 3));
  if (bytes > 0) CHECK(sched_setaffinity, CALL(sched_setaffinity, 0, bytes, cpu_set) == 0);
  int param = -1;
  CHECK(sched_getparam, CALL(sched_getparam, 0, &param) == 0 && param == 0);
  CHECK(sched_setparam, CALL(sched_setparam, 0, &param) == 0);
  const int policy = CALL(sched_getscheduler, 0);
  CHECK(sched_getscheduler, policy >= 0);
  CHECK(sched_setscheduler, CALL(sched_setscheduler, 0, policy, &param) == 0);
  CHECK(sched_yield, CALL(sched_yield) == 0);
  CHECK(sched_get_priority_max, CALL(sched_get_priority_max, 0) == 0);
  CHECK(sched_get_priority_min, CALL(sched_get_priority_min, 0) == 0);
  uint32_t attr[16] = {};
  CHECK(sched_getattr, CALL(sched_getattr, 0, attr, sizeof(attr), 0) == 0 && attr[0] >= 48);
  ERROR(sched_setattr, EFAULT, 0, bad, 0);
  ERROR(mlockall, EINVAL, 0);
  CHECK(munlockall, CALL(munlockall) == 0);
  result = CALL(kcmp, self, self, 0, 0, 0);
  CHECK(kcmp, result == 0 || (result == -1 && errno == EPERM));
  int pidfd = CALL(pidfd_open, self, 0);
  optional("pidfd_open", pidfd, pidfd >= 0);
  if (pidfd >= 0) {
    CHECK(pidfd_send_signal, CALL(pidfd_send_signal, pidfd, 0, NULL, 0) == 0);
    result = CALL(pidfd_getfd, pidfd, INT_MAX, 0);
    optional("pidfd_getfd", result, result == -1 && (errno == EBADF || errno == EPERM));
    close(pidfd);
  }
  uint64_t clone_args[11] = {0, 0, 0, 0, SIGCHLD};
  result = CALL(clone3, clone_args, sizeof(clone_args));
  if (result == 0) CALL(exit_group, 42);
  optional("clone3", result, wait_status(result, 42));
  if (result > 0) ERROR(clone3, EFAULT, bad, 64);
  long child = CALL(fork);
  if (child == 0) {
    const long sid = CALL(setsid);
    const long pgid = CALL(setpgid, 0, 0);
    const int okay = sid == CALL(getpid) && pgid == -1 && errno == EPERM;
    CALL(exit, okay ? 42 : 1);
  }
  CHECK(setsid_setpgid, wait_status(child, 42));
  // The child exits directly from the asm. It never writes to the parent's stack.
  asm volatile("int $0x80\n\t"
               "test %%eax, %%eax\n\t"
               "jnz 1f\n\t"
               "mov %[exit], %%eax\n\t"
               "mov $42, %%ebx\n\t"
               "int $0x80\n"
               "1:" : "=a"(child) : "0"(__NR_vfork), [exit] "i"(__NR_exit) : "ebx", "cc", "memory");
  CHECK(vfork, wait_status(child, 42));
  ERROR(set_thread_area, EFAULT, bad);
  ERROR(set_robust_list, EINVAL, NULL, 0);
  CHECK(set_tid_address, CALL(set_tid_address, NULL) == self);
  result = CALL(rseq, NULL, 0, UINT32_MAX, 0);
  optional("rseq", result, result == -1 && errno == EINVAL);
}

static volatile sig_atomic_t simple_seen, info_seen, alt_seen, fault_seen;
static uintptr_t alt_base;
static size_t alt_size;

static void simple_handler(int signal) {
  simple_seen += signal == SIGUSR1;
}

static void info_handler(int signal, siginfo_t *info, void *raw_context) {
  char local;
  ucontext_t *context = raw_context;
  if (signal == SIGUSR2 && info->si_signo == SIGUSR2 && info->si_code == SI_TKILL &&
      context->uc_mcontext.gregs[REG_EIP] && (context->uc_mcontext.gregs[REG_CS] & 0xffff) == 0x23)
    ++info_seen;
  if ((uintptr_t)&local - alt_base < alt_size) ++alt_seen;
  if (signal == SIGUSR2) raise(SIGUSR1);
}

static void fault_handler(int signal, siginfo_t *info, void *raw_context) {
  ucontext_t *context = raw_context;
  if (signal == SIGSEGV && info->si_signo == SIGSEGV && info->si_code == SEGV_MAPERR && info->si_addr == bad)
    ++fault_seen;
  // Skip the two-byte mov (%eax),%eax below.
  context->uc_mcontext.gregs[REG_EIP] += 2;
}

static void compat_signals(void) {
  struct sigaction action = {.sa_handler = simple_handler};
  sigemptyset(&action.sa_mask);
  CHECK(legacy_glibc_restorer, sigaction(SIGUSR1, &action, NULL) == 0 && raise(SIGUSR1) == 0 && simple_seen == 1);
  action.sa_sigaction = info_handler;
  action.sa_flags = SA_SIGINFO;
  CHECK(rt_glibc_restorer, sigaction(SIGUSR2, &action, NULL) == 0 && raise(SIGUSR2) == 0 && info_seen == 1 && simple_seen == 2);

  alt_size = 64 * 1024;
  void *stack = mmap(NULL, alt_size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  CHECK(altstack_mapping, stack != MAP_FAILED);
  if (stack != MAP_FAILED) {
    alt_base = (uintptr_t)stack;
    stack_t alternate = {.ss_sp = stack, .ss_size = alt_size};
    struct __attribute__((packed)) {
      uintptr_t handler;
      uint32_t flags, restorer;
      uint64_t mask;
    } raw = {(uintptr_t)info_handler, SA_SIGINFO | SA_ONSTACK, 0, 0};
    long installed;
    asm volatile("int $0x80" : "=a"(installed) : "0"(__NR_rt_sigaction), "b"(SIGUSR2), "c"(&raw), "d"(0), "S"(8)
                 : "cc", "memory");
    CHECK(rt_vdso_restorer_and_nested_altstack, sigaltstack(&alternate, NULL) == 0 && installed == 0 &&
          raise(SIGUSR2) == 0 && info_seen == 2 && alt_seen == 1 && simple_seen == 3);
    alternate.ss_flags = SS_DISABLE;
    CHECK(disable_altstack, sigaltstack(&alternate, NULL) == 0);
    munmap(stack, alt_size);
  }

  action.sa_sigaction = fault_handler;
  CHECK(install_fault_handler, sigaction(SIGSEGV, &action, NULL) == 0);
  asm volatile("mov (%%eax), %%eax" : : "a"(bad) : "memory");
  CHECK(fault_siginfo, fault_seen == 1);
}

static void compat_signal_syscalls(void) {
  const uint32_t mask = UINT32_C(1) << (SIGUSR1 - 1);
  uint32_t previous = 0, pending = 0;
  CHECK(old_sigprocmask, CALL(sigprocmask, SIG_BLOCK, &mask, &previous) == 0);
  siginfo_t info = {.si_signo = SIGUSR1, .si_code = SI_QUEUE, .si_pid = getpid(), .si_uid = getuid()};
  info.si_value.sival_int = 42;
  CHECK(queue_signal, CALL(rt_sigqueueinfo, getpid(), SIGUSR1, &info) == 0);
  CHECK(old_sigpending, CALL(sigpending, &pending) == 0 && (pending & mask));
  const uint64_t set = mask;
  struct time32 timeout = {0, 0};
  memset(&info, 0, sizeof(info));
  CHECK(timed_wait_signal, CALL(rt_sigtimedwait, &set, &info, &timeout, sizeof(set)) == SIGUSR1 &&
        info.si_signo == SIGUSR1 && info.si_code == SI_QUEUE && info.si_value.sival_int == 42);
  const int pidfd = CALL(pidfd_open, getpid(), 0);
  CHECK(signal_pidfd_open, pidfd >= 0);
  if (pidfd >= 0) {
    info.si_value.sival_int = 73;
    const struct time64 timeout64 = {0, 0};
    CHECK(pidfd_signal_and_time64_wait, CALL(pidfd_send_signal, pidfd, SIGUSR1, &info, 0) == 0 &&
          CALL(rt_sigtimedwait_time64, &set, &info, &timeout64, sizeof(set)) == SIGUSR1 &&
          info.si_code == SI_QUEUE && info.si_value.sival_int == 73);
    close(pidfd);
  }
  sigset_t readers;
  sigemptyset(&readers);
  sigaddset(&readers, SIGUSR1);
  const int fd = signalfd(-1, &readers, SFD_NONBLOCK | SFD_CLOEXEC);
  CHECK(signalfd, fd >= 0);
  if (fd >= 0) {
    struct signalfd_siginfo queued = {0};
    CHECK(signalfd_info, raise(SIGUSR1) == 0 && read(fd, &queued, sizeof(queued)) == sizeof(queued) &&
          queued.ssi_signo == SIGUSR1 && queued.ssi_code == SI_TKILL);
    close(fd);
  }
  CHECK(restore_old_mask, CALL(sigprocmask, SIG_SETMASK, &previous, NULL) == 0);

  const pid_t child = fork();
  if (child == 0) {
    raise(SIGTERM);
    _exit(1);
  }
  siginfo_t exited = {0};
  CHECK(fatal_signal_and_waitid, child > 0 && waitid(P_PID, child, &exited, WEXITED) == 0 &&
        exited.si_signo == SIGCHLD && exited.si_code == CLD_KILLED && exited.si_status == SIGTERM);
}

static void compat_sockets(void) {
  const int file = open("/dev/null", O_RDONLY);
  CHECK(scm_rights_source, file >= 0);
  if (file < 0) return;
  for (int direct = 0; direct < 2; ++direct) {
    int pair[2];
    const unsigned long args[] = {AF_UNIX, SOCK_DGRAM, 0, (uintptr_t)pair};
    const long made = direct ? CALL(socketpair, AF_UNIX, SOCK_DGRAM, 0, pair) : CALL(socketcall, 8, args);
    check(direct ? "direct socketpair" : "socketcall socketpair", made == 0);
    if (made) continue;
    struct time32 timeo = {0, 15000}, actual = {0, 0};
    socklen_t len = sizeof(actual);
    CHECK(compat_socket_timeout, CALL(setsockopt, pair[0], SOL_SOCKET, 20, &timeo, sizeof(timeo)) == 0 &&
          CALL(getsockopt, pair[0], SOL_SOCKET, 20, &actual, &len) == 0 && len == sizeof(actual) &&
          actual.sec == 0 && actual.sub >= timeo.sub);
    const int enabled = 1;
    CHECK(pass_credentials, setsockopt(pair[1], SOL_SOCKET, SO_PASSCRED, &enabled, sizeof(enabled)) == 0);
    char byte = 'm';
    struct iovec iov = {&byte, 1};
    union { struct cmsghdr align; unsigned char data[CMSG_SPACE(sizeof(int)) + CMSG_SPACE(sizeof(struct ucred))]; } control = {0};
    struct msghdr message = {.msg_iov = &iov, .msg_iovlen = 1, .msg_control = control.data,
                             .msg_controllen = sizeof(control.data)};
    struct cmsghdr *cmsg = CMSG_FIRSTHDR(&message);
    cmsg->cmsg_len = CMSG_LEN(sizeof(file));
    cmsg->cmsg_level = SOL_SOCKET;
    cmsg->cmsg_type = SCM_RIGHTS;
    memcpy(CMSG_DATA(cmsg), &file, sizeof(file));
    cmsg = CMSG_NXTHDR(&message, cmsg);
    const struct ucred credentials = {getpid(), getuid(), getgid()};
    cmsg->cmsg_len = CMSG_LEN(sizeof(credentials));
    cmsg->cmsg_level = SOL_SOCKET;
    cmsg->cmsg_type = SCM_CREDENTIALS;
    memcpy(CMSG_DATA(cmsg), &credentials, sizeof(credentials));
    const unsigned long send_args[] = {pair[0], (uintptr_t)&message, 0};
    const unsigned long recv_args[] = {pair[1], (uintptr_t)&message, MSG_DONTWAIT};
    const long sent = direct ? CALL(sendmsg, pair[0], &message, 0) : CALL(socketcall, 16, send_args);
    byte = 0;
    memset(control.data, 0, sizeof(control.data));
    const long received = direct ? CALL(recvmsg, pair[1], &message, MSG_DONTWAIT) : CALL(socketcall, 17, recv_args);
    int descriptor = -1;
    struct ucred peer = {0};
    if (received == 1) {
      for (cmsg = CMSG_FIRSTHDR(&message); cmsg; cmsg = CMSG_NXTHDR(&message, cmsg)) {
        if (cmsg->cmsg_level != SOL_SOCKET) continue;
        if (cmsg->cmsg_type == SCM_RIGHTS && cmsg->cmsg_len == CMSG_LEN(sizeof(descriptor)))
          memcpy(&descriptor, CMSG_DATA(cmsg), sizeof(descriptor));
        if (cmsg->cmsg_type == SCM_CREDENTIALS && cmsg->cmsg_len == CMSG_LEN(sizeof(peer)))
          memcpy(&peer, CMSG_DATA(cmsg), sizeof(peer));
      }
    }
    CHECK(scm_credentials, peer.pid == credentials.pid && peer.uid == credentials.uid && peer.gid == credentials.gid);
    CHECK(scm_rights, sent == 1 && byte == 'm' && descriptor >= 0 && fcntl(descriptor, F_GETFD) >= 0);
    if (descriptor >= 0) close(descriptor);

    struct mmsghdr batch = {.msg_hdr = {.msg_iov = &iov, .msg_iovlen = 1}};
    const long batch_sent = CALL(sendmmsg, pair[0], &batch, 1, 0);
    byte = 0;
    CHECK(mmsghdr32, batch_sent == 1 && batch.msg_len == 1 &&
          CALL(recvmmsg, pair[1], &batch, 1, MSG_DONTWAIT, NULL) == 1 && batch.msg_len == 1 && byte == 'm');
    close(pair[0]);
    close(pair[1]);
  }
  close(file);
}

static void compat_ipc(void) {
  for (int direct = 0; direct < 2; ++direct) {
    const int sem = direct ? CALL(semget, IPC_PRIVATE, 1, 0600) : CALL(ipc, 2, IPC_PRIVATE, 1, 0600, 0, 0);
    CHECK(semget, sem >= 0);
    if (sem >= 0) {
      struct sembuf op = {0, 1, 0};
      struct time64 timeout = {1, 0};
      CHECK(semop, (direct ? CALL(semtimedop_time64, sem, &op, 1, &timeout) : CALL(ipc, 1, sem, 1, 0, &op, 0)) == 0);
      unsigned char data[64];
      uintptr_t argument = (uintptr_t)data;
      CHECK(semctl_stat, (direct ? CALL(semctl, sem, 0, IPC_STAT, data) : CALL(ipc, 3, sem, 0, IPC_STAT | 0x100, &argument, 0)) == 0);
      if (!direct) {
        memset(data, 0xff, sizeof(data));
        CHECK(semctl_legacy_layout, CALL(ipc, 3, sem, 0, IPC_STAT, &argument, 0) == 0 && data[40] == 1 && data[44] == 0xff);
      }
      CHECK(semctl_remove, (direct ? CALL(semctl, sem, 0, IPC_RMID, 0) : CALL(ipc, 3, sem, 0, IPC_RMID, &argument, 0)) == 0);
    }
    const int msg = direct ? CALL(msgget, IPC_PRIVATE, 0600) : CALL(ipc, 13, IPC_PRIVATE, 0600, 0, 0, 0);
    CHECK(msgget, msg >= 0);
    if (msg >= 0) {
      struct { long type; char data[4]; } message = {7, "abc"};
      CHECK(msgsnd, (direct ? CALL(msgsnd, msg, &message, sizeof(message.data), 0) :
                              CALL(ipc, 11, msg, sizeof(message.data), 0, &message, 0)) == 0);
      memset(&message, 0, sizeof(message));
      const uintptr_t kludge[] = {(uintptr_t)&message, 7};
      CHECK(msgrcv, (direct ? CALL(msgrcv, msg, &message, sizeof(message.data), 7, IPC_NOWAIT) :
                              CALL(ipc, 12, msg, sizeof(message.data), IPC_NOWAIT, kludge, 0)) == sizeof(message.data) &&
            message.type == 7 && strcmp(message.data, "abc") == 0);
      unsigned char data[88];
      CHECK(msgctl_stat, (direct ? CALL(msgctl, msg, IPC_STAT, data) : CALL(ipc, 14, msg, IPC_STAT | 0x100, 0, data, 0)) == 0);
      if (!direct) {
        memset(data, 0xff, sizeof(data));
        CHECK(msgctl_legacy_layout, CALL(ipc, 14, msg, IPC_STAT, 0, data, 0) == 0 && data[46] == 0 && data[56] == 0xff);
      }
      CHECK(msgctl_remove, (direct ? CALL(msgctl, msg, IPC_RMID, 0) : CALL(ipc, 14, msg, IPC_RMID, 0, 0, 0)) == 0);
    }
    const int shm = direct ? CALL(shmget, IPC_PRIVATE, 4096, 0600) : CALL(ipc, 23, IPC_PRIVATE, 4096, 0600, 0, 0);
    CHECK(shmget, shm >= 0);
    if (shm >= 0) {
      uintptr_t ptr = 0;
      const long result = direct ? CALL(shmat, shm, 0, 0) : CALL(ipc, 21, shm, 0, &ptr, 0, 0);
      if (direct) ptr = result;
      CHECK(shmat, ptr && (direct ? result != -1 : result == 0));
      if (ptr && result != -1) {
        *(volatile char *)ptr = 's';
        CHECK(shmdt, (direct ? CALL(shmdt, ptr) : CALL(ipc, 22, 0, 0, 0, ptr, 0)) == 0);
      }
      unsigned char data[84];
      CHECK(shmctl_stat, (direct ? CALL(shmctl, shm, IPC_STAT, data) : CALL(ipc, 24, shm, IPC_STAT | 0x100, 0, data, 0)) == 0);
      if (!direct) {
        memset(data, 0xff, sizeof(data));
        CHECK(shmctl_legacy_layout, CALL(ipc, 24, shm, IPC_STAT, 0, data, 0) == 0 && data[17] == 16 && data[48] == 0xff);
      }
      CHECK(shmctl_remove, (direct ? CALL(shmctl, shm, IPC_RMID, 0) : CALL(ipc, 24, shm, IPC_RMID, 0, 0, 0)) == 0);
    }
  }

  char name[64];
  snprintf(name, sizeof(name), "/fex32-%ld", (long)getpid());
  struct mq_attr attr = {.mq_maxmsg = 2, .mq_msgsize = 8};
  mqd_t mq = mq_open(name, O_CREAT | O_EXCL | O_RDWR | O_NONBLOCK, 0600, &attr);
  CHECK(mq_open, mq != (mqd_t)-1);
  if (mq != (mqd_t)-1) {
    char text[8];
    unsigned priority = 0;
    CHECK(mq_attributes, mq_getattr(mq, &attr) == 0 && attr.mq_maxmsg == 2 && attr.mq_msgsize == 8);
    CHECK(mq_send_receive, mq_send(mq, "ok", 3, 5) == 0 &&
          mq_receive(mq, text, sizeof(text), &priority) == 3 && priority == 5 && strcmp(text, "ok") == 0);
    CHECK(mq_time64, CALL(mq_timedsend_time64, mq, "wide", 5, 6, NULL) == 0 &&
          CALL(mq_timedreceive_time64, mq, text, sizeof(text), &priority, NULL) == 5 && priority == 6 &&
          strcmp(text, "wide") == 0);
    CHECK(mq_unlink, mq_unlink(name) == 0);
    mq_close(mq);
  }
}

static _Thread_local volatile int tls_value;
static pthread_mutex_t robust_mutex;
static int futex_word, futex_destination;
static atomic_int futex_ready;

static void *worker(void *raw) {
  tls_value = 42;
  if (pthread_mutex_lock(&robust_mutex)) return NULL;
  atomic_store(&futex_ready, 1);
  struct time32 timeout = {10, 0};
  const long result = CALL(futex, &futex_word, FUTEX_WAIT_PRIVATE, 0, &timeout, 0, 0);
  return result == 0 && tls_value == 42 ? raw : NULL;
}

static void compat_threads(void) {
  int probe = 0;
  struct time32 timeout = {0, 1000000};
  ERROR(futex, ETIMEDOUT, &probe, FUTEX_WAIT_PRIVATE, 0, &timeout, 0, 0);
  void *head = NULL;
  unsigned length = 0;
  CHECK(robust_list32, CALL(get_robust_list, 0, &head, &length) == 0 && head && length == 12);
  pthread_mutexattr_t attr;
  if (pthread_mutexattr_init(&attr)) {
    check("pthread mutex attributes", 0);
    return;
  }
  const int initialized = pthread_mutexattr_setrobust(&attr, PTHREAD_MUTEX_ROBUST) == 0 &&
                          pthread_mutex_init(&robust_mutex, &attr) == 0;
  pthread_mutexattr_destroy(&attr);
  CHECK(robust_mutex_init, initialized);
  if (!initialized) return;
  pthread_t thread;
  tls_value = 11;
  const int started = pthread_create(&thread, NULL, worker, &probe) == 0;
  CHECK(clone_settls, started);
  if (started) {
    struct timespec delay = {0, 1000000};
    int moved = 0;
    for (int n = 0; n < 5000 && !moved; ++n) {
      if (atomic_load(&futex_ready))
        moved = CALL(futex, &futex_word, FUTEX_REQUEUE_PRIVATE, 0, 1, &futex_destination, 0) == 1;
      if (!moved) nanosleep(&delay, NULL);
    }
    CHECK(futex_requeue, moved);
    CHECK(futex_wake, CALL(futex, &futex_destination, FUTEX_WAKE_PRIVATE, 1, 0, 0, 0) == 1);
    void *result = NULL;
    CHECK(pthread_join_tls, pthread_join(thread, &result) == 0 && result == &probe && tls_value == 11);
    const int lock = pthread_mutex_lock(&robust_mutex);
    CHECK(robust_owner_death, lock == EOWNERDEAD);
    if (lock == EOWNERDEAD) pthread_mutex_consistent(&robust_mutex);
    if (lock == 0 || lock == EOWNERDEAD) pthread_mutex_unlock(&robust_mutex);
  }
  pthread_mutex_destroy(&robust_mutex);
}

static struct user_desc data_descriptor(unsigned entry, const void *base) {
  return (struct user_desc){.entry_number = entry, .base_addr = (uintptr_t)base,
                            .limit = 0xfffff, .seg_32bit = 1, .limit_in_pages = 1, .useable = 1};
}

static unsigned gs_word(unsigned entry) {
  const unsigned short selector = (entry << 3) | 3;
  unsigned short loaded;
  unsigned word;
  // No C calls while GS points at the fixture instead of glibc's TLS.
  asm volatile("push %%gs; mov %2, %%gs; push %%gs; pop %%gs; mov %%gs, %0; "
               "mov %%gs:0, %1; pop %%gs"
               : "=&r"(loaded), "=r"(word) : "r"(selector) : "memory");
  return loaded == selector ? word : 0;
}

static unsigned ldt_word(unsigned entry) {
  const unsigned short selector = (entry << 3) | 7;
  unsigned short loaded;
  unsigned word;
  asm volatile("push %%fs; mov %2, %%fs; push %%fs; pop %%fs; mov %%fs, %0; "
               "mov %%fs:0, %1; pop %%fs"
               : "=&r"(loaded), "=r"(word) : "r"(selector) : "memory");
  return loaded == selector ? word : 0;
}

struct descriptor_thread {
  struct user_desc desc;
  unsigned value;
  atomic_int ready, start;
};

static void *descriptor_worker(void *arg) {
  struct descriptor_thread *worker = arg;
  worker->desc.base_addr = (uintptr_t)&worker->value;
  const int installed = CALL(set_thread_area, &worker->desc) == 0;
  atomic_store(&worker->ready, 1);
  while (!atomic_load(&worker->start)) sched_yield();
  if (!installed) return NULL;
  for (int i = 0; i < 64; ++i) {
    if (gs_word(worker->desc.entry_number) != worker->value) return NULL;
  }
  return arg;
}

static void compat_descriptors(const char *self) {
  unsigned short cs, ds, gs;
  asm volatile("mov %%cs, %0; mov %%ds, %1; mov %%gs, %2" : "=r"(cs), "=r"(ds), "=r"(gs));
  CHECK(i386_selectors, cs == 0x23 && ds == 0x2b && gs >= 0x63 && gs <= 0x73 && (gs & 7) == 3);
  unsigned value = 0x1234;
  struct user_desc local = data_descriptor(-1, &value);
  const int installed = CALL(set_thread_area, &local) == 0;
  CHECK(set_thread_area_allocate, installed && local.entry_number == ((gs >> 3) == 12 ? 13u : 12u));
  if (installed) {
    struct user_desc fetched = {.entry_number = local.entry_number};
    CHECK(get_thread_area, CALL(get_thread_area, &fetched) == 0 && !memcmp(&local, &fetched, sizeof(local)));
    unsigned replacement = 0x3210, refreshed;
    unsigned short saved_fs;
    const unsigned short selector = (local.entry_number << 3) | 3;
    asm volatile("mov %%fs, %0; mov %1, %%fs" : "=&r"(saved_fs) : "r"(selector) : "memory");
    struct user_desc update = data_descriptor(local.entry_number, &replacement);
    const int updated = CALL(set_thread_area, &update) == 0;
    asm volatile("mov %%fs:0, %0; mov %1, %%fs" : "=&r"(refreshed) : "r"(saved_fs) : "memory");
    const int restored = CALL(set_thread_area, &local) == 0;
    CHECK(set_thread_area_refreshes_loaded_fs, updated && refreshed == replacement && restored);
    struct descriptor_thread worker = {.desc = local, .value = 0xabcd};
    pthread_t thread;
    const int started = pthread_create(&thread, NULL, descriptor_worker, &worker) == 0;
    CHECK(descriptor_thread_create, started);
    if (started) {
      while (!atomic_load(&worker.ready)) sched_yield();
      atomic_store(&worker.start, 1);
      int own_value = 1;
      for (int i = 0; i < 64; ++i) own_value &= gs_word(local.entry_number) == value;
      void *result = NULL;
      CHECK(thread_local_gdt, pthread_join(thread, &result) == 0 && result == &worker && own_value);
    }
    struct user_desc extra = data_descriptor(-1, &value);
    const int full = CALL(set_thread_area, &extra) == 0;
    CHECK(all_tls_entries_allocated, full && extra.entry_number >= 12 && extra.entry_number <= 14 &&
          extra.entry_number != local.entry_number && extra.entry_number != (unsigned)(gs >> 3));
    if (full) {
      struct user_desc excess = data_descriptor(-1, &value);
      ERROR(set_thread_area, ESRCH, &excess);
      struct user_desc empty = {.entry_number = extra.entry_number};
      CHECK(clear_tls, CALL(set_thread_area, &empty) == 0 &&
            CALL(get_thread_area, &empty) == 0 && empty.seg_not_present && empty.read_exec_only);
    }
  }
  struct user_desc invalid = data_descriptor(15, &value);
  ERROR(set_thread_area, EINVAL, &invalid);
  ERROR(get_thread_area, EINVAL, &invalid);
  CHECK(compat_arch_get_cpuid, CALL(arch_prctl, ARCH_GET_CPUID, 0) == 1);
  ERROR(arch_prctl, EINVAL, ARCH_GET_FS, &value);

  unsigned char raw[160];
  CHECK(empty_ldt_read, CALL(modify_ldt, 0, raw, sizeof(raw)) == 0);
  memset(raw, 0xff, sizeof(raw));
  const uint8_t zeros[128] = {0};
  CHECK(default_ldt_read, CALL(modify_ldt, 2, raw, sizeof(raw)) == 128 &&
        !memcmp(raw, zeros, sizeof(zeros)) && raw[128] == 0xff);
  // No null-selector case: in 32-bit code an access through a null %fs is a general protection fault (SIGSEGV) on Linux.

  const unsigned entry = 1;
  struct user_desc desc = data_descriptor(entry, &value);
  ERROR(modify_ldt, EINVAL, 0x11, &desc, sizeof(desc) - 1);
  CHECK(ldt_write_old, CALL(modify_ldt, 1, &desc, sizeof(desc)) == 0 &&
        CALL(modify_ldt, 0, raw, 16) == 16 && !(raw[14] & 0x10));
  const int ldt_installed = CALL(modify_ldt, 0x11, &desc, sizeof(desc)) == 0;
  CHECK(ldt_write, ldt_installed);
  if (!ldt_installed) return;
  CHECK(ldt_fs_word, ldt_word(entry) == value);
  memset(raw, 0xff, sizeof(raw));
  CHECK(ldt_read_short, CALL(modify_ldt, 0, raw, 9) == 9 && raw[9] == 0xff);
  CHECK(ldt_read_padding, CALL(modify_ldt, 0, raw, sizeof(raw)) == sizeof(raw) &&
        (raw[14] & 0x10) && !memcmp(raw + 16, zeros, sizeof(zeros)));
  long child = fork();
  if (!child) {
    struct user_desc inherited = {.entry_number = local.entry_number};
    const int tls = installed && CALL(get_thread_area, &inherited) == 0 &&
                    inherited.base_addr == (uintptr_t)&value && gs_word(local.entry_number) == value;
    struct user_desc clear = {.entry_number = entry};
    const int ldt = ldt_word(entry) == value && CALL(modify_ldt, 1, &clear, sizeof(clear)) == 0;
    _exit(tls && ldt ? 42 : 1);
  }
  CHECK(fork_copies_tls_and_ldt, wait_status(child, 42) && ldt_word(entry) == value);
  child = fork();
  if (!child) {
    execl(self, self, "--descriptor-exec", (char *)NULL);
    _exit(1);
  }
  CHECK(exec_clears_ldt_and_tls, wait_status(child, 42));
}

static uintptr_t vdso_symbol(uintptr_t image, const char *name) {
  if (!image) return 0;
  const Elf32_Ehdr *header = (const void *)image;
  const Elf32_Phdr *programs = (const void *)(image + header->e_phoff);
  const Elf32_Dyn *dynamic = NULL;
  for (size_t i = 0; i < header->e_phnum; ++i) {
    if (programs[i].p_type == PT_DYNAMIC) dynamic = (const void *)(image + programs[i].p_vaddr);
  }
  if (!dynamic) return 0;
  const uint32_t *hash = NULL;
  const char *strings = NULL;
  const Elf32_Sym *symbols = NULL;
  for (; dynamic->d_tag != DT_NULL; ++dynamic) {
    const void *entry = (const void *)(image + dynamic->d_un.d_ptr);
    if (dynamic->d_tag == DT_HASH) hash = entry;
    if (dynamic->d_tag == DT_STRTAB) strings = entry;
    if (dynamic->d_tag == DT_SYMTAB) symbols = entry;
  }
  if (!hash || !strings || !symbols) return 0;
  for (uint32_t i = 1; i < hash[1]; ++i) {
    if (symbols[i].st_shndx != SHN_UNDEF && strcmp(strings + symbols[i].st_name, name) == 0)
      return image + symbols[i].st_value;
  }
  return 0;
}

static void compat_vdso_pty(void) {
  const uintptr_t sysinfo = getauxval(AT_SYSINFO);
  const uintptr_t ehdr = getauxval(AT_SYSINFO_EHDR);
  CHECK(vdso_auxv, sysinfo && ehdr);
  if (sysinfo) {
    int result;
    asm volatile("call *%1" : "=a"(result) : "r"(sysinfo), "0"(__NR_getpid) : "cc", "memory");
    CHECK(vsyscall_getpid, result == getpid());
  }
  int (*vdso_clock)(int, struct time32 *) = (void *)vdso_symbol(ehdr, "__vdso_clock_gettime");
  CHECK(vdso_clock_symbol, vdso_clock != NULL);
  struct time32 vdso_time, before, after;
  int okay = 0;
  for (int attempt = 0; vdso_clock && attempt < 8 && !okay; ++attempt) {
    if (CALL(clock_gettime, CLOCK_MONOTONIC, &before) || vdso_clock(CLOCK_MONOTONIC, &vdso_time) ||
        CALL(clock_gettime, CLOCK_MONOTONIC, &after)) break;
    const int64_t ns = (int64_t)vdso_time.sec * 1000000000 + vdso_time.sub;
    okay = llabs(ns - ((int64_t)before.sec * 1000000000 + before.sub)) <= 1000000 &&
           llabs(ns - ((int64_t)after.sec * 1000000000 + after.sub)) <= 1000000;
  }
  CHECK(vdso_clock_agrees, okay);
  int master = posix_openpt(O_RDWR | O_NOCTTY);
  CHECK(pty_open, master >= 0);
  if (master >= 0) {
    unsigned number = UINT_MAX;
    CHECK(pty_ioctl, ioctl(master, TIOCGPTN, &number) == 0 && number != UINT_MAX);
    close(master);
  }
}

// Calls routed to the x86-64 handlers that read the 32-bit layout of their structures (node masks of 32-bit longs,
// arrays of 32-bit pointers, struct compat_iovec, struct compat_sock_fprog), the old stat and ustat structures, and
// the machine-wide calls both ABIs refuse alike.
static void compat_routed(void) {
  CHECK(acct, CALL(acct, NULL) == -1 && errno == EPERM);
  // sigaltstack modes: SS_ONSTACK (restoring a stack_t saved on the alternate stack) is taken as 0, and SS_DISABLE may
  // carry SS_AUTODISARM; any other mode is EINVAL.
  static char alt_memory[65536];
  stack_t alt = {.ss_sp = alt_memory, .ss_size = sizeof(alt_memory), .ss_flags = SS_ONSTACK}, got = {0};
  CHECK(sigaltstack_onstack_mode, sigaltstack(&alt, NULL) == 0 && sigaltstack(NULL, &got) == 0 && got.ss_flags == 0 &&
                                  got.ss_sp == alt_memory);
  alt.ss_flags = SS_DISABLE | SS_AUTODISARM;
  CHECK(sigaltstack_disable_autodisarm, sigaltstack(&alt, NULL) == 0 && sigaltstack(NULL, &got) == 0 &&
                                        (got.ss_flags & SS_DISABLE));
  alt.ss_flags = 4;
  CHECK(sigaltstack_bad_mode, sigaltstack(&alt, NULL) == -1 && errno == EINVAL);
  CHECK(vhangup, CALL(vhangup) == -1 && errno == EPERM);
  CHECK(swapoff, CALL(swapoff, "/") == -1 && errno == EPERM);
  CHECK(finit_module, CALL(finit_module, -1, "", 0) == -1 && errno == EPERM);
  CHECK(ustat, CALL(ustat, 0xffffu, (void *)&(char[32]){0}) == -1 && errno == EINVAL);

  // oldstat: 16-bit inode and link fields, EOVERFLOW when the inode does not fit.
  struct old_stat32 { uint16_t dev, ino, mode, nlink, uid, gid, rdev; uint32_t size, atime, mtime, ctime; } old;
  // The reference is stat64: a plain 32-bit stat is EOVERFLOW itself for an inode over 32 bits (the SD inode store).
  struct stat64 wide;
  memset(&old, 0xa5, sizeof(old));
  errno = 0;
  const char *file = "/proc/self/exe";
  const long old_result = syscall(18, file, &old);
  const int old_errno = errno;
  CHECK(oldstat, stat64(file, &wide) == 0 && (old_result == 0 ? (S_ISREG(old.mode) && old.size == (uint32_t)wide.st_size &&
                                                               old.ino == (uint16_t)wide.st_ino)
                                                            : old_errno == EOVERFLOW && wide.st_ino > UINT16_MAX));
  errno = 0;
  const long dir_result = syscall(84, "/", &old);
  CHECK(oldlstat, dir_result == 0 ? S_ISDIR(old.mode) : errno == EOVERFLOW);

  // NUMA policy with masks of 32-bit longs. set_mempolicy reads one 32-bit word for maxnode 33; get_mempolicy clears
  // ALIGN(maxnode - 1, 64) bits, two 32-bit words, as copy_nodes_to_user does for i386 callers too.
  uint32_t mask[2] = {0xaaaaaaaau, 0xbbbbbbbbu};
  int mode = -1;
  errno = 0;
  CHECK(get_mempolicy, CALL(get_mempolicy, &mode, mask, 33, 0, 0) == 0 && mode == 0 && mask[0] == 0 && mask[1] == 0);
  uint32_t bind[2] = {1, 0xffffffffu}; // the second word is past maxnode and is not read
  CHECK(set_mempolicy, CALL(set_mempolicy, 2, bind, 33) == 0);
  mask[0] = 0, mask[1] = 0xbbbbbbbbu;
  CHECK(get_mempolicy_bind, CALL(get_mempolicy, &mode, mask, 33, 0, 0) == 0 && mode == 2 && mask[0] == 1 && mask[1] == 0);
  CHECK(set_mempolicy_default, CALL(set_mempolicy, 0, NULL, 0) == 0);
  char *page = mmap(NULL, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  page[0] = 1;
  CHECK(mbind, CALL(mbind, page, 4096, 0, NULL, 0, 0) == 0);
  void *pages[2] = {page, (void *)0x5a5a5000};
  int status[2] = {-1, -1};
  CHECK(move_pages, CALL(move_pages, 0, 1, pages, NULL, status, 0) == 0 && status[0] == 0 && status[1] == -1);

  // process_madvise with a struct compat_iovec.
  const int pidfd = CALL(pidfd_open, getpid(), 0);
  struct vector32 advice = {page, 4096};
  CHECK(process_madvise, pidfd >= 0 && CALL(process_madvise, pidfd, &advice, 1, MADV_COLD, 0) == 4096);
  close(pidfd);
  munmap(page, 4096);

  // seccomp with a struct compat_sock_fprog: the filter sees the i386 number of getppid (64).
  const pid_t child = fork();
  if (child == 0) {
    struct sock_filter program[] = {
      BPF_STMT(BPF_LD | BPF_W | BPF_ABS, offsetof(struct seccomp_data, nr)),
      BPF_JUMP(BPF_JMP | BPF_JEQ | BPF_K, 64, 0, 1),
      BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ERRNO | 77),
      BPF_STMT(BPF_RET | BPF_K, SECCOMP_RET_ALLOW),
    };
    struct sock_fprog filter = {sizeof(program) / sizeof(program[0]), program};
    if (prctl(PR_SET_NO_NEW_PRIVS, 1, 0, 0, 0) || CALL(seccomp, SECCOMP_SET_MODE_FILTER, 0, &filter)) _exit(1);
    _exit(syscall(64) == -1 && errno == 77 && getpid() > 0 ? 42 : 2);
  }
  int wait_status = 0;
  CHECK(seccomp_filter, child > 0 && waitpid(child, &wait_status, 0) == child && WIFEXITED(wait_status) &&
                        WEXITSTATUS(wait_status) == 42);
}

int main(int argc, char **argv) {
  if (argc == 2 && !strcmp(argv[1], "--child")) {
    const char *value = getenv("COMPAT32_EXEC");
    return value && !strcmp(value, "verified") ? 42 : 1;
  }
  if (argc == 2 && !strcmp(argv[1], "--descriptor-exec")) {
    uint64_t data;
    unsigned short gs;
    asm volatile("mov %%gs, %0" : "=r"(gs));
    for (unsigned entry = 12; entry < 15; ++entry) {
      if (entry == (unsigned)(gs >> 3)) continue;
      struct user_desc desc = {.entry_number = entry};
      if (CALL(get_thread_area, &desc) || desc.base_addr || !desc.seg_not_present) return 1;
    }
    return CALL(modify_ldt, 0, &data, sizeof(data)) == 0 ? 42 : 1;
  }
  setvbuf(stdout, NULL, _IOLBF, 0);
  puts("TAP version 13");
  files();
  path_calls();
  descriptor_calls();
  memory();
  polling();
  time_calls();
  process(argv[0]);
  process_controls();
  compat_signals();
  compat_signal_syscalls();
  compat_sockets();
  compat_ipc();
  compat_threads();
  compat_descriptors(argv[0]);
  compat_vdso_pty();
  compat_routed();
  printf("1..%u\n", passed + failed + skipped);
  printf("# compat32-suite summary: %u/%u/%u (passed/failed/skipped)\n", passed, failed, skipped);
  const char *results = getenv("FEX_SUITE_RESULTS");
  if (results) {
    int fd = open(results, O_WRONLY | O_APPEND | O_CLOEXEC);
    if (fd >= 0) {
      dprintf(fd, "compat32-suite %u %u %u\n", passed, failed, skipped);
      close(fd);
    }
  }
  return failed ? 1 : 42;
}
