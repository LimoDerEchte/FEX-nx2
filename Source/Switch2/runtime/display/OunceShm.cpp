// SPDX-License-Identifier: MIT
#include "OunceShm.h"

#include <cerrno>
#include <fcntl.h>
#include <new>
#include <sys/iosupport.h>
#include <unistd.h>

namespace {
using FileRef = Switch2Guest::WaylandDescriptor;
constexpr char DeviceName[] = "fexshm";
thread_local const FileRef* PendingFile {};
thread_local Switch2Guest::WaylandPipeFactory PipeFactory {};
thread_local void* PipeContext {};

int Open(struct _reent* Reent, void* State, const char*, int, int) {
  if (!PendingFile || (!PendingFile->Memory && !PendingFile->GuestFile)) {
    Reent->_errno = ENOENT;
    return -1;
  }
  new (State) FileRef {*PendingFile};
  return 0;
}

int Close(struct _reent*, void* State) {
  auto& File = *static_cast<FileRef*>(State);
  if (File.Epoch) ++*File.Epoch;
  File.~FileRef();
  return 0;
}

int Stat(struct _reent*, void* State, struct stat* Info) {
  *Info = {};
  const auto& Memory = static_cast<FileRef*>(State)->Memory;
  Info->st_mode = (Memory ? S_IFREG : S_IFIFO) | 0600;
  Info->st_nlink = 1;
  Info->st_size = Memory ? Memory->Size : 0;
  return 0;
}

ssize_t Read(struct _reent* Reent, void* State, char* Bytes, size_t Count) {
  auto& File = *static_cast<FileRef*>(State);
  const auto Result = File.Read ? File.Read(File.GuestFile.get(), Bytes, Count) : -EBADF;
  if (Result > 0 && File.Epoch) ++*File.Epoch;
  if (Result >= 0) return Result;
  Reent->_errno = -Result;
  return -1;
}

ssize_t Write(struct _reent* Reent, void* State, const char* Bytes, size_t Count) {
  auto& File = *static_cast<FileRef*>(State);
  const auto Result = File.Write ? File.Write(File.GuestFile.get(), Bytes, Count) : -EBADF;
  if (Result > 0 && File.Epoch) ++*File.Epoch;
  if (Result >= 0) return Result;
  Reent->_errno = -Result;
  return -1;
}

const devoptab_t Device = [] {
  devoptab_t Table {};
  Table.name = DeviceName;
  Table.structSize = sizeof(FileRef);
  Table.open_r = Open;
  Table.close_r = Close;
  Table.fstat_r = Stat;
  Table.read_r = Read;
  Table.write_r = Write;
  return Table;
}();
} // namespace

int Switch2Guest::ExportWaylandDescriptor(const WaylandDescriptor& File) {
  if (!File.Memory && !File.GuestFile) {
    errno = EBADF;
    return -1;
  }
  static const int DeviceID = AddDevice(&Device);
  if (DeviceID < 0) {
    errno = ENODEV;
    return -1;
  }

  PendingFile = &File;
  const int FD = open("fexshm:/", O_RDWR);
  PendingFile = nullptr;
  return FD;
}

int Switch2Guest::ExportWaylandMemoryFile(const std::shared_ptr<GuestMemoryFile>& File) {
  return ExportWaylandDescriptor({File, {}});
}

Switch2Guest::WaylandDescriptor Switch2Guest::ImportWaylandDescriptor(int FD) {
  const auto* Handle = __get_handle(FD);
  if (!Handle || devoptab_list[Handle->device] != &Device) return {};
  return *static_cast<const FileRef*>(Handle->fileStruct);
}

extern "C" int fex_wayland_dup_guest_fd(int FD) {
  const auto File = Switch2Guest::ImportWaylandDescriptor(FD);
  return File.Memory || File.GuestFile ? Switch2Guest::ExportWaylandDescriptor(File) : -1;
}

extern "C" int fex_wayland_guest_fd_events(int FD, unsigned Mask) {
  const auto File = Switch2Guest::ImportWaylandDescriptor(FD);
  return File.Events ? static_cast<int>(File.Events(File.GuestFile.get(), Mask)) : -1;
}

void Switch2Guest::SetWaylandPipeFactory(WaylandPipeFactory Factory, void* Context) {
  PipeFactory = Factory;
  PipeContext = Context;
}

extern "C" int fex_wayland_pipe(int FDs[2]) {
  if (PipeFactory) return PipeFactory(PipeContext, FDs);
  errno = ENOSYS;
  return -1;
}

extern "C" int fex_wayland_create_keymap_fd(const char* Data, size_t Size) {
  auto File = std::make_shared<Switch2Guest::GuestMemoryFile>();
  if (File->Write(0, Data, Size)) {
    errno = ENOMEM;
    return -1;
  }
  using MemoryFile = Switch2Guest::GuestMemoryFile;
  File->Seals = 1 | MemoryFile::SealShrink | MemoryFile::SealGrow | MemoryFile::SealWrite;
  return Switch2Guest::ExportWaylandMemoryFile(File);
}

extern "C" int fex_wayland_map_guest_fd(int FD, size_t Size, FexWaylandMapping* Mapping) {
  *Mapping = {};
  const auto File = Switch2Guest::ImportWaylandDescriptor(FD).Memory;
  if (!File) return 0;
  auto Storage = File->Retain(0, Size);
  if (!Storage) {
    errno = EINVAL;
    return -1;
  }
  // The compositor reads the pool directly. Linux reads holes as zero, but an
  // uncommitted arena page would fault the host, so commit (zeroed) pages the
  // client has not yet mapped or written.
  if (File->MarkAllocated(0, Size)) {
    errno = ENOMEM;
    return -1;
  }
  auto* Hold = new (std::nothrow) std::shared_ptr<void> {std::move(Storage)};
  if (!Hold) {
    errno = ENOMEM;
    return -1;
  }
  *Mapping = {Hold->get(), Hold};
  return 1;
}

extern "C" void fex_wayland_unmap_guest_fd(FexWaylandMapping* Mapping) {
  delete static_cast<std::shared_ptr<void>*>(Mapping->owner);
  *Mapping = {};
}
