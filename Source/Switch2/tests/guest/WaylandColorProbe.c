// SPDX-License-Identifier: MIT
#define _GNU_SOURCE
#include "text-input-client-protocol.h"
#include "xdg-shell-client-protocol.h"

#include <stdbool.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>
#include <wayland-client.h>

struct State {
  struct wl_compositor *compositor;
  struct wl_shm *shm;
  struct xdg_wm_base *shell;
  struct wl_seat *seat;
  struct wl_keyboard *keyboard;
  struct zwp_text_input_manager_v3 *text_manager;
  struct zwp_text_input_v3 *text_input;
  struct wl_data_device_manager *data_manager;
  struct wl_subcompositor *subcompositor;
  struct wl_data_offer *offer;
  uint32_t keyboard_serial;
  bool configured, frame_done, closed;
  bool desktop, workspace, fullscreen, text_received, keymap_received, resized, clipboard_sent;
  int width, height;
};

static void ping(void *data, struct xdg_wm_base *shell, uint32_t serial) {
  (void)data;
  xdg_wm_base_pong(shell, serial);
}
static void global(void *data, struct wl_registry *registry, uint32_t name, const char *interface, uint32_t version) {
  (void)version;
  struct State *state = data;
  if (!strcmp(interface, "wl_compositor")) state->compositor = wl_registry_bind(registry, name, &wl_compositor_interface, 1);
  if (!strcmp(interface, "wl_shm")) state->shm = wl_registry_bind(registry, name, &wl_shm_interface, 1);
  if ((state->desktop || state->workspace) && !strcmp(interface, "wl_seat"))
    state->seat = wl_registry_bind(registry, name, &wl_seat_interface, 1);
  if (state->workspace && !strcmp(interface, "wl_data_device_manager"))
    state->data_manager = wl_registry_bind(registry, name, &wl_data_device_manager_interface, 1);
  if (state->workspace && !strcmp(interface, "wl_subcompositor"))
    state->subcompositor = wl_registry_bind(registry, name, &wl_subcompositor_interface, 1);
  if (state->desktop && !strcmp(interface, "zwp_text_input_manager_v3"))
    state->text_manager = wl_registry_bind(registry, name, &zwp_text_input_manager_v3_interface, 1);
  if (!strcmp(interface, "xdg_wm_base")) {
    static const struct xdg_wm_base_listener listener = {ping};
    state->shell = wl_registry_bind(registry, name, &xdg_wm_base_interface, 1);
    xdg_wm_base_add_listener(state->shell, &listener, state);
  }
}
static void global_remove(void *data, struct wl_registry *registry, uint32_t name) {
  (void)data; (void)registry; (void)name;
}
static void configure(void *data, struct xdg_surface *surface, uint32_t serial) {
  ((struct State *)data)->configured = true;
  xdg_surface_ack_configure(surface, serial);
}
static void toplevel_configure(void *data, struct xdg_toplevel *toplevel, int32_t width, int32_t height, struct wl_array *states) {
  (void)toplevel;
  struct State *state = data;
  if (!state->desktop) return;
  if (width > 0 && height > 0) {
    state->width = width;
    state->height = height;
  }
  state->fullscreen = false;
  uint32_t *value;
  wl_array_for_each(value, states) state->fullscreen |= *value == XDG_TOPLEVEL_STATE_FULLSCREEN;
}
static void toplevel_close(void *data, struct xdg_toplevel *toplevel) {
  (void)toplevel;
  ((struct State *)data)->closed = true;
}
static void frame_done(void *data, struct wl_callback *callback, uint32_t time) {
  (void)time;
  ((struct State *)data)->frame_done = true;
  wl_callback_destroy(callback);
}
static void buffer_release(void *data, struct wl_buffer *buffer) {
  (void)buffer;
  *(bool *)data = true;
}

