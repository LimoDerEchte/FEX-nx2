// SPDX-License-Identifier: MIT
#pragma once

#include "desktop/DesktopApps.h"
#include "render/Renderer.h"

namespace ui {
struct DesktopIconPixels {
  Size Dimensions {};
  std::vector<uint8_t> Rgba;
};

DesktopIconPixels DecodeDesktopIcon(const DesktopIconFile& File, Color Ink);
} // namespace ui
