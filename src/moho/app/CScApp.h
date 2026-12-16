// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "scfa/core/time/Timer.h"
#include "scfa/gal/DeviceContext.hpp"
#include "moho/app/IWinApp.h"
#include "moho/app/AppRuntimeTypes.h"

class ShellPoint;

namespace moho
{
  /**
   * Added in our engine implementation: clamps `inOutPosition` so that a window of dimensions `width`x`height` does not
   * end up entirely off-screen or invisible on the nearest monitor.
   */
  void ClampPositionToMonitor(ShellPoint* inOutPosition, std::uint32_t width, std::uint32_t height);

  /**
   * Added in our engine implementation (issue #566): the display, numbered from 1 as platform::window::ListDisplays
   * lists them.
   */
  [[nodiscard]] int APP_ChosenDisplay();
  void APP_SetChosenDisplay(int number);

  /**
   * Added in our engine implementation (issue #566): after the main frame went borderless full screen, gives the
   * device's head 0 and the viewport the frame's client size (the display's).
   */
  void APP_FitFullscreenHeadToFrame();

  /**
   * Added in our engine implementation (issue #566): Alt+Enter, between a window and full screen
   * (`ScfaToggleFullscreen` in Lua).
   */
  void APP_ToggleFullscreen();

  /**
   * Added in our engine implementation (the map editor, src/editor): when not empty, the renderers
   * `CScApp::CreateDevice` tries, in this order, in place of the `graphics_api` option and the
   * command-line switches, with no Direct3D 9 or 10 fallback after them. Empty in the game, which
   * keeps its own order.
   */
  extern std::vector<scfa::gal::DeviceApi> gAppRenderers;

  /**
   * Added in our engine implementation (the map editor): when set, `CScApp::CreateDevice` makes one
   * maximized, movable, resizable window whatever the display options say (`primary_adapter` full
   * screen, a second adapter, `/windowed`, `/fullscreen`). False in the game.
   */
  extern bool gAppWindowed;

  /**
   * Added in our engine implementation (the map editor's particle preview): when set, a frame without a session gives
   * the renderer a clock of its own, 10 ticks a second from the first such frame, never going back, so particles the
   * editor hands to the world particle renderer age and expire (without a session the game's clock is tick 0 every
   * frame). False in the game.
   */
  extern bool gAppIdleClock;

  /**
   * Added in our engine implementation (the map editor): called by `CScApp::CreateAppFrame` just before the device is
   * created, with the context and the top-level frame's window.
   */
  extern void (*gAppBeforeDeviceCreate)(scfa::gal::DeviceContext& context, void* frameWindow);
} // namespace moho

class CScApp final : public moho::IWinApp
{
public:
  struct RollingFrameRates
  {
    float vals[10];     // +0x00
    std::int32_t start; // +0x28
    std::int32_t end;   // +0x2C

    /**
     * Flushes the ring and resets start/end indexes to zero.
     */
    void Reset();

    /**
     * Writes one sample into the ring, advances the head when the buffer is
     * full, advances the tail, and returns the integer carry from end+1.
     */
    std::int32_t Push(float deltaSeconds);

    /**
     * Copies the active ring window to a scratch buffer, sorts it,
     * and returns the middle sample.
     */
    [[nodiscard]]
    float Median() const;

    /// Added in our engine implementation (`wld_FrameClock`): the mean of the
    /// samples `Median` looks at.
    [[nodiscard]] float Mean() const;
  };
  SCFA_LAYOUT_ASSERT(sizeof(RollingFrameRates) == 0x30, "CScApp::RollingFrameRates size must be 0x30");
  SCFA_LAYOUT_ASSERT(
    offsetof(RollingFrameRates, start) == 0x28,
    "CScApp::RollingFrameRates::start offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(offsetof(RollingFrameRates, end) == 0x2C, "CScApp::RollingFrameRates::end offset must be 0x2C");

  /**
   * Initializes core CScApp runtime fields after IWinApp base construction.
   */
  CScApp();

  /**
   * Clears rolling framerate state, then tears down IWinApp base state.
   */
  ~CScApp() override;

  /**
   * App-specific startup phase called from WIN_AppExecute.
   */
  bool Init() override;

  /**
   * App per-frame driver phase called from WIN_AppExecute.
   */
  void Main() override;

  /**
   * App shutdown teardown phase called from WIN_AppExecute.
   */
  void Destroy() override;

  /**
   * Builds gal::DeviceContext heads from command-line/preferences and
   * drives startup adapter/fidelity initialization.
   */
  bool CreateDevice();

  /**
   * Creates primary/secondary frame windows, viewport bindings, and D3D
   * bootstrap handoff for the startup render path.
   */
  bool CreateAppFrame(
    const fa::string& title,
    bool maximized,
    const ShellPoint& position,
    scfa::gal::DeviceContext& context
  );

  /**
   * Returns whether low-level keyboard suppression should be active.
   * Binary behavior requires: render device ready + windowed head + live frame.
   */
  bool AppDoSuppressWindowsKeys() const override;

public:
  // +0x40 in FA complete-object layout. Constructor leaves this slot untouched.
  std::uint32_t unknown40;
  // +0x44 (SPI_SETSCREENSAVEACTIVE value restored in Destroy).
  std::uint32_t usingScreensaver;
  // +0x48
  std::uint8_t initialized;
  // +0x49
  std::uint8_t isMinimized;
  // +0x4A..+0x4B
  std::uint8_t reserved4A[2];
  // +0x4C
  WSupComFrame* supcomFrame;
  // +0x50: the second head's frame, a WSupComFrame like the first
  // (CreateAppFrame builds it through the same constructor).
  WSupComFrame* frame;
  // +0x54 (first-frame timing gate)
  std::uint8_t firstFramePending;
  // +0x55..+0x57
  std::uint8_t reserved55[3];
  // +0x58
  scfa::time::Timer curTime;
  // +0x60
  RollingFrameRates framerates;
};

SCFA_LAYOUT_ASSERT(offsetof(CScApp, unknown40) == 0x40, "CScApp::unknown40 offset must be 0x40");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, usingScreensaver) == 0x44, "CScApp::usingScreensaver offset must be 0x44");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, initialized) == 0x48, "CScApp::initialized offset must be 0x48");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, isMinimized) == 0x49, "CScApp::isMinimized offset must be 0x49");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, supcomFrame) == 0x4C, "CScApp::supcomFrame offset must be 0x4C");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, frame) == 0x50, "CScApp::frame offset must be 0x50");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, firstFramePending) == 0x54, "CScApp::firstFramePending offset must be 0x54");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, curTime) == 0x58, "CScApp::curTime offset must be 0x58");
SCFA_LAYOUT_ASSERT(offsetof(CScApp, framerates) == 0x60, "CScApp::framerates offset must be 0x60");
SCFA_LAYOUT_ASSERT(sizeof(CScApp) == 0x90, "CScApp size must be 0x90");