static void keymap(void *data, struct wl_keyboard *keyboard, uint32_t format, int32_t fd, uint32_t size) {
  (void)keyboard;
  struct State *state = data;
  if (format == WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1 && size > 10) {
    const char *map = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (map != MAP_FAILED) {
      state->keymap_received = !memcmp(map, "xkb_keymap", 10);
      munmap((void *)map, size);
    }
  }
  if (!state->keymap_received) fputs("Wayland keyboard keymap could not be mapped.\n", stderr);
  close(fd);
}
static void key_enter(void *data, struct wl_keyboard *keyboard, uint32_t serial, struct wl_surface *surface, struct wl_array *keys) {
  (void)keyboard; (void)surface; (void)keys;
  ((struct State *)data)->keyboard_serial = serial;
}
static void key_leave(void *data, struct wl_keyboard *keyboard, uint32_t serial, struct wl_surface *surface) {
  (void)data; (void)keyboard; (void)serial; (void)surface;
}
static void key(void *data, struct wl_keyboard *keyboard, uint32_t serial, uint32_t time, uint32_t code, uint32_t state) {
  (void)data; (void)keyboard; (void)serial; (void)time; (void)code; (void)state;
}
static void modifiers(void *data, struct wl_keyboard *keyboard, uint32_t serial, uint32_t depressed,
                      uint32_t latched, uint32_t locked, uint32_t group) {
  (void)data; (void)keyboard; (void)serial; (void)depressed; (void)latched; (void)locked; (void)group;
}
static void seat_capabilities(void *data, struct wl_seat *seat, uint32_t caps) {
  struct State *state = data;
  static const struct wl_keyboard_listener listener = {
    .keymap = keymap, .enter = key_enter, .leave = key_leave, .key = key, .modifiers = modifiers,
  };
  if (!state->keyboard && (caps & WL_SEAT_CAPABILITY_KEYBOARD)) {
    state->keyboard = wl_seat_get_keyboard(seat);
    wl_keyboard_add_listener(state->keyboard, &listener, state);
  }
}
static void text_enter(void *data, struct zwp_text_input_v3 *input, struct wl_surface *surface) {
  (void)data; (void)surface;
  zwp_text_input_v3_enable(input);
  zwp_text_input_v3_commit(input);
}
static void text_leave(void *data, struct zwp_text_input_v3 *input, struct wl_surface *surface) {
  (void)data; (void)input; (void)surface;
}
static void text_preedit(void *data, struct zwp_text_input_v3 *input, const char *text, int32_t begin, int32_t end) {
  (void)data; (void)input; (void)text; (void)begin; (void)end;
}
static void text_commit(void *data, struct zwp_text_input_v3 *input, const char *text) {
  (void)input;
  if (text && !strcmp(text, "fex")) ((struct State *)data)->text_received = true;
}
static void text_delete(void *data, struct zwp_text_input_v3 *input, uint32_t before, uint32_t after) {
  (void)data; (void)input; (void)before; (void)after;
}
static void text_done(void *data, struct zwp_text_input_v3 *input, uint32_t serial) {
  (void)data; (void)input; (void)serial;
}

static const char clipboard_text[] = "fex wayland clipboard";

static void offer_type(void *data, struct wl_data_offer *offer, const char *type) {
  (void)data; (void)offer; (void)type;
}
static void data_offer(void *data, struct wl_data_device *device, struct wl_data_offer *offer) {
  (void)data; (void)device;
  static const struct wl_data_offer_listener listener = {.offer = offer_type};
  wl_data_offer_add_listener(offer, &listener, NULL);
}
static void data_selection(void *data, struct wl_data_device *device, struct wl_data_offer *offer) {
  (void)device;
  struct State *state = data;
  if (state->offer) wl_data_offer_destroy(state->offer);
  state->offer = offer;
}
static void data_target(void *data, struct wl_data_source *source, const char *type) {
  (void)data; (void)source; (void)type;
}
static void data_send(void *data, struct wl_data_source *source, const char *type, int32_t fd) {
  (void)source;
  if (!strcmp(type, "text/plain"))
    ((struct State *)data)->clipboard_sent = write(fd, clipboard_text, sizeof(clipboard_text)) == sizeof(clipboard_text);
  close(fd);
}
static void data_cancelled(void *data, struct wl_data_source *source) {
  (void)data; (void)source;
}

