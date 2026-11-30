// SPDX-License-Identifier: MIT
#include "desktop/DesktopApps.h"
#include "desktop/DesktopIcon.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <unistd.h>
#include <png.h>

namespace {
using namespace ui;
namespace Fs = std::filesystem;

void Check(bool Condition, const char* Description) {
  if (!Condition) {
    std::fprintf(stderr, "desktop icons: %s\n", Description);
    std::exit(1);
  }
}

DesktopFiles NativeFiles(const std::string& Root) {
  return {
    .List = [Root](const std::string& Path) {
      std::error_code Error;
      std::vector<std::string> Names;
      for (auto It = Fs::directory_iterator(Root + Path, Error); !Error && It != Fs::directory_iterator(); It.increment(Error))
        Names.push_back(It->path().filename().string());
      std::sort(Names.begin(), Names.end());
      return Names;
    },
    .Read = [Root](const std::string& Path, size_t Limit) -> std::optional<std::string> {
      std::error_code Error;
      const auto Size = Fs::file_size(Root + Path, Error);
      if (Error || !Size || Size > Limit) return std::nullopt;
      std::string Bytes(Size, '\0');
      std::ifstream File(Root + Path, std::ios::binary);
      if (!File.read(Bytes.data(), Bytes.size())) return std::nullopt;
      return Bytes;
    },
    .Executable = [Root](const std::string& Path) { return access((Root + Path).c_str(), X_OK) == 0; },
  };
}

void CheckReal(const std::string& Root, const char* AppId) {
  const auto Files = NativeFiles(Root);
  const auto Apps = DiscoverDesktopApps(Files, {}, "C");
  const auto* App = MatchDesktopApp(Apps, AppId);
  Check(App && !App->IconName.empty(), "installed app was not found");
  DesktopIconTheme Theme;
  const auto Icon = Theme.Find(Files, {}, {App->IconName, 32});
  const auto Pixels = DecodeDesktopIcon(Icon, Color::Rgb(225, 230, 233));
  Check(!Pixels.Rgba.empty(), "installed app icon has no pixels");
  std::printf("%s: %s (%dx%d)\n", AppId, Icon.Path.c_str(), Pixels.Dimensions.W, Pixels.Dimensions.H);
}
} // namespace

