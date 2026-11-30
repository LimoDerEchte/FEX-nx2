# Milestone 7: FEX desktop session (Wayland compositor)

Status: plan written 2026-11-28 from the user's joint spec (`fex-switch2-joint-spec.md`, Part 3, dated
2026-11-27). Not started: Milestone 6 must be finished first. Review the "Decisions that change the spec" section with the user
before Task 1 starts.

Goal: Launch Desktop on Home starts a Wayland desktop session drawn by the launcher. Unmodified x86-64 Linux apps
from the RootFS (Dolphin, a browser, X11 apps through XWayland) open in it as normal windows, and you can use them
with the controller, the Joy-Con mouse or touch. End session returns to Home with Launch Desktop focused.

Order: after Milestone 6 (non-PIE executables), before Milestone 8 (32-bit guests) and Milestone 9 (graphics acceleration). The first Wayland
experiments are on branch `shelf/graphics` (0.12.x). Copy the parts this plan names from there. Do not merge the branch.

## What the spec covers and what already exists

- Spec Part 1 (launcher UI) and Part 2 (dark and light themes) are already built ([LauncherUiPlan.md](LauncherUiPlan.md),
  `ui/`). The Vulkan 2D renderer (`ui/render/Renderer.h`), the tokens (`ui/theme_dark.cpp`, `ui/theme_light.cpp`), fonts,
  icons, the focus/input core and the `check-ui-colors` hex-literal check all exist. This milestone adds only the new
  desktop tokens from Part 3 and enables the Launch Desktop card. Today the card is disabled in
  `launcher/LauncherBackend.cpp` (`Desktop()` returns "Needs graphics support").
- Spec Part 3 (desktop session) is this milestone.

## Findings from the codebase and from `shelf/graphics`

- **Horizon is not Linux.** The console runs Horizon OS, not a Linux kernel (memory: console runs on HOS, not
  Atmosphère). It has no DRM/KMS, no libinput, no udev and no host AF_UNIX. A homebrew title also cannot start a
  second native process. The spec's "one native ARM64 compositor process next to FEX" therefore becomes compositor
  code that runs inside the launcher NRO. Guest apps already run in the same process, on their own host threads
  (multithreading milestone, b588df4c3).
- **Ounce toolchain limits** (shelf `NextMilestone.md`, "Native wlroots feasibility"):
  - The headers have no epoll, signalfd or timerfd, and `socketpair` returns ENOSYS.
  - Stock libwayland-server stops at `SFD_CLOEXEC`.
  - wlroots 0.20.2 always needs libdrm headers, xkbcommon and Pixman. Its headless and nested Wayland backends
    are always built.
- **What worked on the console in 0.12.x:**
  - `OunceWaylandLoop.c` is a poll-based `wl_event_loop` replacement with timers, idle callbacks and synthetic
    readiness.
  - `wayland-1.26.0-transport.patch` adds `fex_wayland_create_client`, a libwayland server client that sends and
    receives through callbacks instead of a socket fd.
  - `OunceShm.cpp` maps a guest `GuestMemoryFile` (memfd) as a retained native mapping through a newlib devoptab
    descriptor.
  - `wlroots-0.20.2-ounce-shm.patch` makes `wlr_shm` use that import.
  - The 0.12.2 round trip and the 0.12.3 first visible `wl_shm` window from a stock x86-64 libwayland client
    passed on hardware (user confirmed).
  - Vulkan presentation through VI2 passed at 0.12.8. Today the launcher's own Vulkan renderer owns the display.
- **Guest side already in place:**
  - `runtime/ipc/GuestSocket.h` has AF_UNIX stream sockets with SCM_RIGHTS and SCM_CREDENTIALS
    (GuestRuntime.cpp ~14624–14834).
  - memfd is backed by `GuestMemoryFile`.
  - M5 added the controller, keyboard and mouse feed (`runtime/process/GuestInputFeed.h`) and `/dev/input`.
  - The guest has no `XDG_RUNTIME_DIR`, `/run/user/<uid>` or `WAYLAND_DISPLAY` today.
- **The home folder is inside the RootFS.** `GuestRootfsInstall.h` creates `/home/<user>` in the image
  (`DefaultHome` `/home/fex`). The spec wants it outside the RootFS so that it survives a RootFS swap.

## Decisions that change the spec (orchestrator, for user review)

The user said the orchestrator decides implementation questions where the codebase dictates them. Each item
below gives the change and the reason.

1. **The compositor runs inside the launcher NRO, not as its own process** (Horizon limit above). It shares the
   launcher's Vulkan display and `ui::Renderer`, so no display handoff is needed. The desktop is an app mode of the
   launcher, like Shell. If the compositor crashes, the NRO crashes. "Session crash returns to Home" can therefore
   only apply to guest crashes: Xwayland, an app, or the session bus.
2. **wlroots 0.20.2 handles protocol and state only.** The pinned release keeps the patches the shelf already has.
   The build disables all wlroots backends, renderers and allocators. A new FEX backend
   (`desktop/backend/FexBackend.c`) provides one `wlr_output` at the console resolution and the input devices.
   The compositor draws client buffers and decorations itself with `ui::Renderer` and does not use `wlr_scene` or
   `wlr_renderer`. Labwc remains the behaviour reference, as the spec says. This is the spec's "render with the
   launcher's 2D layer", made concrete.
