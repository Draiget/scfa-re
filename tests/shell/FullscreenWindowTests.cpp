// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Full screen in a display mode of its own on Windows, with the game's real windows (src/platform/sdl/WindowSdl.cpp,
// src/platform/shell/Shell.cpp) and SDL's real code (dependencies/patches/sdl3_3_4_18_scfa_leave_own_mode.patch).
//
// Nothing here reaches the player's screen. The windows are on a desktop of the test's own, which is never shown, and
// the program's imports of the calls that read and change the display's mode are replaced by a display that is only a
// size. The tests don't start when one of them could not be replaced.

#include <gtest/gtest.h>

#include <Windows.h>

#include <SDL3/SDL.h>

#include <cstdint>
#include <cstring>
#include <iterator>
#include <memory>

#include "moho/app/CScApp.h"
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
  } gDisplay;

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
    const BOOL known = gRealGetMonitorInfo(monitor, info);
    info->rcMonitor = RECT{0, 0, gDisplay.width, gDisplay.height};
    info->rcWork = info->rcMonitor;
    return known;
  }

  HWND WINAPI GetForeground()
  {
    return gDisplay.foreground;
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
      !replaceTo("GetForegroundWindow", &GetForeground)
    ) {
      return "a call that reads or changes the display could not be replaced";
    }
    // SDL changes the mode through ChangeDisplaySettingsExW alone; another way in the program would not be watched.
    for (const char* const other : {"ChangeDisplaySettingsW", "ChangeDisplaySettingsA", "ChangeDisplaySettingsExA"}) {
      if (replaceTo(other, &ChangeDisplay)) {
        return "the program has another way to change the display";
      }
    }
    return nullptr;
  }

  // The log window's kind, without its content.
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

  private:
    void Draw() override {}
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
      ASSERT_TRUE(platform::window::Init());
      mApp = std::make_unique<ShellApp>();
      mFrame = std::make_unique<ShellTopLevelWindow>(
        nullptr, -1, L"Full screen test", ShellPoint(0, 0), ShellSize(1600, 900), SHELL_NO_BORDER
      );
      mViewport = std::make_unique<ShellWindow>(mFrame.get(), -1, kShellDefaultPosition, ShellSize(1600, 900));
      ASSERT_TRUE(mViewport->IsNativeChild());
      (void)mFrame->Show(true);
      Activate(Handle(*mFrame));
    }

    void TearDown() override
    {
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

    void ComeBack() const
    {
      if (::IsIconic(Handle(*mFrame)) != FALSE) {
        (void)::ShowWindow(Handle(*mFrame), SW_RESTORE);
      }
      Activate(Handle(*mFrame));
    }

    static bool sUnseen;
    static const char* sRefusal;
    std::unique_ptr<ShellApp> mApp;
    std::unique_ptr<ShellTopLevelWindow> mFrame;
    std::unique_ptr<ShellWindow> mViewport;
  };
  bool FullscreenWindow::sUnseen = false;
  const char* FullscreenWindow::sRefusal = nullptr;
} // namespace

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

  const moho::ScreenExtent first = moho::APP_FirstWindowSize(0);
  const moho::ScreenExtent tooLarge = moho::APP_SavedWindowSize(0, {4000, 5000});
  EXPECT_EQ(tooLarge.width, first.width);
  EXPECT_EQ(tooLarge.height, first.height);
  const moho::ScreenExtent made = moho::APP_SavedWindowSize(0, {1280, 1024});
  EXPECT_EQ(made.width, 1280);
  EXPECT_EQ(made.height, 1024);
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
  ASSERT_TRUE(platform::window::SetDesktopFullscreen(mFrame->GetPlatformWindow()));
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
