// SPDX-License-Identifier: MIT
#include "desktop/DesktopScreen.h"
#include "desktop/DesktopIcon.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <utility>

#include "TerminalGrid.h"
#include "PathUtil.h"
#include "platform/Log.h"

namespace ui {
namespace {
constexpr float BarY = 664;
constexpr float WindowRadius = 7;
constexpr float TitleHeight = 44;
enum ResizeEdge { Top = 1, Bottom = 2, Left = 4, Right = 8 };
constexpr Rect MenuPanel {12, 228, 424, 424};
enum class SnapTarget { None, Left, Right, Maximize };

SnapTarget TitleSnapTarget(float X, float Y, float Width) {
  if (Y < 18) return SnapTarget::Maximize;
  if (X < 18) return SnapTarget::Left;
  if (X > Width - 18) return SnapTarget::Right;
  return SnapTarget::None;
}

void DrawSnapTarget(const Frame& F, float X, float Y, float Width) {
  Rect Target {0, 0, Width, BarY};
  switch (TitleSnapTarget(X, Y, Width)) {
  case SnapTarget::None: return;
  case SnapTarget::Left: Target.W *= 0.5f; break;
  case SnapTarget::Right: Target.W *= 0.5f; Target.X = Target.W; break;
  case SnapTarget::Maximize: break;
  }
  F.Dc.R.FillRect(F.Box(Target), Opacity(F.T().Accent, 0.4f));
}

std::string Fold(std::string Text) {
  for (char& Ch : Text)
    Ch = static_cast<char>(std::tolower(static_cast<unsigned char>(Ch)));
  return Text;
}
} // namespace

void DesktopWindow::CaptionButton::Draw(const Frame& F) {
  const auto Ink = Opacity(F.T().KdeText, Op());
  if (Hovered)
    F.Dc.R.FillRoundRect(F.Box(Bounds), 4 * F.S(), Mix(F.T().KdeHeader, F.T().KdeText, Pressed ? 0.22f : 0.14f));
  if (Glyph.empty())
    F.Dc.R.StrokeRoundRect(F.Box(Bounds.X + 13, Bounds.Y + 11, 10, 10), F.S(), F.S(), Ink);
  else
    F.Text(cstyles::Pill, Glyph, Bounds.X + Bounds.W / 2, Bounds.Y, Bounds.H, Ink, Align::Center);
}

void DesktopWindow::SetHoveredControl(bool MouseMode, bool TouchMode, const Widget* Hovered) {
  TouchResize = TouchMode;
  for (auto* Button : {&Minimize, &Maximize, &Close}) {
    Button->MouseMode = MouseMode;
    Button->Hovered = Button->Enabled && Hovered == Button;
  }
}

DesktopWindow::DragHandle::DragHandle() { Focusable = false; }

void DesktopWindow::DragHandle::OnDragStart(float X, float Y, uint64_t) {
  if (Window->OnRaise) Window->OnRaise();
  StartX = X;
  StartY = Y;
  Moved = false;
  Initial = Window->Bounds;
}

void DesktopWindow::DragHandle::OnDragEnd(float X, float Y, uint64_t Now) {
  if (Edges) return;
  if (std::hypot(X - StartX, Y - StartY) <= 4) {
    if (LastTap && Now - LastTap < 350 && Window->OnMaximize) {
      Window->OnMaximize();
      LastTap = 0;
    } else LastTap = Now;
  } else {
    LastTap = 0;
    if (Window->OnDropTitle) Window->OnDropTitle(X, Y);
  }
}

void DesktopWindow::DragHandle::OnDragTo(float X, float Y, uint64_t) {
  DragX = X;
  DragY = Y;
  Moved = std::hypot(X - StartX, Y - StartY) > 4;
  Rect Next = Initial;
  if (Edges) {
    const float DX = X - StartX, DY = Y - StartY;
    if (Edges & Left) { Next.X += DX; Next.W -= DX; }
    if (Edges & Right) Next.W += DX;
    if (Edges & Top) { Next.Y += DY; Next.H -= DY; }
    if (Edges & Bottom) Next.H += DY;
    const float MaxW = Window->MaxSize.W ? Window->MaxSize.W : std::max(4096, Window->MinSize.W);
    const float MaxH = Window->MaxSize.H ? Window->MaxSize.H : std::max(4096, Window->MinSize.H);
    const float W = std::clamp(Next.W, float(Window->MinSize.W), MaxW);
    const float H = std::clamp(Next.H, float(Window->MinSize.H), MaxH);
    if (Edges & Left) Next.X += Next.W - W;
    if (Edges & Top) Next.Y += Next.H - H;
    Next.W = W;
    Next.H = H;
  } else {
    Next.X += X - StartX;
    Next.Y += Y - StartY;
  }
  Window->OnGeometry(Next);
}

void DesktopWindow::DrawSnapPreview(const Frame& F, const Interaction& Controls, float Width) const {
  if (!Visible || !OnDropTitle || !TitleDrag.Moved || !Controls.HasDrag(TitleDrag)) return;
  DrawSnapTarget(F, TitleDrag.DragX, TitleDrag.DragY, Width);
}

DesktopWindow::DesktopWindow() {
  Focusable = false;
  TitleDrag.Window = this;
  constexpr unsigned Edges[] = {Top, Bottom, Left, Right, Top | Left, Top | Right, Bottom | Left, Bottom | Right};
  for (size_t I = 0; I < ResizeDrags.size(); ++I) {
    ResizeDrags[I].Window = this;
    ResizeDrags[I].Edges = Edges[I];
  }
  Task.FixedWidth = 144;
  Task.CornerRadius = 14;
  Task.OnActivate = [this] { if (OnTask) OnTask(); };
  Minimize.Glyph = "−";
  Close.Glyph = "×";
  Minimize.OnActivate = [this] { if (OnMinimize) OnMinimize(); };
  Maximize.OnActivate = [this] { if (OnMaximize) OnMaximize(); };
  Close.OnActivate = [this] { if (OnClose) OnClose(); };
}

void DesktopWindow::Children(std::vector<Widget*>& Out) {
  if (!Visible || Fullscreen || ClientDecorated) return;
  Out.push_back(&TitleDrag);
  for (auto& Drag : ResizeDrags) Out.push_back(&Drag);
  Out.insert(Out.end(), {&Minimize, &Maximize, &Close});
}

Rect DesktopWindow::ClientBounds() const {
  if (ClientDecorated || Fullscreen) return Bounds;
  return {Bounds.X + 1, Bounds.Y + TitleHeight, Bounds.W - 2, Bounds.H - TitleHeight - 1};
}

void DesktopWindow::Draw(const Frame& F) {
  if (!Visible) return;
  const Rect Client = ClientBounds();
  if (ClientDecorated) {
    if (DrawClient) DrawClient(F, Client);
    if (DrawPopups) DrawPopups(F, Client);
    return;
  }
  TitleDrag.Bounds = {Bounds.X, Bounds.Y, Bounds.W - 128, TitleHeight};
  const float Grip = TouchResize ? 28 : 24, Edge = TouchResize ? 16 : 8;
  const float X0 = Bounds.X, X1 = Bounds.X + Bounds.W, Y0 = Bounds.Y, Y1 = Bounds.Y + Bounds.H;
  const Rect Areas[] = {
    {X0 + Grip, Y0, Bounds.W - 2 * Grip, Edge}, {X0 + Grip, Y1 - Edge, Bounds.W - 2 * Grip, Edge},
    {X0, Y0 + Grip, Edge, Bounds.H - 2 * Grip}, {X1 - Edge, Y0 + Grip, Edge, Bounds.H - 2 * Grip},
    {X0, Y0, Grip, Grip}, {X1 - Grip, Y0, Grip, Grip}, {X0, Y1 - Grip, Grip, Grip}, {X1 - Grip, Y1 - Grip, Grip, Grip},
  };
  TitleDrag.Enabled = bool(OnGeometry);
  for (size_t I = 0; I < ResizeDrags.size(); ++I) {
    ResizeDrags[I].Bounds = Areas[I];
    ResizeDrags[I].Enabled = bool(OnGeometry);
  }
  const auto& T = F.T();
  auto& R = F.Dc.R;
  for (int I = 6; I > 0; --I)
    R.FillRoundRect(F.Box(Bounds.X - I, Bounds.Y, Bounds.W + 2 * I, Bounds.H + 2 * I), (WindowRadius + I) * F.S(), Opacity(T.Scrim, 0.07f));
  const bool Light = T.Mode == ThemeMode::Light;
  const auto Highlight = Light ? T.KdeView : T.KdeText;
  const auto TitleFill = Active ? Mix(T.KdeHeader, Highlight, Light ? 0.45f : 0.06f)
                               : Mix(T.KdeHeader, T.KdeWindow, 0.3f);
  const auto Border = Active ? Mix(T.KdeBorder, Highlight, Light ? 0.35f : 0.15f) : T.KdeBorder;
  R.FillRoundRect(F.Box(Bounds), WindowRadius * F.S(), TitleFill);
  const auto DrawStrip = [&](Rect Strip) {
    R.PushClip(Strip);
    R.FillRect(Strip, T.KdeView);
    if (DrawClient) DrawClient(F, Client);
    R.PopClip();
  };
  const auto Device = SnapRect(F.Box(Client));
  const int Radius = std::max(1, int(std::round((WindowRadius - 1) * F.S())));
  if (Device.H > Radius) {
    DrawStrip({Device.X, Device.Y, Device.W, Device.H - Radius});
    for (int Y = 0; Y < Radius; ++Y) {
      const float Offset = Y + 0.5f;
      const float Inset = std::ceil(Radius - std::sqrt(float(Radius * Radius) - Offset * Offset));
      DrawStrip({Device.X + Inset, Device.Y + Device.H - Radius + Y, Device.W - 2 * Inset, 1});
    }
  } else {
    DrawStrip(Device);
  }
  R.StrokeRoundRect(F.Box(Bounds), WindowRadius * F.S(), F.S(), Border);
  const Rect IconBounds {Bounds.X + 12, Bounds.Y + 12, 20, 20};
  if (DrawWindowIcon) DrawWindowIcon(F, IconBounds);
  else F.Dc.I.Draw(Icon, F.Box(IconBounds), Active ? T.KdeText : T.KdeTextInactive);
  const auto Name = F.Dc.F.Fit(cstyles::Name17, Title, F.S(), (Bounds.W - 180) * F.S(), Ellipsis::End);
  F.Text(cstyles::Name17, Name, Bounds.X + 40, Bounds.Y, TitleHeight, Active ? T.KdeText : T.KdeTextInactive);
  Minimize.Enabled = bool(OnMinimize);
  Maximize.Enabled = bool(OnMaximize);
  Close.Enabled = bool(OnClose);
  size_t Index = 0;
  for (auto* Button : {&Minimize, &Maximize, &Close}) {
    Button->Bounds = {Bounds.X + Bounds.W - 128 + 40 * float(Index++), Bounds.Y + 6, 36, 32};
    Button->Draw(F);
  }
  if (OnGeometry) {
    const float Right = Bounds.X + Bounds.W;
    const float Bottom = Bounds.Y + Bounds.H;
    R.FillRect(F.Box(Right - 16, Bottom - 7, 10, 1), T.KdeTextInactive);
    R.FillRect(F.Box(Right - 12, Bottom - 11, 6, 1), T.KdeTextInactive);
  }
  if (DrawPopups) DrawPopups(F, Client);
}

DesktopScreen::DesktopScreen(System& System, std::vector<DesktopApp> Entries)
  : Services(System) {
  Start.Text = "Start";
  for (auto* Button : {&Start, &Search, &Previous, &Next, &End}) Button->CornerRadius = 14;
  Start.K = PillButton::Kind::Secondary;
  Start.FixedWidth = 86;
  Start.OnActivate = [this] { ToggleMenu(); };
  Search.FixedWidth = 392;
  Search.K = PillButton::Kind::Secondary;
  Search.OnActivate = [this] {
    if (OnSearch ? OnSearch(Query) : Services.ShowKeyboard("Search apps", Query)) MatchApps();
  };
  Previous.Text = "Previous";
  Previous.K = PillButton::Kind::Secondary;
  Previous.OnActivate = [this] { if (Page) SetPage(Page - 1); };
  Next.Text = "Next";
  Next.K = PillButton::Kind::Secondary;
  Next.OnActivate = [this] { SetPage(Page + 1); };
  End.Text = "End session";
  End.K = PillButton::Kind::Secondary;
  End.OnActivate = [this] { AskEndSession(); };
  EndDialog.Title = "End session?";
  EndDialog.ConfirmText = "End session";
  EndDialog.OnConfirm = [this] {
    Modals.Close();
    if (OnEnd) OnEnd();
    else Send(Request::Kind::Back);
  };
  Dismiss.OnActivate = [this] { ToggleMenu(); };
  for (auto& Row : Rows) {
    Row.DrawAppIcon = [this](const Frame& F, Rect Bounds, std::string_view Name) {
      return DrawAppIcon && DrawAppIcon(F, Bounds, Name);
    };
    Row.OnActivate = [this, &Row] {
      if (!Row.App || !OnLaunch) return;
      ToggleMenu();
      OnLaunch(*Row.App);
    };
  }
  Layout(Width);
  Controls.SetRoot({&Start});
  Controls.OnBack = [this] { AskEndSession(); };
  Controls.OnButton = [this](Button B) {
    if (B == Button::Plus && !Modals.IsOpen()) ToggleMenu();
  };
  SetApps(std::move(Entries));
}

void DesktopScreen::SetApps(std::vector<DesktopApp> Entries) {
  Apps = std::move(Entries);
  std::stable_sort(Apps.begin(), Apps.end(), [](const auto& A, const auto& B) { return Fold(A.Name) < Fold(B.Name); });
  MatchApps();
}

const DesktopApp* DesktopScreen::FindApp(std::string_view AppId) const {
  return MatchDesktopApp(Apps, AppId);
}

void DesktopScreen::SetWindows(std::vector<DesktopWindow*> Stack) {
  Windows = std::move(Stack);
  std::vector<Widget*> Root(Windows.begin(), Windows.end());
  Root.push_back(&Start);
  for (auto* Window : Windows) Root.push_back(&Window->Task);
  Controls.SetRoot(Root);
}

void DesktopScreen::Layout(float W) {
  Width = W;
  Dismiss.Bounds = {0, 0, Width, 720};
  Panel.Bounds = MenuPanel;
  Start.Bounds = {12, BarY + 6, 86, 44};
  Search.Bounds = {28, 244, 392, 44};
  for (size_t I = 0; I < Rows.size(); ++I)
    Rows[I].Bounds = {28, 300 + 44 * float(I), 392, 44};
  Previous.Bounds = {28, 592, 88, 44};
  Next.Bounds = {124, 592, 66, 44};
  End.Bounds = {294, 592, 126, 44};
  Previous.FixedWidth = Previous.Bounds.W;
  Next.FixedWidth = Next.Bounds.W;
  End.FixedWidth = End.Bounds.W;
}

void DesktopScreen::ToggleMenu() {
  MenuOpen = !MenuOpen;
  Menu.Go(MenuOpen ? 1 : 0, Now, 120);
  if (!MenuOpen) {
    Controls.PopLayer();
    return;
  }
  Query.clear();
  MatchApps();
  std::vector<Widget*> Items {&Dismiss, &Panel, &Start, &Search, &Previous, &Next, &End};
  for (auto& Row : Rows) Items.push_back(&Row);
  Controls.PushLayer(Items, &Search, [this] { ToggleMenu(); });
}

void DesktopScreen::MatchApps() {
  Matches.clear();
  const auto Needle = Fold(Query);
  for (const auto& App : Apps) {
    if (Needle.empty() || Fold(App.Name + ' ' + App.GenericName + ' ' + App.Keywords).find(Needle) != std::string::npos)
      Matches.push_back(&App);
  }
  Search.Text = Query.empty() ? "Search apps" : Query;
  SetPage(0);
}

void DesktopScreen::SetPage(size_t Index) {
  const size_t Last = Matches.empty() ? 0 : (Matches.size() - 1) / Rows.size();
  Page = std::min(Index, Last);
  Previous.Visible = Next.Visible = Last > 0;
  Previous.Enabled = Page > 0;
  Next.Enabled = Page < Last;
  for (size_t I = 0; I < Rows.size(); ++I) {
    const size_t Match = Page * Rows.size() + I;
    Rows[I].App = Match < Matches.size() ? Matches[Match] : nullptr;
    Rows[I].Visible = Rows[I].App != nullptr;
    Rows[I].Enabled = bool(OnLaunch);
  }
}

void DesktopScreen::AskEndSession() {
  if (MenuOpen) ToggleMenu();
  EndDialog.Summary.clear();
  std::vector<std::function<void(const Frame&, Rect)>> Icons;
  for (const auto* Window : Windows) {
    EndDialog.Summary.push_back(Window->Title);
    Icons.push_back(Window->DrawWindowIcon);
  }
  if (DrawAppIcon) {
    EndDialog.DrawSummaryIcon = [Icons = std::move(Icons)](const Frame& F, Rect Bounds, size_t Index) {
      if (Icons[Index]) Icons[Index](F, Bounds);
      else F.Dc.I.Draw(IconId::Package, F.Box(Bounds), F.T().Text);
    };
  }
  EndDialog.Open(Now);
  Modals.Open(EndDialog);
}

void DesktopScreen::ConfirmForceClose(const std::string& Title, uint64_t Time, std::function<void()> Close) {
  ForceDialog.Title = "Force quit?";
  ForceDialog.Message = Title + " is still open. Force quitting may lose unsaved changes.";
  ForceDialog.ConfirmText = "Force quit";
  ForceDialog.Destructive = true;
  ForceDialog.OnConfirm = [this, Close = std::move(Close)] {
    Modals.Close();
    Close();
  };
  ForceDialog.Open(Time);
  Modals.Open(ForceDialog);
}

void DesktopScreen::Update(uint64_t Time, float Scale, const std::vector<Event>& Raw) {
  Now = Time;
  Modals.Tick(Now);
  std::vector<Event> Input;
  for (const auto& E : Raw) {
    if (MenuOpen && E.Kind == Event::Type::KeyDown && E.Modifiers == 0) {
      if (E.KeyboardKey == Key::Escape) {
        ToggleMenu();
        continue;
      }
      if (E.KeyboardKey == Key::Text && E.Codepoint >= 32 && Query.size() < 120) {
        AppendTerminalUtf8(Query, E.Codepoint);
        MatchApps();
        continue;
      }
      if (E.KeyboardKey == Key::Backspace && !Query.empty()) {
        size_t Pos = Query.size() - 1;
        while (Pos && (static_cast<unsigned char>(Query[Pos]) & 0xc0) == 0x80) --Pos;
        Query.resize(Pos);
        MatchApps();
        continue;
      }
    }
    Input.push_back(E);
  }
  Controls.Update(Now, Scale, Input);
}

void DesktopScreen::AppRow::Draw(const Frame& F) {
  if (!App || !Visible) return;
  if (Focused || Pressed)
    F.Dc.R.FillRoundRect(F.Box(Bounds), 6 * F.S(), Opacity(F.T().SurfaceRaised, Fade));
  const Rect IconBounds {Bounds.X + 10, Bounds.Y + 10, 24, 24};
  if (!DrawAppIcon(F, IconBounds, App->IconName) &&
      (App->IconName.empty() || !DrawAppIcon(F, IconBounds, "application-x-executable")))
    F.Dc.I.Draw(App->Icon, F.Box(IconBounds), Opacity(F.T().Accent, Op()));
  const auto Name = F.Dc.F.Fit(cstyles::Name17, App->Name, F.S(), (Bounds.W - 60) * F.S(), Ellipsis::End);
  F.Text(cstyles::Name17, Name, Bounds.X + 48, Bounds.Y, Bounds.H, Opacity(F.T().Text, Op()));
}

void DesktopScreen::Draw(const DrawContext& C, uint64_t Time) {
  Layout(float(C.R.TargetSize().W) / C.S);
  const Frame F {C, Time};
  if (!Windows.empty()) {
    auto* Window = Windows.back();
    if (Window->Visible && Window->Fullscreen && Window->DrawClient) {
      C.R.FillRect(C.Du(0, 0, Width, 720), C.T.KdeView);
      Window->DrawClient(F, {0, 0, Width, 720});
      if (Window->DrawPopups) Window->DrawPopups(F, {0, 0, Width, 720});
      Modals.Draw(F, {&EndDialog, &ForceDialog});
      return;
    }
  }
  // The wallpaper follows the active theme, including when rendered headless.
  for (int Y = 0; Y < int(BarY); Y += 8) {
    const auto Tint = Mix(C.T.Bg, C.T.Accent, 0.02f + 0.10f * float(Y) / BarY);
    C.R.FillRect(C.Du(0, float(Y), Width, 8), Tint);
  }
  C.R.PushClip(C.Du(0, 0, Width, BarY));
  const auto& Pointer = Controls.GetModes();
  const bool MouseMode = Pointer.GetMode() == Mode::Mouse;
  const Widget* Hovered = MouseMode && Pointer.PointerVisible()
    ? Controls.HitWidget(Pointer.PointerX(), Pointer.PointerY(), Time) : nullptr;
  for (auto* Window : Windows) {
    Window->SetHoveredControl(MouseMode, Pointer.GetMode() == Mode::Touch, Hovered);
    Window->DrawSnapPreview(F, Controls, Width);
    Window->Draw(F);
  }
  C.R.PopClip();
  C.R.FillRect(C.Du(0, BarY, Width, 56), C.T.Surface);
  C.R.FillRect(C.Du(0, BarY, Width, 1), C.T.Divider);
  Start.Draw(F);
  float TaskX = 110;
  for (auto* Window : Windows) {
    auto& Task = Window->Task;
    Task.Visible = bool(Window->OnTask) && TaskX + Task.FixedWidth < Width - 168;
    if (!Task.Visible) continue;
    Task.Bounds = {TaskX, BarY + 6, Task.FixedWidth, 44};
    Task.Text = C.F.Fit(cstyles::Pill, Window->Title, C.S, (Task.DrawLeading ? 92 : 124) * C.S, Ellipsis::End);
    Task.K = Window->Visible && Window->Active ? PillButton::Kind::Secondary : PillButton::Kind::Normal;
    Task.Draw(F);
    TaskX += Task.FixedWidth + 8;
  }
  WallTime TimeOfDay;
  if (Services.WallClock(TimeOfDay)) {
    char Text[16];
    std::snprintf(Text, sizeof(Text), "%02d:%02d", TimeOfDay.Hour, TimeOfDay.Minute);
    F.Text(cstyles::Pill, Text, Width - 16, BarY, 56, C.T.Text, Align::Right);
  }
  int Battery = 0;
  bool Charging = false;
  if (Services.Battery(Battery, Charging)) {
    char Text[16];
    std::snprintf(Text, sizeof(Text), "%s%d%%", Charging ? "+" : "", Battery);
    F.Text(cstyles::Pill, Text, Width - 86, BarY, 56, Battery < 5 ? C.T.Error : Battery < 15 ? C.T.Warn : C.T.TextMuted, Align::Right);
  }
  const float Alpha = Menu.Value(Time);
  if (Alpha > 0) {
    const Frame Sliding {C, Time, -8 * (1 - Alpha)};
    C.R.FillRoundRect(Sliding.Box(MenuPanel), 12 * C.S, Opacity(C.T.Surface, Alpha));
    for (auto* Button : {&Search, &Previous, &Next, &End}) {
      Button->Fade = Alpha;
      if (Button->Visible) {
        C.R.PushClip(Sliding.Box(Button->Bounds));
        Button->Draw(Sliding);
        C.R.PopClip();
      }
    }
    for (auto& Row : Rows) {
      Row.Fade = Alpha;
      Row.Draw(Sliding);
    }
    if (Matches.empty())
      Sliding.Text(cstyles::Name17, Query.empty() ? "No apps installed" : "No matching apps", 42, 310, 44,
                   Opacity(C.T.TextMuted, Alpha));
  }
  Modals.Draw(F, {&EndDialog, &ForceDialog});
  Controls.DrawOverlay(F);
}

DesktopPreview::DesktopPreview(System& Services)
  : DesktopScreen(Services, {
    {"org.kde.dolphin", "Dolphin", "File manager", "files folders", IconId::Folder},
    {"org.gnome.Epiphany", "Epiphany", "Web browser", "internet", IconId::Monitor},
    {"org.kde.falkon", "Falkon", "Web browser", "internet", IconId::Monitor},
    {"xterm", "xterm", "Terminal emulator", "shell command", IconId::TerminalSquare},
  }) {
  Window.DrawClient = [](const Frame& F, Rect Client) {
    F.Text(cstyles::Name17, "Client surface preview", Client.X + Client.W / 2, Client.Y, Client.H, F.T().TextMuted, Align::Center);
  };
  Window.OnClose = [this] { SetWindows({}); };
  Window.OnMinimize = [this] { Window.Visible = false; };
  Window.OnTask = [this] { Window.Visible = !Window.Visible; };
  Window.OnMaximize = [this] {
    if (!Maximized) Restore = Window.Bounds;
    Maximized = !Maximized;
    Window.Bounds = Maximized ? Rect {0, 0, WorkspaceWidth(), BarY} : Restore;
  };
  Window.OnGeometry = [this](Rect Next) {
    if (Maximized) return;
    Next.X = std::clamp(Next.X, 0.0f, std::max(0.0f, WorkspaceWidth() - Window.Bounds.W));
    Next.Y = std::clamp(Next.Y, 0.0f, BarY - Window.Bounds.H);
    Next.W = std::clamp(Next.W, 320.0f, std::max(320.0f, WorkspaceWidth() - Next.X));
    Next.H = std::clamp(Next.H, 200.0f, std::max(200.0f, BarY - Next.Y));
    Window.Bounds = Next;
  };
  OnLaunch = [this](const DesktopApp& App) {
    constexpr float Width = 660;
    Window.Bounds = {(WorkspaceWidth() - Width) / 2, 120, Width, 424};
    Window.Title = App.Name;
    Window.Icon = App.Icon;
    Window.Visible = true;
    Maximized = false;
    SetWindows({&Window});
  };
}

WaylandScreen::WaylandScreen(System& Services, Renderer& Renderer, LauncherBackend& Be, SessionSpec Spec, int Limit)
  : DesktopScreen(Services, Spec.Id == "desktop_session" ? std::vector<DesktopApp> {
      {"run_elf", "Run program…", "Choose an executable", "ELF launch", IconId::Folder}
    } : std::vector<DesktopApp> {}), Output(Renderer), Backend(Be), Persistent(Spec.Id == "desktop_session"),
    ResolutionLimit(Limit) {
  if (Persistent) {
    DrawAppIcon = [this](const Frame& F, Rect Bounds, std::string_view Name) { return DrawIcon(F, Bounds, Name); };
    OnSearch = [this](std::string& Query) { return Backend.KeyboardText("Search apps", Query, KeyboardKind::Text, Query); };
    OnLaunch = [this](const DesktopApp& App) {
      if (!Session || EndAt) return;
      if (App.Id != "run_elf") {
        if (App.Command.empty()) return;
        std::vector<std::string> Args(App.Command.begin() + 1, App.Command.end());
        if (App.Terminal) {
          Args.insert(Args.begin(), {"-e", App.Command.front()});
          LaunchProgram("/usr/bin/konsole", std::move(Args), true);
        } else {
          LaunchProgram(App.Command.front(), std::move(Args), true);
        }
        return;
      }
      Request Pick;
      Pick.K = Request::Kind::OpenFilePicker;
      Pick.Picker.Title = "Choose a Wayland program";
      Pick.Picker.Current = "sdmc:/fex/games";
      Pick.OnPicked = [this](const std::string& Path) { LaunchProgram(Path); };
      if (OnRequest) OnRequest(Pick);
    };
    OnEnd = [this] {
      if (!Session) {
        Send(Request::Kind::Back);
      } else if (!EndAt) {
        EndAt = PreviousTick + 5000;
        for (const auto* Client : Stack) Commands.Actions.emplace_back(Client->Frame.Id, ClientAction::Close);
      }
    };
  }
  Placeholder.Title = Spec.Path.empty() ? "Wayland program" : BaseName(Spec.Path);
  Placeholder.Bounds = {304, 135, 672, 424};
  Placeholder.OnClose = [this] { Send(Request::Kind::Back); };
  Placeholder.DrawClient = [this](const Frame& F, Rect Area) {
    F.Text(cstyles::Meta14, Status, Area.X + Area.W / 2, Area.Y + (Area.H - 34) / 2, 34, F.T().KdeText, Align::Center);
  };
  if (!Persistent) SetWindows({&Placeholder});
  Session = Backend.OpenSession(Spec, Status);
  if (Session) {
    Backend.SessionResize(Session, 80, 24);
    Backend.SessionForeground(Session, true);
    Status = Persistent ? "" : "Waiting for guest window";
  }
}

WaylandScreen::~WaylandScreen() {
  for (const int Program : Programs) Backend.SessionClose(Program);
  if (Session) Backend.SessionClose(Session);
  ClearIcons();
  for (const auto& [Id, Client] : Views) {
    if (Client->ClientIconTexture != NoTexture) Output.DestroyTexture(Client->ClientIconTexture);
    for (const auto& [Layer, Texture] : Client->Textures) Output.DestroyTexture(Texture.Texture);
  }
}

void WaylandScreen::LaunchProgram(std::string Path, std::vector<std::string> Args, bool DesktopEntry) {
  if (!Session || EndAt) return;
  Status.clear();
  const int Program = Backend.OpenSession({
    SessionSpec::Kind::Program, DesktopEntry ? "desktop_entry" : "desktop_program", std::move(Path), std::move(Args)}, Status);
  if (!Program) return;
  Backend.SessionResize(Program, 80, 24);
  Programs.push_back(Program);
}

void WaylandScreen::ClearIcons() {
  for (const auto& [Key, Icon] : AppTextures) {
    if (Icon.Texture != NoTexture) Output.DestroyTexture(Icon.Texture);
  }
  AppTextures.clear();
}

bool WaylandScreen::DrawIcon(const Frame& F, Rect Bounds, std::string_view Name) {
  if (Name.empty() || !Session || EndAt) return false;
  const int Pixels = std::clamp(int(std::lround(Bounds.W * F.S())), 1, 256);
  const auto Key = std::pair {std::string(Name), Pixels};
  const auto Entry = AppTextures.find(Key);
  if (Entry == AppTextures.end()) {
    if (!PendingIcon && !Commands.ReadIcon) Commands.ReadIcon = DesktopIconRequest {Key.first, Pixels};
    return false;
  }
  const auto& Icon = Entry->second;
  if (Icon.Texture == NoTexture) return false;
  const float Fit = std::min(Bounds.W / Icon.Dimensions.W, Bounds.H / Icon.Dimensions.H);
  const float W = Icon.Dimensions.W * Fit, H = Icon.Dimensions.H * Fit;
  F.Dc.R.Image(Icon.Texture, F.Box(Bounds.X + (Bounds.W - W) / 2, Bounds.Y + (Bounds.H - H) / 2, W, H),
               {0, 0, float(Icon.Dimensions.W), float(Icon.Dimensions.H)}, Color::Rgb(255, 255, 255));
  return true;
}

void WaylandScreen::UpdateWindowIcon(View& Client) {
  if (!Persistent) return;
  const auto* App = FindApp(Client.Frame.AppId);
  Client.Window.IconName = App && !App->IconName.empty() ? App->IconName : Client.Frame.IconName;
}

void WaylandScreen::ReadDesktopResources(uint64_t Now) {
  auto Assets = Backend.TakeDesktopResources(Session);
  if (Assets.Revision != AssetRevision) {
    AssetRevision = Assets.Revision;
    CatalogRefreshAt = Now + 350;
    ClearIcons();
    PendingIcon.reset();
  }
  if (CatalogRefreshAt && Now >= CatalogRefreshAt) {
    CatalogRefreshAt = 0;
    Commands.ReadDesktopApps = true;
  }
  if (Assets.Apps) {
    Assets.Apps->push_back({"run_elf", "Run program…", "Choose an executable", "ELF launch", IconId::Folder});
    SetApps(std::move(*Assets.Apps));
    for (auto& [Id, Client] : Views) UpdateWindowIcon(*Client);
  }
  if (Assets.Icon && Assets.Icon->Request == PendingIcon) {
    const auto& Key = *PendingIcon;
    auto Pixels = DecodeDesktopIcon(*Assets.Icon, IconInk);
    AppTexture Texture;
    if (!Pixels.Rgba.empty()) {
      Texture.Dimensions = Pixels.Dimensions;
      const auto [W, H] = Texture.Dimensions;
      Texture.Texture = Output.CreateTexture(W, H, TextureFormat::Rgba8, TextureFilter::Linear);
      if (Texture.Texture != NoTexture && !Output.UpdateTexture(Texture.Texture, 0, 0, W, H, Pixels.Rgba.data(), 0)) {
        Output.DestroyTexture(Texture.Texture);
        Texture.Texture = NoTexture;
      }
    }
    AppTextures.emplace(std::pair {Key.Name, Key.Pixels}, Texture);
    PendingIcon.reset();
  }
}

void WaylandScreen::Draw(const DrawContext& C, uint64_t Now) {
  if (Persistent && (IconScale != C.S || IconInk.R != C.T.Text.R || IconInk.G != C.T.Text.G || IconInk.B != C.T.Text.B)) {
    IconScale = C.S;
    IconInk = C.T.Text;
    ClearIcons();
  }
  DesktopScreen::Draw(C, Now);
  if (!DesktopOverlayOpen() && GrabWindow && std::hypot(MouseX - GrabX, MouseY - GrabY) > 4) {
    const auto View = Views.find(GrabWindow);
    if (View != Views.end() && View->second->Frame.GrabEdges == 16)
      DrawSnapTarget({C, Now}, MouseX, MouseY, WorkspaceWidth());
  }
  if (Persistent && !DesktopOverlayOpen() && (EndAt || (!Status.empty() && Stack.empty()))) {
    const Frame F {C, Now};
    F.Text(cstyles::Meta14, EndAt ? "Ending desktop session…" : Status,
           WorkspaceWidth() / 2, BarY - 36, 28, C.T.Text, Align::Center);
  }
}

void WaylandScreen::UpdateWindows() {
  Stack.clear();
  for (const auto& [Id, Client] : Views)
    if (Client->Frame.Mapped) Stack.push_back(Client.get());
  std::sort(Stack.begin(), Stack.end(), [](const View* A, const View* B) { return A->Frame.Order < B->Frame.Order; });
  std::vector<DesktopWindow*> Windows;
  for (auto* Client : Stack) Windows.push_back(&Client->Window);
  if (Windows.empty() && !Persistent) Windows.push_back(&Placeholder);
  SetWindows(std::move(Windows));
}

void WaylandScreen::QueueAction(uint64_t Id, ClientAction Action) {
  if (!Session) return;
  if (Action == ClientAction::Close && Views.contains(Id)) Views.at(Id)->CloseAt = PreviousTick + 5000;
  Commands.Actions.emplace_back(Id, Action);
}

void WaylandScreen::Place(View& Client, Rect Bounds) {
  const auto& F = Client.Frame;
  const float FrameW = F.ClientDecorated ? 0 : 2;
  const float FrameH = F.ClientDecorated ? 0 : TitleHeight + 1;
  const float MaxW = std::min(WorkspaceWidth(), F.MaxWidth ? F.MaxWidth + FrameW : WorkspaceWidth());
  const float MaxH = std::min(BarY, F.MaxHeight ? F.MaxHeight + FrameH : BarY);
  const float MinW = std::min(MaxW, std::max(320.0f, F.MinWidth + FrameW));
  const float MinH = std::min(MaxH, std::max(200.0f, F.MinHeight + FrameH));
  Bounds.W = std::clamp(Bounds.W, MinW, MaxW);
  Bounds.H = std::clamp(Bounds.H, MinH, MaxH);
  Bounds.X = std::clamp(Bounds.X, 0.0f, std::max(0.0f, WorkspaceWidth() - Bounds.W));
  Bounds.Y = std::clamp(Bounds.Y, 0.0f, std::max(0.0f, BarY - Bounds.H));
  Client.Window.Bounds = Bounds;
}

void WaylandScreen::Snap(View& Client, int Direction) {
  if (!Client.Snap) Client.Restore = Client.Window.Bounds;
  Client.Snap = Direction;
  if (Client.Frame.Maximized || Client.Frame.Fullscreen) QueueAction(Client.Frame.Id, ClientAction::Restore);
  const float Half = WorkspaceWidth() * 0.5f;
  Place(Client, {Direction < 0 ? 0.0f : Half, 0, Half, BarY});
}

void WaylandScreen::DropTitle(View& Client, float X, float Y) {
  switch (TitleSnapTarget(X, Y, WorkspaceWidth())) {
  case SnapTarget::Maximize: QueueAction(Client.Frame.Id, ClientAction::Maximize); break;
  case SnapTarget::Left: Snap(Client, -1); break;
  case SnapTarget::Right: Snap(Client, 1); break;
  case SnapTarget::None: break;
  }
}

void WaylandScreen::UpdateView(ClientFrame Frame) {
  const auto Id = Frame.Id;
  if (!Frame.Mapped && !Views.contains(Id)) return;
  auto& Entry = Views[Id];
  if (!Entry) {
    Entry = std::make_unique<View>();
    auto& Client = *Entry;
    auto& Window = Client.Window;
    const float W = std::clamp(Frame.Width / GuestUnitsPerUiUnit + 2.0f, 320.0f, WorkspaceWidth());
    const float H = std::clamp(Frame.Height / GuestUnitsPerUiUnit + TitleHeight + 1, 200.0f, BarY);
    const float Offset = float((Views.size() - 1) % 5) * 32;
    if (const auto Parent = Views.find(Frame.Parent); Parent != Views.end() && Parent->second->Frame.Mapped) {
      const auto B = Parent->second->Window.Bounds;
      Window.Bounds = {B.X + (B.W - W) * 0.5f, B.Y + (B.H - H) * 0.5f, W, H};
    } else {
      Window.Bounds = {(WorkspaceWidth() - W) * 0.5f + Offset, (BarY - H) * 0.5f + Offset, W, H};
    }
    Client.Restore = Window.Bounds;
    if (Persistent) {
      Window.DrawWindowIcon = [this, Id](const ui::Frame& F, Rect Bounds) {
        if (const auto It = Views.find(Id); It != Views.end()) {
          const auto& View = *It->second;
          if (DrawIcon(F, Bounds, View.Window.IconName)) return;
          if (View.ClientIconTexture != NoTexture && View.Frame.Icon) {
            const float Side = View.Frame.Icon->Width;
            F.Dc.R.Image(View.ClientIconTexture, F.Box(Bounds), {0, 0, Side, Side}, Color::Rgb(255, 255, 255));
            return;
          }
        }
        if (!DrawIcon(F, Bounds, "application-x-executable"))
          F.Dc.I.Draw(IconId::Package, F.Box(Bounds), F.T().Text);
      };
      Window.Task.DrawLeading = Window.DrawWindowIcon;
    }
    Window.OnRaise = [this, Id] { QueueAction(Id, ClientAction::Focus); };
    Window.OnClose = [this, Id] { QueueAction(Id, ClientAction::Close); };
    Window.OnTask = [this, Id] { QueueAction(Id, ClientAction::Focus); };
    Window.OnMinimize = [this, Id] { QueueAction(Id, ClientAction::Minimize); };
    Window.OnMaximize = [this, Id, &Client] {
      if (Client.Snap) {
        Client.Snap = 0;
        Place(Client, Client.Restore);
      } else {
        QueueAction(Id, Client.Frame.Maximized ? ClientAction::Restore : ClientAction::Maximize);
      }
    };
    Window.OnGeometry = [this, &Client](Rect Bounds) {
      if (Client.Frame.Maximized) return;
      Client.Snap = 0;
      Place(Client, Bounds);
    };
    Window.OnDropTitle = [this, &Client](float X, float Y) { DropTitle(Client, X, Y); };
    Window.DrawClient = [this, &Client](const ui::Frame& F, Rect Area) { DrawView(Client, F, Area, false); };
    Window.DrawPopups = [this, &Client](const ui::Frame& F, Rect Area) { DrawView(Client, F, Area, true); };
  }
  auto& Client = *Entry;
  if (Frame.GrabEdges && !Client.Frame.GrabEdges) {
    GrabWindow = Id;
    GrabX = MouseX;
    GrabY = MouseY;
    GrabBounds = Client.Window.Bounds;
  } else if (!Frame.GrabEdges && GrabWindow == Id) {
    GrabWindow = 0;
  }
  if (Frame.Maximized && !Client.Frame.Maximized) {
    if (!Client.Snap) Client.Restore = Client.Window.Bounds;
    Client.Snap = 0;
  }
  if (!Frame.Maximized && Client.Frame.Maximized && !Client.Snap) Place(Client, Client.Restore);
  Client.Window.Title = Frame.Title.empty() ? Placeholder.Title : Frame.Title;
  Client.Window.Active = Frame.Active;
  Client.Window.Fullscreen = Frame.Fullscreen;
  Client.Window.ClientDecorated = Frame.ClientDecorated;
  Client.Window.Visible = Frame.Mapped && !Frame.Minimized;
  const auto UiSize = [this](int GuestSize) { return int(std::ceil(std::min(GuestSize, 4096) / GuestUnitsPerUiUnit)); };
  const int FrameW = Frame.ClientDecorated ? 0 : 2;
  const int FrameH = Frame.ClientDecorated ? 0 : int(TitleHeight) + 1;
  Client.Window.MaxSize = {Frame.MaxWidth ? UiSize(Frame.MaxWidth) + FrameW : 0,
                          Frame.MaxHeight ? UiSize(Frame.MaxHeight) + FrameH : 0};
  const int MinWidth = std::max(320, UiSize(Frame.MinWidth) + FrameW);
  const int MinHeight = std::max(200, UiSize(Frame.MinHeight) + FrameH);
  Client.Window.MinSize = {
    Client.Window.MaxSize.W ? std::min(Client.Window.MaxSize.W, MinWidth) : MinWidth,
    Client.Window.MaxSize.H ? std::min(Client.Window.MaxSize.H, MinHeight) : MinHeight,
  };
  if (Persistent && Client.Frame.Icon != Frame.Icon) {
    if (Client.ClientIconTexture != NoTexture) Output.DestroyTexture(Client.ClientIconTexture);
    Client.ClientIconTexture = NoTexture;
    if (Frame.Icon) {
      const int Side = Frame.Icon->Width;
      Client.ClientIconTexture = Output.CreateTexture(Side, Side, TextureFormat::Rgba8, TextureFilter::Linear);
      if (Client.ClientIconTexture != NoTexture &&
          !Output.UpdateTexture(Client.ClientIconTexture, 0, 0, Side, Side, Frame.Icon->Rgba.data(), 0)) {
        Output.DestroyTexture(Client.ClientIconTexture);
        Client.ClientIconTexture = NoTexture;
      }
    }
  }
  Client.Frame = std::move(Frame);
  UpdateWindowIcon(Client);
  Client.Upload = true;
}

void WaylandScreen::DrawView(View& Client, const Frame& F, Rect Area, bool Popups) {
  const auto& Frame = Client.Frame;
  if (Frame.Width <= 0 || Frame.Height <= 0) return;
  if (Client.Upload) {
    Client.Upload = false;
    std::erase_if(Client.Textures, [&](const auto& Entry) {
      if (std::any_of(Frame.Layers.begin(), Frame.Layers.end(), [&](const auto& Layer) { return Layer.Id == Entry.first; }))
        return false;
      Output.DestroyTexture(Entry.second.Texture);
      return true;
    });
    for (const auto& Layer : Frame.Layers) {
      auto& Texture = Client.Textures[Layer.Id];
      if (Texture.Dimensions.W != Layer.Width || Texture.Dimensions.H != Layer.Height) {
        Output.DestroyTexture(Texture.Texture);
        Texture.Texture = NoTexture;
        Texture.Sequence = 0;
        Texture.Dimensions = {Layer.Width, Layer.Height};
      }
      if (Texture.Texture == NoTexture)
        Texture.Texture = Output.CreateTexture(Layer.Width, Layer.Height, TextureFormat::Rgba8, TextureFilter::Linear);
      if (Texture.Texture != NoTexture && (Texture.Sequence != Layer.Sequence || !Texture.Sequence)) {
        if (Output.UpdateTexture(Texture.Texture, 0, 0, Layer.Width, Layer.Height, Layer.Pixels.data(), 0))
          Texture.Sequence = Layer.Sequence;
      }
    }
    for (auto& Layer : Client.Frame.Layers) std::vector<uint32_t>().swap(Layer.Pixels);
  }
  const float Scale = std::min(Area.W / Frame.Width, Area.H / Frame.Height);
  const float W = Frame.Width * Scale, H = Frame.Height * Scale;
  Client.Image = {Area.X + (Area.W - W) / 2, Area.Y + (Area.H - H) / 2, W, H};
  for (const auto& Layer : Frame.Layers) {
    if (Layer.Popup != Popups || Layer.SourceWidth <= 0 || Layer.SourceHeight <= 0) continue;
    const auto Texture = Client.Textures.at(Layer.Id).Texture;
    if (Texture == NoTexture) continue;
    const Rect Dst {Client.Image.X + Layer.X * Scale, Client.Image.Y + Layer.Y * Scale,
                    Layer.LogicalWidth * Scale, Layer.LogicalHeight * Scale};
    Output.Image(Texture, F.Box(Dst), {Layer.SourceX, Layer.SourceY, Layer.SourceWidth, Layer.SourceHeight},
                 Color {255, 255, 255, 255});
  }
}

WaylandScreen::View* WaylandScreen::ActiveView() {
  const auto It = std::find_if(Stack.rbegin(), Stack.rend(), [](const auto* V) { return V->Frame.Active; });
  return It == Stack.rend() ? nullptr : *It;
}

WaylandScreen::View* WaylandScreen::HitClient(float X, float Y, bool Touch) {
  if (DesktopOverlayOpen()) return nullptr;
  const float Edge = Touch ? 16 : 8, Grip = Touch ? 28 : 24;
  const auto Contains = [X, Y](Rect R) { return X >= R.X && Y >= R.Y && X < R.X + R.W && Y < R.Y + R.H; };
  for (auto It = Stack.rbegin(); It != Stack.rend(); ++It) {
    auto* Client = *It;
    const auto& Window = Client->Window;
    const auto& Bounds = Window.Bounds;
    const auto& Image = Client->Image;
    if (!Window.Visible || Image.W <= 0 || Image.H <= 0) continue;
    const auto& Frame = Client->Frame;
    for (const auto& Layer : Frame.Layers) {
      if (!Layer.Popup) continue;
      const float S = Image.W / Frame.Width;
      if (Contains({Image.X + Layer.X * S, Image.Y + Layer.Y * S, Layer.LogicalWidth * S, Layer.LogicalHeight * S}))
        return Client;
    }
    if (Window.Fullscreen) return Contains(Image) ? Client : nullptr;
    if (Window.ClientDecorated) {
      if (Contains(Image)) return Client;
      // Client decorations may extend outside the declared xdg window geometry.
      const float S = Image.W / Frame.Width;
      for (const auto& Layer : Frame.Layers) {
        if (Contains({Image.X + Layer.X * S, Image.Y + Layer.Y * S, Layer.LogicalWidth * S, Layer.LogicalHeight * S}))
          return Client;
      }
      continue;
    }
    if (!Contains(Bounds)) continue;
    if (X < Bounds.X + Edge || X >= Bounds.X + Bounds.W - Edge || Y >= Bounds.Y + Bounds.H - Edge ||
        ((X < Bounds.X + Grip || X >= Bounds.X + Bounds.W - Grip) && Y >= Bounds.Y + Bounds.H - Grip)) return nullptr;
    return Contains(Image) ? Client : nullptr;
  }
  return nullptr;
}

void WaylandScreen::InputEvent(ClientInput::Kind Kind, uint64_t Now, float X, float Y, uint32_t Code, bool Pressed,
                                   unsigned Phase) {
  auto* Client = HitClient(X, Y, Kind == ClientInput::Kind::Touch);
  if (Client) {
    const auto Area = Client->Image;
    Commands.Input.push_back({Kind, Client->Frame.Id, (X - Area.X) / Area.W, (Y - Area.Y) / Area.H,
                              static_cast<uint32_t>(Now), Code, Pressed, Phase});
  } else if (Kind == ClientInput::Kind::Pointer || Phase == unsigned(TouchPhase::Up)) {
    Commands.Input.push_back({Kind, 0, -1, -1, static_cast<uint32_t>(Now), Code, Pressed, Phase});
  }
}

void WaylandScreen::MoveGuestGrab(float X, float Y) {
  const auto It = Views.find(GrabWindow);
  if (It == Views.end()) return;
  auto& Client = *It->second;
  const float DX = X - GrabX, DY = Y - GrabY;
  auto Bounds = GrabBounds;
  const auto Edges = Client.Frame.GrabEdges;
  if (Edges == 16) {
    Bounds.X += DX;
    Bounds.Y += DY;
  } else {
    if (Edges & Left) { Bounds.X += DX; Bounds.W -= DX; }
    if (Edges & Right) Bounds.W += DX;
    if (Edges & Top) { Bounds.Y += DY; Bounds.H -= DY; }
    if (Edges & Bottom) Bounds.H += DY;
  }
  Place(Client, Bounds);
}

void WaylandScreen::EndGuestGrab(bool Drop) {
  if (!GrabWindow) return;
  const auto It = Views.find(std::exchange(GrabWindow, 0));
  if (Drop && It != Views.end() && It->second->Frame.GrabEdges == 16 &&
      std::hypot(MouseX - GrabX, MouseY - GrabY) > 4)
    DropTitle(*It->second, MouseX, MouseY);
}

void WaylandScreen::Update(uint64_t Now, float Scale, const std::vector<Event>& Raw) {
  if (Session) {
    if (Persistent && !EndAt) ReadDesktopResources(Now);
    auto Frames = Backend.TakeClientFrames(Session);
    if (!Frames.empty()) {
      for (auto& Frame : Frames) UpdateView(std::move(Frame));
      UpdateWindows();
    }
    char Buffer[1025];
    if (const size_t Count = Backend.SessionRead(Session, Buffer, sizeof(Buffer) - 1)) {
      Buffer[Count] = 0;
      Log("Wayland probe: %s", Buffer);
    }
    const auto State = Backend.SessionState(Session);
    if (!State.Running) {
      Status = State.ExitNote;
      Log("Wayland session ended: %s", Status.c_str());
      if (Persistent && !Stopping) {
        Backend.StopDesktopSession(Session);
        Stopping = true;
        if (Backend.SessionState(Session).Running) return;
      }
      Backend.SessionClose(Session);
      Session = 0;
      if (Persistent) {
        Send(Request::Kind::Back);
        return;
      }
    }
  }
  std::erase_if(Programs, [this](int Program) {
    char Buffer[1025];
    if (const size_t Count = Backend.SessionRead(Program, Buffer, sizeof(Buffer) - 1)) {
      Buffer[Count] = 0;
      Log("Desktop program: %s", Buffer);
    }
    const auto State = Backend.SessionState(Program);
    if (State.Running) return false;
    if (!State.ExitNote.empty() && State.ExitNote != "Exited with status 0") Status = State.Title + ": " + State.ExitNote;
    Backend.SessionClose(Program);
    return true;
  });
  if (Persistent && EndAt && Session && !Stopping && (Stack.empty() || Now >= EndAt)) {
    Backend.StopDesktopSession(Session);
    Stopping = true;
  }
  using K = ClientInput::Kind;
  const uint32_t Tick = static_cast<uint32_t>(Now);
  const auto* ActiveWindow = ActiveView();
  const bool Fullscreen = ActiveWindow && ActiveWindow->Frame.Fullscreen;
  std::vector<Event> Input;
  const auto Cycle = [&](bool Back) {
    auto* Active = ActiveView();
    if (Stack.empty()) return;
    const auto It = std::find(Stack.begin(), Stack.end(), Active);
    const size_t I = It == Stack.end() ? 0 : size_t(It - Stack.begin());
    QueueAction(Stack[(I + (Back ? Stack.size() - 1 : 1)) % Stack.size()]->Frame.Id, ClientAction::Focus);
  };
  for (const auto& E : Raw) {
    using T = Event::Type;
    if (E.Kind == T::PadCancel) {
      StickButtons.fill(0);
      UsedChord.fill(false);
      MoveStick = ScrollStick = {};
      Precision = ControllerResize = false;
      MinusAt = 0;
    }
    const bool ButtonEdge = E.Kind == T::ButtonDown || E.Kind == T::ButtonUp;
    if (ButtonEdge && E.Pad < StickButtons.size() && (E.Btn == Button::StickL || E.Btn == Button::StickR)) {
      auto& Held = StickButtons[E.Pad];
      const uint8_t Bit = E.Btn == Button::StickL ? 1 : 2;
      const bool Open = Held != 3;
      if (E.Kind == T::ButtonDown) Held |= Bit;
      else Held &= ~Bit;
      if (Open && Held == 3 && Session) {
        UsedChord[E.Pad] = true;
        std::string Text;
        Log("Wayland: keyboard chord");
        if (Backend.KeyboardText("Type into the guest window", {}, KeyboardKind::Text, Text) && !Text.empty())
          Commands.Text.push_back(std::move(Text));
      }
      if (E.Kind == T::ButtonUp && E.Btn == Button::StickR && !UsedChord[E.Pad] && !Fullscreen) {
        InputEvent(K::Pointer, Now, MouseX, MouseY, 0x112, true);
        InputEvent(K::Pointer, Now, MouseX, MouseY, 0x112, false);
      }
      if (!Held) UsedChord[E.Pad] = false;
      continue;
    }
    if (Fullscreen && (ButtonEdge || E.Kind == T::Stick) && !DesktopOverlayOpen()) {
      if (ButtonEdge && E.Btn == Button::Minus) MinusAt = E.Kind == T::ButtonDown ? Now : 0;
      continue;
    }
    if (E.Kind == T::Stick && !DesktopOverlayOpen()) {
      auto& Stick = E.StickIndex ? ScrollStick : MoveStick;
      Stick = {E.X, E.Y};
      if (std::hypot(E.X, E.Y) > 0.15f) ControllerPointer = true;
      continue;
    }
    if (ButtonEdge && !DesktopOverlayOpen() && ActiveView()) {
      const bool Down = E.Kind == T::ButtonDown;
      if (E.Btn == Button::L || E.Btn == Button::R) {
        if (Down) Cycle(E.Btn == Button::L);
        continue;
      }
      if (E.Btn == Button::ZL || E.Btn == Button::Y) {
        if (E.Btn == Button::ZL) Precision = Down;
        else ControllerResize = Down;
        continue;
      }
      if (ControllerPointer && (E.Btn == Button::A || E.Btn == Button::X)) {
        const bool Left = E.Btn == Button::A;
        InputEvent(K::Pointer, Now, MouseX, MouseY, Left ? 0x110 : 0x111, Down);
        if (Left && !Down) EndGuestGrab(true);
        if (!Down || !HitClient(MouseX, MouseY))
          Input.push_back({.Kind = T::MouseButton, .TimeMs = Now, .Mouse = Left ? MouseButton::Left : MouseButton::Right, .Pressed = Down});
        continue;
      }
      const uint32_t Code = E.Btn == Button::Up ? 103 : E.Btn == Button::Down ? 108 :
                            E.Btn == Button::Left ? 105 : E.Btn == Button::Right ? 106 : E.Btn == Button::B ? 1 : 0;
      if (Code) {
        Commands.Input.push_back({K::Key, 0, 0, 0, Tick, Code, Down});
        continue;
      }
    }
    if (E.Kind == T::KeyState) {
      if (E.LinuxKeyCode == 56 || E.LinuxKeyCode == 100) FastMove = E.Pressed;
      if (E.LinuxKeyCode == 125 || E.LinuxKeyCode == 126) {
        if (E.Pressed) SuperUsed = false;
        else if (SuperHeld && !SuperUsed && !Fullscreen)
          Input.push_back({.Kind = T::ButtonDown, .TimeMs = Now, .Btn = Button::Plus});
        SuperHeld = E.Pressed;
        continue;
      }
      if (SuperHeld && E.Pressed) SuperUsed = true;
      auto* Active = ActiveView();
      if (Active && FastMove && E.Pressed && E.LinuxKeyCode == 15) Cycle(false);
      else if (Active && FastMove && E.Pressed && E.LinuxKeyCode == 62) QueueAction(Active->Frame.Id, ClientAction::Close);
      else if (Active && SuperHeld && E.Pressed && (E.LinuxKeyCode == 105 || E.LinuxKeyCode == 106))
        Snap(*Active, E.LinuxKeyCode == 105 ? -1 : 1);
      else if (Active && SuperHeld && E.Pressed && E.LinuxKeyCode == 103)
        QueueAction(Active->Frame.Id, ClientAction::Maximize);
      else if (Active && SuperHeld && E.Pressed && E.LinuxKeyCode == 108)
        QueueAction(Active->Frame.Id, Active->Frame.Maximized ? ClientAction::Restore : ClientAction::Minimize);
      else if (!DesktopOverlayOpen() || !E.Pressed) Commands.Input.push_back({K::Key, 0, 0, 0, Tick, E.LinuxKeyCode, E.Pressed});
      continue;
    }
    if (E.Kind == T::MouseMove) {
      ControllerPointer = false;
      MouseX = E.X / Scale;
      MouseY = E.Y / Scale;
      MoveGuestGrab(MouseX, MouseY);
      InputEvent(K::Pointer, Now, MouseX, MouseY);
    } else if (E.Kind == T::MouseButton || E.Kind == T::MouseCancel) {
      constexpr uint32_t Buttons[] = {0x110, 0x111, 0x112, 0x116, 0x115};
      const auto Index = static_cast<size_t>(E.Mouse);
      if (Index < std::size(Buttons))
        InputEvent(K::Pointer, Now, MouseX, MouseY, Buttons[Index], E.Kind == T::MouseButton && E.Pressed);
      if (E.Kind == T::MouseCancel) EndGuestGrab(false);
      else if (E.Mouse == MouseButton::Left && !E.Pressed) EndGuestGrab(true);
      if (E.Kind == T::MouseButton && E.Pressed && HitClient(MouseX, MouseY)) continue;
    } else if (E.Kind == T::MouseWheel && HitClient(MouseX, MouseY)) {
      Commands.Input.push_back({K::Scroll, 0, -E.DX * 15, -E.DY * 15, Tick});
      continue;
    } else if (E.Kind == T::Touch) {
      if (HitClient(E.X / Scale, E.Y / Scale)) ControllerPointer = false;
      MouseX = E.X / Scale;
      MouseY = E.Y / Scale;
      if (E.Phase == TouchPhase::Move) MoveGuestGrab(MouseX, MouseY);
      InputEvent(K::Touch, Now, E.X / Scale, E.Y / Scale, E.TouchId, false, unsigned(E.Phase));
      if (E.Phase == TouchPhase::Up) EndGuestGrab(true);
      if (E.Phase == TouchPhase::Down && HitClient(MouseX, MouseY, true)) continue;
    }
    Input.push_back(E);
  }

  const float Dt = PreviousTick ? std::min<uint64_t>(Now - PreviousTick, 32) / 1000.0f : 0;
  PreviousTick = Now;
  if (Fullscreen && MinusAt && Now - MinusAt >= 1000) {
    QueueAction(ActiveWindow->Frame.Id, ClientAction::Restore);
    MinusAt = 0;
  } else if (!Fullscreen) MinusAt = 0;
  if (!Fullscreen && !DesktopOverlayOpen() && ControllerPointer) {
    const float Length = std::hypot(MoveStick[0], MoveStick[1]);
    if (Length > 0.15f) {
      const float Curve = std::min(1.0f, (Length - 0.15f) / 0.85f);
      const float Speed = Curve * Curve * Dt * (Precision ? 225.0f : 900.0f) / Length;
      const float DX = MoveStick[0] * Speed, DY = -MoveStick[1] * Speed;
      if (auto* Client = ActiveView(); ControllerResize && Client && !Client->Frame.Fullscreen && !Client->Frame.Maximized) {
        Rect Bounds = Client->Window.Bounds;
        Bounds.W += DX;
        Bounds.H += DY;
        Place(*Client, Bounds);
      } else {
        if (MouseX < 0) MouseX = WorkspaceWidth() * 0.5f;
        if (MouseY < 0) MouseY = 360;
        MouseX = std::clamp(MouseX + DX, 0.0f, WorkspaceWidth() - 1);
        MouseY = std::clamp(MouseY + DY, 0.0f, 719.0f);
        MoveGuestGrab(MouseX, MouseY);
        Input.push_back({.Kind = Event::Type::MouseMove, .TimeMs = Now, .X = MouseX * Scale, .Y = MouseY * Scale,
                         .DX = DX * Scale, .DY = DY * Scale});
        InputEvent(K::Pointer, Now, MouseX, MouseY);
      }
    }
    if (std::hypot(ScrollStick[0], ScrollStick[1]) > 0.2f && HitClient(MouseX, MouseY))
      Commands.Input.push_back({K::Scroll, 0, ScrollStick[0] * Dt * 600, -ScrollStick[1] * Dt * 600, Tick});
  }
  DesktopScreen::Update(Now, Scale, Input);
  if (Session) {
    const auto Target = Output.TargetSize();
    if (Target.W > 0 && Target.H > 0) {
      ClientOutput Mode {Target.W, Target.H, Scale};
      if (ResolutionLimit > 0 && Target.H > ResolutionLimit) {
        Mode = {std::max(1, int(int64_t(Target.W) * ResolutionLimit / Target.H)), ResolutionLimit, 1};
      }
      GuestUnitsPerUiUnit = Mode.Height / (720.0f * Mode.Scale);
      if (Mode != LastOutput) {
        Log("Wayland output: %dx%d, scale %.2f", Mode.Width, Mode.Height, Mode.Scale);
        Commands.Output = LastOutput = Mode;
      }
    }
    for (auto* Client : Stack) {
      if (!EndAt && Client->CloseAt && Now >= Client->CloseAt && !DesktopOverlayOpen()) {
        Client->CloseAt = 0;
        ConfirmForceClose(Client->Window.Title, Now, [this, Id = Client->Frame.Id] { QueueAction(Id, ClientAction::ForceClose); });
      }
      if (Client->Frame.Maximized) Client->Window.Bounds = {0, 0, WorkspaceWidth(), BarY};
      else if (Client->Snap) {
        const float Half = WorkspaceWidth() * 0.5f;
        Place(*Client, {Client->Snap < 0 ? 0.0f : Half, 0, Half, BarY});
      } else Place(*Client, Client->Window.Bounds);
      if (!Client->Frame.Maximized && !Client->Frame.Fullscreen) {
        const auto Bounds = Client->Window.ClientBounds();
        const ClientResize Resize {Client->Frame.Id, int(std::lround(Bounds.W * GuestUnitsPerUiUnit)),
          int(std::lround(Bounds.H * GuestUnitsPerUiUnit)), int(std::lround(Bounds.X * GuestUnitsPerUiUnit)),
          int(std::lround(Bounds.Y * GuestUnitsPerUiUnit))};
        if (Resize != Client->LastResize) {
          Client->LastResize = Resize;
          Commands.Resize.push_back(Resize);
        }
      }
    }
    if (Commands.ReadIcon) PendingIcon = Commands.ReadIcon;
    if (Commands.Output || Commands.ReadDesktopApps || Commands.ReadIcon || !Commands.Resize.empty() ||
        !Commands.Actions.empty() || !Commands.Text.empty() || !Commands.Input.empty())
      Backend.SendClientCommands(Session, std::exchange(Commands, {}));
  }
  std::erase_if(Views, [&](const auto& Entry) {
    if (Entry.second->Frame.Mapped) return false;
    if (Entry.second->ClientIconTexture != NoTexture) Output.DestroyTexture(Entry.second->ClientIconTexture);
    for (const auto& [Id, Texture] : Entry.second->Textures) Output.DestroyTexture(Texture.Texture);
    return true;
  });
}

} // namespace ui
