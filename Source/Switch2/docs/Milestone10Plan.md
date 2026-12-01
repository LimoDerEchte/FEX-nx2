# Milestone 10: graphics acceleration (Vulkan and OpenGL through FEX)

Status: plan written 2026-11-28 (user request: Vulkan and OpenGL must reach the GPU directly through FEX, like Wayland
in M7, with no custom guest library). Not started. It needs Milestone 7 (desktop compositor), because guest GPU frames
are presented there. Renumbered from M8 to M9 on 2026-11-30 and to M10 on 2026-12-01 (user decisions):
performance runs as Milestone 8 and 32-bit guests as Milestone 9 first. Review the "Design" and "Decisions" sections with the user before Task 0.

Goal: unmodified x86-64 Linux programs use the stock Vulkan loader and Mesa from the RootFS and get hardware Vulkan
and OpenGL on the console GPU. Their frames appear in the M7 desktop without a CPU copy. Examples: `vkcube`, `vkmark`,
`glmark2-wayland`, `glxgears` through XWayland, an SDL2/GL game.


Steam (moved here from the 32-bit milestone, user decision 2026-11-30; 32-bit is M9 since 2026-12-01): the Steam client is 32-bit. Acceptance includes Steam
opening under XWayland in the desktop session with server-side decorations and its real icon, and being
moved, resized, maximized, minimized and closed, plus the Steam ladder levels D and E (start, login,
library, a download and verify) with cold and warm timings.

## Findings

- **The console driver is NVK.** The devkit's OunceVK (`/opt/devkitpro/portlibs/switch2`, `libouncevk.a`, Mesa
  26.2.2) is Mesa's NVK with a Horizon backend. The backend opens `/dev/nvhost-gpu`, `/dev/nvhost-as-gpu`,
  `/dev/nvhost-ctrl-gpu` and `/dev/nvhost-tsg-gpu`. Per its README it offers Vulkan 1.4 on `VK_NN_vi_surface` and
  OpenGL and OpenGL ES through Zink with EGL. There is no Vulkan loader: the driver is linked statically. The
  binary contains Mesa's full extension name table. Which extensions the device really exposes (external memory,
  `VK_EXT_external_memory_host`, `VK_EXT_map_memory_placed`, DRM format modifiers) is only known at run time on
  the console (Task 0).
- **On the console in 0.12.x (`shelf/graphics`, user confirmed):**
  - OunceVK instance and device creation, GPU command submission with readback, and Vulkan presentation of
    Wayland buffers through VI2 all worked.
  - The launcher must release its VI2 layer before the driver initializes (0.12.7). The launcher's current
    renderer already owns the display through OunceVK.
  - The shelf's guest side was a custom `libvulkan.so.1` that forwarded calls through a private syscall, plus FEX
    thunks. This milestone drops that approach (user decision, spec Part 3 "Decisions").
- **The RootFS Mesa is new.**
  - The installed Ubuntu 24.04 RootFS has Mesa 26.1.6 (kisak-mesa PPA, part of the FEX RootFS image), amd64 and
    i386, and libdrm 2.4.125.
  - Vulkan ICDs present: `libvulkan_virtio.so` (Venus, API 1.4.354), `libvulkan_nouveau.so` (NVK), lavapipe,
    gfxstream and others.
  - GL drivers present: `virtio_gpu_dri.so`, `zink_dri.so`, `nouveau_dri.so`, swrast, and `libgbm1`.
  - Everything a stock Linux guest needs to drive a virtio-gpu device with Venus and Zink is therefore already
    in the distro packages.

## Design

FEX provides a Linux GPU device in its kernel layer, the same way M7 provides the Wayland socket. The stock guest Mesa
drives that device with its normal driver. FEX's host side runs the commands on OunceVK. No file in the RootFS is
added or replaced, and no guest library calls host functions.