static bool check_workspace(struct wl_display *display, struct State *state, struct wl_shm_pool *pool,
                            uint32_t *pixels, int slot_bytes) {
  // The primary surface already mapped and holds a real keyboard-enter serial.
  if (!state->data_manager || !state->subcompositor || !state->seat || !state->keyboard_serial) return false;
  static const struct wl_data_device_listener device_listener = {.data_offer = data_offer, .selection = data_selection};
  static const struct wl_data_source_listener source_listener = {.target = data_target, .send = data_send, .cancelled = data_cancelled};
  struct wl_data_device *device = wl_data_device_manager_get_data_device(state->data_manager, state->seat);
  wl_data_device_add_listener(device, &device_listener, state);
  struct wl_data_source *source = wl_data_device_manager_create_data_source(state->data_manager);
  wl_data_source_add_listener(source, &source_listener, state);
  wl_data_source_offer(source, "text/plain");
  wl_data_device_set_selection(device, source, state->keyboard_serial);
  if (wl_display_roundtrip(display) < 0 || !state->offer) return false;
  int pipe_fds[2];
  if (pipe2(pipe_fds, O_NONBLOCK | O_CLOEXEC) < 0) return false;
  wl_data_offer_receive(state->offer, "text/plain", pipe_fds[1]);
  close(pipe_fds[1]);
  bool same = false;
  for (int attempt = 0; attempt < 4 && wl_display_roundtrip(display) >= 0; ++attempt) {
    char received[sizeof(clipboard_text)];
    const ssize_t count = read(pipe_fds[0], received, sizeof(received));
    if (count == sizeof(received)) {
      same = state->clipboard_sent && !memcmp(received, clipboard_text, sizeof(received));
      break;
    }
  }
  close(pipe_fds[0]);
  wl_data_offer_destroy(state->offer);
  state->offer = NULL;
  wl_data_source_destroy(source);
  wl_data_device_destroy(device);
  if (!same) return false;
  puts("Wayland clipboard pipe passed.");

  static const struct xdg_surface_listener surface_listener = {configure};
  static const struct xdg_toplevel_listener toplevel_listener = {.configure = toplevel_configure, .close = toplevel_close};
  static const struct wl_callback_listener frame_listener = {frame_done};
  struct wl_surface *surface = wl_compositor_create_surface(state->compositor);
  struct xdg_surface *xdg = xdg_wm_base_get_xdg_surface(state->shell, surface);
  struct xdg_toplevel *top = xdg_surface_get_toplevel(xdg);
  xdg_surface_add_listener(xdg, &surface_listener, state);
  xdg_toplevel_add_listener(top, &toplevel_listener, state);
  xdg_toplevel_set_title(top, "Wayland second window");
  state->configured = false;
  wl_surface_commit(surface);
  while (!state->configured) if (wl_display_dispatch(display) < 0) return false;
  enum {w = 160, h = 96};
  uint32_t *image = pixels + 2 * (slot_bytes / sizeof(*pixels));
  for (int i = 0; i < w * h; ++i) image[i] = 0xff00ff;
  struct wl_buffer *buffer = wl_shm_pool_create_buffer(pool, 2 * slot_bytes, w, h, w * 4, WL_SHM_FORMAT_XRGB8888);
  const int child_offset = 2 * slot_bytes + w * h * 4;
  uint32_t *child_pixels = pixels + child_offset / sizeof(*pixels);
  for (int i = 0; i < 16 * 16; ++i) child_pixels[i] = 0x00ffff;
  struct wl_buffer *child_buffer = wl_shm_pool_create_buffer(pool, child_offset, 16, 16, 64, WL_SHM_FORMAT_XRGB8888);
  struct wl_surface *child = wl_compositor_create_surface(state->compositor);
  struct wl_subsurface *sub = wl_subcompositor_get_subsurface(state->subcompositor, child, surface);
  wl_subsurface_set_position(sub, 32, 24);
  wl_surface_attach(child, child_buffer, 0, 0);
  wl_surface_damage(child, 0, 0, 16, 16);
  wl_surface_commit(child);
  wl_surface_attach(surface, buffer, 0, 0);
  wl_surface_damage(surface, 0, 0, w, h);
  state->frame_done = false;
  wl_callback_add_listener(wl_surface_frame(surface), &frame_listener, state);
  wl_surface_commit(surface);
  while (!state->frame_done) if (wl_display_dispatch(display) < 0) return false;
  for (int i = 0; i < 12; ++i) if (wl_display_roundtrip(display) < 0) return false;
  wl_subsurface_destroy(sub);
  wl_surface_destroy(child);
  wl_buffer_destroy(child_buffer);
  wl_buffer_destroy(buffer);
  xdg_toplevel_destroy(top);
  xdg_surface_destroy(xdg);
  wl_surface_destroy(surface);
  return wl_display_roundtrip(display) >= 0;
}

