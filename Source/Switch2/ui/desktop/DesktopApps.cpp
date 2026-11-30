// SPDX-License-Identifier: MIT
#include "desktop/DesktopApps.h"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <set>
#include <tuple>
#include <utility>

namespace ui {
namespace {
using Section = std::map<std::string, std::string, std::less<>>;
using Ini = std::map<std::string, Section, std::less<>>;

std::string_view Trim(std::string_view Line) {
  const auto First = Line.find_first_not_of(" \t\r");
  if (First == Line.npos) return {};
  return Line.substr(First, Line.find_last_not_of(" \t\r") - First + 1);
}

Ini ParseIni(std::string_view Text) {
  Ini Sections;
  if (Text.find('\0') != Text.npos) return Sections;
  Section* Group = nullptr;
  while (!Text.empty()) {
    const auto End = Text.find('\n');
    const auto Line = Trim(Text.substr(0, End));
    if (End == Text.npos) Text = {};
    else Text.remove_prefix(End + 1);
    if (Line.empty() || Line.front() == '#') continue;
    if (Line.starts_with('[') && Line.ends_with(']')) {
      Group = &Sections[std::string(Line.substr(1, Line.size() - 2))];
    } else if (const auto Equal = Line.find('='); Group && Equal != Line.npos) {
      (*Group)[std::string(Trim(Line.substr(0, Equal)))] = Trim(Line.substr(Equal + 1));
    }
  }
  return Sections;
}

std::string_view Value(const Section& Keys, std::string_view Key) {
  const auto It = Keys.find(Key);
  return It != Keys.end() ? std::string_view(It->second) : std::string_view {};
}

std::string Unescape(std::string_view Value) {
  std::string Result;
  for (size_t I = 0; I < Value.size(); ++I) {
    if (Value[I] != '\\' || I + 1 == Value.size()) {
      Result += Value[I];
      continue;
    }
    switch (const auto Code = Value[++I]) {
    case 's': Result += ' '; break;
    case 'n': Result += '\n'; break;
    case 'r': Result += '\r'; break;
    case 't': Result += '\t'; break;
    case '\\': Result += '\\'; break;
    default: Result += '\\'; Result += Code; break;
    }
  }
  return Result;
}

std::vector<std::string> Split(std::string_view List, std::string_view Delimiters) {
  std::vector<std::string> Parts;
  while (!List.empty()) {
    const auto End = List.find_first_of(Delimiters);
    const auto Part = Trim(List.substr(0, End));
    if (!Part.empty()) Parts.emplace_back(Part);
    if (End == List.npos) break;
    List.remove_prefix(End + 1);
  }
  return Parts;
}

std::vector<std::string> Locales(std::string_view Locale) {
  const auto Modifier = Locale.find('@');
  const auto LangCountry = Locale.substr(0, std::min(Locale.find('.'), Modifier));
  const auto Language = LangCountry.substr(0, LangCountry.find('_'));
  if (Language.empty() || Language == "C" || Language == "POSIX") return {};
  std::vector<std::string> Result;
  const auto Suffix = Modifier == Locale.npos ? std::string {} : std::string(Locale.substr(Modifier));
  if (!Suffix.empty()) Result.push_back(std::string(LangCountry) + Suffix);
  Result.emplace_back(LangCountry);
  if (Language != LangCountry) {
    if (!Suffix.empty()) Result.push_back(std::string(Language) + Suffix);
    Result.emplace_back(Language);
  }
  return Result;
}

std::string Localized(const Section& Keys, const std::vector<std::string>& Locale, const std::string& Key) {
  for (const auto& Tag : Locale) {
    if (const auto Text = Value(Keys, Key + '[' + Tag + ']'); !Text.empty()) return Unescape(Text);
  }
  return Unescape(Value(Keys, Key));
}

bool AdvertisesFex(std::string_view List) {
  const auto Desktops = Split(List, ";");
  return std::find(Desktops.begin(), Desktops.end(), "FEX") != Desktops.end();
}

std::vector<std::string> ParseExec(std::string_view Raw, const DesktopApp& App, const std::string& Path) {
  const auto Line = Unescape(Raw);
  std::vector<std::string> Tokens;
  std::string Argument;
  bool Quoted = false, Started = false;
  for (size_t I = 0; I < Line.size(); ++I) {
    const char Ch = Line[I];
    if (Ch == '"') {
      Quoted = !Quoted;
      Started = true;
    } else if (Ch == '\\' && I + 1 < Line.size()) {
      Argument += Line[++I];
      Started = true;
    } else if (!Quoted && (Ch == ' ' || Ch == '\t')) {
      if (Started) Tokens.push_back(std::exchange(Argument, {}));
      Started = false;
    } else {
      Argument += Ch;
      Started = true;
    }
  }
  if (Quoted) return {};
  if (Started) Tokens.push_back(std::move(Argument));
  if (Tokens.empty() || Tokens[0].empty() || Tokens[0].find_first_of("%=") != std::string::npos) return {};

  std::vector<std::string> Command {std::move(Tokens[0])};
  for (size_t I = 1; I < Tokens.size(); ++I) {
    const auto& Token = Tokens[I];
    if (Token == "%i") {
      if (!App.IconName.empty()) {
        Command.emplace_back("--icon");
        Command.push_back(App.IconName);
      }
      continue;
    }
    std::string Expanded;
    bool Removed = false;
    for (size_t J = 0; J < Token.size(); ++J) {
      if (Token[J] != '%') {
        Expanded += Token[J];
        continue;
      }
      if (++J == Token.size()) return {};
      switch (Token[J]) {
      case '%': Expanded += '%'; break;
      case 'c': Expanded += App.Name; break;
      case 'k': Expanded += Path; break;
      case 'f': case 'u': case 'F': case 'U':
      case 'd': case 'D': case 'n': case 'N': case 'v': case 'm':
        Removed = true;
        break;
      default: return {};
      }
    }
    if (!Expanded.empty() || !Removed) Command.push_back(std::move(Expanded));
  }
  return Command;
}

std::string ResolveExecutable(const DesktopFiles& Files, const std::string& Command) {
  if (Command.starts_with('/')) return Files.Executable(Command) ? Command : std::string {};
  if (Command.empty() || Command.find('/') != Command.npos) return {};
  for (const std::string_view Dir : {"/usr/local/bin/", "/usr/bin/", "/bin/"}) {
    const auto Path = std::string(Dir) + Command;
    if (Files.Executable(Path)) return Path;
  }
  return {};
}

std::optional<DesktopApp> ParseApp(const DesktopFiles& Files, const Section& Keys, std::string Id,
                                    const std::string& Path, const std::vector<std::string>& Locale) {
  if (Value(Keys, "Type") != "Application" || Value(Keys, "NoDisplay") == "true" || Value(Keys, "Hidden") == "true" ||
      (!Value(Keys, "OnlyShowIn").empty() && !AdvertisesFex(Value(Keys, "OnlyShowIn"))) ||
      AdvertisesFex(Value(Keys, "NotShowIn"))) return std::nullopt;
  if (const auto Try = Unescape(Value(Keys, "TryExec")); !Try.empty() && ResolveExecutable(Files, Try).empty())
    return std::nullopt;
  DesktopApp App {.Id = std::move(Id), .Name = Localized(Keys, Locale, "Name"), .GenericName = Localized(Keys, Locale, "GenericName"),
                  .Keywords = Localized(Keys, Locale, "Keywords")};
  if (App.Name.empty()) return std::nullopt;
  App.IconName = Unescape(Value(Keys, "Icon"));
  App.StartupClass = Unescape(Value(Keys, "StartupWMClass"));
  App.Terminal = Value(Keys, "Terminal") == "true";
  App.Command = ParseExec(Value(Keys, "Exec"), App, Path);
  if (App.Command.empty()) return std::nullopt;
  App.Command.front() = ResolveExecutable(Files, App.Command.front());
  if (App.Command.front().empty()) return std::nullopt;
  return App;
}

bool SafePart(std::string_view Name) {
  return !Name.empty() && Name != "." && Name != ".." && Name.find('/') == Name.npos;
}

std::string Lower(std::string_view Text) {
  std::string Result(Text);
  for (auto& C : Result) C = static_cast<char>(std::tolower(static_cast<unsigned char>(C)));
  return Result;
}
} // namespace

std::vector<DesktopApp> DiscoverDesktopApps(const DesktopFiles& Files, std::string_view Home, std::string_view Locale) {
  std::set<std::string> Seen;
  std::vector<DesktopApp> Apps;
  const auto LocaleTags = Locales(Locale);
  const auto Scan = [&](auto&& Self, const std::string& Directory, const std::string& Prefix, unsigned Depth) -> void {
    const auto Names = Files.List(Directory);
    for (const auto& Name : Names) {
      if (!SafePart(Name)) continue;
      const auto Path = Directory + '/' + Name;
      if (!Name.ends_with(".desktop")) {
        if (Depth < 3) Self(Self, Path, Prefix + Name + '-', Depth + 1);
        continue;
      }
      const auto Text = Files.Read(Path, 256 * 1024);
      if (!Text) continue;
      const auto Ini = ParseIni(*Text);
      const auto Group = Ini.find("Desktop Entry");
      auto Id = Prefix + Name.substr(0, Name.size() - 8);
      if (Group == Ini.end() || !Seen.insert(Id).second) continue;
      if (auto App = ParseApp(Files, Group->second, std::move(Id), Path, LocaleTags)) Apps.push_back(std::move(*App));
    }
  };
  if (!Home.empty() && Home != "/") Scan(Scan, std::string(Home) + "/.local/share/applications", "", 0);
  Scan(Scan, "/usr/local/share/applications", "", 0);
  Scan(Scan, "/usr/share/applications", "", 0);
  return Apps;
}

const DesktopApp* MatchDesktopApp(const std::vector<DesktopApp>& Apps, std::string_view AppId) {
  if (AppId.ends_with(".desktop")) AppId.remove_suffix(8);
  if (AppId.empty()) return nullptr;
  for (const auto& App : Apps)
    if (App.Id == AppId) return &App;
  const auto Name = Lower(AppId);
  for (const auto& App : Apps)
    if (Lower(App.Id) == Name || Lower(App.StartupClass) == Name) return &App;
  return nullptr;
}

const DesktopIconTheme::Theme& DesktopIconTheme::LoadTheme(const DesktopFiles& Files, std::string_view Home, const std::string& Name) {
  const auto [It, Added] = Themes.try_emplace(Name);
  auto& Theme = It->second;
  if (!Added) return Theme;
  std::vector<std::string> Roots;
  if (!Home.empty() && Home != "/") {
    Roots.push_back(std::string(Home) + "/.icons");
    Roots.push_back(std::string(Home) + "/.local/share/icons");
  }
  Roots.insert(Roots.end(), {"/usr/local/share/icons", "/usr/share/icons"});
  Ini Index;
  for (const auto& Root : Roots) {
    if (auto Text = Files.Read(Root + '/' + Name + "/index.theme", 256 * 1024)) {
      Index = ParseIni(*Text);
      if (Index.contains("Icon Theme")) break;
    }
  }
  if (!Index.contains("Icon Theme")) return Theme;
  std::erase_if(Roots, [&](const auto& Root) { return Files.List(Root + '/' + Name).empty(); });
  const auto& Keys = Index.at("Icon Theme");
  Theme.Inherits = Split(Value(Keys, "Inherits"), ",;");
  auto Directories = Split(Value(Keys, "Directories"), ",;");
  auto Scaled = Split(Value(Keys, "ScaledDirectories"), ",;");
  Directories.insert(Directories.end(), Scaled.begin(), Scaled.end());
  const auto Number = [](std::string_view Text, int Default) {
    if (Text.empty()) return Default;
    int Number {};
    const auto [End, Error] = std::from_chars(Text.data(), Text.data() + Text.size(), Number);
    return Error == std::errc {} && End == Text.data() + Text.size() && Number > 0 && Number <= 4096 ? Number : Default;
  };
  for (const auto& Root : Roots) {
    for (const auto& Dir : Directories) {
      const auto Attr = Index.find(Dir);
      if (Attr == Index.end() || Dir.starts_with('/') || Dir.find("..") != Dir.npos) continue;
      const auto Size = Number(Value(Attr->second, "Size"), 0);
      if (!Size) continue;
      Theme.Directories.push_back({Root + '/' + Name + '/' + Dir, Size * Number(Value(Attr->second, "Scale"), 1),
        Value(Attr->second, "Type") == "Scalable", Value(Attr->second, "Context") == "Applications"});
    }
  }
  return Theme;
}

bool DesktopIconTheme::HasFile(const DesktopFiles& Files, const std::string& Directory, std::string_view Name) {
  const auto [It, Added] = Names.try_emplace(Directory);
  if (Added) {
    It->second = Files.List(Directory);
    std::sort(It->second.begin(), It->second.end());
  }
  return std::binary_search(It->second.begin(), It->second.end(), Name);
}

DesktopIconFile DesktopIconTheme::Find(const DesktopFiles& Files, std::string_view Home, DesktopIconRequest Request) {
  DesktopIconFile Icon {.Request = std::move(Request), .Path = {}, .Bytes = {}};
  const auto Read = [&](const std::string& Path) {
    if (auto Data = Files.Read(Path, 2 * 1024 * 1024)) {
      Icon.Path = Path;
      Icon.Bytes = std::move(*Data);
      return true;
    }
    return false;
  };
  if (Icon.Request.Name.starts_with('/') && (Icon.Request.Name.ends_with(".png") || Icon.Request.Name.ends_with(".svg"))) {
    if (Read(Icon.Request.Name)) return Icon;
  }
  const auto Try = [&](const std::string& Name) {
    if (!SafePart(Name)) return false;
    std::set<std::string> Visited;
    const auto InTheme = [&](auto&& Self, const std::string& ThemeName) -> bool {
      if (!SafePart(ThemeName) || Visited.size() >= 16 || !Visited.insert(ThemeName).second) return false;
      const auto& Theme = LoadTheme(Files, Home, ThemeName);
      std::vector<const Directory*> Ordered;
      for (const auto& Dir : Theme.Directories) Ordered.push_back(&Dir);
      const auto Rank = [&](const Directory* D) {
        return std::tuple {D->Scalable ? 0 : D->Size >= Icon.Request.Pixels ? 1 : 2,
                           D->Size >= Icon.Request.Pixels ? D->Size : -D->Size, !D->Application};
      };
      std::stable_sort(Ordered.begin(), Ordered.end(), [&](const auto* A, const auto* B) { return Rank(A) < Rank(B); });
      for (const auto* Dir : Ordered) {
        for (const std::string_view Ext : {".svg", ".png"}) {
          if (Name.ends_with(".svg") || Name.ends_with(".png")) {
            if (!Name.ends_with(Ext)) continue;
            if (HasFile(Files, Dir->Path, Name) && Read(Dir->Path + '/' + Name)) return true;
          } else {
            const auto File = Name + std::string(Ext);
            if (HasFile(Files, Dir->Path, File) && Read(Dir->Path + '/' + File)) return true;
          }
        }
      }
      for (const auto& Parent : Theme.Inherits)
        if (Parent != "hicolor" && Self(Self, Parent)) return true;
      return false;
    };
    return InTheme(InTheme, "breeze") || InTheme(InTheme, "hicolor") ||
      Read("/usr/share/pixmaps/" + Name + (Name.ends_with(".png") || Name.ends_with(".svg") ? "" : ".png")) ||
      (!Name.ends_with(".png") && !Name.ends_with(".svg") && Read("/usr/share/pixmaps/" + Name + ".svg"));
  };
  Try(Icon.Request.Name);
  return Icon;
}

void DesktopIconTheme::Clear() {
  Themes.clear();
  Names.clear();
}

} // namespace ui
