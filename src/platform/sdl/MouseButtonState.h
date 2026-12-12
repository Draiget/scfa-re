// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
#pragma once

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_mouse.h>

namespace platform::window::sdl
{
  /**
   * Engine addition: the mouse buttons held as each event in SDL's queue saw them, as a Win32 mouse message carries
   * them (a button-down message holds its own button, a button-up message no longer does). `SDL_GetMouseState` answers
   * for the end of the last pump instead, so a press drained in the same pump as its release (a macOS trackpad's tap,
   * which sends both at once, or any click within one long frame) read as made with no button held: FAF's build menu,
   * which wants `modifiers.Left`, played the click and entered no build mode.
   */
  class CMouseButtonState
  {
  public:
    /** Takes in an event the queue hands out, in queue order, whether or not the engine sees it afterwards. */
    void Observe(
      const SDL_Event& event
    ) noexcept
    {
      switch (event.type) {
      case SDL_EVENT_MOUSE_MOTION:
        // SDL stamps a motion event with the buttons held when it queued it.
        mHeld = event.motion.state;
        break;
      case SDL_EVENT_MOUSE_BUTTON_DOWN:
        mHeld |= SDL_BUTTON_MASK(event.button.button);
        break;
      case SDL_EVENT_MOUSE_BUTTON_UP:
        mHeld &= ~SDL_BUTTON_MASK(event.button.button);
        break;
      default:
        break;
      }
    }

    /** The buttons held as of the last event observed. */
    [[nodiscard]] SDL_MouseButtonFlags Held() const noexcept
    {
      return mHeld;
    }

  private:
    SDL_MouseButtonFlags mHeld = 0;
  };
} // namespace platform::window::sdl
