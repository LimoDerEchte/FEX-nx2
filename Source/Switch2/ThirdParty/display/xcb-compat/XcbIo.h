// SPDX-License-Identifier: MIT
#pragma once

#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/uio.h>
#include <unistd.h>

int fex_xcb_close(int fd);
int fex_xcb_fcntl(int fd, int command, ...);
int fex_xcb_poll(struct pollfd* descriptors, nfds_t count, int timeout);
ssize_t fex_xcb_recv(int fd, void* bytes, size_t size, int flags);
ssize_t fex_xcb_writev(int fd, const struct iovec* vectors, int count);

#define close fex_xcb_close
#define fcntl fex_xcb_fcntl
#define poll fex_xcb_poll
#define recv fex_xcb_recv
#define writev fex_xcb_writev
