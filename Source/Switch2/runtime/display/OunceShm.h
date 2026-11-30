// SPDX-License-Identifier: MIT
#pragma once

#include <stddef.h>

#ifdef __cplusplus
#include "GuestMemoryFile.h"
extern "C" {
#endif

struct FexWaylandMapping {
  void* data;
  void* owner;
};

// 1 is a guest mapping, 0 is a descriptor from another device, and -1 is
// an invalid range on a guest memory descriptor.
int fex_wayland_map_guest_fd(int fd, size_t size, struct FexWaylandMapping* mapping);
void fex_wayland_unmap_guest_fd(struct FexWaylandMapping* mapping);
int fex_wayland_create_keymap_fd(const char* data, size_t size);
#ifdef __SWITCH2__
int fex_wayland_dup_guest_fd(int fd);
int fex_wayland_guest_fd_events(int fd, unsigned mask);
int fex_wayland_pipe(int fds[2]);
#endif

#ifdef __cplusplus
}

namespace Switch2Guest {
struct WaylandDescriptor {
  std::shared_ptr<GuestMemoryFile> Memory;
  std::shared_ptr<void> GuestFile;
  ssize_t (*Read)(void*, char*, size_t) {};
  ssize_t (*Write)(void*, const char*, size_t) {};
  unsigned (*Events)(void*, unsigned) {};
  uint64_t* Epoch {};
};
using WaylandPipeFactory = int (*)(void*, int[2]);
void SetWaylandPipeFactory(WaylandPipeFactory Factory, void* Context);
int ExportWaylandDescriptor(const WaylandDescriptor& File);
WaylandDescriptor ImportWaylandDescriptor(int FD);
int ExportWaylandMemoryFile(const std::shared_ptr<GuestMemoryFile>& File);
}
#endif
