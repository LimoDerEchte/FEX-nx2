// SPDX-License-Identifier: MIT
#include "WaylandWindow.h"

#include <drm_fourcc.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wlr/interfaces/wlr_keyboard.h>
#include <wlr/types/wlr_buffer.h>
#include <wlr/types/wlr_compositor.h>
#include <wlr/types/wlr_data_device.h>
#include <wlr/types/wlr_fractional_scale_v1.h>
#include <wlr/types/wlr_output.h>
#include <wlr/types/wlr_seat.h>
#include <wlr/types/wlr_shm.h>
#include <wlr/types/wlr_subcompositor.h>
#include <wlr/types/wlr_text_input_v3.h>
#include <wlr/types/wlr_viewporter.h>
#include <wlr/types/wlr_xdg_activation_v1.h>
#include <wlr/types/wlr_xdg_decoration_v1.h>
#include <wlr/types/wlr_xdg_shell.h>
#include <wlr/types/wlr_xdg_toplevel_icon_v1.h>
#ifdef FEX_OUNCE_XWM
#include <wlr/xwayland/shell.h>
#include "xwayland/xwm.h"
#endif

struct FexWaylandWindow {
#ifdef FEX_OUNCE_XWM
  struct wlr_xwayland xwayland;
  struct wlr_xwayland_server xserver;
  struct wl_listener new_x11;
#endif
  struct wlr_seat* seat;
  struct wlr_keyboard keyboard;
  struct wlr_output output;
  bool output_ready;
  struct wlr_text_input_manager_v3* text_input;
  struct wlr_xdg_activation_v1* activation;
  struct wl_listener activate, set_icon;
  struct wl_listener destroy, toplevel, new_text_input, new_surface, selection, decoration, modifiers;
  struct View* active;
  struct wl_list views, snapshots;
  uint64_t next_id, order;
  uintptr_t next_surface_id;
  size_t snapshot_bytes;
  FexWaylandPresent present;
  void* data;
  int output_width, output_height;
  float scale;
};

#ifdef FEX_OUNCE_XWM
static void new_x11_view(struct wl_listener* listener, void* data);

bool fex_wayland_prepare_xwayland(struct FexWaylandWindow* window) {
  struct wlr_xwayland* xwayland = &window->xwayland;
  xwayland->shell_v1 = wlr_xwayland_shell_v1_create(xwayland->wl_display, 1);
  if (!xwayland->shell_v1) return false;
  xwayland->server = &window->xserver;
  wl_signal_init(&xwayland->events.destroy);
  wl_signal_init(&xwayland->events.ready);
  wl_signal_init(&xwayland->events.new_surface);
  wl_signal_init(&xwayland->events.remove_startup_info);
  window->new_x11.notify = new_x11_view;
  wl_signal_add(&xwayland->events.new_surface, &window->new_x11);
  return true;
}

void fex_wayland_set_xwayland_client(struct FexWaylandWindow* window, struct wl_client* client, int pid) {
  window->xserver.client = client;
  window->xserver.pid = pid;
  wlr_xwayland_shell_v1_set_client(window->xwayland.shell_v1, client);
}

bool fex_wayland_start_xwm(struct FexWaylandWindow* window, int fd) {
  struct wlr_xwayland* xwayland = &window->xwayland;
  xwayland->xwm = xwm_create(xwayland, fd);
  if (!xwayland->xwm) return false;
  wlr_xwayland_set_seat(xwayland, window->seat);
  return true;
}

void fex_wayland_stop_xwm(struct FexWaylandWindow* window) {
  struct wlr_xwayland* xwayland = &window->xwayland;
  wlr_xwayland_set_seat(xwayland, NULL);
  xwm_destroy(xwayland->xwm);
  if (window->new_x11.notify) {
    wl_list_remove(&window->new_x11.link);
    window->new_x11.notify = NULL;
  }
  wlr_xwayland_shell_v1_destroy(xwayland->shell_v1);
  xwayland->shell_v1 = NULL;
  // A restarted server connects as a new client.
  window->xserver.client = NULL;
  window->xserver.pid = 0;
}
#endif

struct View {
  struct FexWaylandWindow* window;
  struct wlr_xdg_toplevel* toplevel;
#ifdef FEX_OUNCE_XWM
  struct wlr_xwayland_surface* x11;
  struct wl_listener associate, dissociate, request_configure;
#endif
  uint64_t id, order;
  int width, height, x, y;
  unsigned grab_edges;
  bool mapped, minimized, maximized, fullscreen, dirty;
  struct wlr_xdg_toplevel_decoration_v1* decoration;
  struct wl_list link;
  struct wl_listener commit, destroy, fullscreen_request, maximize_request, minimize_request, move_request, resize_request, title, app_id;
  struct wl_listener decoration_request, decoration_destroy;
  char* icon_name;
  uint32_t* icon_pixels;
  unsigned icon_width;
  uint64_t icon_sequence;
  bool icon_alpha;
};

static struct wlr_surface* view_surface(const struct View* view) {
#ifdef FEX_OUNCE_XWM
  if (view->x11) return view->x11->surface;
#endif
  return view->toplevel->base->surface;
}

static void set_activated(struct View* view, bool active) {
#ifdef FEX_OUNCE_XWM
  if (view->x11) {
    wlr_xwayland_surface_activate(view->x11, active);
    return;
  }
#endif
  wlr_xdg_toplevel_set_activated(view->toplevel, active);
}

struct Snapshot {
  struct FexWaylandWindow* window;
  struct wlr_surface* surface;
  struct wl_list link;
  struct wl_listener commit, destroy, unmap;
  uint32_t* pixels;
  uintptr_t id;
  unsigned width, height;
  bool alpha;
};

static bool server_decorated(const struct View* view) {
  return view->decoration &&
    view->decoration->current.mode == WLR_XDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE;
}

static struct View* find_view(struct FexWaylandWindow* window, uint64_t id) {
  if (!id) return window->active;
  struct View* view;
  wl_list_for_each(view, &window->views, link) if (view->id == id) return view;
  return NULL;
}

