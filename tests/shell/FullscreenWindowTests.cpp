// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Full screen on Windows, with the game's real windows (src/platform/sdl/WindowSdl.cpp, src/platform/shell/Shell.cpp)
// and SDL's real code: over a display whose mode another program changes (WSupComFrame::FollowDisplay), and in a mode
// of its own (dependencies/patches/sdl3_3_4_18_scfa_leave_own_mode.patch).
//
// Nothing here reaches the player's screen. The windows are on a desktop of the test's own, which is never shown, and
// the program's imports of the calls that read and change the display's mode are replaced by a display that is only a
// size. The tests don't start when one of them could not be replaced. The log window's keys are tested here too, as
// they need the same: two windows the keyboard goes between, and nobody's keyboard.

#include <gtest/gtest.h>

#include <Windows.h>

#include <SDL3/SDL.h>

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <iterator>
#include <memory>
#include <new>

#include "moho/app/AppRuntimeTypes.h"
#include "moho/app/CScApp.h"
#include "moho/console/CConCommand.h"
#include "moho/ui/UiRuntimeTypes.h"
#include "platform/Window.h"
#include "platform/sdl/ToolWindow.h"
#include "platform/shell/Shell.h"
#include "platform/shell/app.h"
#include "platform/shell/toplevel.h"

namespace
{
  constexpr int kDesktopWidth = 3840;
  constexpr int kDesktopHeight = 2160;

  struct StandInDisplay
  {
    int width = kDesktopWidth;
    int height = kDesktopHeight;
    int switches = 0;
    HWND foreground = nullptr;
    bool there = true;
    bool second = false;       // another one right of it, edge to edge: it moves as the first one's width changes
    bool secondIsMain = false; // the second one is the main display, at 0,0, and the first one left of it
  } gDisplay;

  HMONITOR const kSecondDisplay = reinterpret_cast<HMONITOR>(static_cast<std::uintptr_t>(0x7E570002));
  constexpr const wchar_t* kSecondName = L"\\\\.\\SECOND";
  constexpr int kSecondWidth = 2560;
  constexpr int kSecondHeight = 1440;

  [[nodiscard]] RECT FirstArea()
  {
    const int left = gDisplay.secondIsMain ? -gDisplay.width : 0;
    return RECT{left, 0, left + gDisplay.width, gDisplay.height};
  }

  [[nodiscard]] RECT SecondArea()
  {
    const int left = gDisplay.secondIsMain ? 0 : gDisplay.width;
    return RECT{left, 0, left + kSecondWidth, kSecondHeight};
  }

  bool gCtrlHeld = false;

  decltype(&::EnumDisplaySettingsW) gRealEnumDisplaySettings = nullptr;
  decltype(&::GetMonitorInfoW) gRealGetMonitorInfo = nullptr;

  BOOL CALLBACK TellDisplayChange(
    HWND const window,
    LPARAM
  )
  {
    (void)::SendMessageW(window, WM_DISPLAYCHANGE, 32, MAKELPARAM(gDisplay.width, gDisplay.height));
    return TRUE;
  }

  void ReportDisplayChange()
  {
    (void)::EnumThreadWindows(::GetCurrentThreadId(), &TellDisplayChange, 0);
  }

  LONG WINAPI ChangeDisplay(
    LPCWSTR,
    DEVMODEW* const mode,
    HWND,
    DWORD,
    LPVOID
  )
  {
    gDisplay.width = mode != nullptr ? static_cast<int>(mode->dmPelsWidth) : kDesktopWidth;
    gDisplay.height = mode != nullptr ? static_cast<int>(mode->dmPelsHeight) : kDesktopHeight;
    ++gDisplay.switches;
    ReportDisplayChange();
    return DISP_CHANGE_SUCCESSFUL;
  }

