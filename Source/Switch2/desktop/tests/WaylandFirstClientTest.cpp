// SPDX-License-Identifier: MIT
#include "OunceShm.h"
#include "WaylandStream.h"
#include "WaylandWindow.h"

#include <cassert>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

extern "C" int fex_wayland_map_guest_fd(int Fd, size_t Size, FexWaylandMapping* Mapping) {
  struct stat Info {};
  if (fstat(Fd, &Info) || Info.st_size < 0 || Size > size_t(Info.st_size)) return -1;
  void* Address = mmap(nullptr, Size, PROT_READ, MAP_SHARED, Fd, 0);
  if (Address == MAP_FAILED) return -1;
  *Mapping = {Address, new size_t(Size)};
  return 1;
}

extern "C" void fex_wayland_unmap_guest_fd(FexWaylandMapping* Mapping) {
  auto* Size = static_cast<size_t*>(Mapping->owner);
  if (Size) munmap(Mapping->data, *Size);
  delete Size;
  *Mapping = {};
}

extern "C" int fex_wayland_create_keymap_fd(const char* Data, size_t Size) {
  const auto FD = memfd_create("wayland-keymap", MFD_CLOEXEC);
  assert(FD >= 0 && write(FD, Data, Size) == static_cast<ssize_t>(Size));
  return FD;
}

extern "C" int fex_wayland_dup_guest_fd(int FD) { return dup(FD); }

namespace {
struct File {
  explicit File(int Fd) : Fd(Fd) {}
  ~File() { close(Fd); }
  int Fd;
};
using Socket = Switch2Guest::StreamSocket<File>;

bool ToGuestStream(int Fd, Socket& Endpoint) {
  uint8_t Bytes[4096];
  alignas(cmsghdr) uint8_t Control[CMSG_SPACE(28 * sizeof(int))];
  iovec Vector {Bytes, sizeof(Bytes)};
  msghdr Message {};
  Message.msg_iov = &Vector;
  Message.msg_iovlen = 1;
  Message.msg_control = Control;
  Message.msg_controllen = sizeof(Control);
  const auto Read = recvmsg(Fd, &Message, MSG_DONTWAIT | MSG_CMSG_CLOEXEC);
  if (Read <= 0) return Read < 0 && errno == EAGAIN;
  assert(!(Message.msg_flags & MSG_CTRUNC));
  std::vector<std::shared_ptr<File>> Files;
  for (auto* Header = CMSG_FIRSTHDR(&Message); Header; Header = CMSG_NXTHDR(&Message, Header)) {
    assert(Header->cmsg_level == SOL_SOCKET && Header->cmsg_type == SCM_RIGHTS);
    const size_t Count = (Header->cmsg_len - CMSG_LEN(0)) / sizeof(int);
    for (size_t I = 0; I < Count; ++I) {
      int Incoming;
      std::memcpy(&Incoming, CMSG_DATA(Header) + I * sizeof(Incoming), sizeof(Incoming));
      Files.push_back(std::make_shared<File>(Incoming));
    }
  }
  assert(Endpoint.Send({Bytes, size_t(Read)}, std::move(Files)) == size_t(Read));
  return true;
}

void ToClientSocket(int Fd, Socket& Endpoint) {
  if (Endpoint.Input.empty()) return;
  const auto Count = Endpoint.MessageBytes(Endpoint.Input.size());
  std::vector<uint8_t> Bytes(Endpoint.Input.begin(), Endpoint.Input.begin() + Count);
  ssize_t Written;
  if (const auto* Rights = Endpoint.MessageRights(Count)) {
    assert(Rights->Files.size() <= 28);
    alignas(cmsghdr) uint8_t Control[CMSG_SPACE(28 * sizeof(int))] {};
    iovec Vector {Bytes.data(), Bytes.size()};
    msghdr Message {};
    Message.msg_iov = &Vector;
    Message.msg_iovlen = 1;
    Message.msg_control = Control;
    Message.msg_controllen = CMSG_SPACE(Rights->Files.size() * sizeof(int));
    auto* Header = CMSG_FIRSTHDR(&Message);
    Header->cmsg_level = SOL_SOCKET;
    Header->cmsg_type = SCM_RIGHTS;
    Header->cmsg_len = CMSG_LEN(Rights->Files.size() * sizeof(int));
    for (size_t I = 0; I < Rights->Files.size(); ++I)
      std::memcpy(CMSG_DATA(Header) + I * sizeof(int), &Rights->Files[I]->Fd, sizeof(int));
    Written = sendmsg(Fd, &Message, MSG_DONTWAIT);
    assert(Written > 0 || errno == EAGAIN);
  } else {
    Written = write(Fd, Bytes.data(), Bytes.size());
  }
  if (Written > 0) Endpoint.Consume(size_t(Written));
}
} // namespace