static bool check_socket(struct wl_display *display, const char *name) {
  const char *runtime = getenv("XDG_RUNTIME_DIR");
  const uid_t owner = getuid() ? getuid() : 1000;
  struct stat info;
  if (!runtime || stat(runtime, &info) || !S_ISDIR(info.st_mode) ||
      (info.st_mode & 07777) != 0700 || info.st_uid != owner) return false;
  if (!name) name = getenv("WAYLAND_DISPLAY");
  if (!name || !*name) name = "wayland-0";
  struct sockaddr_un peer = {0};
  char path[sizeof(peer.sun_path)];
  int size = name[0] == '/' ? snprintf(path, sizeof(path), "%s", name)
                            : snprintf(path, sizeof(path), "%s/%s", runtime, name);
  if (size < 0 || (size_t)size >= sizeof(path) || stat(path, &info) ||
      !S_ISSOCK(info.st_mode) || info.st_uid != owner) return false;
  const int fd = wl_display_get_fd(display);
  socklen_t length = sizeof(peer);
  if (getpeername(fd, (struct sockaddr *)&peer, &length) || peer.sun_family != AF_UNIX ||
      strcmp(peer.sun_path, path)) return false;
  struct ucred creds;
  length = sizeof(creds);
  return !getsockopt(fd, SOL_SOCKET, SO_PEERCRED, &creds, &length) &&
         length == sizeof(creds) && creds.uid == owner;
}

static int suite_results(unsigned passed, const char *failure) {
  const unsigned total = 6;
  const unsigned failed = failure != NULL;
  const unsigned skipped = total - passed - failed;
  if (failure) printf("# failed: %s\n", failure);
  printf("# display-suite summary: %u/%u/%u (passed/failed/skipped)\n", passed, failed, skipped);
  // Same line as every suite: its name, then passed, failed and skipped. The
  // runner creates the file; opening it without O_CREAT also works in a sticky /tmp.
  const char *path = getenv("FEX_SUITE_RESULTS");
  if (path) {
    const int results = open(path, O_WRONLY | O_APPEND | O_CLOEXEC);
    if (results < 0) return 1;
    const int wrote = dprintf(results, "display-suite %u %u %u\n", passed, failed, skipped);
    if (close(results) || wrote < 0) return 1;
  }
  return failed ? 1 : 42;
}