  // Three modes, whatever the monitor of the PC the test runs on has.
  BOOL WINAPI EnumDisplaySettings(
    LPCWSTR const device,
    const DWORD index,
    DEVMODEW* const mode
  )
  {
    if (device != nullptr && std::wcscmp(device, kSecondName) == 0) {
      if (index != 0 && index != ENUM_CURRENT_SETTINGS && index != ENUM_REGISTRY_SETTINGS) {
        return FALSE;
      }
      *mode = DEVMODEW{};
      mode->dmSize = sizeof(*mode);
      mode->dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT | DM_DISPLAYFREQUENCY | DM_DISPLAYFLAGS;
      mode->dmBitsPerPel = 32;
      mode->dmPelsWidth = kSecondWidth;
      mode->dmPelsHeight = kSecondHeight;
      mode->dmDisplayFrequency = 60;
      return TRUE;
    }
    constexpr int kModes[][2] = {{kDesktopWidth, kDesktopHeight}, {2560, 1440}, {1024, 768}};
    if (index != ENUM_CURRENT_SETTINGS && index != ENUM_REGISTRY_SETTINGS && index >= std::size(kModes)) {
      return FALSE;
    }
    if (gRealEnumDisplaySettings(device, ENUM_CURRENT_SETTINGS, mode) == FALSE) {
      return FALSE;
    }
    const bool listed = index < std::size(kModes);
    const bool current = index == ENUM_CURRENT_SETTINGS;
    mode->dmPelsWidth = static_cast<DWORD>(listed ? kModes[index][0] : (current ? gDisplay.width : kDesktopWidth));
    mode->dmPelsHeight = static_cast<DWORD>(listed ? kModes[index][1] : (current ? gDisplay.height : kDesktopHeight));
    mode->dmDisplayFrequency = 120;
    return TRUE;
  }

  BOOL WINAPI GetMonitorInfo(
    HMONITOR const monitor,
    LPMONITORINFO const info
  )
  {
    if (monitor == kSecondDisplay) {
      info->rcMonitor = SecondArea();
      info->rcWork = info->rcMonitor;
      info->dwFlags = gDisplay.secondIsMain ? MONITORINFOF_PRIMARY : 0;
      if (info->cbSize == sizeof(MONITORINFOEXW)) {
        (void)::wcscpy_s(reinterpret_cast<MONITORINFOEXW*>(info)->szDevice, kSecondName);
      }
      return gDisplay.second ? TRUE : FALSE;
    }
    const BOOL known = gRealGetMonitorInfo(monitor, info);
    info->rcMonitor = FirstArea();
    info->rcWork = info->rcMonitor;
    if (gDisplay.secondIsMain) {
      info->dwFlags = 0;
    }
    return known;
  }

  BOOL WINAPI EnumMonitors(
    HDC,
    LPCRECT,
    MONITORENUMPROC const tell,
    const LPARAM data
  )
  {
    RECT area = FirstArea();
    if (gDisplay.there && tell(::MonitorFromPoint(POINT{}, MONITOR_DEFAULTTOPRIMARY), nullptr, &area, data) == FALSE) {
      return FALSE;
    }
    area = SecondArea();
    return gDisplay.second ? tell(kSecondDisplay, nullptr, &area, data) : TRUE;
  }

  // The frame frees the cursor as the player leaves; the player's own stays as it is.
  BOOL WINAPI KeepCursor(
    const RECT*
  )
  {
    return TRUE;
  }

  HWND WINAPI GetForeground()
  {
    return gDisplay.foreground;
  }

  BOOL WINAPI SetForeground(
    HWND const window
  )
  {
    gDisplay.foreground = window;
    return TRUE;
  }

  SHORT WINAPI KeyHeld(
    const int virtualKey
  )
  {
    return static_cast<SHORT>(virtualKey == VK_CONTROL && gCtrlHeld ? 0x8000 : 0);
  }

  // Replaces the program's import of `name`; false when it has none.
  bool ReplaceImport(
    const char* const name,
    void* const replacement,
    void** const original
  )
  {
    auto* const base = reinterpret_cast<std::uint8_t*>(::GetModuleHandleW(nullptr));
    const auto* const headers =
      reinterpret_cast<IMAGE_NT_HEADERS*>(base + reinterpret_cast<IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const auto* library = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(
      base + headers->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress
    );
    bool replaced = false;
    for (; library->Name != 0; ++library) {
      const auto* entry = reinterpret_cast<IMAGE_THUNK_DATA*>(base + library->OriginalFirstThunk);
      auto* slot = reinterpret_cast<IMAGE_THUNK_DATA*>(base + library->FirstThunk);
      for (; entry->u1.AddressOfData != 0; ++entry, ++slot) {
        if (
          IMAGE_SNAP_BY_ORDINAL(entry->u1.Ordinal) ||
          std::strcmp(reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base + entry->u1.AddressOfData)->Name, name) != 0
        ) {
          continue;
        }
        DWORD access = 0;
        if (::VirtualProtect(&slot->u1.Function, sizeof(void*), PAGE_READWRITE, &access) == FALSE) {
          return false;
        }
        if (original != nullptr && *original == nullptr) {
          *original = reinterpret_cast<void*>(slot->u1.Function);
        }
        slot->u1.Function = reinterpret_cast<ULONG_PTR>(replacement);
        (void)::VirtualProtect(&slot->u1.Function, sizeof(void*), access, &access);
        replaced = true;
      }
    }
    return replaced;
  }