```text
 guest (x86-64, stock RootFS)                FEX runtime (kernel layer)                 host (native, in the NRO)
 ┌──────────────────────────────┐   ioctl   ┌──────────────────────────────┐   calls   ┌────────────────────────┐
 │ app → libvulkan.so.1 (loader) │ ───────▶ │ /dev/dri/renderD128          │ ───────▶ │ virglrenderer (Venus)  │
 │   → libvulkan_virtio (Venus)  │          │  virtio-gpu uAPI: contexts,  │          │   → OunceVK (NVK)      │
 │ app → libGL/EGL → zink_dri    │  mmap    │  blobs, execbuffer, fences   │  memory  │   → GPU                │
 │   → Venus                     │ ◀──────▶ │ dma-buf, sync_file, syncobj  │ ◀──────▶ │ compositor (M7) imports│
 │ Wayland WSI → linux-dmabuf    │  socket  │ M7 bridge carries dmabuf fds │          │   dmabufs, presents    │
 └──────────────────────────────┘          └──────────────────────────────┘          └────────────────────────┘
```

- **Vulkan: Venus.**
  - The guest's Venus driver encodes Vulkan commands into a shared-memory ring and submits them through
    `DRM_IOCTL_VIRTGPU_EXECBUFFER` on a Venus context.
  - FEX's host side decodes them with virglrenderer's Venus renderer (pinned) and calls OunceVK.
  - Device memory that the guest maps is a host-visible `VkDeviceMemory` mapped into the guest's address space
    as a blob resource.
- **OpenGL and GLES: Zink on Venus.**
  - Guest Mesa's Zink turns GL into Vulkan on top of Venus, so GL needs no second host path. EGL (Wayland, GBM,
    surfaceless) and GLX through XWayland use the same stack.
  - Task 0 measures guest Zink's CPU cost under the JIT. If it dominates, the alternative is virgl. That would
    mean a `virgl` capset in addition, host virglrenderer's GL decoder on OunceVK's EGL/Zink, and the guest's
    `virtio_gpu_dri.so`. The alternative is kept only if the console shows a measured gain.
- **Buffers to the compositor (dma-buf).**
  - A guest exports a blob as a dma-buf fd (`DRM_IOCTL_PRIME_HANDLE_TO_FD`). The fd is a FEX dma-buf file object
    that references the host resource.
  - Mesa's Wayland WSI sends it through `linux-dmabuf-v1`, and the M7 bridge carries it as an opaque descriptor.
  - The compositor resolves it to the host memory, imports it into its own `VkDevice` and samples it.
  - Implicit sync follows the Linux rule: WSI attaches its render fence with `DMA_BUF_IOCTL_IMPORT_SYNC_FILE`,
    and the compositor waits on the dma-buf's fences before sampling. Explicit sync goes through
    `wp_linux_drm_syncobj_manager_v1` on top of FEX's DRM syncobj objects.
- **Why this path** (orchestrator decision; alternatives below):
  1. The command builder runs natively. OunceVK builds GPU commands as ARM64 code. Only Venus's light encoder
     runs under the JIT.
  2. The host driver is the devkit's tested OunceVK. FEX does not re-implement GPU channels, the GPU address
     space or syncpoints.
  3. The guest never submits raw GPU push buffers, so a guest cannot hang the GPU channel the launcher and
     compositor use.
  4. The virtio-gpu uAPI is small and stable (`include/uapi/drm/virtgpu_drm.h`). Mesa's Venus and Zink on Venus
     are in production use (ChromeOS, crosvm and QEMU guests).
  5. The device is GPU-independent, so a RootFS swap or a Mesa update in the RootFS keeps working inside Venus
     protocol versioning.

**Alternatives rejected:**

| Option | Why not |
| --- | --- |
| FEX thunks or a forwarding guest `libvulkan.so.1` (shelf 0.12.9–0.12.11) | User rule: no custom guest library |
| Emulate the nouveau DRM uAPI and NVIF for the stock guest NVK | Stock NVK has no Switch 2 backend (OunceVK had to add one). FEX would have to re-implement channels, VM_BIND, syncobj timelines and fault recovery on `nvhost-*`. The guest NVK would build commands under the JIT. Guest push buffers would share the GPU channel. Kept as a documented fallback only if Venus cannot meet the performance bar. |
| gfxstream (also present in the RootFS) | The host side is the large AOSP C++ stack. Venus has a smaller host and is the Mesa upstream path |

## Decisions (orchestrator, for user review)