int main(int argc, char **argv) {
  enum {max_width = 3840, max_height = 2160};
  static const struct wl_registry_listener registry_listener = {global, global_remove};
  static const struct xdg_surface_listener surface_listener = {configure};
  static const struct xdg_toplevel_listener toplevel_listener = {.configure = toplevel_configure, .close = toplevel_close};
  static const struct wl_callback_listener frame_listener = {frame_done};
  static const struct wl_buffer_listener buffer_listener = {buffer_release};

  const bool keyboard_only = argc > 1 && !strcmp(argv[1], "--desktop-keyboard");
  const bool suite = argc > 1 && !strcmp(argv[1], "--suite");
  unsigned passed = 0;
  struct State state = {.width = 320, .height = 180, .workspace = suite || (argc > 1 && !strcmp(argv[1], "--workspace")),
                        .desktop = keyboard_only || (argc > 1 && !strcmp(argv[1], "--desktop"))};
  const char *name = !state.desktop && !state.workspace && argc > 1 ? argv[1] : NULL;
  const int slot_bytes = (state.desktop ? max_width * max_height : state.width * state.height) * sizeof(uint32_t);
  const int pool_bytes = (state.workspace ? 3 : 2) * slot_bytes;
  alarm(state.desktop ? 75 : 45);
  const char *stage = "connecting";
  const bool inherited_socket = getenv("WAYLAND_SOCKET") != NULL;
  if (suite && !inherited_socket && !getenv("XDG_RUNTIME_DIR")) {
    // Started outside a desktop or display probe: there is no compositor to test.
    puts("# skipped: no Wayland compositor (XDG_RUNTIME_DIR is not set)");
    return suite_results(passed, NULL);
  }
  struct wl_display *display = wl_display_connect(name);
  if (!display) { perror("Wayland display"); return suite ? suite_results(passed, stage) : 1; }
  if (!inherited_socket && !check_socket(display, name)) {
    fputs("Wayland pathname socket or peer credentials check failed.\n", stderr);
    wl_display_disconnect(display);
    return suite ? suite_results(passed, "checking socket credentials and path") : 1;
  }
  ++passed;
  struct wl_registry *registry = wl_display_get_registry(display);
  struct wl_surface *surface = NULL;
  struct xdg_surface *role = NULL;
  struct xdg_toplevel *toplevel = NULL;
  struct wl_buffer *buffers[2] = {NULL, NULL};
  struct wl_shm_pool *pool = NULL;
  int buffer_width[2] = {0}, buffer_height[2] = {0};
  bool released[2] = {true, true};
  uint32_t *pixels = MAP_FAILED;
  int fd = -1, status = 1;

  stage = "discovering globals";
  wl_registry_add_listener(registry, &registry_listener, &state);
  if (wl_display_roundtrip(display) < 0 || !state.compositor || !state.shm || !state.shell) goto cleanup;
  if (state.workspace && (!state.seat || !state.data_manager || !state.subcompositor)) goto cleanup;
  ++passed;
  if (state.desktop || state.workspace) {
    stage = "binding seat and text input";
    if (!state.seat || (state.desktop && !state.text_manager)) goto cleanup;
    static const struct wl_seat_listener seat_listener = {.capabilities = seat_capabilities};
    static const struct zwp_text_input_v3_listener text_listener = {
      .enter = text_enter, .leave = text_leave, .preedit_string = text_preedit, .commit_string = text_commit,
      .delete_surrounding_text = text_delete, .done = text_done,
    };
    wl_seat_add_listener(state.seat, &seat_listener, &state);
    if (state.text_manager) {
      state.text_input = zwp_text_input_manager_v3_get_text_input(state.text_manager, state.seat);
      zwp_text_input_v3_add_listener(state.text_input, &text_listener, &state);
    }
  }
  stage = "configuring xdg toplevel";
  surface = wl_compositor_create_surface(state.compositor);
  role = xdg_wm_base_get_xdg_surface(state.shell, surface);
  xdg_surface_add_listener(role, &surface_listener, &state);
  toplevel = xdg_surface_get_toplevel(role);
  xdg_toplevel_add_listener(toplevel, &toplevel_listener, &state);
  xdg_toplevel_set_title(toplevel, "FEX Wayland color probe");
  wl_surface_commit(surface);
  while (!state.configured && !state.closed) {
    if (wl_display_dispatch(display) < 0) goto cleanup;
  }
  if (state.closed) goto cleanup;
  ++passed;

  stage = "creating wl_shm pool";
  fd = memfd_create("fex-wayland-colors", MFD_CLOEXEC);
  if (fd < 0 || ftruncate(fd, pool_bytes) < 0) goto cleanup;
  pixels = mmap(NULL, pool_bytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (pixels == MAP_FAILED) goto cleanup;
  pool = wl_shm_create_pool(state.shm, fd, pool_bytes);
  close(fd);
  fd = -1;
  ++passed;
  stage = "presenting shared pixels";
  int initial_width = state.width, initial_height = state.height;
  bool fullscreen_requested = false;
  unsigned fullscreen_frames = 0;
  for (unsigned frame = 0; !state.closed && (state.desktop ? fullscreen_frames < 60 : frame < 120); ++frame) {
    const unsigned index = frame % 2;
    while (!released[index] && !state.closed) {
      if (wl_display_dispatch(display) < 0) goto cleanup;
    }
    if (state.closed) break;
    const int width = state.width, height = state.height;
    if (width <= 0 || width > max_width || height <= 0 || height > max_height) {
      fprintf(stderr, "Wayland configure size outside probe bounds: %d x %d.\n", width, height);
      goto cleanup;
    }
    if (state.desktop && frame == 30) {
      initial_width = width;
      initial_height = height;
      puts(keyboard_only ? "Press both sticks and enter fex." : "Resize the window, then press both sticks and enter fex.");
    }
    if (state.desktop && frame > 30 && !fullscreen_requested) {
      if (!state.resized && (width != initial_width || height != initial_height)) {
        state.resized = true;
        puts("Wayland resize passed.");
      }
      if ((keyboard_only || state.resized) && state.text_received && state.keymap_received) {
        puts("Wayland keymap FD and text input passed.");
        xdg_toplevel_set_fullscreen(toplevel, NULL);
        fullscreen_requested = true;
      }
    }
    if (state.fullscreen) ++fullscreen_frames;
    if (buffer_width[index] != width || buffer_height[index] != height) {
      if (buffers[index]) wl_buffer_destroy(buffers[index]);
      buffers[index] = wl_shm_pool_create_buffer(pool, index * slot_bytes, width, height,
          width * sizeof(uint32_t), WL_SHM_FORMAT_XRGB8888);
      wl_buffer_add_listener(buffers[index], &buffer_listener, &released[index]);
      buffer_width[index] = width;
      buffer_height[index] = height;
    }
    uint32_t *image = pixels + index * (slot_bytes / sizeof(uint32_t));
    for (int y = 0; y < height; ++y) {
      uint32_t *row = image + y * width;
      const unsigned shade = y * 128 / height;
      for (int x = 0; x < width;) {
        const unsigned band = (x / 24 + frame / 3) % 3;
        const uint32_t color = (0xffu << (band * 8)) | (shade << ((band + 1) % 3 * 8));
        const int end = x + 24 < width ? x + 24 : width;
        for (; x < end; ++x) row[x] = color;
      }
    }
    released[index] = state.frame_done = false;
    struct wl_callback *callback = wl_surface_frame(surface);
    wl_callback_add_listener(callback, &frame_listener, &state);
    wl_surface_attach(surface, buffers[index], 0, 0);
    wl_surface_damage(surface, 0, 0, width, height);
    wl_surface_commit(surface);
    while (!state.frame_done && !state.closed) {
      if (wl_display_dispatch(display) < 0) goto cleanup;
    }
    if (state.workspace && frame == 10) {
      stage = "checking clipboard and multiple windows";
      if (!state.keymap_received || !check_workspace(display, &state, pool, pixels, slot_bytes)) goto cleanup;
      ++passed;
      stage = "presenting shared pixels";
    }
  }
  if (!state.closed) { status = 42; ++passed; }

cleanup:
  if (status == 42) {
    if (state.desktop) puts("Wayland fullscreen passed.");
    puts("Wayland shared-buffer animation passed.");
  }
  else if (state.closed) fputs("Wayland probe closed before completing.\n", stderr);
  else fprintf(stderr, "Wayland shared-buffer probe failed while %s (display error %d).\n", stage, wl_display_get_error(display));
  for (unsigned i = 0; i < 2; ++i) if (buffers[i]) wl_buffer_destroy(buffers[i]);
  if (pool) wl_shm_pool_destroy(pool);
  if (fd >= 0) close(fd);
  if (pixels != MAP_FAILED) munmap(pixels, pool_bytes);
  if (toplevel) xdg_toplevel_destroy(toplevel);
  if (role) xdg_surface_destroy(role);
  if (surface) wl_surface_destroy(surface);
  if (state.shell) xdg_wm_base_destroy(state.shell);
  if (state.shm) wl_shm_destroy(state.shm);
  if (state.compositor) wl_compositor_destroy(state.compositor);
  if (state.text_input) zwp_text_input_v3_destroy(state.text_input);
  if (state.text_manager) zwp_text_input_manager_v3_destroy(state.text_manager);
  if (state.keyboard) wl_keyboard_destroy(state.keyboard);
  if (state.seat) wl_seat_destroy(state.seat);
  if (state.data_manager) wl_data_device_manager_destroy(state.data_manager);
  if (state.subcompositor) wl_subcompositor_destroy(state.subcompositor);
  wl_registry_destroy(registry);
  wl_display_disconnect(display);
  return suite ? suite_results(passed, status == 42 ? NULL : stage) : status;
}