3. **CPU buffers only in M7.** `wl_shm` is the only buffer type. `linux-dmabuf-v1`, dmabuf pass-through and guest
   GL/Vulkan buffer sharing move to Milestone 9. Advertising `linux-dmabuf-v1` with no GPU buffer path would fake
   support. GL clients use the RootFS's Mesa llvmpipe through its Wayland `wl_shm` path.
4. **Steam moves to Milestone 8.** The Steam client is 32-bit (`ubuntu12_32`), so it cannot run before M8. M7 tests
   XWayland with x86-64 X11 apps from Ubuntu packages: `xterm`, `x11-apps` (`xeyes`) and `mesa-utils` (`glxgears`).
   The Steam checks are added to Milestone 8's acceptance.
5. **Browser: Falkon** (Qt WebEngine, a normal deb). Ubuntu 24.04's `firefox` and `chromium` packages are snap
   stubs, and snapd cannot run here. Epiphany (`epiphany-browser`) is the second test browser, so the plan covers
   GTK and WebKit too.
6. **App SVG renderer: lunasvg 3.x** (C++, MIT). librsvg and resvg need a Rust toolchain, which the spec rules out.
   Breeze icons use `<style>` and `currentColor`, which nanosvg does not support. nanosvg stays for the UI glyphs.
7. **Settings rows stay real only** (memory: UI settings real only). M7 adds no "Desktop session" enum and no
   "Display server" enum: the FEX desktop is the only session that works. Full desktops (Plasma and others) and a
   custom start command are backlog items. Each will add its row when it works. M7 adds one real row: Desktop >
   Reduce motion (toggle, app `reduce_motion`), which the spec's animations require. Pinned apps are edited from the
   bar, not from Settings.
8. **Games and controller routing.** When a fullscreen client has focus, the controller goes to that client as the
   M5 evdev gamepad, and the cursor mapping is off. Holding − for 1 s gives the controller back to the desktop and
   shows the bar. This is the same chord M5 uses to return to the launcher. The console Home button is reserved by
   Horizon, so it cannot be the spec's "Home shows the bar". In windowed mode the controller drives the cursor
   (spec Input table), and no evdev gamepad events are sent. Otherwise one button press would arrive twice.
9. **Home folder outside the RootFS.** Home moves to `sdmc:/fex/home/<user>` and is mounted at `/home/<user>`
   through the existing mount layer, with the same inode store semantics as the RootFS tree. An existing in-image
   home is moved once, on first start of the new version.
10. **Desktop packages come from the distro.** RootFS setup gets a "Desktop apps" package set (`xwayland`, `dolphin`,
    `breeze-icon-theme`, `hicolor-icon-theme`, `falkon`, `epiphany-browser`, `xterm`, `x11-apps`, `mesa-utils`,
    `dbus-user-session`, `fonts-noto-core`). It installs through apt into the RootFS. No project files go into the
    RootFS. The passwd entry for the user is distro config written the way `useradd` writes it, which is what
    happens today.
11. **Wayland socket is `/run/user/<uid>/wayland-0`.** The runtime creates `/run/user/<uid>` as a 0700 tmpfs owned
    by the session user, as logind does. The session environment sets `XDG_RUNTIME_DIR`, `WAYLAND_DISPLAY=wayland-0`
    and, once Xwayland is up, `DISPLAY=:0`. It also sets `XDG_SESSION_TYPE=wayland`, `XDG_CURRENT_DESKTOP=FEX`,
    `QT_QPA_PLATFORM=wayland` and `GDK_BACKEND=wayland,x11`. These are the same variables a Linux session manager
    exports, not per-app workarounds.
12. **Output scale.** The output keeps the spec's `s = height / 720`. Clients see integer `wl_output` scale `ceil(s)`
    and `wp_fractional_scale_v1` with the exact value (1.5 handheld). A client without fractional scale renders at
    the integer scale, and the compositor scales it down.

**Open questions for the user** (the plan continues with the default shown):
- Volume tray button: if the homebrew SDK gives no system volume read or write, the button is drawn disabled with a
  reason line (default). The other choice is an app-level mixer volume.
- Lock (start-menu footer): there is no screen locker in M7. The button is drawn disabled with "Not available yet"
  (default). The other choice is to drop it until a locker exists.

## Architecture

```text
 launcher NRO (one Horizon process)
 ┌─────────────────────────────────────────────────────────────────────────────┐
 │ ui::App ── DesktopScreen ── desktop::Session                                  │
 │              │                ├─ wl_display + OunceWaylandLoop (UI thread)    │
 │              │                ├─ wlroots types: compositor, xdg-shell, seat,  │
 │              │                │  layer-shell, data-device, text-input, ...    │
 │              │                ├─ FexBackend: wlr_output + input devices      │
 │              │                ├─ Wm: stacking, focus, move/resize, SSD        │
 │              │                ├─ Shell: bar, tray, start menu, OSK            │
 │              │                ├─ Icons: .desktop + icon theme + lunasvg       │
 │              │                └─ Xwm: wlr_xwayland over a bridged socket      │
 │              └─ ui::Renderer (Vulkan) draws surfaces, decorations, shell      │
 │ Switch2Guest runtime                                                          │
 │   DisplayBridge: listener at /run/user/<uid>/wayland-0, byte+fd stream        │
 │   per client, fd translation (memfd ⇄ retained mapping, opaque passthrough)   │
 │   guest threads: Dolphin, Falkon, Xwayland, dbus-daemon (x86-64 via FEX)      │
 └─────────────────────────────────────────────────────────────────────────────┘
```