static struct View* view_for_surface(struct wlr_surface* surface) {
  while (surface) {
    surface = wlr_surface_get_root_surface(surface);
#ifdef FEX_OUNCE_XWM
    struct wlr_xwayland_surface* x11 = wlr_xwayland_surface_try_from_wlr_surface(surface);
    if (x11) return x11->data;
#endif
    struct wlr_xdg_surface* xdg = wlr_xdg_surface_try_from_wlr_surface(surface);
    if (!xdg) return NULL;
    if (xdg->role == WLR_XDG_SURFACE_ROLE_TOPLEVEL) return xdg->data;
    if (xdg->role != WLR_XDG_SURFACE_ROLE_POPUP) return NULL;
    surface = xdg->popup->parent;
  }
  return NULL;
}

static void mark_surface(struct wlr_surface* surface) {
  struct View* view = view_for_surface(surface);
  if (view) view->dirty = true;
}

static void clear_snapshot(struct Snapshot* snapshot) {
  snapshot->window->snapshot_bytes -= (size_t)snapshot->width * snapshot->height * 4;
  free(snapshot->pixels);
  snapshot->pixels = NULL;
  snapshot->width = snapshot->height = 0;
}

static int desktop_units(const struct FexWaylandWindow* window, int units) {
  return (int)round(units * (window->output_height / window->scale) / 720.0);
}

static void capture_surface(struct wl_listener* listener, void* data) {
  struct Snapshot* snapshot = wl_container_of(listener, snapshot, commit);
  struct wlr_surface* surface = data;
  struct wlr_xdg_popup* popup = wlr_xdg_popup_try_from_wlr_surface(surface);
  if (popup && popup->base->initial_commit) {
    struct View* view = view_for_surface(surface);
    bool fullscreen = view && view->fullscreen;
    bool maximized = view && view->maximized && !fullscreen;
    bool framed = maximized && server_decorated(view);
    int x = fullscreen ? 0 : maximized ? (framed ? desktop_units(snapshot->window, 1) : 0) : view ? view->x : 0;
    int y = fullscreen ? 0 : maximized ? (framed ? desktop_units(snapshot->window, 44) : 0) : view ? view->y : 0;
    struct wlr_box bounds = {-x, -y, (int)(snapshot->window->output_width / snapshot->window->scale),
        (int)(snapshot->window->output_height / snapshot->window->scale) - (fullscreen ? 0 : desktop_units(snapshot->window, 56))};
    wlr_xdg_popup_unconstrain_from_box(popup, &bounds);
    wlr_xdg_surface_schedule_configure(popup->base);
  }
  mark_surface(surface);
  if (!wlr_surface_state_has_buffer(&surface->current)) {
    clear_snapshot(snapshot);
    return;
  }
  struct wlr_buffer* buffer = surface->current.buffer;
  if (!buffer || buffer->width > 4096 || buffer->height > 4096) return;
  void* pixels;
  uint32_t format;
  size_t stride;
  if (!wlr_buffer_begin_data_ptr_access(buffer, WLR_BUFFER_DATA_PTR_ACCESS_READ, &pixels, &format, &stride)) return;
  if (format == DRM_FORMAT_ARGB8888 || format == DRM_FORMAT_XRGB8888) {
    const unsigned width = buffer->width, height = buffer->height;
    if (snapshot->width != width || snapshot->height != height) {
      clear_snapshot(snapshot);
      const size_t bytes = (size_t)width * height * 4;
      if (snapshot->window->snapshot_bytes + bytes <= 128 * 1024 * 1024 &&
          (snapshot->pixels = malloc(bytes))) {
        snapshot->width = width;
        snapshot->height = height;
        snapshot->window->snapshot_bytes += bytes;
      }
    }
    if (snapshot->pixels) {
      for (unsigned y = 0; y < height; ++y)
        memcpy(snapshot->pixels + (size_t)y * width, (const char*)pixels + y * stride, (size_t)width * 4);
      snapshot->alpha = format == DRM_FORMAT_ARGB8888;
    }
  }
  wlr_buffer_end_data_ptr_access(buffer);
}

static void destroy_snapshot(struct wl_listener* listener, void* data) {
  struct Snapshot* snapshot = wl_container_of(listener, snapshot, destroy);
  mark_surface(data);
  snapshot->surface->data = NULL;
  clear_snapshot(snapshot);
  wl_list_remove(&snapshot->commit.link);
  wl_list_remove(&snapshot->destroy.link);
  wl_list_remove(&snapshot->unmap.link);
  wl_list_remove(&snapshot->link);
  free(snapshot);
}

static void unmap_snapshot(struct wl_listener* listener, void* data) {
  (void)data;
  struct Snapshot* snapshot = wl_container_of(listener, snapshot, unmap);
  mark_surface(snapshot->surface);
}

static void new_surface(struct wl_listener* listener, void* data) {
  struct FexWaylandWindow* window = wl_container_of(listener, window, new_surface);
  struct wlr_surface* surface = data;
  struct Snapshot* snapshot = calloc(1, sizeof(*snapshot));
  if (!snapshot) {
    wl_resource_post_no_memory(surface->resource);
    return;
  }
  snapshot->window = window;
  snapshot->surface = surface;
  snapshot->id = ++window->next_surface_id;
  surface->data = snapshot;
  wl_list_insert(&window->snapshots, &snapshot->link);
  snapshot->commit.notify = capture_surface;
  snapshot->destroy.notify = destroy_snapshot;
  snapshot->unmap.notify = unmap_snapshot;
  wl_signal_add(&surface->events.commit, &snapshot->commit);
  wl_signal_add(&surface->events.destroy, &snapshot->destroy);
  wl_signal_add(&surface->events.unmap, &snapshot->unmap);
}

