// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "moho/app/DefaultSize.h"

namespace moho
{
  /** @brief What the game does when the system changes its frame size or fullscreen state. */
  enum class FrameFollow
  {
    Window,          ///< a window was resized: the picture takes its size, and the size is saved
    Picture,         ///< the display changed under full screen: the picture takes its size, nothing is saved
    EnterFullscreen, ///< the window went full screen by the system's own way: the game's mode follows
    LeaveFullscreen, ///< the system left full screen: the game follows the window
  };

  /**
   * @brief Compares the frame with the game's display mode.
   *
   * Tiling a fullscreen window or using the green button on macOS changes the frame independently of the
   * game's options. A fullscreen frame can even have the same size as a tile.
   * @param frameFullscreen The window system shows the frame full screen.
   * @param gameFullscreen The game's display mode is full screen (`Head::mWindowed`).
   */
  [[nodiscard]] constexpr FrameFollow FollowFrame(
    const bool frameFullscreen,
    const bool gameFullscreen
  ) noexcept
  {
    if (frameFullscreen == gameFullscreen) {
      return gameFullscreen ? FrameFollow::Picture : FrameFollow::Window;
    }
    return frameFullscreen ? FrameFollow::EnterFullscreen : FrameFollow::LeaveFullscreen;
  }

  /** @brief A tile uses its own pixels for both drawing and input. Only fullscreen fits a chosen resolution. */
  [[nodiscard]] constexpr ScreenExtent FramePictureSize(
    const bool fullscreen,
    const ScreenExtent window,
    const ScreenExtent resolution
  ) noexcept
  {
    return fullscreen && resolution.Known() ? resolution : window;
  }

  /** @brief What the game does about its frame once a change of it has settled. */
  enum class FollowStep
  {
    FitWindow,     ///< give the picture the window's size, and save the size
    FitFullscreen, ///< give the picture the display's size
    TakeUpMode,    ///< ask again for the mode that waited for the space
    FollowFrame,   ///< the system changed the frame's mode independently of the game
    Wait,          ///< the space still opens or closes, so neither side can be compared
  };

  /**
   * @brief The next step after a change of the frame.
   * @param follow FollowFrame for the frame and the game's mode as they are.
   * @param modeWaits A mode the game was asked for waits for the space (APP_ModeWaits). It comes before the player's
   * own way out: the space closed because the game asked for it, and nothing of that is to be saved.
   * @param settled No space is opening or closing (platform::window::FullscreenSettled).
   */
  [[nodiscard]] constexpr FollowStep NextFollowStep(
    const FrameFollow follow,
    const bool modeWaits,
    const bool settled
  ) noexcept
  {
    const bool differs = follow == FrameFollow::EnterFullscreen || follow == FrameFollow::LeaveFullscreen;
    if ((differs || modeWaits) && !settled) {
      return FollowStep::Wait;
    }
    if (modeWaits) {
      return FollowStep::TakeUpMode;
    }
    if (differs) {
      return FollowStep::FollowFrame;
    }
    return follow == FrameFollow::Picture ? FollowStep::FitFullscreen : FollowStep::FitWindow;
  }

  /**
   * @brief Whether the game's mode has followed the frame, or another try is due.
   * @param before,after FollowFrame before and after the change of mode.
   * @param unbound The device took the mode but could not make its targets again (`APP_DeviceUnbound`), so nothing is
   * drawn. The next try finds frame and game in the same mode and binds the device alone.
   */
  [[nodiscard]] constexpr bool FollowIsDone(
    const FrameFollow before,
    const FrameFollow after,
    const bool unbound
  ) noexcept
  {
    return before != after && !unbound;
  }
} // namespace moho