  // False for a service or a program started over SSH: its windows are kept, but none counts as visible.
  [[nodiscard]] bool SessionHasScreen()
  {
    USEROBJECTFLAGS flags{};
    const BOOL known =
      ::GetUserObjectInformationW(::GetProcessWindowStation(), UOI_FLAGS, &flags, sizeof(flags), nullptr);
    return known != FALSE && (flags.dwFlags & WSF_VISIBLE) != 0U;
  }

  // Once for the program: the windows go on a desktop nobody sees. False where the system gives none.
  [[nodiscard]] bool TakeUnseenDesktop()
  {
    HDESK const desktop = ::CreateDesktopW(L"scfa_fullscreen_tests", nullptr, nullptr, 0, GENERIC_ALL, nullptr);
    return desktop != nullptr && ::SetThreadDesktop(desktop) != FALSE;
  }

  // Once for the program: the display is only a size. What went wrong, or null.
  [[nodiscard]] const char* TakeStandInDisplay()
  {
    const auto replaceTo = [](const char* const name, auto* const replacement, void** const original = nullptr) {
      return ReplaceImport(name, reinterpret_cast<void*>(replacement), original);
    };
    if (
      !replaceTo("ChangeDisplaySettingsExW", &ChangeDisplay) ||
      !replaceTo("EnumDisplaySettingsW", &EnumDisplaySettings, reinterpret_cast<void**>(&gRealEnumDisplaySettings)) ||
      !replaceTo("GetMonitorInfoW", &GetMonitorInfo, reinterpret_cast<void**>(&gRealGetMonitorInfo)) ||
      !replaceTo("EnumDisplayMonitors", &EnumMonitors) || !replaceTo("ClipCursor", &KeepCursor) ||
      !replaceTo("GetForegroundWindow", &GetForeground) || !replaceTo("SetForegroundWindow", &SetForeground) ||
      !replaceTo("GetAsyncKeyState", &KeyHeld)
    ) {
      return "a call that reads or changes the display, the keyboard or the cursor could not be replaced";
    }
    // SDL changes the mode through ChangeDisplaySettingsExW alone; another way in the program would not be watched.
    for (const char* const other : {"ChangeDisplaySettingsW", "ChangeDisplaySettingsA", "ChangeDisplaySettingsExA"}) {
      if (replaceTo(other, &ChangeDisplay)) {
        return "the program has another way to change the display";
      }
    }
    return nullptr;
  }

  // The log window's kind, without its content. F9 closes it, as the player's key for it, and Ctrl+F9 where asked for.
  class EmptyToolWindow final : public platform::tools::ToolWindow
  {
  public:
    EmptyToolWindow()
      : ToolWindow("Full screen test log", 200, 100)
    {}

    [[nodiscard]] HWND Handle() const
    {
      return static_cast<HWND>(platform::window::NativeHandle(SdlWindow()));
    }

    std::uint32_t mCloseModifiers = 0;

  private:
    void Draw() override {}
    [[nodiscard]] bool ClosesWithKey(
      const int virtualKey,
      const std::uint32_t modifiers
    ) override
    {
      return virtualKey == VK_F9 && modifiers == mCloseModifiers;
    }
  };

  class FullscreenWindow : public ::testing::Test
  {
  protected:
    static void SetUpTestSuite()
    {
      sUnseen = TakeUnseenDesktop();
      sRefusal = TakeStandInDisplay();
    }

    void SetUp() override
    {
      ASSERT_EQ(sRefusal, nullptr) << sRefusal;
      if (!sUnseen) {
        GTEST_SKIP() << "no desktop of its own for the windows";
      }
      gDisplay = StandInDisplay{};
      gCtrlHeld = false;
      ASSERT_TRUE(platform::window::Init());
      mApp = std::make_unique<ShellApp>();
      mFrame =
        std::make_unique<WSupComFrame>("Full screen test", ShellPoint(0, 0), ShellSize(1600, 900), SHELL_NO_BORDER);
      moho::sMainWindow = mFrame.get();
      mViewport = std::make_unique<ShellWindow>(mFrame.get(), -1, kShellDefaultPosition, ShellSize(1600, 900));
      ASSERT_TRUE(mViewport->IsNativeChild());
      (void)mFrame->Show(true);
      Activate(Handle(*mFrame));
    }