1. **Device model.** FEX exposes one render node, `/dev/dri/renderD128` (char 226:128), with driver name
   `virtio_gpu`. It has no primary node and no KMS: the compositor owns the display. sysfs models a virtio-gpu PCI
   device (vendor `0x1af4`, device `0x1050`) under `/sys/devices/pci0000:00/0000:00:02.0/virtio0/drm/renderD128`,
   because libdrm's `drmGetDevices2` and Mesa's Venus probe read those files. udev data comes from the M5 udev
   database, with `ID_SEAT=seat0` and `TAGS=:uaccess:`. Permissions follow Ubuntu: group `render`, mode 0660, plus
   a session ACL for the desktop user, the same as M5's input ACL. The device is a real implementation of the
   virtio-gpu uAPI, not a fake. `KernelFilesInventory.md` lists it.
2. **Capsets.** FEX offers only `VIRTGPU_DRM_CAPSET_VENUS`. The `virgl` capset is added only if Task 4's measurement
   picks virgl for GL. Advertising a capset without its decoder would fake support.
3. **Driver choice in the guest** (user decision 2026-11-28: test it). Mesa picks Venus by itself, because it is the
   only Vulkan ICD whose device probe succeeds. For GL, Task 0 tests whether Mesa 26.1.6's loader picks Zink for a
   Venus-only virtio-gpu node.
   - If it does, nothing more is needed.
   - If it does not, the session selects Zink the documented Mesa way, with `MESA_LOADER_DRIVER_OVERRIDE=zink` (or
     the specific variable the test shows is needed). FEX sets it in the session environment when the render node is
     present. Guest processes started from the desktop, the Shell and Run ELF all inherit it, the same way they get
     `XDG_RUNTIME_DIR`. It is not written into the RootFS, and it is not set when GPU acceleration is Off.
     `GpuInventory.md` records which branch was taken and the test that decided it.
4. **Settings: one real row.** Settings > Graphics > GPU acceleration (toggle, app `gpu_accel`, default On). Off
   removes the render node from new guest processes, so Mesa falls back to lavapipe and llvmpipe. This is useful
   for bug reports and is real behaviour. The spec's example rows ("Vulkan driver", "Vulkan thunking") are not
   added (memory: UI settings real only). Settings > Developer > GPU report writes the OunceVK device, its
   extensions and the Venus renderer version to the SD log.
5. **32-bit.** The i386 Venus and Zink are installed too. Their ioctls go through M9's compat layer, which exists
   before this milestone starts. This milestone adds the 32-bit ioctl translation for `virtgpu_drm.h`, DRM core, `dma-buf` and `sync_file`.
6. **Video decode and encode (VA-API, Vulkan Video), OpenCL and ray tracing are backlog items** (user decision
   2026-11-28). Until then the host filters their extensions out of the device.

## Process

Same as Milestone 7: tasks run **one after another**, each implemented by **one Sonnet agent**, from briefs in
`.superpowers/sdd/m8-task-<N>-brief.md`. **Task 0 is the orchestrator's own** console feasibility gate. One Sonnet
agent reviews the whole milestone (`.superpowers/sdd/m8-review.md`). The Opus orchestrator fixes the findings, writes
the suite, runs the console acceptance and commits once on `nx2`.

## Global constraints

- Follow `AGENTS.md`: real semantics, root causes, separate host, native and console evidence, no task-agent
  commits. Nothing under `FEXCore/` changes, apart from what a task names explicitly. The Linux and Windows FEX
  builds keep working.
- No file in the RootFS is added, patched or replaced. Guests use the RootFS's own loader, Mesa and libdrm.
- One build tree, one NRO per console run, test modes in sidecar files. `guest_nro` and all existing `check-*`
  targets keep passing with 0 warnings in our code.
- Pin third-party sources with version and SHA-256 through `ThirdParty/display/Fetch.py` (from M7): virglrenderer
  (the newest release at Task 1 that is at least two weeks old and supports the Venus protocol of Mesa 26.1; record
  the Venus protocol range) and its required dependencies. Add the licenses to About and to `licenses/`.