- **Thread model.** One thread owns `wl_display`, the wlroots objects and rendering: the launcher's UI thread. Each
  frame it runs the loop with a timeout to the next vsync. It dispatches client requests, lays out, renders, presents,
  then sends `wl_callback.done` and `presentation-time` feedback with the present timestamp. Guest threads never touch
  wlroots objects. They queue bytes and descriptors into the per-client stream, and that stream signals the loop's
  synthetic readiness source.
- **Data path for a frame.** The client writes pixels into a memfd → `wl_shm_pool` imports it as a retained
  `GuestMemoryFile` mapping (no copy) → on `wl_surface.commit` the damaged rectangles are uploaded to a
  `ui::Renderer` texture through `UpdateTexture` → drawn in stacking order. Zero-copy sampling of guest memory
  through `VK_EXT_external_memory_host` is a measured follow-up (Task 7). It is kept only if the console shows a
  gain (AGENTS.md performance rule).
- **Source layout.** New code goes in `Source/Switch2/desktop/`. The runtime-side bridge goes in
  `Source/Switch2/runtime/display/`. Third-party build recipes and patches go in `Source/Switch2/ThirdParty/display/`.
  Built libraries go in `build/deps/` and are never committed. `desktop/` may include wlroots and Vulkan-free
  `ui/` headers. `check-ui-includes` keeps Vulkan and libnx out of everything except `ui/platform` and
  `ui/render`.

## Process

1. The tasks below run **one after another**, each implemented by **one Sonnet agent**. Never run two tasks at
   once. Each agent gets the "Global constraints" and its task text as a brief file in `.superpowers/sdd/`
   (`m7-task-<N>-brief.md`), writes its report next to it and returns status, a one-line test summary and
   concerns.
2. The orchestrator checks each report and runs the task's done-when commands before starting the next task. The
   orchestrator does all console debugging and root-cause work on crashes and hangs itself.
3. After the last task, **one Sonnet agent reviews the whole milestone** and writes
   `.superpowers/sdd/m7-review.md`, ranked by severity.
4. The **Opus orchestrator** fixes the findings, writes `display-suite.elf`, makes it pass natively, builds the
   NRO, hands the user console runs until acceptance passes, updates the checkpoint and commits once on `nx2`.

## Global constraints

- Follow `AGENTS.md`: real semantics, root causes, separate host, native and console evidence. Task agents do not
  commit.
- One build tree (`Source/Switch2/build/guest`, SD staging in `build/guest/sd`) and one NRO per console run.
  Per-launch test behaviour goes in sidecar files.
- `guest_nro` and every existing `make -C Source/Switch2 check-*` target keep passing, with 0 warnings in our
  code. The Linux and Windows FEX builds keep working. Nothing under `FEXCore/` changes in this milestone.
- Pin every third-party release by version and SHA-256: wayland 1.26.0, wlroots 0.20.2, pixman 0.46.x, libxkbcommon
  1.11.x, libffi 3.4.8, libxcb 1.17 with xcb-proto 1.17, xcb-util-wm 0.4.2, xcb-util-errors 1.0.1, lunasvg 3.x
  (pick the newest x.y.z at Task 1, at least two weeks old, and record it). Add each one's license to the About
  list (`ui/LicenseStore.cpp`) and to the staged `licenses/` folder.
- Colors only through theme tokens. The spec's new desktop tokens (`wall`, `wall_dot`, `title_focused`,
  `title_unfocused`) go into `ui/theme.h`, `ui/theme_dark.cpp` and `ui/theme_light.cpp` with the spec's values.
  `check-ui-colors` must cover `desktop/` too.
- Sizes in design units on 1280×720, scaled by `s = output_height / 720` and snapped to device pixels, as in
  Part 1.
- The RootFS stays clean: the compositor only reads `.desktop` files and icon themes there and treats each as
  optional. Assets (fallback icon, cursor, keymap, wallpaper) are embedded in the NRO (memory: NRO-only install).
  Desktop settings (pinned apps, reduce motion) go to `ui.json` in the FEX config folder.
- Every protocol the compositor advertises must work. A missing piece is listed in
  `Source/Switch2/docs/DisplayInventory.md` (new, one row per global: name, version, Done/Partial/Not offered, notes)
  and is not advertised until it works.
- Real app icons everywhere an app is shown. The spec's two-letter tiles never ship.
- Do not bump the launcher version. The orchestrator bumps it for console runs (three places: memory note).

## Tasks

### Task 1: native display libraries and the build

Goal: the NRO links libwayland-server, wlroots and their dependencies, built from pinned sources for Ounce. The same
sources also build for the Linux host, so tests can run.

- `Source/Switch2/ThirdParty/display/Fetch.py`: downloads each pinned tarball into `build/deps/src/`, checks its
  SHA-256 and applies the patches in `ThirdParty/display/patches/` in name order. It refuses a hash mismatch.
- Meson cross file `ThirdParty/display/ounce-cross.ini`, generated from `Toolchain.cmake` values, plus
  `ThirdParty/display/Build.py --target {ounce,host}`. Build output goes to `build/deps/<target>/` as static
  libraries and headers. Wire both scripts into `CMakeLists.txt` (guest_nro depends on the ounce deps) and into the
  `Makefile` (`make display-deps`, `make display-deps-host`).