static void focus_text_input(struct FexWaylandWindow* window, struct wlr_text_input_v3* input) {
  struct wlr_surface* surface = window->active ? view_surface(window->active) : NULL;
  if (surface && input->seat == window->seat &&
      wl_resource_get_client(input->resource) == wl_resource_get_client(surface->resource)) {
    if (input->focused_surface != surface) {
      if (input->focused_surface) wlr_text_input_v3_send_leave(input);
      wlr_text_input_v3_send_enter(input, surface);
    }
  } else if (input->focused_surface) {
    wlr_text_input_v3_send_leave(input);
  }
}

static void focus(struct FexWaylandWindow* window, struct View* view) {
  if (window->active == view) return;
  if (window->active) {
    set_activated(window->active, false);
    window->active->dirty = true;
  }
  window->active = view;
  if (view) {
    view->order = ++window->order;
    view->dirty = true;
    struct wlr_keyboard* keyboard = &window->keyboard;
    set_activated(view, true);
    wlr_seat_keyboard_notify_enter(window->seat, view_surface(view),
        keyboard->keycodes, keyboard->num_keycodes, &keyboard->modifiers);
  } else {
    wlr_seat_keyboard_notify_clear_focus(window->seat);
  }
  struct wlr_text_input_v3* input;
  wl_list_for_each(input, &window->text_input->text_inputs, link) focus_text_input(window, input);
}

static void activate_view(struct wl_listener* listener, void* data) {
  struct FexWaylandWindow* window = wl_container_of(listener, window, activate);
  const struct wlr_xdg_activation_v1_request_activate_event* event = data;
  struct wlr_xdg_activation_token_v1* token = event->token;
  if (token->data != window) {
    if (token->seat != window->seat || !token->surface || view_for_surface(token->surface) != window->active) return;
    struct wlr_seat_client* client = wlr_seat_client_for_wl_client(window->seat,
        wl_resource_get_client(token->surface->resource));
    if (!client || !wlr_seat_client_validate_event_serial(client, token->serial)) return;
  }
  struct View* view = view_for_surface(event->surface);
  if (!view || !view->mapped) return;
  view->minimized = false;
  focus(window, view);
}

const char* fex_wayland_window_activation_token(struct FexWaylandWindow* window) {
  if (!window || !window->activation) return NULL;
  struct wlr_xdg_activation_token_v1* token = wlr_xdg_activation_token_v1_create(window->activation);
  if (!token) return NULL;
  token->data = window;
  return wlr_xdg_activation_token_v1_get_name(token);
}

static void focus_next(struct FexWaylandWindow* window) {
  struct View* best = NULL;
  struct View* view;
  wl_list_for_each(view, &window->views, link)
    if (view->mapped && !view->minimized && (!best || view->order > best->order)) best = view;
  focus(window, best);
}

static void new_text_input(struct wl_listener* listener, void* data) {
  struct FexWaylandWindow* window = wl_container_of(listener, window, new_text_input);
  focus_text_input(window, data);
}

static void configure(struct View* view) {
  struct FexWaylandWindow* window = view->window;
#ifdef FEX_OUNCE_XWM
  if (view->x11) {
    int width = view->width, height = view->height;
    if (view->fullscreen || view->maximized) {
      width = (int)(window->output_width / window->scale);
      height = (int)(window->output_height / window->scale);
      if (!view->fullscreen) {
        width -= desktop_units(window, 2);
        height -= desktop_units(window, 101);
      }
    }
    wlr_xwayland_surface_set_fullscreen(view->x11, view->fullscreen);
    wlr_xwayland_surface_set_maximized(view->x11, view->maximized, view->maximized);
    if (width > 0 && height > 0)
      wlr_xwayland_surface_configure(view->x11, view->x, view->y, width, height);
    return;
  }
#endif
  struct wlr_xdg_toplevel* top = view->toplevel;
  if (!top->base->initialized) return;
  const bool full = view->fullscreen;
  const bool max = view->maximized && !full;
  const bool framed = server_decorated(view);
  wlr_xdg_toplevel_set_fullscreen(top, full);
  wlr_xdg_toplevel_set_maximized(top, max);
  int width = full || max ? (int)(window->output_width / window->scale) - (max && framed ? desktop_units(window, 2) : 0) : view->width;
  int height = full ? (int)(window->output_height / window->scale) :
      max ? (int)(window->output_height / window->scale) - desktop_units(window, 56 + (framed ? 45 : 0)) : view->height;
  if (!full && !max) {
    if (width && width < top->current.min_width) width = top->current.min_width;
    if (height && height < top->current.min_height) height = top->current.min_height;
    if (top->current.max_width && width > top->current.max_width) width = top->current.max_width;
    if (top->current.max_height && height > top->current.max_height) height = top->current.max_height;
  }
  wlr_xdg_toplevel_set_size(top, width, height);
}

static void request_fullscreen(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, fullscreen_request);
  view->fullscreen = view->toplevel->requested.fullscreen;
  configure(view);
}

static void request_maximize(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, maximize_request);
  view->maximized = view->toplevel->requested.maximized;
  configure(view);
}

static void request_minimize(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, minimize_request);
  fex_wayland_window_action(view->window, view->id, FEX_MINIMIZE);
}

static void begin_client_grab(struct View* view, struct wlr_seat_client* client, uint32_t serial, unsigned edges) {
  struct wlr_seat* seat = view->window->seat;
  struct wlr_surface* surface = view->toplevel->base->surface;
  if (!view->mapped || view->fullscreen || view->maximized || !client || client->seat != seat ||
      (!wlr_seat_validate_pointer_grab_serial(seat, surface, serial) &&
       !wlr_seat_validate_touch_grab_serial(seat, surface, serial, NULL))) return;
  view->grab_edges = edges;
  if (edges != 16) wlr_xdg_toplevel_set_resizing(view->toplevel, true);
  view->dirty = true;
}

static void request_move(struct wl_listener* listener, void* data) {
  struct View* view = wl_container_of(listener, view, move_request);
  const struct wlr_xdg_toplevel_move_event* event = data;
  begin_client_grab(view, event->seat, event->serial, 16);
}

static void request_resize(struct wl_listener* listener, void* data) {
  struct View* view = wl_container_of(listener, view, resize_request);
  const struct wlr_xdg_toplevel_resize_event* event = data;
  if (event->edges) begin_client_grab(view, event->seat, event->serial, event->edges);
}