    void TearDown() override
    {
      moho::sMainWindow = nullptr;
      mViewport.reset();
      mFrame.reset();
      mApp.reset();
      if (platform::window::IsInitialized()) {
        platform::window::Shutdown();
      }
    }

    [[nodiscard]] static HWND Handle(
      const ShellWindow& window
    )
    {
      return reinterpret_cast<HWND>(static_cast<std::uintptr_t>(window.GetHandle()));
    }

    void Dispatch() const
    {
      for (int pass = 0; pass < 10; ++pass) {
        while (mApp->Pending()) {
          mApp->Dispatch();
        }
      }
    }

    // What Windows tells a window as the player goes to it, or from it to another program.
    void Activate(
      HWND const window
    ) const
    {
      gDisplay.foreground = window;
      (void)::SendMessageW(window, WM_NCACTIVATE, TRUE, 0);
      (void)::SendMessageW(window, WM_ACTIVATE, WA_ACTIVE, 0);
      Dispatch();
    }

    void LeaveTo(
      HWND const other
    ) const
    {
      gDisplay.foreground = other;
      (void)::SendMessageW(Handle(*mFrame), WM_NCACTIVATE, FALSE, 0);
      (void)::SendMessageW(Handle(*mFrame), WM_ACTIVATE, WA_INACTIVE, 0);
      Dispatch();
    }

    // What Windows puts in a window's queue for a key.
    static void PostKey(
      HWND const window,
      const UINT message,
      const int virtualKey,
      const LPARAM state
    )
    {
      const auto scanCode = static_cast<LPARAM>(::MapVirtualKeyW(static_cast<UINT>(virtualKey), MAPVK_VK_TO_VSC)) << 16;
      ASSERT_NE(::PostMessageW(window, message, static_cast<WPARAM>(virtualKey), scanCode | state), FALSE);
    }

    static void Key(
      HWND const window,
      const int virtualKey,
      const bool down
    )
    {
      PostKey(window, down ? WM_KEYDOWN : WM_KEYUP, virtualKey, down ? 1 : static_cast<LPARAM>(0xC0000001));
    }

    // A key that is held: Windows says with each repeat that it was down before, whichever window had the keyboard.
    static void Repeat(
      HWND const window,
      const int virtualKey
    )
    {
      PostKey(window, WM_KEYDOWN, virtualKey, 0x40000001);
    }

    // The keyboard goes from the game to the log window, or back.
    void MoveKeyboard(
      HWND const from,
      HWND const to
    ) const
    {
      gDisplay.foreground = to;
      (void)::SendMessageW(from, WM_ACTIVATE, WA_INACTIVE, 0);
      Activate(to);
    }

    void ComeBack() const
    {
      if (::IsIconic(Handle(*mFrame)) != FALSE) {
        (void)::ShowWindow(Handle(*mFrame), SW_RESTORE);
      }
      Activate(Handle(*mFrame));
    }

    // Another program gives the first display another mode, and the game hears of it.
    void SwitchDisplay(
      const int width,
      const int height
    ) const
    {
      gDisplay.width = width;
      gDisplay.height = height;
      ReportDisplayChange();
      Dispatch();
    }

    void GoFullscreen() const
    {
      ASSERT_EQ(
        platform::window::SetDesktopFullscreen(mFrame->GetPlatformWindow()), platform::window::FullscreenChange::Done
      );
      Dispatch();
    }

    // The main loop, for longer than full screen waits for more changes.
    void RunMainLoop() const
    {
      Dispatch();
      const auto end = std::chrono::steady_clock::now() + std::chrono::milliseconds(350);
      for (bool over = false; !over;) {
        ::Sleep(10);
        over = std::chrono::steady_clock::now() >= end;
        WSupComFrame::FollowDisplay();
        Dispatch();
      }
    }

    [[nodiscard]] RECT FrameArea() const
    {
      RECT area{};
      (void)::GetWindowRect(Handle(*mFrame), &area);
      return area;
    }

    static bool sUnseen;
    static const char* sRefusal;
    std::unique_ptr<ShellApp> mApp;
    std::unique_ptr<WSupComFrame> mFrame;
    std::unique_ptr<ShellWindow> mViewport;
  };
  bool FullscreenWindow::sUnseen = false;
  const char* FullscreenWindow::sRefusal = nullptr;

