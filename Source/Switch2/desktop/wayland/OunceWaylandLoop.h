// SPDX-License-Identifier: MIT
#pragma once

#include <wayland-server-core.h>

#ifdef __cplusplus
extern "C" {
#endif

// Synthetic readiness is sampled from the thread that owns the Wayland
// display. The guest scheduler must dispatch with timeout 0 after changes.
typedef uint32_t (*fex_wayland_ready_func_t)(uint32_t mask, void *data);
struct wl_event_source *fex_wayland_add_transport(
  struct wl_event_loop *loop, uint32_t mask, fex_wayland_ready_func_t ready,
  wl_event_loop_fd_func_t dispatch, void *data);

#ifdef __cplusplus
}
#endif