- Bring from `shelf/graphics` and rebase onto these versions:
  - `wayland-1.26.0-ounce.patch` and `wayland-1.26.0-transport.patch`.
  - `wlroots-0.20.2-ounce-shm.patch`.
  - `OunceWaylandLoop.c/.h` → `desktop/loop/`.
  - `OunceShm.cpp/.h` → `runtime/display/`.
  - The `WaylandStream.h` design, used by Task 2.
- New wlroots patch `wlroots-0.20.2-no-backends.patch`: builds without the headless and nested Wayland backends and
  without libwayland-client, and lets `wlr_compositor_create` take a NULL renderer. Upstream already allows a NULL
  renderer in this version; check it and drop that hunk if it is not needed.
- xkbcommon on Ounce has no XKB data directory. Build time compiles the `us` keymap (evdev rules, pc105) from the
  pinned xkeyboard-config into a text keymap. Embed it in the NRO as a romfs asset (`desktop/assets/keymap-us.xkb`,
  generated, not committed) and load it with `xkb_keymap_new_from_string`. Add it to `check-nro-assets`. Other
  layouts are a backlog item.
- Native Xwayland support needs libxcb, xcb-util-wm and xcb-util-errors for wlroots' `xwayland` feature. Build them
  here. Task 7 uses them.
- lunasvg builds with the same scripts.
- **Done when:**
  - `make -C Source/Switch2 display-deps display-deps-host` builds both targets from a clean `build/deps`.
  - A link probe `desktop/tests/LinkProbe.c` creates a `wl_display`, `wlr_compositor`, `wlr_xdg_shell` and
    `wlr_seat` with the FEX loop, then destroys them. It runs on host (`make check-desktop-link`) and links into
    `guest_nro`.
  - `cmake --build Source/Switch2/build/guest --target guest_nro` passes with 0 warnings in our code.
  - The licenses are listed. Record the NRO size growth in the report.

### Task 2: FEX display layer in the runtime

Goal: a stock x86-64 `libwayland-client` from the RootFS connects to `/run/user/<uid>/wayland-0` and talks to the
native `wl_display`, with descriptors passing both ways.

- `runtime/display/DisplayBridge.h/.cpp` owns the bridge. Interface for Task 3:

```cpp
namespace Switch2Guest {
struct DisplayClientInfo { pid_t Pid; uid_t Uid; gid_t Gid; };
class DisplayBridge {
public:
  // Binds a listening AF_UNIX stream socket inode at Path inside the guest VFS (owner Uid, mode 0700 dir already made).
  // Each accepted guest connection calls OnClient on the display thread with a transport ready for fex_wayland_create_client.
  int Listen(const std::string& Path, uid_t Uid, gid_t Gid,
             std::function<void(const FexWaylandTransport&, DisplayClientInfo)> OnClient);
  void Close();                         // unlinks the socket, disconnects every client (EOF to the guest)
  uint32_t ReadinessFd() const;         // synthetic readiness source for OunceWaylandLoop
};
}
```

- **Accept:** the native side is a listening socket object inside the guest socket layer (`GuestSocket.h`). A guest
  `connect()` gets a normal connected stream socket. The native end is a `DisplayStream`, not a guest descriptor.
  `SO_PEERCRED` on the native end gives the guest pid, uid and gid, which fill `DisplayClientInfo` and the
  transport's credential fields.
- **Bytes** keep message boundaries the way AF_UNIX streams do. Ancillary data rides with the first byte of its
  `sendmsg`, as GuestRuntime.cpp already does for guest-to-guest sockets. Readiness wakes the display thread's
  loop. A guest that fills the buffer gets EAGAIN or blocks, as on Linux.