- The ioctl structures follow the Linux uAPI headers byte for byte. Every guest pointer passes through the existing
  checked copy helpers. Every guest-visible error code matches the Linux kernel driver
  (`drivers/gpu/drm/virtio/`, `drivers/gpu/drm/drm_syncobj.c`, `drivers/dma-buf/`) for the same input.
- An extension or feature the guest sees must work end to end. The host side filters what it forwards from
  OunceVK to the guest. `Source/Switch2/docs/GpuInventory.md` (new) lists each ioctl, each fd type and each
  filtered extension (Done, Partial or Filtered, with the reason).
- Performance changes follow the AGENTS.md rule: measure on the console, then keep or revert.

## Tasks

### Task 0 (orchestrator): console feasibility gate

Native probes built into the NRO behind Settings > Developer > GPU report. Results go to the SD log and into this
plan. Each answer picks a branch for later tasks. Stop and bring it to the user if a blocker appears.

1. **OunceVK capabilities.** Device extensions, features and memory types on the console, especially:
   - `VK_KHR_external_memory_fd` and `VK_EXT_external_memory_dma_buf` (the handle types that really work).
   - `VK_EXT_external_memory_host` and `VK_EXT_map_memory_placed`.
   - `VK_EXT_image_drm_format_modifier` (which modifiers).
   - `VK_KHR_external_semaphore_fd` and `VK_KHR_external_fence_fd` (sync fd), timeline semaphores.
2. **Sharing inside one process.** Two `VkDevice`s at once, where the launcher and compositor own one and a guest
   context owns the other, used from different threads. Memory exported from one device and imported by the other.
   If OunceVK cannot import between devices, test the fallback: `VK_EXT_external_memory_host` import of one host
   allocation into both devices. If both fail, the compositor path uses a GPU copy into a compositor-owned image on
   the producer's queue, and its cost is measured.
3. **Guest mapping.** Map host-visible device memory at an address that FEX chooses in the guest arena (placed
   mapping), or register the driver's mapped pointer as a guest VMA backing in `GuestMemoryView`. The answer picks
   the blob mapping design in Task 2.
4. **virglrenderer on Ounce.** Venus-only cross-configure of the pinned virglrenderer. Find out:
   - Whether the Venus renderer runs in-process or needs its render server. The render server forks a process,
     which Horizon cannot do. The fallback is the server's thread worker over a bridged stream pair (M7
     `DisplayBridge::SocketPair`).
   - Which dependencies (epoxy, libdrm, gbm) are mandatory.
5. **Guest Mesa behaviour** (natively on a PC, with the Task 1 harness as soon as it exists):
   - The host Venus protocol version and extensions that Mesa 26.1.6 needs.
   - Whether the loader picks Zink for a Venus-only node (decision 3).
   - Whether GBM works on Zink on Venus, for Xwayland glamor and DRI3.
   - Guest Zink CPU time per draw under FEX on the console, taken after Task 2 exists.
- **Done when:** every item has a recorded answer and a chosen branch in this file, with console log path
  `.superpowers/sdd/console-<ver>-gpu-report.log`.

### Task 1: host Venus renderer

Goal: virglrenderer's Venus renderer runs inside the NRO on OunceVK, behind one FEX interface. The same code also
builds for a Linux PC on its system Vulkan driver, for tests.

- `ThirdParty/display/` recipes for virglrenderer (Venus only) and the dependencies Task 0 found. Ounce patches go
  in `ThirdParty/display/patches/virglrenderer-<ver>-ounce-*.patch`: in-process or thread worker, the Vulkan
  library as `libouncevk` (no loader), no `fork`.
- `Source/Switch2/gpu/host/GpuHost.h/.cpp` hides virglrenderer from the runtime:

```cpp
namespace fexgpu {
using ContextId = uint32_t; using ResourceId = uint32_t;
struct BlobInfo { uint64_t Size; uint32_t MapInfo; /* VIRTIO_GPU_MAP_CACHE_* */ };
class GpuHost {
public:
  static GpuHost* Get();                                    // created on first render-node open; owns the OunceVK instance for guests
  std::vector<uint8_t> Capset(uint32_t Id, uint32_t Version);   // Venus capset bytes
  int CreateContext(ContextId, uint32_t CapsetId, std::string_view DebugName);
  void DestroyContext(ContextId);
  int Submit(ContextId, std::span<const uint8_t> Commands, uint32_t RingIdx, uint64_t FenceId);
  int CreateBlob(ContextId, ResourceId, uint32_t BlobMem, uint32_t BlobFlags, uint64_t BlobId, uint64_t Size, BlobInfo&);
  int MapBlob(ResourceId, void*& HostPtr, uint64_t& Size);  // host-visible memory for the guest mapping (Task 0 item 3)
  int ExportBlob(ResourceId, ExportedMemory&);              // for the compositor import (Task 0 item 2 branch)
  void ReleaseResource(ResourceId);
  void SetFenceCallback(std::function<void(ContextId, uint32_t RingIdx, uint64_t FenceId)>);  // fence retired
};
}
```

- Fences retire on a host thread and call back into the runtime (Task 2), never into wlroots.
- Extension filter: the guest sees only the extensions in `GpuInventory.md`'s Done list.
- Host PC harness `tests/unit/GpuHarness/`. It is not shipped and is used for tests only. An `LD_PRELOAD` library
  routes `open("/dev/dri/renderD128")`, its ioctls, `mmap` and the sysfs reads of an x86-64 Linux process to a host
  build of Task 2's device code, backed by `GpuHost` on the PC's Vulkan driver. With it the RootFS's own
  `libvulkan_virtio.so` and `zink_dri.so` run unmodified on the PC.
- **Done when:**
  - `make -C Source/Switch2 check-gpu-host` passes: create context, submit a Venus `vkCreateInstance` stream
    recorded from a real guest, fence retire, blob create, map and release.
  - `guest_nro` links with 0 warnings.
  - Task 0 item 4 is answered.

### Task 2: the render node in the FEX kernel layer

Goal: the RootFS's `vulkaninfo` lists "Virtio-GPU Venus (…)" with OunceVK's device, and offscreen Vulkan rendering
(no window system) passes.

- `runtime/gpu/GuestDrm.h/.cpp` holds the DRM core ioctls: `DRM_IOCTL_VERSION` (name `virtio_gpu`, version
  0.1.0, as the kernel driver), `GET_CAP` (PRIME import and export, `SYNCOBJ`, `SYNCOBJ_TIMELINE`), `GEM_CLOSE`,
  `PRIME_HANDLE_TO_FD` and `PRIME_FD_TO_HANDLE`, `SET_CLIENT_CAP`, and the syncobj ioctls (`CREATE`, `DESTROY`,
  `HANDLE_TO_FD`, `FD_TO_HANDLE` both ways, `WAIT`, `TIMELINE_WAIT`, `QUERY`, `TRANSFER`, `SIGNAL`,
  `TIMELINE_SIGNAL`, `RESET`, `EVENTFD`).
- `runtime/gpu/GuestVirtgpu.h/.cpp` holds the virtio-gpu ioctls: `GETPARAM` (3D_FEATURES, CAPSET_QUERY_FIX,
  RESOURCE_BLOB, HOST_VISIBLE, CONTEXT_INIT, SUPPORTED_CAPSET_IDs; CROSS_DEVICE only if Task 0 item 2 supports it),
  `GET_CAPS`, `CONTEXT_INIT` (capset id, num rings, poll rings mask), `RESOURCE_CREATE_BLOB`, `MAP`,
  `EXECBUFFER` (in/out sync_file fds, ring index, syncobj in/out if the kernel version FEX models has them),
  `WAIT`, `RESOURCE_INFO`. The 3D transfer ioctls return the kernel's errors for blob-only resources.
- Each open file is one DRM file. GEM handles are per file. Contexts are per file and are destroyed on the last
  close. Blob mappings live in the process's `GuestMemoryView`, follow the Task 0 item 3 branch, and obey fork:
  shared mappings stay shared, as `VM_SHARED` mmaps of a device do.
- `runtime/gpu/GuestDmaBuf.h` holds the dma-buf file: `mmap`, `DMA_BUF_IOCTL_SYNC`, `EXPORT_SYNC_FILE` and
  `IMPORT_SYNC_FILE` with the reservation semantics (read and write fences), `fstat`, `/proc/<pid>/fdinfo`, and
  `lseek(SEEK_END)` for the size, as Mesa uses it.