  void ExpectArea(
    const RECT& area,
    const RECT& expected,
    const char* const when
  )
  {
    EXPECT_NE(::EqualRect(&area, &expected), FALSE)
      << when << ": " << area.left << "," << area.top << " to " << area.right << "," << area.bottom << ", expected "
      << expected.left << "," << expected.top << " to " << expected.right << "," << expected.bottom;
  }
} // namespace

TEST_F(
  FullscreenWindow,
  TheGameCoversItsDisplayAgainAfterAnotherProgramChangedTheMode
)
{
  ASSERT_NO_FATAL_FAILURE(GoFullscreen());
  HWND const other = ::CreateWindowExW(
    0, L"STATIC", L"Another game", WS_POPUP | WS_VISIBLE, 0, 0, 640, 480, nullptr, nullptr, nullptr, nullptr
  );
  ASSERT_NE(other, nullptr);
  (void)::SetActiveWindow(other);

  // Smaller than the player may make the game's window.
  SwitchDisplay(640, 480);
  RunMainLoop();
  ExpectArea(FrameArea(), {0, 0, 640, 480}, "another game switched the display");
  SwitchDisplay(kDesktopWidth, kDesktopHeight);
  RunMainLoop();
  ExpectArea(FrameArea(), {0, 0, kDesktopWidth, kDesktopHeight}, "it ended");
  EXPECT_TRUE(platform::window::CoverDisplay(mFrame->GetPlatformWindow()));

  bool behind = false;
  for (HWND next = other; next != nullptr && !behind; next = ::GetWindow(next, GW_HWNDNEXT)) {
    behind = next == Handle(*mFrame);
  }
  EXPECT_TRUE(behind) << "the game came to the front";
  EXPECT_EQ(::GetActiveWindow(), other);
  EXPECT_EQ(gDisplay.switches, 0) << "the game changed the mode itself";
  (void)::DestroyWindow(other);
}

TEST_F(
  FullscreenWindow,
  TheGameHearsOfAModeThatLeavesTheDisplayInItsPlace
)
{
  // On Linux and macOS SDL tells of the new mode alone then. On Windows a new size counts as a new place too.
  ASSERT_NO_FATAL_FAILURE(GoFullscreen());
  SDL_SetEventEnabled(SDL_EVENT_DISPLAY_MOVED, false);
  SwitchDisplay(1920, 1080);
  SDL_SetEventEnabled(SDL_EVENT_DISPLAY_MOVED, true);
  RunMainLoop();
  ExpectArea(FrameArea(), {0, 0, 1920, 1080}, "the mode alone");
}