int main(int Argc, char** Argv) {
  assert(Argc == 2 || Argc == 3 || (Argc == 4 && std::strcmp(Argv[2], "--gtk") == 0));
  const bool Gtk = Argc == 4;
  const bool KeyboardOnly = Argc == 3 && std::strcmp(Argv[2], "--desktop-keyboard") == 0;
  const bool Workspace = Argc == 3 &&
    (std::strcmp(Argv[2], "--workspace") == 0 || std::strcmp(Argv[2], "--suite") == 0);
  auto* Display = wl_display_create();
  struct Result {
    bool Desktop, KeyboardOnly, Gtk, Workspace;
    bool Resized {}, Fullscreen {}, Popup {}, Maximized {}, Closed {}, Scaled {}, Minimized {}, FirstFocused {}, Restored {}, Subsurface {};
    bool PopupDismissed {};
    unsigned Frames {};
    uint32_t Sequence {};
    uint64_t SecondId {};
    int WindowCommands = 0;
  } Result {Argc == 3 && !Workspace, KeyboardOnly, Gtk, Workspace};
  assert(Display);
  auto* Window = fex_wayland_window_create(Display, [](void* Data, const FexWaylandView* View) {
    auto& State = *static_cast<struct Result*>(Data);
    if (State.Gtk) {
      if (!View->mapped && State.Frames) State.Closed = true;
      if (!View->layer_count) return;
      assert(View->client_decorated);
      State.Maximized |= View->maximized;
      State.Resized |= View->width == 620 && View->height == 400;
      bool HasPopup = false;
      for (size_t I = 0; I < View->layer_count; ++I) {
        const auto& Layer = View->layers[I];
        HasPopup |= Layer.popup;
        State.Scaled |= !Layer.popup && Layer.width == 2u * Layer.logical_width;
      }
      State.PopupDismissed |= State.Popup && !HasPopup;
      State.Popup |= HasPopup;
      ++State.Frames;
      return;
    }
    if (State.Workspace && View->title && std::strcmp(View->title, "Wayland second window") == 0) {
      if (View->mapped) State.SecondId = View->id;
      for (size_t I = 0; I < View->layer_count; ++I) {
        const auto& Layer = View->layers[I];
        if (Layer.width == 16 && Layer.height == 16 && Layer.x == 32 && Layer.y == 24 && Layer.pixels[0] == 0x00ffff)
          State.Subsurface = true;
      }
      State.Minimized |= View->mapped && View->minimized;
      State.Restored |= State.WindowCommands == 2 && View->active && !View->minimized;
      return;
    }
    if (State.Workspace && State.WindowCommands >= 1 && View->active) State.FirstFocused = true;
    if (!View->layer_count) return;
    assert(View->layer_count == 1);
    const auto& Layer = View->layers[0];
    if (State.Sequence == Layer.sequence) return;
    State.Sequence = Layer.sequence;
    const auto Width = Layer.width, Height = Layer.height;
    assert(Layer.stride == Width * 4 && !Layer.alpha);
    if (View->fullscreen) {
      assert(State.Desktop && Width == (State.KeyboardOnly ? 2560u : 853u) && Height == (State.KeyboardOnly ? 1440u : 480u));
      State.Fullscreen = true;
    } else if (Width != 320 || Height != 180) {
      assert(State.Desktop && Width == 480 && Height == 240);
      State.Resized = true;
    }
    if (!State.Frames) assert(Layer.pixels[0] == 0xff && Layer.pixels[24] == 0xff00);
    ++State.Frames;
  }, &Result);
  assert(Window);
  const char* Token = fex_wayland_window_activation_token(Window);
  assert(Token && std::strlen(Token) == 32);
  auto Guest = std::make_shared<Socket>();
  auto Native = std::make_shared<Socket>();
  Guest->Connect(Native);
  Native->Connect(Guest);
  Switch2Guest::WaylandStream<File> Bridge {Native, getpid(), getuid(), getgid(), nullptr,
    [](void*, const std::shared_ptr<File>& File) { return dup(File->Fd); },
    [](void*, int FD) { return std::make_shared<File>(dup(FD)); }};
  assert(fex_wayland_create_client(Display, Bridge.Transport()));
  Native.reset();

  int Fds[2];
  assert(socketpair(AF_UNIX, SOCK_STREAM, 0, Fds) == 0);
  const auto Child = fork();
  assert(Child >= 0);
  if (Child == 0) {
    close(Fds[0]);
    char Fd[24];
    std::snprintf(Fd, sizeof(Fd), "%d", Fds[1]);
    setenv("WAYLAND_SOCKET", Fd, 1);
    if (Gtk) {
      setenv("GDK_BACKEND", "wayland", 1);
      setenv("GTK_A11Y", "none", 1);
      setenv("GSETTINGS_BACKEND", "memory", 1);
      execl(Argv[1], Argv[1], "preview", Argv[3], static_cast<char*>(nullptr));
    } else execl(Argv[1], Argv[1], Argc == 3 ? Argv[2] : nullptr, static_cast<char*>(nullptr));
    _exit(127);
  }
  close(Fds[1]);
  signal(SIGPIPE, SIG_IGN);
  assert(fcntl(Fds[0], F_SETFL, O_NONBLOCK) == 0);
  bool Finished = false;
  int Status = 0;
  bool TextSent = false;
  bool GtkResized = false, GtkPopupOpened = false, GtkClickedOutside = false, GtkMaximized = false, GtkClosed = false;
  for (int Tick = 0; Tick < 1500; ++Tick) {
    pollfd Event {Fds[0], POLLIN, 0};
    poll(&Event, 1, 10);
    if (Event.revents & POLLIN) ToGuestStream(Fds[0], *Guest);
    assert(wl_event_loop_dispatch(wl_display_get_event_loop(Display), 0) == 0);
    if (Result.Desktop && Result.Frames == 40) {
      fex_wayland_window_output(Window, KeyboardOnly ? 2560 : 853, KeyboardOnly ? 1440 : 480, 1);
      if (!KeyboardOnly) fex_wayland_window_resize(Window, 0, 480, 240, 0, 0);
    }
    if (!Gtk && (Result.Resized || (KeyboardOnly && Result.Frames >= 40)) && !TextSent) {
      fex_wayland_window_text(Window, "fex");
      TextSent = true;
    }
    if (Gtk && Result.Frames && !GtkResized) {
      fex_wayland_window_resize(Window, 0, 620, 400, 0, 0);
      GtkResized = true;
    }
    if (Gtk && Result.Resized && !GtkPopupOpened) {
      fex_wayland_window_pointer(Window, 1, 0.25f, 0.27f, Tick * 10, 0x110, true);
      fex_wayland_window_pointer(Window, 1, 0.25f, 0.27f, Tick * 10, 0x110, false);
      GtkPopupOpened = true;
    }
    if (Gtk && Result.Popup && !GtkClickedOutside) {
      fex_wayland_window_pointer(Window, 0, -1, -1, Tick * 10, 0x110, true);
      fex_wayland_window_pointer(Window, 0, -1, -1, Tick * 10, 0x110, false);
      GtkClickedOutside = true;
    }
    if (Gtk && Result.PopupDismissed && !GtkMaximized) {
      fex_wayland_window_output(Window, 1920, 1080, 1.5f);
      fex_wayland_window_action(Window, 0, FEX_MAXIMIZE);
      GtkMaximized = true;
    }
    if (Gtk && Result.Maximized && Result.Scaled && !GtkClosed) {
      fex_wayland_window_action(Window, 0, FEX_CLOSE);
      GtkClosed = true;
    }
    if (Workspace && Result.SecondId && Result.WindowCommands == 0) {
      fex_wayland_window_action(Window, Result.SecondId, FEX_MINIMIZE);
      Result.WindowCommands = 1;
    }
    if (Workspace && Result.WindowCommands == 1 && Result.Minimized && Result.FirstFocused) {
      fex_wayland_window_action(Window, Result.SecondId, FEX_FOCUS);
      Result.WindowCommands = 2;
    }
    fex_wayland_window_frame(Window);
    wl_display_flush_clients(Display);
    ToClientSocket(Fds[0], *Guest);
    if ((Finished = (waitpid(Child, &Status, WNOHANG) == Child))) break;
    if (Gtk && Result.Closed) break;
  }
  if (!Finished) {
    kill(Child, SIGKILL);
    waitpid(Child, &Status, 0);
  }
  close(Fds[0]);
  wl_display_destroy_clients(Display);
  wl_display_destroy(Display);
  if (Gtk) {
    std::printf("GTK Wayland: %u updates, resize=%d, popup=%d, maximize=%d, scaled=%d, closed=%d\n",
        Result.Frames, Result.Resized, Result.Popup, Result.Maximized, Result.Scaled, Result.Closed);
    assert(Result.Resized && Result.Popup && Result.PopupDismissed && Result.Maximized && Result.Scaled && Result.Closed);
    return 0;
  }
  assert(Finished && WIFEXITED(Status) && WEXITSTATUS(Status) == 42);
  if (Workspace) {
    assert(Result.SecondId && Result.Minimized && Result.FirstFocused && Result.Restored && Result.Subsurface);
    std::puts("Wayland two-window focus, subsurface, minimize and restore passed.");
  }
  assert(Result.Desktop ? Result.Resized != KeyboardOnly && Result.Fullscreen : Result.Frames == 120);
  std::printf("Wayland transport, SCM_RIGHTS and shared pixels: %u frames\n", Result.Frames);
}
