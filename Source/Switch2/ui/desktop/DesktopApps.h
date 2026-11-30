// SPDX-License-Identifier: MIT
#pragma once

#include "assets/Assets.h"

#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace ui {

struct DesktopApp {
  std::string Id, Name, GenericName, Keywords;
  IconId Icon = IconId::Package;
  std::string IconName {}, StartupClass {};
  std::vector<std::string> Command {};
  bool Terminal {};
};

struct DesktopFiles {
  std::function<std::vector<std::string>(const std::string&)> List;
  std::function<std::optional<std::string>(const std::string&, size_t)> Read;
  std::function<bool(const std::string&)> Executable;
};

struct DesktopIconRequest {
  std::string Name;
  int Pixels {};
  bool operator==(const DesktopIconRequest&) const = default;
};
struct DesktopIconFile {
  DesktopIconRequest Request;
  std::string Path, Bytes;
};

std::vector<DesktopApp> DiscoverDesktopApps(const DesktopFiles& Files, std::string_view Home, std::string_view Locale);
const DesktopApp* MatchDesktopApp(const std::vector<DesktopApp>& Apps, std::string_view AppId);

class DesktopIconTheme {
public:
  DesktopIconFile Find(const DesktopFiles& Files, std::string_view Home, DesktopIconRequest Request);
  void Clear();

private:
  struct Directory {
    std::string Path;
    int Size {};
    bool Scalable {}, Application {};
  };
  struct Theme {
    std::vector<std::string> Inherits;
    std::vector<Directory> Directories;
  };
  const Theme& LoadTheme(const DesktopFiles& Files, std::string_view Home, const std::string& Name);
  bool HasFile(const DesktopFiles& Files, const std::string& Directory, std::string_view Name);

  std::map<std::string, Theme> Themes;
  std::map<std::string, std::vector<std::string>> Names;
};

} // namespace ui
