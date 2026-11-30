// SPDX-License-Identifier: MIT
#pragma once

#include <sys/socket.h>
#include <wayland-server-core.h>

#ifdef __cplusplus
extern "C" {
#endif

// Callbacks follow sendmsg/recvmsg conventions, including EAGAIN and EOF.
// All callbacks run on the thread that owns the native Wayland display.
struct FexWaylandTransport {
  void *data;
  uint32_t (*ready)(uint32_t events, void *data);
  ssize_t (*send)(const struct msghdr *message, int flags, void *data);
  ssize_t (*receive)(struct msghdr *message, int flags, void *data);
  void (*disconnect)(void *data);
  pid_t pid;
  uid_t uid;
  gid_t gid;
};

// The transport remains owned by the caller on failure. On success the
// caller keeps it alive through the disconnect callback.
struct wl_client *fex_wayland_create_client(struct wl_display *display, const struct FexWaylandTransport *transport);

#ifdef __cplusplus
}
#endif