- **Descriptor translation** (guest → native, in `receive`):
  - A memfd or another file backed by a `GuestMemoryFile` becomes a native devoptab descriptor with a retained
    mapping (the shelf's `OunceShm` import).
  - A pipe, socket or any other file becomes an opaque native devoptab descriptor that holds a reference to the
    guest file. libwayland can store it, dup it, close it and send it on. If native code reads or writes it, the
    call is forwarded to the guest file object. `wl_data_device` needs this to pass a clipboard pipe from one client
    to another.
- **Descriptor translation** (native → guest, in `send`):
  - An opaque descriptor that came from a guest becomes that guest file again in the receiving process's table.
  - A native-created buffer (the keymap) becomes a new sealed guest memfd. `wl_keyboard.keymap` then gives the
    client a real file it can `mmap` read-only.
  - Both use the existing `scm_detach_fds` path (MSG_CTRUNC rules unchanged).
- **Session runtime dir:** `/run` is tmpfs (if it is not, make it so). `CreateRuntimeDir(uid)` makes
  `/run/user/<uid>` at mode 0700 with the user's owner, and `RemoveRuntimeDir` removes it at session end.
- **Teardown:** guest close or exit gives the transport EOF and calls `disconnect`. Closing the native side gives
  the guest EPOLLHUP and EOF on its socket. Retained mappings stay valid until the compositor releases its last
  `wl_shm_buffer` (wlroots' `wlr_buffer` lock).
- Tests:
  - `tests/unit/DisplayBridgeTest.cpp` (`make check-display-bridge`, host): byte boundaries, fd order and
    MSG_CTRUNC, memfd import and live pixel visibility after the guest closes its descriptor, opaque pipe
    passthrough guest→native→guest with data arriving, keymap memfd mmap and seals, EOF both ways, peer
    credentials, 64 concurrent clients.
  - Guest probe `tests/guest/WaylandProbe.c` → `wayland-probe.elf`. It is linked against the RootFS's
    `libwayland-client.so.0` with the Debian startup objects and declares x86-64-baseline (shelf 0.12.2 lesson). It
    runs `wl_display_roundtrip`, lists globals and receives a keymap fd. Native run against weston or the host
    compositor build from Task 3: `make check-wayland-probe-native`.
- **Done when:** `check-display-bridge` passes on host, `guest_nro` builds with 0 warnings, and the probe passes
  natively. Its console run happens after Task 3, when a server exists.

### Task 3: compositor core

Goal: `desktop::Session` serves real clients. A `wl_shm` xdg-toplevel client shows up on screen, gets frame
callbacks at the output rate and gets keyboard, pointer and touch events.

- `desktop/Session.h/.cpp`: owns `wl_display`, `OunceWaylandLoop`, the bridge listener and the protocol globals.
  API for `ui::App`:

```cpp
namespace desktop {
struct SessionConfig { uid_t Uid; gid_t Gid; std::string User; bool ReduceMotion; const ui::Theme* Theme; };
class Session {
public:
  static std::unique_ptr<Session> Start(Switch2Guest::GuestRuntime&, const SessionConfig&, std::string& Error);
  void Dispatch(int TimeoutMs);                         // runs the loop until the timeout or work drains
  void Render(ui::Renderer&, uint64_t FrameTimeNs);     // draws everything for this frame
  void FramePresented(uint64_t PresentTimeNs, uint32_t RefreshNs);  // frame callbacks + presentation feedback
  void Input(const std::vector<ui::Input::Event>&);     // console events (Task 4 maps them)
  void SetOutput(ui::Size Pixels, float Scale);         // dock/undock
  void SetTheme(const ui::Theme*);
  bool Ended() const;                                   // End session finished
  void End();                                           // closes clients, waits up to 5 s, then kills the session's guests
};
}
```

- `desktop/backend/FexBackend.c`: a `wlr_backend` implementation with one `wlr_output`. Mode = console pixels,
  60 Hz, scale per decision 12. Commits carry state only and no buffers. It also creates `wlr_keyboard`,
  `wlr_pointer` and `wlr_touch` devices that Task 4 feeds. On dock or undock it changes the mode and sends
  `wl_output` and `xdg_output` updates.
- Globals in this task: `wl_compositor` 6, `wl_subcompositor`, `wl_shm` (ARGB8888 and XRGB8888, plus ABGR8888 and
  XBGR8888 only if the upload path handles them), `wl_seat` 9 (keyboard with the embedded keymap, pointer with
  axis v2 events, touch), `xdg_wm_base` 6, `zxdg_decoration_manager_v1` (always server-side), `wp_viewporter`,
  `wp_fractional_scale_manager_v1`, `wp_presentation`, `xdg_activation_v1`, `wp_cursor_shape_manager_v1`,
  `wl_data_device_manager` 3 (clipboard, DnD), `zxdg_output_manager_v1`, `wp_single_pixel_buffer_manager_v1`.
  Each one gets its row in `DisplayInventory.md`.
- `desktop/render/SurfaceTextures.h/.cpp`: a texture per committed buffer. Uploads damaged rows only, keeps
  subsurface order, applies viewport source and destination and buffer scale and transform (normal only;
  rotated transforms are Partial in the inventory), and releases `wl_buffer` after upload. Surfaces are drawn at
  device pixels from logical coordinates × output scale.
- `ui/screens/desktop.cpp`: a `DesktopScreen` that runs `Session` inside the app frame loop (`Dispatch` →
  `Render` → present → `FramePresented`), owns no layout of its own, and leaves when `Ended()`. Home's Launch
  Desktop sends the existing `Request::Kind::LaunchDesktop`. `LauncherBackend::Desktop()` returns available once
  the RootFS has `/usr/bin/Xwayland` or any `.desktop` app. Otherwise it returns a real reason ("Install the Desktop
  apps package set in Settings").
- Session start: create the runtime dir, then start `dbus-daemon --session --address=unix:path=$XDG_RUNTIME_DIR/bus`
  from the RootFS as the session user (`dbus-user-session` package). Then export the environment from decision 11.
  No app starts automatically.
- Host build: `desktop/` also builds for Linux as `fex-desktop-host`. It uses the host platform (`ui/platform/host`)
  and a real AF_UNIX listener instead of the bridge, so stock Linux clients (`weston-simple-shm`, `foot`,
  `wayland-probe`) run against it. The host listener is the only difference between the two builds.
- Tests: `desktop/tests/SessionTest.cpp` (`make check-desktop-core`, host, headless PNG through
  `ui/platform/host/PngWriter`) drives `weston-simple-shm` and a two-client clipboard copy (`wl-copy` and
  `wl-paste` from `wl-clipboard`). It checks frame callback cadence, the output scale event and fractional scale
  1.5 at 1920×1080.
- **Done when:** `check-desktop-core` passes on host. Native Linux: `wayland-probe` against `fex-desktop-host` exits
  42. `guest_nro` builds with 0 warnings. Console gate (orchestrator): `wayland-probe.elf` exits 42 twice, and the
  shelf's `wayland-color-probe.elf` (rebuilt in `tests/guest/`) shows its window and exits 42.

### Task 4: window manager, decorations and input

Goal: the spec's "Windows" and "Window management" sections and the controller, Joy-Con mouse, touch and
keyboard parts of "Input".

- `desktop/wm/Wm.h/.cpp`: one floating workspace and the stacking order. Exactly one focused toplevel. Focus,
  move, resize, maximize, snap left and right, minimize and close follow the spec's action table and new-window
  rules (centred, cascaded 32 du, clamped, dialogs centred on their parent, min 320×200 du or client min, client
  max respected). Fullscreen clients cover the bar. The 5 s close timeout opens the "Force quit?" modal
  (`ui/components/Modals.h` PickerModal). Force quit sends SIGKILL to the client's guest pid.
- `desktop/wm/Decorations.cpp`: the spec's frame, title bar, buttons and resize zones, with all values copied from
  "Windows (server-side decorations)". Shadows are drawn only here, as blurred rounded-rect layers built from
  `FillRoundRect` with alpha steps (the renderer has no blur). The look must match the spec's shadow numbers within
  the screenshot tolerance. Hit areas are 32×32 in pointer mode and 44×44 in touch mode. Edge and corner zones are
  8 and 16 du, or 16 and 28 du in touch mode.
- `desktop/input/Mapper.h/.cpp`: console events → `wlr_pointer`, `wlr_keyboard` and `wlr_touch` per the spec's
  input table:
  - Left stick: 0.15 deadzone, quadratic curve, 900 du/s. ZL precision 25%.
  - A = left button and X = right button. Right stick = smooth axis scroll; right stick click = middle button.
  - D-pad = arrow keys, B = Escape, L and R = window switcher (Alt+Tab overlay).
  - + = start menu (Task 5 hook), − = OSK (Task 5 hook), Y + left stick = resize from the bottom-right corner.
  - The Joy-Con mouse sends relative motion with no curve. USB and Bluetooth keyboards and mice come through the
    same `ui::Input` events the Shell already uses.
  - The last device used sets the mode, as in Part 1. Controller mode hides the cursor after 3 s idle.
- Fullscreen routing (decision 8): `Mapper` stops cursor mapping, and the M5 `GuestInputFeed` gets the pad. Hold −
  for 1 s to return.
- Cursor: a 24 du arrow and resize shapes, drawn from embedded vector icons. `cursor-shape-v1` shapes are mapped to
  the set we draw (default, pointer, text, move, the resize directions, not-allowed, wait). Client cursor surfaces
  from `wl_pointer.set_cursor` are drawn as given.
- Keyboard shortcuts: Super opens the start menu. Alt+Tab, Alt+F4, Super+←/→ snap, Super+↑ maximize, Super+↓
  restore or minimize.
- Tests: `desktop/tests/WmTest.cpp` (`make check-desktop-wm`, host) covers spatial rules, clamping, min and max
  sizes, maximize/restore geometry, snap preview, minimize focus order, close timeout and hit zones in both modes.
  `desktop/tests/MapperTest.cpp` covers the deadzone and curve maths, the repeat rules and mode switching. Host
  screenshots of the windows view in dark and light themes (`make check-desktop-shots`) are compared with
  `ui/tests/CheckPng.py` against reference PNGs exported from the mockup canvas. The orchestrator exports these
  with the Artifact tool and stores them in `desktop/tests/data/`. Tolerance is 2 du on edges and exact on tokens.
- **Done when:** both tests and the screenshot checks pass on host, and `foot` or `weston-terminal` run natively
  can be moved, resized, maximized, snapped and closed in `fex-desktop-host` with a real mouse.

### Task 5: shell — bar, tray, start menu, keyboard, session lifecycle, home folder

Goal: the spec's "Bottom bar", "Start menu" and "On-screen keyboard" and the End-session flow, plus decisions 9
and 10.

- `desktop/shell/Bar.cpp`, `Tray.cpp`, `StartMenu.cpp` and `Osk.cpp` are compositor-internal surfaces drawn with
  `ui::Renderer` and the shared components. They take part in the layer-shell stacking model (top layer, exclusive
  zone 56), and the same code serves `zwlr_layer_shell_v1` for clients, so the bar's exclusive zone and client
  panels follow one set of rules. All geometry, tokens, the 120 ms fade plus 8 du slide and the search filter
  (`Name`, `GenericName`, `Keywords`) are copied from the spec.
- Tray data sources (real only):
  - Battery: the M5 power supply source, the same numbers as `/sys/class/power_supply/BAT0`. Below 15% the icon
    turns `warn`, below 5% `error`, and a bolt shows while charging.
  - Wi-Fi: `nifm` connection state and signal strength.
  - Clock: local time.
  - Volume: see the open question.
  - Each popover shows what the platform really reports.
- Task bar items: pinned apps come first, in the user's order (saved in `ui.json` `desktop_pinned` as `.desktop`
  ids), then running apps. A long press or right click on an item opens Pin/Unpin. The running and focused
  indicators and multi-window cycling follow the spec.
- OSK (`Osk.cpp`): `zwp_text_input_manager_v3` is advertised, and the compositor acts as the input method itself
  (no `input-method-v2` client: the OSK is built in, so that global is not offered and the inventory says so).
  - When the focused client enables text input, the OSK docks above the bar and shrinks the work area so the
    field's cursor rectangle stays visible. Keys commit through `commit_string` and `delete_surrounding_text`.
  - When − toggles the OSK for a client without text-input, the keys are sent as `wl_keyboard` events with the
    embedded keymap.
- End session (footer pill): the confirmation lists open apps with their real icons (Task 6). It then sends close to
  every toplevel, waits 5 s, kills the rest of the session's guest processes, stops `dbus-daemon`, removes the runtime
  dir, then returns to Home with Launch Desktop focused (`ui::App` restores focus). The same path runs if Xwayland or
  the session bus dies on its own.
- Home folder (decision 9): `runtime/fs` gains a home mount from `sdmc:/fex/home/<user>` at `/home/<user>`. It is
  configured at RootFS mount time, owned by UID 1000, and keeps the same inode-store metadata rules. One-time
  migration moves the in-image home out on first start and leaves the image without it. Wipe RootFS
  (`Settings`) no longer deletes home. Its description text changes to say so, and a separate "Delete home folder"
  row with confirmation is added.
- Desktop packages (decision 10): an extra package set in `GuestRootfsInstall.h` ("Desktop apps") and a RootFS setup
  checkbox, plus Settings > Paths "Install Desktop apps" for existing RootFS installs. It uses the existing apt
  path.
- Settings: Desktop > Reduce motion (toggle, `reduce_motion`, default Off). It is a real row because Task 7's
  animations read it.
- Tests: `desktop/tests/ShellTest.cpp` (`make check-desktop-shell`, host) covers bar layout against the spec numbers,
  pinned and running order, indicator states, start menu filtering against sample `.desktop` files in
  `desktop/tests/data/`, work-area shrink with the OSK, and the End-session state machine with fake clients.
  Screenshot checks of the start-menu view in both themes. The `runtime/fs` home mount gets cases in
  `fs-suite` (new `home/*` group): survives an image swap, permissions, ownership.
- **Done when:** the host checks and the screenshot checks pass, `fs-suite` passes natively, and `guest_nro` builds
  with 0 warnings.

### Task 6: app icons and `.desktop` lookup

Goal: the spec's "App icons" section, applied in the bar, the start menu, title bars and the End-session dialog.

- `desktop/icons/DesktopEntries.h/.cpp`: parses Desktop Entry files (Type=Application, NoDisplay, Hidden,
  OnlyShowIn/NotShowIn against `FEX`, TryExec, localized Name using `LANG`, Exec field codes for launching). It
  searches `~/.local/share/applications` then `/usr/share/applications` inside the guest view (user home first),
  and maps `app_id` and `StartupWMClass` as the spec's step 1 says. A new `ui::Backend` call reads guest files on
  behalf of the session user.
- `desktop/icons/IconTheme.h/.cpp`: freedesktop Icon Theme lookup. The user theme (default `breeze`, from
  `index.theme`, `Inherits` chain), then `hicolor`, then `/usr/share/pixmaps`. Sizes are picked per the spec's
  step 3 (scalable first, else the smallest bitmap at or above the target, else the largest). PNG through the
  existing PNG decoder, or one that is added. SVG through lunasvg, with `currentColor` resolved to the theme's
  `text` token.
- Fallbacks follow step 4. `_NET_WM_ICON` (Task 7) and `xdg-toplevel-icon-v1`: offered only if wlroots 0.20.2
  provides it, otherwise Not offered in the inventory. Then `application-x-executable` from the theme, then the
  NRO's embedded fallback icon.
- Cache by (icon name, theme, pixel size), rebuilt on scale change and when the RootFS icon directories change
  (inotify, M5).
- Launching from the start menu runs the entry's `Exec` (field codes removed, as the spec says) as the session user,
  with the session environment and the user's home as cwd, through the same runtime spawn path the Shell uses. It
  sends `xdg_activation` tokens so the new window gets focus.
- Tests: `desktop/tests/IconsTest.cpp` (`make check-desktop-icons`, host) with fixture trees in
  `desktop/tests/data/icons/`. It covers the inherits chain, size choice, absolute paths, missing theme fallback,
  `StartupWMClass` matching, case-insensitive class match, `currentColor`, and Exec field-code stripping. Against
  the real Ubuntu RootFS (`build/rootfs-real/sd2/fex/rootfs`), resolve `org.kde.dolphin`, `org.kde.falkon`,
  `org.gnome.Epiphany` and `xterm` and check that each loads non-placeholder pixels.
- **Done when:** the icon checks pass on host, and the native `fex-desktop-host` start menu shows the host
  RootFS's real icons.

### Task 7: XWayland and polish

Goal: X11 apps get the same window manager and decorations. The spec's polish items: animations, switcher overlay,
force quit and snapping preview.

- `desktop/xwayland/Xwm.cpp` uses wlroots' `wlr_xwayland` with its XWM.
  - The Xwayland server is the RootFS's `/usr/bin/Xwayland`, started as a guest process through the runtime spawn
    API, not `fork`. This needs a patch to `wlr_xwayland_server` start
    (`wlroots-0.20.2-xwayland-spawn.patch`, a spawn hook in place of `posix_spawn`).
  - Its Wayland connection is a normal bridge client.
  - The `-wm` and `-listenfd` sockets are bridged stream pairs. They are made by a new `DisplayBridge::SocketPair`
    that gives one native opaque descriptor and one guest descriptor, because Ounce `socketpair` is ENOSYS.
  - The X11 display socket `/tmp/.X11-unix/X0` is a guest listener owned by Xwayland itself. `DISPLAY=:0` goes into
    the session environment.
  - native libxcb talks over the opaque descriptor (read, write and poll are forwarded, from Task 2).
- X11 windows go through `Wm` with the same decorations: `WM_CLASS` → `.desktop` lookup, `_NET_WM_ICON` fallback,
  WM_DELETE_WINDOW close, `_NET_WM_PID` for force quit.
- Animations: open 120 ms (scale 0.96→1 plus fade), minimize 150 ms toward the bar item, maximize/restore 150 ms
  tween, start menu 120 ms. All are time-based and all skipped when Reduce motion is on. Window switcher overlay on
  L/R or Alt+Tab. Snap preview at 40% `accent`.
- Measured experiment (AGENTS.md performance rule): import guest shm through `VK_EXT_external_memory_host` instead of
  per-commit upload. Measure frame time with the console's `glxgears` and Falkon scrolling. Keep it only with a
  measured gain, otherwise revert it and record the numbers.
- Tests: `desktop/tests/XwmTest.cpp` (host, real Xwayland and `xterm` and `xeyes` against `fex-desktop-host`) covers
  map, decorate, move, resize, close via WM_DELETE_WINDOW, icon from `.desktop`, `_NET_WM_ICON` fallback, and
  `DISPLAY` reaching a second client. Animation timing tests in `WmTest.cpp`.
- **Done when:** the host checks pass, natively `xterm` and `glxgears` run under `fex-desktop-host` with decorations,
  and `guest_nro` builds with 0 warnings.

## Orchestrator: review fixes, suite, console acceptance

- **Suite:** `tests/guest/DisplaySuite.c` → `display-suite.elf` and `display-suite-root.elf`. Add both to
  `FINAL_PASS_SUITES` in `tools/StageDebian.py`. The suite prints `# display-suite summary: P/F/S`, writes
  `$FEX_SUITE_RESULTS` and exits 42 when nothing failed. Linked against the RootFS libwayland-client. Groups:
  - `socket/`: runtime dir mode and owner, `WAYLAND_DISPLAY`, a second uid denied by dir permissions, peer
    credentials.
  - `registry/`: every advertised global matches `DisplayInventory.md` Done rows, with versions.
  - `shm/`: pool create, resize, two buffers and release, damage, a format list without dmabuf formats.
  - `xdg/`: configure and ack, SSD answer, min and max sizes honoured, close event round trip, maximize and
    fullscreen states.
  - `frame/`: callback cadence within 10% of the refresh, presentation feedback timestamps that only increase.
  - `seat/`: keymap fd mmap and seals, keyboard enter on activation, repeat info.
  - `data/`: clipboard between two clients through a pipe, DnD offer lifetime.
  - `scale/`: integer scale event and preferred fractional scale.
  - `x11/`: `DISPLAY` connect, map a window, `WM_DELETE_WINDOW` close.
  - `rootfs/`: a scan that finds no project files in the RootFS after a session (compared with the package
    manifests through `dpkg -S`, skipping `/home` and `/run`).
  - Input and visuals cannot be scripted from the guest and are checked manually below.
- **Native:** `make check-display-suite-native` runs the suite against `fex-desktop-host`.
- **Console acceptance checklist** (handed to the user with artifact paths; expected result for each):
  1. Settings > Install Desktop apps completes. Launch Desktop is enabled and opens the wallpaper and bar.
  2. Open Dolphin, Falkon, Epiphany and xterm from the start menu. Search filters by name and keyword. Each shows
     its real icon in the start menu, the bar and the title bar.
  3. Move, resize from all four edges and corners, maximize (button, double-click and top edge), snap left and
     right, minimize and close each one, with the controller only, with the Joy-Con mouse only, and with touch only.
  4. Type into Falkon's address bar: the OSK opens and the field stays visible above it.
  5. Copy text in xterm (X11) and paste in Falkon (Wayland), then the reverse.
  6. Run `glxgears -fullscreen` from xterm: it covers the bar, and holding − returns the cursor and bar.
  7. Dock and undock with windows open: everything rescales within one frame, and windows keep their positions in
     du.
  8. Switch the theme in Settings and return to the desktop: wallpaper, bar, start menu and title bars follow.
  9. End session with apps open: the confirmation lists them with icons, and Home returns with Launch Desktop
     focused.
  10. Wipe and reinstall the RootFS: the home folder survives, and the desktop works with the new RootFS.
  11. Final Pass Suite (milestone final pass only): every suite including `display-suite` passes.
- Screenshot acceptance on the console: capture with the existing `Display::ReadPixels` path to the SD log folder.
  Compare against the mockup references with the same `CheckPng.py` tolerance.

## Spec acceptance mapping

| Spec checklist item | Where it is checked |
| --- | --- |
| Windows and start-menu views match the mockups within 2 du | Task 4/5 host screenshots, console screenshots |
| Real icons everywhere | Task 6 tests, console step 2 |
| Dolphin, a browser and Steam (XWayland): move, resize, maximize, snap, minimize, close | Console steps 2–3. Steam → M8 (decision 4); xterm/glxgears stand in |
| Controller only, Joy-Con mouse only, touch only | Console step 3 |
| Text fields open the OSK and stay visible | Task 5 test, console step 4 |
| End session returns to Home with Launch Desktop focused | Task 5 test, console step 9 |
| Dark and light themes | Task 4/5 screenshots, console step 8 |
| RootFS has no project files; a RootFS swap keeps the desktop working | Suite `rootfs/`, console step 10 |

## Backlog (not in M7, tracked)

- `linux-dmabuf-v1`, GPU buffer import, guest GL and Vulkan presentation: Milestone 9.
- Steam under XWayland: Milestone 8 acceptance.
- Full desktop sessions (Plasma, Xfce, LXQt, GNOME) as nested sessions, with a "Desktop session" setting. A custom
  start command.
- `input-method-v2` for third-party IMEs, keyboard layouts other than `us`, a screen locker, notifications.
