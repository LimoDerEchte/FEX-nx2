# Switch 2 Wayland protocol inventory

In the Switch 2 desktop, libwayland uses the guest VFS listener. wlroots tracks the surface tree, buffers, toplevels, output and seat. FEX draws window decorations and presents the textures on the console.

| Global | Version | Status | Notes |
| --- | --- | --- | --- |
| `wl_compositor` | 6 | Done | SHM surfaces, damage, transforms, buffer scale and frame callbacks for visible surfaces. |
| `wl_subcompositor` | 1 | Done | Synchronized and desynchronized children follow the wlroots surface tree. |
| `wl_shm` | 1 | Done | XRGB8888 and ARGB8888 through the guest memory file backing. |
| `wl_output` | 4 | Done | One output with current mode and integer buffer scale. |
| `xdg_wm_base` | 6 | Partial | Floating toplevels, popup trees, activation, maximize, minimize, resize, fullscreen and close. Launcher decorations and seat-validated client requests can start moves and resizing. Client window menus remain pending. |
| `zxdg_decoration_manager_v1` | 1 | Done | The launcher draws server-side decorations. Fullscreen omits them. |
| `wp_viewporter` | 1 | Done | Source crop and destination size are used to draw the committed surface. |
| `wp_fractional_scale_manager_v1` | 1 | Done | The preferred scale tracks output height relative to 720 design units. |
| `wl_seat` | 9 | Partial | Keyboard edges and modifiers, mouse motion/buttons/scroll, controller mapping, and touch. The launcher arrow is used. Client cursor images and shape requests are pending. |
| `zwp_text_input_manager_v3` | 1 | Done | Both stick clicks open the Horizon keyboard. Confirmed text goes to the enabled text input, with an ASCII US-keyboard fallback. |
| `wl_data_device_manager` | 3 | Partial | The focused client can set or receive clipboard content. Pipe FDs cross the guest transport in both directions. Drag and drop is pending. |
| `xdg_activation_v1` | 1 | Offered | Desktop launches receive a token. Client requests require a token from the launcher, or the active surface and a valid seat serial. |
| `xdg_toplevel_icon_manager_v1` | 1 | Offered | Named icons and small SHM icons can back desktop window controls. |
| `wp_presentation`, `zxdg_output_manager_v1`, `wp_cursor_shape_manager_v1` | — | Not offered | Presentation feedback, extended output layout and cursor shapes remain pending. |
| `wp_single_pixel_buffer_manager_v1`, `zwp_linux_dmabuf_v1`, `zwlr_layer_shell_v1` | — | Not offered | Additional buffer formats, accelerated import and desktop layers remain pending. |

The developer picker runs a selected ELF in an isolated Wayland session. Launch Desktop runs the persistent session and discovers installed guest programs. Rootless XWayland has opened xterm on Switch 2. X11 clipboard, full window hints, and automated X11 acceptance remain pending.