static void set_title(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, title);
  view->dirty = true;
}

static void set_app_id(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, app_id);
  view->dirty = true;
}

static void set_icon(struct wl_listener* listener, void* data) {
  (void)listener;
  const struct wlr_xdg_toplevel_icon_manager_v1_set_icon_event* event = data;
  struct View* view = event->toplevel->base->data;
  if (!view) return;
  free(view->icon_name);
  free(view->icon_pixels);
  view->icon_name = NULL;
  view->icon_pixels = NULL;
  view->icon_width = 0;
  view->icon_sequence++;
  view->dirty = true;
  if (!event->icon) return;

  if (event->icon->name && !strchr(event->icon->name, '/') && strlen(event->icon->name) <= 256)
    view->icon_name = strdup(event->icon->name);
  const struct wlr_xdg_toplevel_icon_v1_buffer* candidate;
  struct wlr_buffer* best = NULL;
  wl_list_for_each(candidate, &event->icon->buffers, link) {
    struct wlr_buffer* buffer = candidate->buffer;
    if (buffer->width > 0 && buffer->width <= 256 &&
        (!best || (best->width < 64 && buffer->width > best->width) ||
         (buffer->width >= 64 && buffer->width < best->width))) best = buffer;
  }
  if (!best) return;
  void* pixels;
  uint32_t format;
  size_t stride;
  if (!wlr_buffer_begin_data_ptr_access(best, WLR_BUFFER_DATA_PTR_ACCESS_READ, &pixels, &format, &stride)) return;
  const size_t row = (size_t)best->width * 4;
  if ((format == DRM_FORMAT_ARGB8888 || format == DRM_FORMAT_XRGB8888) && stride >= row &&
      (view->icon_pixels = malloc(row * best->width))) {
    for (int y = 0; y < best->width; ++y)
      memcpy((char*)view->icon_pixels + y * row, (const char*)pixels + y * stride, row);
    view->icon_width = best->width;
    view->icon_alpha = format == DRM_FORMAT_ARGB8888;
  }
  wlr_buffer_end_data_ptr_access(best);
}

static void destroy_view(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, destroy);
  if (view->toplevel) view->toplevel->base->data = NULL;
  wl_list_remove(&view->link);
  if (view->window->active == view) {
    view->window->active = NULL;
    wlr_seat_keyboard_notify_clear_focus(view->window->seat);
    focus_next(view->window);
  }
  const struct FexWaylandView removed = {.id = view->id};
  view->window->present(view->window->data, &removed);
  free(view->icon_name);
  free(view->icon_pixels);
  wl_list_remove(&view->destroy.link);
#ifdef FEX_OUNCE_XWM
  if (view->x11) {
    view->x11->data = NULL;
    if (view->commit.notify) wl_list_remove(&view->commit.link);
    wl_list_remove(&view->associate.link);
    wl_list_remove(&view->dissociate.link);
    wl_list_remove(&view->request_configure.link);
    free(view);
    return;
  }
#endif
  wl_list_remove(&view->commit.link);
  wl_list_remove(&view->fullscreen_request.link);
  wl_list_remove(&view->maximize_request.link);
  wl_list_remove(&view->minimize_request.link);
  wl_list_remove(&view->move_request.link);
  wl_list_remove(&view->resize_request.link);
  wl_list_remove(&view->title.link);
  wl_list_remove(&view->app_id.link);
  if (view->decoration) {
    wl_list_remove(&view->decoration_request.link);
    wl_list_remove(&view->decoration_destroy.link);
  }
  free(view);
}

static void commit(struct wl_listener* listener, void* data) {
  struct View* view = wl_container_of(listener, view, commit);
  struct FexWaylandWindow* window = view->window;
  struct wlr_surface* surface = data;
  if (view->toplevel && view->toplevel->base->initial_commit) configure(view);
  view->dirty = true;
  if (!surface->mapped) {
    view->mapped = false;
    if (window->active == view) focus_next(window);
    return;
  }
  if (!view->mapped) {
    view->mapped = true;
    view->minimized = false;
    focus(window, view);
  }
}

#ifdef FEX_OUNCE_XWM
static void associate_x11(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, associate);
  view->commit.notify = commit;
  wl_signal_add(&view->x11->surface->events.commit, &view->commit);
}

static void dissociate_x11(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, dissociate);
  if (view->commit.notify) wl_list_remove(&view->commit.link);
  view->commit.notify = NULL;
  view->mapped = false;
  view->dirty = true;
  if (view->window->active == view) {
    view->window->active = NULL;
    wlr_seat_keyboard_notify_clear_focus(view->window->seat);
    focus_next(view->window);
  }
}

static void configure_x11(struct wl_listener* listener, void* data) {
  struct View* view = wl_container_of(listener, view, request_configure);
  const struct wlr_xwayland_surface_configure_event* event = data;
  wlr_xwayland_surface_configure(view->x11, event->x, event->y, event->width, event->height);
}

static void new_x11_view(struct wl_listener* listener, void* data) {
  struct FexWaylandWindow* window = wl_container_of(listener, window, new_x11);
  struct wlr_xwayland_surface* x11 = data;
  struct View* view = calloc(1, sizeof(*view));
  if (!view) return;
  view->window = window;
  view->x11 = x11;
  x11->data = view;
  view->id = ++window->next_id;
  wl_list_insert(&window->views, &view->link);
  view->associate.notify = associate_x11;
  view->dissociate.notify = dissociate_x11;
  view->request_configure.notify = configure_x11;
  view->destroy.notify = destroy_view;
  wl_signal_add(&x11->events.associate, &view->associate);
  wl_signal_add(&x11->events.dissociate, &view->dissociate);
  wl_signal_add(&x11->events.request_configure, &view->request_configure);
  wl_signal_add(&x11->events.destroy, &view->destroy);
}
#endif