TEST_F(
  FullscreenWindow,
  TheGameStaysOnItsOwnOfTwoDisplays
)
{
  const RECT onFirst{0, 0, kDesktopWidth, kDesktopHeight};
  const RECT onSecond{kDesktopWidth, 0, kDesktopWidth + kSecondWidth, kSecondHeight};
  const auto moveTo = [this](const int x, const int y) {
    (void)::SetWindowPos(Handle(*mFrame), nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    RunMainLoop();
  };

  // In the display's corner already, the window doesn't move as it goes to full screen.
  gDisplay.second = true;
  SwitchDisplay(1920, 1080);
  moveTo(1920, 0);
  ASSERT_NO_FATAL_FAILURE(GoFullscreen());
  SwitchDisplay(kDesktopWidth, kDesktopHeight);
  RunMainLoop();
  ExpectArea(FrameArea(), onSecond, "the first display has the place now where the game was");

  gDisplay.second = false;
  ReportDisplayChange();
  RunMainLoop();
  ExpectArea(FrameArea(), onFirst, "the second display went");
  gDisplay.second = true;
  ReportDisplayChange();
  RunMainLoop();
  ExpectArea(FrameArea(), onFirst, "the second display came back");

  moveTo(100, 50);
  ExpectArea(FrameArea(), {100, 50, 100 + kDesktopWidth, 50 + kDesktopHeight}, "no display changed");
  // The player's keys: SDL has the game cover the display it comes to.
  const RECT onSecondCloser{1920, 0, 1920 + kSecondWidth, kSecondHeight};
  SwitchDisplay(1920, 1080);
  RunMainLoop();
  moveTo(1920, 0);
  ExpectArea(FrameArea(), onSecondCloser, "the player moved the game");
  // The log window comes and goes on the first display meanwhile.
  SDL_Window* const log = SDL_CreateWindow("Log", 400, 300, 0);
  ASSERT_TRUE(SDL_SetWindowPosition(log, 200, 100));
  Dispatch();
  SDL_DestroyWindow(log);
  SwitchDisplay(kDesktopWidth, kDesktopHeight);
  RunMainLoop();
  ExpectArea(FrameArea(), onSecond, "the first display has the place now where the player put the game");

  SwitchDisplay(1920, 1080);
  RunMainLoop();
  ExpectArea(FrameArea(), onSecondCloser, "the second display came closer");
  (void)::ShowWindow(Handle(*mFrame), SW_MINIMIZE);
  SwitchDisplay(kDesktopWidth, kDesktopHeight);
  RunMainLoop();
  (void)::ShowWindow(Handle(*mFrame), SW_RESTORE);
  RunMainLoop();
  ExpectArea(FrameArea(), onSecond, "the first display grew while the game was minimized");

  // Windows may move a window whose display goes.
  gDisplay.there = false;
  gDisplay.second = false;
  ReportDisplayChange();
  moveTo(200, 100);
  ExpectArea(FrameArea(), {200, 100, 200 + kSecondWidth, 100 + kSecondHeight}, "no display is left");
}

TEST_F(
  FullscreenWindow,
  TheGameGoesFullScreenWhereItIsAfterTheDisplaysChangedPlaces
)
{
  // Two displays of one size: after the change the other one has the place where the game was in full screen before.
  const RECT mainArea{0, 0, kSecondWidth, kSecondHeight};
  gDisplay.second = true;
  SwitchDisplay(kSecondWidth, kSecondHeight);
  ASSERT_NO_FATAL_FAILURE(GoFullscreen());
  ExpectArea(FrameArea(), mainArea, "on the first display");
  (void)platform::window::SetFullscreen(mFrame->GetPlatformWindow(), false);
  gDisplay.secondIsMain = true;
  ReportDisplayChange();
  RunMainLoop();
  ASSERT_EQ(platform::window::DisplayOfWindow(mFrame->GetPlatformWindow()), 1) << "the main display is listed first";

  ASSERT_NO_FATAL_FAILURE(GoFullscreen());
  ExpectArea(FrameArea(), mainArea, "on the second display");
  SwitchDisplay(1920, 1080);
  RunMainLoop();
  ExpectArea(FrameArea(), mainArea, "the display beside it changed");
}

TEST_F(
  FullscreenWindow,
  AFrameNobodyWentToIsNotActive
)
{
  // The game starts behind another program, and no activation comes. Nothing clears the memory a frame is made in.
  alignas(WSupComFrame) std::array<std::byte, sizeof(WSupComFrame)> memory{};
  memory.fill(std::byte{0xCD});
  auto* const frame = ::new (static_cast<void*>(memory.data()))
    WSupComFrame("Behind another program", ShellPoint(0, 0), ShellSize(640, 480), SHELL_NO_BORDER);
  EXPECT_FALSE(frame->IsApplicationActive());
  frame->~WSupComFrame();
}

TEST_F(
  FullscreenWindow,
  SeveralChangesOfTheDisplayAreFollowedOnce
)
{
  ASSERT_NO_FATAL_FAILURE(GoFullscreen());
  const RECT before = FrameArea();
  for (const int width : {1024, 1280, 1600, 1920}) {
    const auto start = std::chrono::steady_clock::now();
    SwitchDisplay(width, 1080);
    ::Sleep(150);
    WSupComFrame::FollowDisplay();
    if (std::chrono::steady_clock::now() - start < std::chrono::milliseconds(300)) { // longer on a busy PC
      ExpectArea(FrameArea(), before, "the display is still changing");
    }
  }
  RunMainLoop();
  ExpectArea(FrameArea(), {0, 0, 1920, 1080}, "no change for 300 ms");
}

TEST_F(
  FullscreenWindow,
  OnlyAFrameThatCoversTheDisplayFollowsIt
)
{
  void* const window = mFrame->GetPlatformWindow();
  const RECT windowed = FrameArea();
  SwitchDisplay(1920, 1080);
  RunMainLoop();
  ExpectArea(FrameArea(), windowed, "a window");
  EXPECT_FALSE(platform::window::CoverDisplay(window));
  EXPECT_FALSE(platform::window::CoverDisplay(nullptr));

  // A mode of the game's own changes the display too, and is SDL's to look after.
  ASSERT_TRUE(platform::window::SetFullscreenMode(window, 1024, 768, 120));
  RunMainLoop();
  EXPECT_FALSE(platform::window::CoverDisplay(window));
  EXPECT_EQ(gDisplay.switches, 1);

  ASSERT_NO_FATAL_FAILURE(GoFullscreen());
  SwitchDisplay(2560, 1440);
  moho::sMainWindow = nullptr;
  RunMainLoop();
  ExpectArea(FrameArea(), {0, 0, kDesktopWidth, kDesktopHeight}, "the game has no window yet, or none any more");
  moho::sMainWindow = mFrame.get();

  // In the task bar the game waits.
  (void)::ShowWindow(Handle(*mFrame), SW_MINIMIZE);
  RunMainLoop();
  EXPECT_FALSE(platform::window::CoverDisplay(window));
  EXPECT_NE(::IsIconic(Handle(*mFrame)), FALSE);
  (void)::ShowWindow(Handle(*mFrame), SW_RESTORE);
  RunMainLoop();
  ExpectArea(FrameArea(), {0, 0, 2560, 1440}, "back from the task bar");
}

TEST_F(
  FullscreenWindow,
  TheDesktopIsAsLargeAsItsDisplays
)
{
  int width = 0;
  int height = 0;
  ASSERT_TRUE(platform::window::GetDesktopSize(&width, &height));
  EXPECT_EQ(width, kDesktopWidth);
  EXPECT_EQ(height, kDesktopHeight);

  EXPECT_EQ(moho::APP_SavedWindowSize(0, {4000, 5000}), moho::kDefaultScreen);
  EXPECT_EQ(moho::APP_SavedWindowSize(0, {1280, 0}), moho::kDefaultScreen);
  EXPECT_EQ(moho::APP_SavedWindowSize(0, {1280, 1024}), (moho::ScreenExtent{1280, 1024}));
}

TEST_F(
  FullscreenWindow,
  TheLogWindowStaysWhenTheGameIsMinimizedForIt
)
{
  if (!SessionHasScreen()) {
    GTEST_SKIP() << "a session without a screen shows no window";
  }

  EmptyToolWindow log;
  ASSERT_TRUE(log.IsValid());
  log.SetOwner(mFrame->GetPlatformWindow());
  ASSERT_TRUE(platform::window::SetFullscreenMode(mFrame->GetPlatformWindow(), 2560, 1440, 120));
  Dispatch();

  log.Show(true);
  LeaveTo(log.Handle());
  EXPECT_NE(::IsIconic(Handle(*mFrame)), FALSE);
  EXPECT_NE(::IsWindowVisible(log.Handle()), FALSE) << "the log window went with the game";
  EXPECT_EQ(gDisplay.width, kDesktopWidth);

  // In a frame that stays up the log window stands above the game again.
  ComeBack();
  ASSERT_EQ(
    platform::window::SetDesktopFullscreen(mFrame->GetPlatformWindow()), platform::window::FullscreenChange::Done
  );
  platform::tools::RenderAll();
  EXPECT_EQ(::GetWindow(log.Handle(), GW_OWNER), Handle(*mFrame));
}

TEST_F(
  FullscreenWindow,
  AModeOfItsOwnIsLeftEachTimeThePlayerLeaves
)
{
  ASSERT_TRUE(platform::window::SetFullscreenMode(mFrame->GetPlatformWindow(), 2560, 1440, 120));
  Dispatch();
  EXPECT_EQ(gDisplay.width, 2560);
  // The game makes its log window right after it went full screen, and SDL looks at the displays as it makes it.
  SDL_Window* const log = SDL_CreateWindow("Log", 400, 300, SDL_WINDOW_HIDDEN);
  ASSERT_NE(log, nullptr);

  for (int turn = 0; turn < 2; ++turn) {
    LeaveTo(::GetDesktopWindow());
    EXPECT_EQ(gDisplay.width, kDesktopWidth) << "time " << turn + 1 << ": the desktop has the game's resolution";
    ComeBack();
    EXPECT_EQ(gDisplay.width, 2560) << "time " << turn + 1;
  }
  // Windows reports a display change more than once when a screen takes its time with a new mode.
  ReportDisplayChange();
  LeaveTo(::GetDesktopWindow());
  EXPECT_EQ(gDisplay.width, kDesktopWidth);
  SDL_DestroyWindow(log);
}

TEST_F(
  FullscreenWindow,
  TheKeyThatOpensTheLogWindowClosesItAndTheGameHasTheKeyboard
)
{
  EmptyToolWindow log;
  ASSERT_TRUE(log.IsValid());
  log.SetOwner(mFrame->GetPlatformWindow());
  const HWND game = Handle(*mFrame);

  // The player opens it with the key and holds that for a moment: it repeats, now in the log window.
  for (int repeats = 0; repeats < 4; ++repeats) {
    Key(game, VK_F9, true);
    Dispatch();
    log.Show(true);
    MoveKeyboard(game, log.Handle());
    for (int turn = 0; turn < repeats; ++turn) {
      Repeat(log.Handle(), VK_F9);
    }
    Key(log.Handle(), VK_F9, false);
    Dispatch();
    EXPECT_TRUE(log.IsShown()) << "held since it opened the window, for " << repeats << " repeats";
    if (repeats < 3) {
      log.Show(false);
      MoveKeyboard(log.Handle(), game);
    }
  }

  Key(log.Handle(), VK_F9, true);
  Dispatch();
  EXPECT_TRUE(log.IsShown()) << "a key still down would go on in the game and open it again";
  Key(log.Handle(), VK_F9, false);
  Dispatch();
  EXPECT_FALSE(log.IsShown());
  EXPECT_EQ(gDisplay.foreground, game);

  // Another key between, or another key altogether.
  log.Show(true);
  MoveKeyboard(game, log.Handle());
  Key(log.Handle(), VK_F9, true);
  Key(log.Handle(), 'A', true);
  Key(log.Handle(), VK_F9, false);
  Key(log.Handle(), 'A', false);
  Dispatch();
  EXPECT_TRUE(log.IsShown());

  // The player goes to another program with the key down.
  Key(log.Handle(), VK_F9, true);
  Dispatch();
  const HWND other = ::GetDesktopWindow();
  gDisplay.foreground = other;
  (void)::SendMessageW(log.Handle(), WM_ACTIVATE, WA_INACTIVE, 0);
  Dispatch();
  EXPECT_TRUE(log.IsShown());
  EXPECT_EQ(gDisplay.foreground, other) << "the game came to the front";
}

TEST_F(
  FullscreenWindow,
  CtrlHeldWhileTheLogWindowOpensAndClosesCountsForEachKey
)
{
  EmptyToolWindow log;
  ASSERT_TRUE(log.IsValid());
  log.mCloseModifiers = platform::window::kModifierControl;
  const HWND game = Handle(*mFrame);
  const auto ctrlWithKey = [game] {
    Key(game, VK_F9, true);
    platform::window::Event event;
    while (platform::window::HasEvents()) {
      if (platform::window::PollEvent(event) && event.type == platform::window::EventType::KeyDown) {
        return (event.modifiers & platform::window::kModifierControl) != 0u;
      }
    }
    ADD_FAILURE() << "no key";
    return false;
  };

  // Windows sends a held Ctrl once: to the game, before the log window opens.
  gCtrlHeld = true;
  Key(game, VK_CONTROL, true);
  Dispatch();
  log.Show(true);
  MoveKeyboard(game, log.Handle());
  Key(log.Handle(), VK_F9, true);
  Key(log.Handle(), VK_F9, false);
  Dispatch();
  EXPECT_FALSE(log.IsShown());

  MoveKeyboard(log.Handle(), game);
  EXPECT_TRUE(ctrlWithKey());
  Key(game, VK_F9, false);
  gCtrlHeld = false;
  Dispatch();
  EXPECT_FALSE(ctrlWithKey()) << "let go of";
}

TEST(
  KeyMap,
  TellsWhetherAKeyRunsACommand
)
{
  moho::CON_Execute("IN_SetKeyName 78 F9");
  moho::CON_Execute("IN_BindKey Ctrl-F9 WIN_ToggleLogDialog");
  using platform::window::kModifierControl;
  using platform::window::kModifierShift;
  EXPECT_TRUE(moho::IN_KeyRunsCommand(VK_F9, kModifierControl, "WIN_ToggleLogDialog"));
  EXPECT_FALSE(moho::IN_KeyRunsCommand(VK_F9, 0, "WIN_ToggleLogDialog"));
  EXPECT_FALSE(moho::IN_KeyRunsCommand(VK_F9, kModifierControl | kModifierShift, "WIN_ToggleLogDialog"));
  EXPECT_FALSE(moho::IN_KeyRunsCommand(VK_F8, kModifierControl, "WIN_ToggleLogDialog"));
  EXPECT_FALSE(moho::IN_KeyRunsCommand(VK_F9, kModifierControl, "UI_ToggleConsole"));
}
