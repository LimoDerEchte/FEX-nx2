// SPDX-License-Identifier: MIT
#pragma once

#include <array>
#include <map>

#include "platform/System.h"
#include "screens/Screen.h"

namespace ui {

// Decorations are rendered by FEX. The compositor supplies the client content
// and handles the window actions when it owns the session.
class DesktopWindow final : public Widget {
public:
  DesktopWindow();
  std::string Title;
  IconId Icon = IconId::Monitor;
  std::string IconName;
  std::function<void(const Frame&, Rect)> DrawWindowIcon;
  bool Active = true;
  bool Fullscreen = false;
  bool ClientDecorated = false;
  Rect ClientBounds() const;
  Size MinSize {}, MaxSize {};
  std::function<void(const Frame&, Rect)> DrawClient, DrawPopups;
  std::function<void()> OnMinimize, OnMaximize, OnClose, OnTask, OnRaise;
  std::function<void(Rect)> OnGeometry;
  std::function<void(float, float)> OnDropTitle;
  PillButton Task;

  void Draw(const Frame& F) override;
  void Children(std::vector<Widget*>& Out) override;
  void SetHoveredControl(bool MouseMode, bool TouchMode, const Widget* Hovered);
  void DrawSnapPreview(const Frame& F, const Interaction& Controls, float Width) const;

private:
  class CaptionButton final : public Widget {
  public:
    std::string Glyph;
    bool Hovered = false, MouseMode = false;
    void Draw(const Frame& F) override;
    float RingStroke() const override { return 2; }
    float RingOutset() const override { return 0; }
    float RingRadius() const override { return 6; }
    bool ShowsRing() const override { return !MouseMode; }
  };

  class DragHandle final : public Widget {
  public:
    DragHandle();
    DesktopWindow* Window = nullptr;
    unsigned Edges = 0;
    void Draw(const Frame&) override {}
    bool WantsDrag() const override { return bool(Window->OnGeometry); }
    bool UseMinimumHitSize() const override { return false; }
    void OnDragStart(float X, float Y, uint64_t Now) override;
    void OnDragTo(float X, float Y, uint64_t Now) override;
    void OnDragEnd(float X, float Y, uint64_t Now) override;
    float DragX = 0, DragY = 0;
    bool Moved = false;
  private:
    float StartX = 0, StartY = 0;
    Rect Initial;
    uint64_t LastTap = 0;
  };

  DragHandle TitleDrag;
  std::array<DragHandle, 8> ResizeDrags;
  bool TouchResize = false;
  CaptionButton Minimize, Maximize, Close;
};

class DesktopScreen : public Screen {
public:
  explicit DesktopScreen(System& System, std::vector<DesktopApp> Apps);
  void Update(uint64_t Now, float Scale, const std::vector<Event>& Raw) override;
  void Draw(const DrawContext& C, uint64_t Now) override;
  Interaction& Input() override { return Controls; }
  // Back to front, with lifetimes owned by the caller until removed.
  void SetWindows(std::vector<DesktopWindow*> Stack);

  std::function<void(const DesktopApp&)> OnLaunch;

protected:
  float WorkspaceWidth() const { return Width; }
  bool DesktopOverlayOpen() const { return MenuOpen || Modals.IsOpen(); }
  void SetApps(std::vector<DesktopApp> Entries);
  const DesktopApp* FindApp(std::string_view AppId) const;
  std::function<bool(const Frame&, Rect, std::string_view)> DrawAppIcon;
  std::function<void()> OnEnd;
  std::function<bool(std::string&)> OnSearch;
  void ConfirmForceClose(const std::string& Title, uint64_t Time, std::function<void()> Close);

private:
  class AppRow final : public Widget {
  public:
    const DesktopApp* App = nullptr;
    std::function<bool(const Frame&, Rect, std::string_view)> DrawAppIcon;
    void Draw(const Frame& F) override;
    float RingOutset() const override { return 0; }
    float RingStroke() const override { return 3; }
    float RingRadius() const override { return 6; }
  };

  void ToggleMenu();
  void MatchApps();
  void SetPage(size_t Index);
  void AskEndSession();
  void Layout(float Width);