static void new_toplevel(struct wl_listener* listener, void* data) {
  struct FexWaylandWindow* window = wl_container_of(listener, window, toplevel);
  struct wlr_xdg_toplevel* top = data;
  struct View* view = calloc(1, sizeof(*view));
  if (!view) {
    wl_resource_post_no_memory(top->resource);
    return;
  }
  view->window = window;
  view->toplevel = top;
  view->id = ++window->next_id;
  top->base->data = view;
  wl_list_insert(&window->views, &view->link);
  view->commit.notify = commit;
  view->destroy.notify = destroy_view;
  view->fullscreen_request.notify = request_fullscreen;
  view->maximize_request.notify = request_maximize;
  view->minimize_request.notify = request_minimize;
  view->move_request.notify = request_move;
  view->resize_request.notify = request_resize;
  view->title.notify = set_title;
  view->app_id.notify = set_app_id;
  wl_signal_add(&top->base->surface->events.commit, &view->commit);
  wl_signal_add(&top->events.destroy, &view->destroy);
  wl_signal_add(&top->events.request_fullscreen, &view->fullscreen_request);
  wl_signal_add(&top->events.request_maximize, &view->maximize_request);
  wl_signal_add(&top->events.request_minimize, &view->minimize_request);
  wl_signal_add(&top->events.request_move, &view->move_request);
  wl_signal_add(&top->events.request_resize, &view->resize_request);
  wl_signal_add(&top->events.set_title, &view->title);
  wl_signal_add(&top->events.set_app_id, &view->app_id);
}

static void destroy_window(struct wl_listener* listener, void* data) {
  (void)data;
  struct FexWaylandWindow* window = wl_container_of(listener, window, destroy);
  if (window->seat) wlr_seat_set_keyboard(window->seat, NULL);
  if (window->toplevel.notify) wl_list_remove(&window->toplevel.link);
  if (window->new_text_input.notify) wl_list_remove(&window->new_text_input.link);
  if (window->new_surface.notify) wl_list_remove(&window->new_surface.link);
  if (window->selection.notify) wl_list_remove(&window->selection.link);
  if (window->decoration.notify) wl_list_remove(&window->decoration.link);
  if (window->modifiers.notify) wl_list_remove(&window->modifiers.link);
  if (window->activate.notify) wl_list_remove(&window->activate.link);
  if (window->set_icon.notify) wl_list_remove(&window->set_icon.link);
  wl_list_remove(&window->destroy.link);
  if (window->output_ready) {
    if (window->output.global) {
      wl_list_remove(&window->output.display_destroy.link);
      wl_global_destroy(window->output.global);
    }
    if (window->output.idle_done) wl_event_source_remove(window->output.idle_done);
  }
  wlr_keyboard_finish(&window->keyboard);
  free(window);
}

static void set_output_mode(struct FexWaylandWindow* window, int width, int height) {
  struct wlr_output* output = &window->output;
  output->width = width;
  output->height = height;
  struct wl_resource* resource;
  wl_resource_for_each(resource, &output->resources) {
    wl_output_send_mode(resource, WL_OUTPUT_MODE_CURRENT, width, height, output->refresh);
    if (wl_resource_get_version(resource) >= WL_OUTPUT_SCALE_SINCE_VERSION)
      wl_output_send_scale(resource, (int)ceil(output->scale));
  }
  if (!wl_list_empty(&output->resources)) wlr_output_schedule_done(output);
}

static void set_selection(struct wl_listener* listener, void* data) {
  struct FexWaylandWindow* window = wl_container_of(listener, window, selection);
  const struct wlr_seat_request_set_selection_event* event = data;
  wlr_seat_set_selection(window->seat, event->source, event->serial);
}

static void send_modifiers(struct wl_listener* listener, void* data) {
  (void)data;
  struct FexWaylandWindow* window = wl_container_of(listener, window, modifiers);
  wlr_seat_keyboard_notify_modifiers(window->seat, &window->keyboard.modifiers);
}

static void configure_decoration(struct wlr_xdg_toplevel_decoration_v1* decoration) {
  const enum wlr_xdg_toplevel_decoration_v1_mode mode =
    decoration->requested_mode == WLR_XDG_TOPLEVEL_DECORATION_V1_MODE_CLIENT_SIDE ?
    WLR_XDG_TOPLEVEL_DECORATION_V1_MODE_CLIENT_SIDE : WLR_XDG_TOPLEVEL_DECORATION_V1_MODE_SERVER_SIDE;
  wlr_xdg_toplevel_decoration_v1_set_mode(decoration, mode);
}

static void request_decoration(struct wl_listener* listener, void* data) {
  (void)listener;
  configure_decoration(data);
}

static void remove_decoration(struct wl_listener* listener, void* data) {
  (void)data;
  struct View* view = wl_container_of(listener, view, decoration_destroy);
  wl_list_remove(&view->decoration_request.link);
  wl_list_remove(&view->decoration_destroy.link);
  view->decoration = NULL;
  view->dirty = true;
}

static void new_decoration(struct wl_listener* listener, void* data) {
  (void)listener;
  struct wlr_xdg_toplevel_decoration_v1* decoration = data;
  struct View* view = decoration->toplevel->base->data;
  if (!view) return;
  view->decoration = decoration;
  view->decoration_request.notify = request_decoration;
  view->decoration_destroy.notify = remove_decoration;
  wl_signal_add(&decoration->events.request_mode, &view->decoration_request);
  wl_signal_add(&decoration->events.destroy, &view->decoration_destroy);
  configure_decoration(decoration);
}

struct FexWaylandWindow* fex_wayland_window_create(struct wl_display* display, FexWaylandPresent present, void* data) {
  struct FexWaylandWindow* window = calloc(1, sizeof(*window));
  if (!window) return NULL;
  window->present = present;
  window->data = data;
  window->output_width = 1280;
  window->output_height = 720;
  window->scale = 1;
  wl_list_init(&window->views);
  wl_list_init(&window->snapshots);
  wlr_keyboard_init(&window->keyboard, NULL, "FEX keyboard");
  window->destroy.notify = destroy_window;
  wl_display_add_destroy_listener(display, &window->destroy);