- `runtime/gpu/GuestSyncFile.h` holds the sync_file: `poll` (POLLIN when signalled), `SYNC_IOC_MERGE` and
  `SYNC_IOC_FILE_INFO`. Fences come from `GpuHost`'s retire callback. Blocking waits are real waits that obey
  signals (multithreading rules).
- `/dev/dri`, sysfs and udev entries and permissions per decision 1, in `GuestSysfs.h`, the M5 udev database and
  `GuestKernelTree.h`. The `gpu_accel` setting off removes them for new processes.
- Tests:
  - `tests/unit/GuestVirtgpuTest.cpp` and `GuestDrmSyncobjTest.cpp` (`make check-guest-gpu`, host) check each
    ioctl's success and error paths against the kernel's rules.
  - The harness runs `vulkaninfo`, `vkcube --headless` if available, otherwise the suite's offscreen render, and
    the Vulkan suite cases natively on the PC (`make check-gpu-suite-native`).
- **Done when:** the host checks and native harness runs pass and `guest_nro` builds. Console gate (orchestrator):
  `vulkaninfo --summary` in the Shell names the OunceVK GPU through Venus, and `gpu-suite.elf` `vk/` passes.

### Task 3: GPU buffers in the desktop (M7 compositor)

Goal: Vulkan and GL clients present to the compositor with no CPU copy, and their frames are correctly
synchronised.

- Compositor `zwp_linux_dmabuf_v1` version 5 with feedback. The main device is the render node's `dev_t`. Formats
  and modifiers come from `GpuHost` (only those the import path really supports). Import resolves the FEX dma-buf
  to the host resource and follows the Task 0 item 2 branch to a texture in the compositor's `VkDevice`.
  `ui::Renderer` gains `TextureId ImportExternal(const fexgpu::ExportedMemory&, Format, Modifier, Size)` and
  `ReleaseExternal`. Only the Vulkan renderer implements them. `check-ui-includes` keeps Vulkan types out of the
  screens.
- Sync: before sampling, the compositor waits on the dma-buf's write fences without blocking the UI thread. It uses
  fence readiness in the loop, and the frame keeps the previous buffer until the fence signals.
  `wp_linux_drm_syncobj_manager_v1` does acquire and release points on FEX syncobjs. Release is signalled when the
  compositor's sampling submission retires.
- `wl_shm` keeps working. M7's `DisplayInventory.md` rows for `linux-dmabuf-v1` and the syncobj protocol move to
  Done.
- XWayland: Xwayland's glamor uses GBM on the render node (Task 0 item 5 branch). DRI3 and Present let GLX and
  Vulkan X11 clients share dma-bufs with Xwayland. If GBM on Zink on Venus does not work, Xwayland stays on its
  software path, X11 GL apps use llvmpipe, and the inventory records it as Partial.
- Fullscreen direct presentation (skip composition for one opaque fullscreen dma-buf) is a measured experiment.
  Keep it only with a console gain.
- Tests: `desktop/tests/DmabufTest.cpp` (host, PC GPU through the harness) covers the dma-buf feedback contents,
  import of a Venus-rendered image, a pixel check of the composited frame, implicit-sync ordering (a slow GPU write
  is never sampled early), and syncobj acquire and release.
- **Done when:** the host tests pass. Natively, `vkcube` (Wayland WSI) and `es2gears_wayland` run in
  `fex-desktop-host` through the harness on the PC GPU. `guest_nro` builds.

### Task 4: OpenGL, settings and measurements

Goal: GL, GLES, EGL and GLX work through Zink on Venus. The settings rows exist. Performance is measured and the GL
path is chosen on that evidence.

- GL path from decision 3 and Task 0 item 5. Check EGL on Wayland, GBM and surfaceless, GLX through XWayland, and
  GLES 3.x. `eglinfo` and `glxinfo -B` show Zink on the OunceVK GPU through Venus.
- Settings > Graphics > GPU acceleration and Settings > Developer > GPU report (decision 4), built from the schema
  with persistence in `ui.json`.
