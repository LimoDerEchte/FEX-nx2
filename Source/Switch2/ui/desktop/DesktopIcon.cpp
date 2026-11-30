// SPDX-License-Identifier: MIT
#include "desktop/DesktopIcon.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <png.h>

#ifdef FEX_DESKTOP_SVG
#include <lunasvg.h>
#endif

namespace ui {
DesktopIconPixels DecodeDesktopIcon(const DesktopIconFile& File, Color Ink) {
  if (File.Bytes.empty()) return {};
  if (File.Path.ends_with(".png")) {
    png_image Image {};
    Image.version = PNG_IMAGE_VERSION;
    DesktopIconPixels Pixels;
    if (png_image_begin_read_from_memory(&Image, File.Bytes.data(), File.Bytes.size()) &&
        Image.width > 0 && Image.height > 0 && Image.width <= 1024 && Image.height <= 1024) {
      Image.format = PNG_FORMAT_RGBA;
      Pixels.Dimensions = {int(Image.width), int(Image.height)};
      Pixels.Rgba.resize(PNG_IMAGE_SIZE(Image));
      if (!png_image_finish_read(&Image, nullptr, Pixels.Rgba.data(), 0, nullptr)) Pixels = {};
    }
    png_image_free(&Image);
    const auto [W, H] = Pixels.Dimensions;
    const int Target = std::clamp(File.Request.Pixels, 1, 256);
    const int LongSide = std::max(W, H);
    if (LongSide <= Target) return Pixels;
    const int Width = std::max(1, Target * W / LongSide), Height = std::max(1, Target * H / LongSide);
    DesktopIconPixels Fit {{Width, Height}, std::vector<uint8_t>(size_t(Width) * Height * 4)};
    for (int Y = 0; Y < Height; ++Y) {
      for (int X = 0; X < Width; ++X) {
        const auto Source = (size_t((2 * Y + 1) * H / (2 * Height)) * W + (2 * X + 1) * W / (2 * Width)) * 4;
        std::memcpy(Fit.Rgba.data() + (size_t(Y) * Width + X) * 4, Pixels.Rgba.data() + Source, 4);
      }
    }
    return Fit;
  }
#ifdef FEX_DESKTOP_SVG
  if (File.Path.ends_with(".svg")) {
    const auto Document = lunasvg::Document::loadFromData(File.Bytes);
    if (!Document) return {};
    char Style[96];
    std::snprintf(Style, sizeof(Style), "svg, .ColorScheme-Text { color: #%02x%02x%02x; }",
                  unsigned(Ink.R), unsigned(Ink.G), unsigned(Ink.B));
    Document->applyStyleSheet(Style);
    const int Size = std::clamp(File.Request.Pixels, 1, 256);
    auto Bitmap = Document->renderToBitmap(Size, Size);
    if (Bitmap.isNull()) return {};
    Bitmap.convertToRGBA();
    DesktopIconPixels Pixels {{Bitmap.width(), Bitmap.height()},
      std::vector<uint8_t>(size_t(Bitmap.width()) * Bitmap.height() * 4)};
    for (int Y = 0; Y < Bitmap.height(); ++Y)
      std::memcpy(Pixels.Rgba.data() + size_t(Y) * Bitmap.width() * 4,
                  Bitmap.data() + size_t(Y) * Bitmap.stride(), size_t(Bitmap.width()) * 4);
    return Pixels;
  }
#else
  (void)Ink;
#endif
  return {};
}
} // namespace ui