  static const char keymap_source[] =
#include "fex-keymap.inc"
      ;
  struct xkb_context* context = xkb_context_new(XKB_CONTEXT_NO_DEFAULT_INCLUDES);
  struct xkb_keymap* keymap = context ? xkb_keymap_new_from_string(context, keymap_source,
      XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS) : NULL;
  const bool keymap_ready = keymap && wlr_keyboard_set_keymap(&window->keyboard, keymap);
  xkb_keymap_unref(keymap);
  xkb_context_unref(context);
  if (!keymap_ready) return NULL;

  static const uint32_t formats[] = {DRM_FORMAT_XRGB8888, DRM_FORMAT_ARGB8888};
  struct wlr_compositor* compositor = wlr_compositor_create(display, 6, NULL);
#ifdef FEX_OUNCE_XWM
  window->xwayland.wl_display = display;
  window->xwayland.compositor = compositor;
#endif
  if (!compositor || !wlr_shm_create(display, 1, formats, 2) || !wlr_subcompositor_create(display) ||
      !wlr_viewporter_create(display) || !wlr_fractional_scale_manager_v1_create(display, 1) ||
      !wlr_data_device_manager_create(display)) return NULL;
  struct wlr_xdg_shell* shell = wlr_xdg_shell_create(display, 6);
  struct wlr_xdg_decoration_manager_v1* decorations = wlr_xdg_decoration_manager_v1_create(display);
  window->seat = wlr_seat_create(display, "FEX");
  window->text_input = wlr_text_input_manager_v3_create(display);
  window->activation = wlr_xdg_activation_v1_create(display);
  struct wlr_xdg_toplevel_icon_manager_v1* icons = wlr_xdg_toplevel_icon_manager_v1_create(display, 1);
  if (!shell || !decorations || !window->seat || !window->text_input || !window->activation || !icons) return NULL;
  int icon_sizes[] = {24, 48, 64};
  wlr_xdg_toplevel_icon_manager_v1_set_sizes(icons, icon_sizes, sizeof(icon_sizes) / sizeof(icon_sizes[0]));
  window->set_icon.notify = set_icon;
  wl_signal_add(&icons->events.set_icon, &window->set_icon);
  window->activation->token_timeout_msec = 120000;
  window->activate.notify = activate_view;
  wl_signal_add(&window->activation->events.request_activate, &window->activate);
  wlr_seat_set_keyboard(window->seat, &window->keyboard);
  wlr_seat_set_capabilities(window->seat, WL_SEAT_CAPABILITY_KEYBOARD | WL_SEAT_CAPABILITY_POINTER | WL_SEAT_CAPABILITY_TOUCH);
  window->toplevel.notify = new_toplevel;
  window->new_text_input.notify = new_text_input;
  window->new_surface.notify = new_surface;
  window->selection.notify = set_selection;
  window->decoration.notify = new_decoration;
  window->modifiers.notify = send_modifiers;
  wl_signal_add(&compositor->events.new_surface, &window->new_surface);
  wl_signal_add(&shell->events.new_toplevel, &window->toplevel);
  wl_signal_add(&window->text_input->events.new_text_input, &window->new_text_input);
  wl_signal_add(&window->seat->events.request_set_selection, &window->selection);
  wl_signal_add(&decorations->events.new_toplevel_decoration, &window->decoration);
  wl_signal_add(&window->keyboard.events.modifiers, &window->modifiers);
  // This output reports the launcher mode. The launcher retains the real swapchain.
  window->output.name = "FEX-1";
  window->output.scale = 1;
  window->output.refresh = 60000;
  window->output.enabled = true;
  window->output.event_loop = wl_display_get_event_loop(display);
  wl_list_init(&window->output.resources);
  wl_list_init(&window->output.display_destroy.link);
  wl_signal_init(&window->output.events.bind);
  wl_signal_init(&window->output.events.destroy);
  set_output_mode(window, window->output_width, window->output_height);
  window->output_ready = true;
  wlr_output_create_global(&window->output, display);
  if (!window->output.global) return NULL;
  return window;
}

void fex_wayland_window_output(struct FexWaylandWindow* window, int width, int height, float scale) {
  if (width <= 0 || height <= 0 || scale <= 0 ||
      (window->output_width == width && window->output_height == height && window->scale == scale)) return;
  window->output_width = width;
  window->output_height = height;
  window->scale = scale;
  window->output.scale = scale;
  set_output_mode(window, width, height);
  struct View* view;
  wl_list_for_each(view, &window->views, link) {
    view->dirty = true;
    if (view->fullscreen || view->maximized) configure(view);
  }
}

void fex_wayland_window_resize(struct FexWaylandWindow* window, uint64_t id, int width, int height, int x, int y) {
  struct View* view = find_view(window, id);
  if (!view) return;
  view->x = x;
  view->y = y;
  if (view->width == width && view->height == height) return;
  view->width = width;
  view->height = height;
  configure(view);
}

void fex_wayland_window_action(struct FexWaylandWindow* window, uint64_t id, enum FexWindowAction action) {
  struct View* view = find_view(window, id);
  if (!view || !view->mapped) return;
  switch (action) {
  case FEX_FOCUS:
    view->minimized = false;
    focus(window, view);
    break;
  case FEX_MINIMIZE:
    view->minimized = true;
    if (window->active == view) focus_next(window);
    break;
  case FEX_MAXIMIZE:
    view->maximized = true;
    configure(view);
    break;
  case FEX_RESTORE:
    view->fullscreen = view->maximized = view->minimized = false;
    configure(view);
    break;
  case FEX_CLOSE:
#ifdef FEX_OUNCE_XWM
    if (view->x11) {
      wlr_xwayland_surface_close(view->x11);
      break;
    }
#endif
    wlr_xdg_toplevel_send_close(view->toplevel);
    break;
  }
  view->dirty = true;
}