int main(int Argc, char** Argv) {
  if (Argc > 2) {
    for (int I = 2; I < Argc; ++I) CheckReal(Argv[1], Argv[I]);
    return 0;
  }

  std::map<std::string, std::string> Text {
    {"/home/fex/.local/share/applications/hidden.desktop", "[Desktop Entry]\nHidden=true\n"},
    {"/usr/share/applications/hidden.desktop", "[Desktop Entry]\nType=Application\nName=Hidden\nExec=dolphin\n"},
    {"/usr/share/applications/missing.desktop", "[Desktop Entry]\nType=Application\nName=Missing\nExec=dolphin\nTryExec=missing\n"},
    {"/usr/share/applications/nodisplay.desktop", "[Desktop Entry]\nType=Application\nName=No display\nExec=dolphin\nNoDisplay=true\n"},
    {"/usr/share/applications/kde.desktop", "[Desktop Entry]\nType=Application\nName=KDE\nExec=dolphin\nOnlyShowIn=KDE;\n"},
    {"/usr/share/applications/not-fex.desktop", "[Desktop Entry]\nType=Application\nName=Other\nExec=dolphin\nNotShowIn=FEX;\n"},
    {"/usr/share/applications/gui/org.kde.dolphin.desktop",
      "[Desktop Entry]\nType=Application\nName=File Manager\nName[de]=Dateien\nName[de_DE]=Dateiverwaltung\n"
      "StartupWMClass=Dolphin\nOnlyShowIn=FEX;\nIcon=org.kde.dolphin\nExec=dolphin \"two words\" %U %% %c %i %k\n"
      "[Desktop Action other]\nName=Ignored\nExec=missing\n"},
    {"/usr/share/icons/breeze/index.theme", "[Icon Theme]\nInherits=example\n"},
    {"/usr/share/icons/example/index.theme",
      "[Icon Theme]\nInherits=breeze\nDirectories=16/apps,32/apps,64/apps,scalable/apps\n"
      "[16/apps]\nSize=16\n[32/apps]\nSize=32\n[64/apps]\nSize=64\n[scalable/apps]\nSize=48\nType=Scalable\n"},
    {"/usr/share/icons/example/16/apps/picture.png", "small"},
    {"/usr/share/icons/example/32/apps/picture.png", "near"},
    {"/usr/share/icons/example/64/apps/picture.png", "large"},
    {"/usr/share/icons/example/scalable/apps/org.kde.dolphin.svg",
      "<svg xmlns='http://www.w3.org/2000/svg' width='16' height='16'>"
      "<style>.ColorScheme-Text { color: #010203; }</style>"
      "<rect class='ColorScheme-Text' width='16' height='16' fill='currentColor'/></svg>"},
    {"/usr/share/pixmaps/application-x-executable.png", "fallback"},
  };
  png_image Png {};
  Png.version = PNG_IMAGE_VERSION;
  Png.width = Png.height = 1;
  Png.format = PNG_FORMAT_RGBA;
  const uint8_t Sample[] = {12, 44, 89, 255};
  png_alloc_size_t Length {};
  Check(png_image_write_to_memory(&Png, nullptr, &Length, 0, Sample, 0, nullptr), "could not size PNG fixture");
  std::string PngBytes(Length, '\0');
  Check(png_image_write_to_memory(&Png, PngBytes.data(), &Length, 0, Sample, 0, nullptr), "could not encode PNG fixture");
  Text["/icons/absolute.png"] = std::move(PngBytes);

  const DesktopFiles Files {
    .List = [&](const std::string& Dir) {
      const auto Prefix = Dir + '/';
      std::vector<std::string> Names;
      for (const auto& [Path, Content] : Text) {
        if (!Path.starts_with(Prefix)) continue;
        const std::string_view Tail(Path.data() + Prefix.size(), Path.size() - Prefix.size());
        Names.emplace_back(Tail.substr(0, Tail.find('/')));
      }
      std::sort(Names.begin(), Names.end());
      Names.erase(std::unique(Names.begin(), Names.end()), Names.end());
      return Names;
    },
    .Read = [&](const std::string& Path, size_t Limit) -> std::optional<std::string> {
      const auto It = Text.find(Path);
      if (It != Text.end() && It->second.size() <= Limit) return It->second;
      return std::nullopt;
    },
    .Executable = [](const std::string& Path) { return Path == "/usr/bin/dolphin"; },
  };
  const auto Apps = DiscoverDesktopApps(Files, "/home/fex", "de_DE.UTF-8");
  Check(Apps.size() == 1, "desktop visibility or home precedence");
  const auto* App = MatchDesktopApp(Apps, "dOlPhIn");
  Check(App && App->Name == "Dateiverwaltung" && App->Id == "gui-org.kde.dolphin", "locale or app ID matching");
  Check(App->Command == std::vector<std::string> {"/usr/bin/dolphin", "two words", "%", "Dateiverwaltung", "--icon",
      "org.kde.dolphin", "/usr/share/applications/gui/org.kde.dolphin.desktop"}, "Exec argument expansion");

  DesktopIconTheme Theme;
  auto Icon = Theme.Find(Files, {}, {App->IconName, 24});
  Check(Icon.Path.ends_with("/scalable/apps/org.kde.dolphin.svg"), "inheritance, cycles, or scalable selection");
  auto Image = DecodeDesktopIcon(Icon, Color::Rgb(80, 120, 200));
  Check(Image.Dimensions == Size {24, 24} && Image.Rgba.size() == 24 * 24 * 4 &&
        Image.Rgba[0] == 80 && Image.Rgba[1] == 120 && Image.Rgba[2] == 200 && Image.Rgba[3] == 255, "SVG currentColor");
  Check(Theme.Find(Files, {}, {"picture", 24}).Bytes == "near", "nearest larger bitmap");
  Check(Theme.Find(Files, {}, {"picture", 96}).Bytes == "large", "largest available bitmap");
  Check(Theme.Find(Files, {}, {"absent", 24}).Bytes.empty(), "missing icon");
  Check(Theme.Find(Files, {}, {"application-x-executable", 24}).Bytes == "fallback", "generic icon fallback");
  Check(Theme.Find(Files, {}, {"../picture", 24}).Bytes.empty(), "theme path traversal");
  Icon = Theme.Find(Files, {}, {"/icons/absolute.png", 24});
  Image = DecodeDesktopIcon(Icon, {});
  Check(Image.Dimensions == Size {1, 1} && Image.Rgba == std::vector<uint8_t>(Sample, Sample + 4), "absolute PNG decoding");
  std::puts("Desktop entries and icon themes passed.");
}
