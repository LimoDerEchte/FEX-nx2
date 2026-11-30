// SPDX-License-Identifier: MIT
#include "XcbTransport.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <poll.h>
#include <time.h>

// A single inherited XWM connection belongs to each desktop display thread.
static _Thread_local struct {
  const struct FexWaylandTransport* stream;
  bool (*wait)(void*);
  void* wait_data;
} connection;

int fex_xcb_open_transport(const struct FexWaylandTransport* transport,
                           bool (*wait_for_guest)(void*), void* wait_data) {
  if (connection.stream || !transport || !transport->ready || !transport->send ||
      !transport->receive || !transport->disconnect || !wait_for_guest) {
    errno = connection.stream ? EBUSY : EINVAL;
    return -1;
  }
  connection.stream = transport;
  connection.wait = wait_for_guest;
  connection.wait_data = wait_data;
  return INT_MAX;
}

uint32_t fex_xcb_transport_ready(uint32_t events) {
  return connection.stream ? connection.stream->ready(events, connection.stream->data) : WL_EVENT_HANGUP;
}

static bool valid(int fd) {
  if (fd == INT_MAX && connection.stream) return true;
  errno = EBADF;
  return false;
}

int fex_xcb_close(int fd) {
  if (!valid(fd)) return -1;
  const struct FexWaylandTransport* stream = connection.stream;
  connection.stream = NULL;
  stream->disconnect(stream->data);
  return 0;
}

int fex_xcb_fcntl(int fd, int command, ...) {
  if (!valid(fd)) return -1;
  if (command == F_GETFL) return O_NONBLOCK;
  if (command == F_SETFL || command == F_SETFD) return 0;
  errno = EINVAL;
  return -1;
}

ssize_t fex_xcb_recv(int fd, void* bytes, size_t size, int flags) {
  if (!valid(fd)) return -1;
  struct iovec vector = {.iov_base = bytes, .iov_len = size};
  struct msghdr message = {.msg_iov = &vector, .msg_iovlen = 1};
  return connection.stream->receive(&message, flags, connection.stream->data);
}

ssize_t fex_xcb_writev(int fd, const struct iovec* vectors, int count) {
  if (!valid(fd)) return -1;
  struct msghdr message = {.msg_iov = (struct iovec*)vectors, .msg_iovlen = count};
  return connection.stream->send(&message, 0, connection.stream->data);
}

static uint64_t now_ms(void) {
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  return (uint64_t)now.tv_sec * 1000 + now.tv_nsec / 1000000;
}

int fex_xcb_poll(struct pollfd* descriptors, nfds_t count, int timeout) {
  if (!descriptors || count != 1 || !valid(descriptors[0].fd)) {
    errno = EBADF;
    return -1;
  }
  struct pollfd* fd = descriptors;
  const uint32_t events = ((fd->events & POLLIN) ? WL_EVENT_READABLE : 0) |
                          ((fd->events & POLLOUT) ? WL_EVENT_WRITABLE : 0);
  const uint64_t deadline = now_ms() + (timeout < 0 ? 30000 : timeout);
  for (;;) {
    const uint32_t ready = fex_xcb_transport_ready(events);
    fd->revents = ((ready & WL_EVENT_READABLE) ? POLLIN : 0) |
                  ((ready & WL_EVENT_WRITABLE) ? POLLOUT : 0) |
                  ((ready & WL_EVENT_HANGUP) ? POLLHUP : 0) |
                  ((ready & WL_EVENT_ERROR) ? POLLERR : 0);
    if (fd->revents) return 1;
    if (now_ms() >= deadline) {
      if (timeout >= 0) return 0;
      errno = ETIMEDOUT;
      return -1;
    }
    if (!connection.wait(connection.wait_data)) {
      errno = ECONNRESET;
      return -1;
    }
  }
}