int fex_wayland_window_client_pid(struct FexWaylandWindow* window, uint64_t id) {
  struct View* view = find_view(window, id);
  if (!view || !view->mapped) return 0;
#ifdef FEX_OUNCE_XWM
  if (view->x11) return view->x11->pid;
#endif
  pid_t pid = 0;
  wl_client_get_credentials(wl_resource_get_client(view->toplevel->resource), &pid, NULL, NULL);
  return pid;
}

void fex_wayland_window_text(struct FexWaylandWindow* window, const char* text) {
  struct wlr_text_input_v3* input;
  wl_list_for_each(input, &window->text_input->text_inputs, link) {
    if (input->focused_surface && input->current_enabled) {
      wlr_text_input_v3_send_commit_string(input, text);
      wlr_text_input_v3_send_done(input);
      return;
    }
  }
  if (!window->active) return;
  // US keymap fallback for clients without text-input-v3. Unicode is sent
  // through text-input-v3, where it does not depend on the client keymap.
  struct xkb_keymap* keymap = window->keyboard.keymap;
  const xkb_mod_index_t shift = xkb_keymap_mod_get_index(keymap, XKB_MOD_NAME_SHIFT);
  if (shift >= 32) return;
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  const uint32_t time = (uint32_t)(now.tv_sec * 1000 + now.tv_nsec / 1000000);
  for (const unsigned char* ch = (const unsigned char*)text; *ch; ++ch) {
    if (*ch >= 0x80) continue;
    const xkb_keysym_t target = *ch == '\n' ? XKB_KEY_Return :
        *ch == '\t' ? XKB_KEY_Tab : xkb_utf32_to_keysym(*ch);
    bool sent = false;
    for (xkb_keycode_t key = xkb_keymap_min_keycode(keymap); key <= xkb_keymap_max_keycode(keymap) && !sent; ++key) {
      if (key < 8) continue; // Wayland key events use evdev codes.
      for (xkb_level_index_t level = 0; level < 2; ++level) {
        const xkb_keysym_t* syms;
        if (xkb_keymap_key_get_syms_by_level(keymap, key, 0, level, &syms) != 1 || *syms != target) continue;
        struct wlr_keyboard_modifiers mods = {.depressed = level ? UINT32_C(1) << shift : 0};
        wlr_seat_keyboard_notify_modifiers(window->seat, &mods);
        wlr_seat_keyboard_notify_key(window->seat, time, key - 8, WL_KEYBOARD_KEY_STATE_PRESSED);
        wlr_seat_keyboard_notify_key(window->seat, time, key - 8, WL_KEYBOARD_KEY_STATE_RELEASED);
        sent = true;
        break;
      }
    }
  }
  wlr_seat_keyboard_notify_modifiers(window->seat, &window->keyboard.modifiers);
}

static struct wlr_surface* surface_at(struct View* view, float x, float y, double* sx, double* sy) {
#ifdef FEX_OUNCE_XWM
  if (view->x11) {
    struct wlr_surface* surface = view->x11->surface;
    return surface ? wlr_surface_surface_at(surface, x * surface->current.width,
      y * surface->current.height, sx, sy) : NULL;
  }
#endif
  struct wlr_xdg_surface* base = view->toplevel->base;
  const double px = x * base->geometry.width + base->geometry.x;
  const double py = y * base->geometry.height + base->geometry.y;
  return wlr_xdg_surface_surface_at(base, px, py, sx, sy);
}

void fex_wayland_window_pointer(struct FexWaylandWindow* window, uint64_t id, float x, float y,
    uint32_t time, uint32_t button, bool pressed) {
  struct wlr_seat* seat = window->seat;
  struct View* view = id ? find_view(window, id) : NULL;
  double sx, sy;
  struct wlr_surface* surface = view && view->mapped ? surface_at(view, x, y, &sx, &sy) : NULL;
  const bool grabbed = wlr_seat_pointer_has_grab(seat);
  if (surface) {
    if (button && pressed && !grabbed) focus(window, view);
    if (seat->pointer_state.focused_surface != surface && (grabbed || !seat->pointer_state.button_count))
      wlr_seat_pointer_notify_enter(seat, surface, sx, sy);
    if (seat->pointer_state.focused_surface == surface) wlr_seat_pointer_notify_motion(seat, time, sx, sy);
    if (button) wlr_seat_pointer_notify_button(seat, time, button, pressed);
  } else {
    if (grabbed) wlr_seat_pointer_notify_clear_focus(seat);
    if (button && (grabbed || (!pressed && seat->pointer_state.button_count)))
      wlr_seat_pointer_notify_button(seat, time, button, pressed);
    if (!seat->pointer_state.button_count) wlr_seat_pointer_notify_clear_focus(seat);
  }
  wlr_seat_pointer_notify_frame(seat);
}

void fex_wayland_window_scroll(struct FexWaylandWindow* window, uint32_t time, float x, float y) {
  if (x) wlr_seat_pointer_notify_axis(window->seat, time, WL_POINTER_AXIS_HORIZONTAL_SCROLL, x, 0,
      WL_POINTER_AXIS_SOURCE_CONTINUOUS, WL_POINTER_AXIS_RELATIVE_DIRECTION_IDENTICAL);
  if (y) wlr_seat_pointer_notify_axis(window->seat, time, WL_POINTER_AXIS_VERTICAL_SCROLL, y, 0,
      WL_POINTER_AXIS_SOURCE_CONTINUOUS, WL_POINTER_AXIS_RELATIVE_DIRECTION_IDENTICAL);
  wlr_seat_pointer_notify_frame(window->seat);
}

void fex_wayland_window_key(struct FexWaylandWindow* window, uint32_t time, uint32_t code, bool pressed) {
  struct wlr_keyboard_key_event event = {
    .time_msec = time, .keycode = code, .update_state = true,
    .state = pressed ? WL_KEYBOARD_KEY_STATE_PRESSED : WL_KEYBOARD_KEY_STATE_RELEASED,
  };
  wlr_seat_keyboard_notify_key(window->seat, time, code, event.state);
  wlr_keyboard_notify_key(&window->keyboard, &event);
}

