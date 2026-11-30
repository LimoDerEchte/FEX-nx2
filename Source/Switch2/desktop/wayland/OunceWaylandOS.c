// SPDX-License-Identifier: MIT
#include <errno.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

#ifdef __SWITCH2__
// Newlib declares eaccess. Horizon has one process identity for these file checks.
int eaccess(const char* path, int mode) {
  return access(path, mode);
}
#endif

// The Ounce server accepts FEX transports. These are used only by the
// remaining libwayland routines that operate on actual newlib descriptors.
int wl_os_dupfd_cloexec(int fd, int minfd) {
#ifdef __SWITCH2__
  extern int fex_wayland_dup_guest_fd(int fd);
  const int guest_fd = fex_wayland_dup_guest_fd(fd);
  if (guest_fd >= 0) return guest_fd;
#endif
  return fcntl(fd, F_DUPFD, minfd);
}

ssize_t wl_os_recvmsg_cloexec(int fd, struct msghdr* message, int flags) {
  (void)fd;
  (void)message;
  (void)flags;
  errno = ENOTSUP;
  return -1;
}

int wl_os_socket_peercred(int fd, uid_t* uid, gid_t* gid, pid_t* pid) {
  (void)fd;
  (void)uid;
  (void)gid;
  (void)pid;
  errno = ENOTSUP;
  return -1;
}
