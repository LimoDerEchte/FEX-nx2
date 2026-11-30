// SPDX-License-Identifier: MIT
#pragma once

#include "desktop/DesktopApps.h"

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace ui {

struct ClientLayer {
  uintptr_t Id = 0;
  uint32_t Sequence = 0;
  int Width = 0, Height = 0;
  int X = 0, Y = 0, LogicalWidth = 0, LogicalHeight = 0;
  float SourceX = 0, SourceY = 0, SourceWidth = 0, SourceHeight = 0;
  bool Popup = false;
  std::vector<uint32_t> Pixels;
};

// An owned window snapshot passed from the guest scheduler to the UI frame loop.
struct ClientIcon {
  unsigned Width {};
  std::vector<uint32_t> Rgba;
};

struct ClientFrame {
  uint64_t Id = 0, Order = 0, Parent = 0;
  std::string Title;
  std::string AppId {}, IconName {};
  std::shared_ptr<const ClientIcon> Icon {};
  int Width = 0, Height = 0;
  int MinWidth = 0, MinHeight = 0, MaxWidth = 0, MaxHeight = 0;
  unsigned GrabEdges = 0;
  bool Mapped = false, Active = false, Fullscreen = false, Maximized = false, Minimized = false;
  bool ClientDecorated = false;
  std::vector<ClientLayer> Layers;
};

struct ClientOutput {
  int Width = 0, Height = 0;
  float Scale = 1;
  bool operator==(const ClientOutput&) const = default;
};

struct ClientResize {
  uint64_t Id = 0;
  int Width = 0, Height = 0;
  int X = 0, Y = 0;
  bool operator==(const ClientResize&) const = default;
};

enum class ClientAction { Focus, Minimize, Maximize, Restore, Close, ForceClose };

struct ClientInput {
  enum class Kind { Pointer, Scroll, Key, Touch };
  Kind Type = Kind::Pointer;
  uint64_t Id = 0;
  float X = 0, Y = 0; // Relative to the drawn client image for pointer and touch.
  uint32_t TimeMs = 0, Code = 0;
  bool Pressed = false;
  unsigned Phase = 0;
};

struct ClientCommands {
  std::optional<ClientOutput> Output;
  bool ReadDesktopApps {};
  std::optional<DesktopIconRequest> ReadIcon {};
  std::vector<ClientResize> Resize;
  std::vector<std::string> Text;
  std::vector<ClientInput> Input;
  std::vector<std::pair<uint64_t, ClientAction>> Actions;
};
struct DesktopResources {
  uint64_t Revision {};
  std::optional<std::vector<DesktopApp>> Apps;
  std::optional<DesktopIconFile> Icon;
};
} // namespace ui