void fex_wayland_window_touch(struct FexWaylandWindow* window, uint64_t id, float x, float y,
    uint32_t time, int32_t finger, unsigned phase) {
  struct wlr_seat* seat = window->seat;
  struct wlr_touch_point* point = wlr_seat_touch_get_point(seat, finger);
  if (phase == 2) {
    if (point) wlr_seat_touch_notify_up(seat, time, finger);
  } else {
    struct View* view = id ? find_view(window, id) : NULL;
    double sx, sy;
    struct wlr_surface* surface = view && view->mapped ? surface_at(view, x, y, &sx, &sy) : NULL;
    if (surface && !phase && !point) {
      focus(window, view);
      wlr_seat_touch_notify_down(seat, surface, time, finger, sx, sy);
    } else if (point && point->surface == surface) {
      wlr_seat_touch_notify_motion(seat, time, finger, sx, sy);
    }
  }
  wlr_seat_touch_notify_frame(seat);
}

struct LayerCollector {
  struct FexWaylandWindow* window;
  struct wlr_box geometry;
  struct FexWaylandLayer layers[128];
  size_t count;
  bool popup;
};

static void collect_layer(struct wlr_surface* surface, int x, int y, void* data) {
  struct LayerCollector* collector = data;
  struct Snapshot* snapshot = surface->data;
  if (!snapshot || !snapshot->pixels || collector->count == sizeof(collector->layers) / sizeof(collector->layers[0])) return;
  struct FexWaylandWindow* window = collector->window;
  wlr_surface_send_enter(surface, &window->output);
  wlr_surface_set_preferred_buffer_scale(surface, (int32_t)ceil(window->scale));
  wlr_fractional_scale_v1_notify_scale(surface, window->scale);
  struct wlr_fbox source;
  wlr_surface_get_buffer_source_box(surface, &source);
  wlr_fbox_transform(&source, &source, surface->current.transform, snapshot->width, snapshot->height);
  collector->layers[collector->count++] = (struct FexWaylandLayer) {
    .id = snapshot->id, .sequence = surface->current.seq, .pixels = snapshot->pixels,
    .width = snapshot->width, .height = snapshot->height,
    .stride = snapshot->width * 4, .x = x - collector->geometry.x, .y = y - collector->geometry.y,
    .logical_width = surface->current.width, .logical_height = surface->current.height,
    .src_x = source.x, .src_y = source.y, .src_width = source.width, .src_height = source.height,
    .transform = surface->current.transform, .alpha = snapshot->alpha, .popup = collector->popup,
  };
}

static void frame_done(struct wlr_surface* surface, int x, int y, void* time) {
  (void)x;
  (void)y;
  wlr_surface_send_frame_done(surface, time);
}

void fex_wayland_window_frame(struct FexWaylandWindow* window) {
  struct timespec now;
  clock_gettime(CLOCK_MONOTONIC, &now);
  struct View* view;
  wl_list_for_each(view, &window->views, link) {
#ifdef FEX_OUNCE_XWM
    if (view->x11) {
      const struct wlr_xwayland_surface* x11 = view->x11;
      struct wlr_surface* surface = x11->surface;
      if (view->dirty) {
        view->dirty = false;
        struct LayerCollector collector = {.window = window};
        if (surface && view->mapped && !view->minimized)
          wlr_surface_for_each_surface(surface, collect_layer, &collector);
        const struct View* parent = x11->parent ? x11->parent->data : NULL;
        const struct FexWaylandView frame = {
          .id = view->id, .order = view->order, .parent = parent ? parent->id : 0,
          .title = x11->title, .app_id = x11->class,
          .width = surface ? surface->current.width : x11->width,
          .height = surface ? surface->current.height : x11->height,
          .mapped = view->mapped, .active = window->active == view, .fullscreen = view->fullscreen,
          .client_decorated = x11->override_redirect, .maximized = view->maximized, .minimized = view->minimized,
          .layers = collector.layers, .layer_count = collector.count,
        };
        window->present(window->data, &frame);
      }
      if (surface && view->mapped && !view->minimized)
        wlr_surface_for_each_surface(surface, frame_done, &now);
      continue;
    }
#endif
    struct wlr_xdg_surface* base = view->toplevel->base;
    if (view->grab_edges && !window->seat->pointer_state.button_count && !wlr_seat_touch_num_points(window->seat)) {
      if (view->grab_edges != 16 && base->initialized) wlr_xdg_toplevel_set_resizing(view->toplevel, false);
      view->grab_edges = 0;
      view->dirty = true;
    }
    if (view->dirty) {
      view->dirty = false;
      struct LayerCollector collector = {.window = window, .geometry = base->geometry};
      if (view->mapped && !view->minimized) {
        wlr_surface_for_each_surface(base->surface, collect_layer, &collector);
        collector.popup = true;
        wlr_xdg_surface_for_each_popup_surface(base, collect_layer, &collector);
      }
      const struct wlr_xdg_toplevel_state* state = &view->toplevel->current;
      const struct View* parent = view->toplevel->parent ? view->toplevel->parent->base->data : NULL;
      const struct FexWaylandView frame = {
        .id = view->id, .order = view->order, .parent = parent ? parent->id : 0, .title = view->toplevel->title,
        .app_id = view->toplevel->app_id, .icon_name = view->icon_name, .icon_pixels = view->icon_pixels,
        .icon_width = view->icon_width, .icon_sequence = view->icon_sequence, .icon_alpha = view->icon_alpha,
        .width = base->geometry.width, .height = base->geometry.height,
        .min_width = state->min_width, .min_height = state->min_height,
        .max_width = state->max_width, .max_height = state->max_height,
        .grab_edges = view->grab_edges,
        .mapped = view->mapped, .active = window->active == view, .fullscreen = state->fullscreen,
        .client_decorated = !server_decorated(view),
        .maximized = state->maximized, .minimized = view->minimized,
        .layers = collector.layers, .layer_count = collector.count,
      };
      window->present(window->data, &frame);
    }
    if (view->mapped && !view->minimized) wlr_xdg_surface_for_each_surface(base, frame_done, &now);
  }
}