  System& Services;
  std::vector<DesktopApp> Apps;
  std::vector<DesktopWindow*> Windows;
  std::vector<const DesktopApp*> Matches;
  std::string Query;
  std::array<AppRow, 6> Rows;
  size_t Page = 0;
  Interaction Controls;
  ModalHost Modals {Controls};
  ConfirmDialog EndDialog, ForceDialog;
  PillButton Start, Search, Previous, Next, End;
  HitArea Dismiss, Panel;
  Tween Menu;
  uint64_t Now = 0;
  float Width = 1280;
  bool MenuOpen = false;
};

// Shared by the launcher developer action and the Linux headless preview.
class DesktopPreview final : public DesktopScreen {
public:
  explicit DesktopPreview(System& Services);

private:
  DesktopWindow Window;
  Rect Restore;
  bool Maximized = false;
};

class WaylandScreen final : public DesktopScreen {
public:
  WaylandScreen(System& Services, Renderer& Renderer, LauncherBackend& Backend, SessionSpec Spec, int ResolutionLimit = 0);
  ~WaylandScreen() override;
  void Draw(const DrawContext& C, uint64_t Now) override;
  void Update(uint64_t Now, float Scale, const std::vector<Event>& Raw) override;

private:
  struct LayerTexture {
    TextureId Texture = NoTexture;
    Size Dimensions {};
    uint32_t Sequence = 0;
  };
  struct View {
    DesktopWindow Window;
    ClientFrame Frame;
    TextureId ClientIconTexture = NoTexture;
    std::map<uintptr_t, LayerTexture> Textures;
    Rect Image {}, Restore {};
    std::optional<ClientResize> LastResize;
    bool Upload = false;
    int Snap = 0;
    uint64_t CloseAt = 0;
  };
  void LaunchProgram(std::string Path, std::vector<std::string> Args = {}, bool DesktopEntry = false);
  void ReadDesktopResources(uint64_t Now);
  void UpdateWindowIcon(View& Client);
  bool DrawIcon(const Frame& F, Rect Bounds, std::string_view Name);
  void ClearIcons();
  void UpdateWindows();
  void UpdateView(ClientFrame Frame);
  void DrawView(View& Client, const Frame& F, Rect Area, bool Popups);
  void QueueAction(uint64_t Id, ClientAction Action);
  void Place(View& Client, Rect Bounds);
  void Snap(View& Client, int Direction);
  View* ActiveView();
  View* HitClient(float X, float Y, bool Touch = false);
  void MoveGuestGrab(float X, float Y);
  void EndGuestGrab(bool Drop);
  void DropTitle(View& Client, float X, float Y);
  void InputEvent(ClientInput::Kind Kind, uint64_t Now, float X, float Y, uint32_t Code = 0, bool Pressed = false,
                  unsigned Phase = 0);
  Renderer& Output;
  LauncherBackend& Backend;
  DesktopWindow Placeholder;
  std::map<uint64_t, std::unique_ptr<View>> Views;
  std::vector<View*> Stack;
  int Session = 0;
  const bool Persistent;
  std::vector<int> Programs;
  uint64_t EndAt {};
  bool Stopping {};
  std::string Status;
  struct AppTexture {
    TextureId Texture = NoTexture;
    Size Dimensions {};
  };
  std::map<std::pair<std::string, int>, AppTexture> AppTextures;
  std::optional<DesktopIconRequest> PendingIcon;
  uint64_t AssetRevision {}, CatalogRefreshAt = 1;
  Color IconInk {};
  float IconScale {};
  ClientCommands Commands;
  std::optional<ClientOutput> LastOutput;
  int ResolutionLimit {};
  float GuestUnitsPerUiUnit = 1;
  std::array<uint8_t, 16> StickButtons {};
  std::array<bool, 16> UsedChord {};
  std::array<float, 2> MoveStick {}, ScrollStick {};
  bool ControllerPointer = false, Precision = false, ControllerResize = false, FastMove = false;
  bool SuperHeld = false, SuperUsed = false;
  uint64_t PreviousTick = 0, MinusAt = 0;
  float MouseX = -1, MouseY = -1;
  float GrabX = 0, GrabY = 0;
  Rect GrabBounds {};
  uint64_t GrabWindow = 0;
};

} // namespace ui
