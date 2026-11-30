// SPDX-License-Identifier: MIT
#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

struct wl_display;
struct wl_client;
struct FexWaylandWindow;

#ifdef __cplusplus
extern "C" {
#endif

struct FexWaylandLayer {
  uintptr_t id;
  uint32_t sequence;
  const uint32_t* pixels;
  unsigned width, height, stride;
  int x, y, logical_width, logical_height;
  double src_x, src_y, src_width, src_height;
  unsigned transform;
  bool alpha, popup;
};
struct FexWaylandView {
  uint64_t id, order, parent;
  const char* title;
  const char* app_id;
  const char* icon_name;
  const uint32_t* icon_pixels;
  unsigned icon_width;
  uint64_t icon_sequence;
  bool icon_alpha;
  int width, height;
  int min_width, min_height, max_width, max_height;
  unsigned grab_edges; // 16 denotes move; 1/2/4/8 are resize edges.
  bool mapped, active, fullscreen, maximized, minimized, client_decorated;
  const struct FexWaylandLayer* layers;
  size_t layer_count;
};
enum FexWindowAction { FEX_FOCUS, FEX_MINIMIZE, FEX_MAXIMIZE, FEX_RESTORE, FEX_CLOSE };
typedef void (*FexWaylandPresent)(void*, const struct FexWaylandView*);
struct FexWaylandWindow* fex_wayland_window_create(struct wl_display* display, FexWaylandPresent present, void* data);
#ifdef FEX_OUNCE_XWM
bool fex_wayland_prepare_xwayland(struct FexWaylandWindow* window);
void fex_wayland_set_xwayland_client(struct FexWaylandWindow* window, struct wl_client* client, int pid);
bool fex_wayland_start_xwm(struct FexWaylandWindow* window, int fd);
void fex_wayland_stop_xwm(struct FexWaylandWindow* window);
#endif
const char* fex_wayland_window_activation_token(struct FexWaylandWindow* window);
void fex_wayland_window_output(struct FexWaylandWindow* window, int width, int height, float scale);
void fex_wayland_window_resize(struct FexWaylandWindow* window, uint64_t id, int width, int height, int x, int y);
void fex_wayland_window_action(struct FexWaylandWindow* window, uint64_t id, enum FexWindowAction action);
int fex_wayland_window_client_pid(struct FexWaylandWindow* window, uint64_t id);
void fex_wayland_window_text(struct FexWaylandWindow* window, const char* text);
void fex_wayland_window_pointer(struct FexWaylandWindow* window, uint64_t id, float x, float y, uint32_t time, uint32_t button, bool pressed);
void fex_wayland_window_scroll(struct FexWaylandWindow* window, uint32_t time, float x, float y);
void fex_wayland_window_key(struct FexWaylandWindow* window, uint32_t time, uint32_t code, bool pressed);
void fex_wayland_window_touch(struct FexWaylandWindow* window, uint64_t id, float x, float y, uint32_t time, int32_t finger, unsigned phase);
void fex_wayland_window_frame(struct FexWaylandWindow* window);
#ifdef __cplusplus
}
#endif