- Measurements on the console (orchestrator runs them from the Task 4 checklist). Each is compared with llvmpipe
  and lavapipe with GPU acceleration Off:
  - `vkmark` (Wayland), `glmark2-wayland`, `glmark2-es2-wayland`.
  - `glxgears` through XWayland.
  - One x86-64 GL game from the Ubuntu archive (`supertuxkart`).
  - Guest Zink CPU time from FEX's per-thread CPU time.
  - Record them in `GpuInventory.md`. If Zink's guest CPU cost limits the frame rate, prototype the virgl GL path
    (decision 2) as a labelled experiment. Keep it only if it wins on the same benchmarks.
- **Done when:** the console numbers are recorded, the GL path is chosen with evidence, and the settings work.

## Orchestrator: review fixes, suite, console acceptance

- **Suite:** `tests/guest/GpuSuite.c` → `gpu-suite.elf` and `gpu-suite-root.elf`. Add both to `FINAL_PASS_SUITES`.
  It prints the summary line, writes `$FEX_SUITE_RESULTS` and exits 42 with no failures. It links the RootFS
  `libvulkan.so.1`, `libEGL.so.1` and `libgbm.so.1`. Groups:
  - `node/`: device files, sysfs and udev, permissions and ACL, `drmGetDevices2`, version and caps.
  - `ioctl/`: virtio-gpu and DRM error paths from the guest side.
  - `vk/`: instance and device, memory types, a compute shader writing a buffer that is read back, a render pass to
    an image with pixel checks, timeline semaphores, sync fd export and import, multiple queues if exposed.
  - `mem/`: blob map coherency, fork with a mapped blob, munmap, exhaustion errors.
  - `dmabuf/`: export, import in a second process through a Unix socket, `IMPORT_SYNC_FILE` and
    `EXPORT_SYNC_FILE` ordering.
  - `syncobj/`: binary and timeline, `WAIT_FOR_SUBMIT`, eventfd.
  - `gl/`: EGL surfaceless GLES 3 and GL 4.x contexts, a draw with readback, GBM buffer object export.
  - `wsi/`: a Wayland swapchain presenting 120 frames, checked through compositor `presentation-time` feedback.
- **dEQP subset:** a pinned VK-GL-CTS release built as x86-64 ELFs (`deqp-vk`, `deqp-gles3`) and staged to games with
  case lists. The lists are `dEQP-VK.api.*`, `dEQP-VK.memory.*`, `dEQP-VK.synchronization2.basic.*`,
  `dEQP-VK.wsi.wayland.*` and `dEQP-GLES3.functional.*` subsets. Record pass, fail and not-supported counts, compared
  with the same lists natively through the harness. Failures that are OunceVK's own are tracked as such and not
  hidden by filters.
- **Console acceptance checklist** (handed to the user with artifact paths and expected results):
  1. Settings > Developer > GPU report writes the device and extension lines.
  2. Shell: `vulkaninfo --summary`, `eglinfo -B` and `glxinfo -B` (in the desktop) name the console GPU through
     Venus and Zink.
  3. Desktop: `vkcube`, `vkmark`, `glmark2-wayland` and `es2gears_wayland` render in windows. Move, resize,
     maximize and fullscreen each one, with no tearing or stale frames. Frame rate is recorded.
  4. `glxgears` and `vkcube` (xcb) through XWayland render with GPU acceleration.
  5. `supertuxkart` plays for 5 minutes with the controller as the gamepad (M7 decision 8). Frame rate is recorded.
  6. GPU acceleration Off: the same apps run on llvmpipe and lavapipe. Restoring it brings the GPU back.
  7. Open and close the GPU apps 20 times, then end the session: GPU memory returns to its starting value (GPU
     report) and the launcher still renders.
  8. Final Pass Suite (milestone final pass only), including `gpu-suite` and `display-suite`.

## Backlog (not in M10, tracked)

- Proton/DXVK and VKD3D validation.
- Video decode and encode (VA-API, Vulkan Video), OpenCL (Rusticl on Zink), ray tracing (user decision
  2026-11-28).
- The nouveau uAPI path (rejected alternative). It is revisited only if Venus misses the performance bar on
  measured workloads.
