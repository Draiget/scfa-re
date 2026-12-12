// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
#pragma once

#include <SDL3/SDL_mouse.h>

namespace platform::window::sdl
{
  /**
   * Engine addition: the mouse buttons held as a button event saw them. A press holds its own button (`own`), as a
   * Win32 mouse message carries it; everything else is as SDL reports it (`endOfPump`, from `SDL_GetMouseState`). That
   * state is the end of the last pump's, so on its own a press drained in the same pump as its release (a macOS
   * trackpad's tap, which sends both at once, or any click within one long frame) read as made with no button held:
   * FAF's build menu, which wants `modifiers.Left`, played the click and entered no build mode.
   */
  [[nodiscard]] inline SDL_MouseButtonFlags ButtonsHeldAt(
    const SDL_MouseButtonFlags endOfPump,
    const SDL_MouseButtonFlags own,
    const bool down
  ) noexcept
  {
    return down ? (endOfPump | own) : endOfPump;
  }
} // namespace platform::window::sdl
