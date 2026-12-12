// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
// The mouse buttons each queued SDL event carries to the engine (src/platform/sdl/MouseButtonState.h).

#include "platform/sdl/MouseButtonState.h"

#include <gtest/gtest.h>

namespace
{
  using platform::window::sdl::CMouseButtonState;

  SDL_Event Button(
    const Uint8 button,
    const bool down
  )
  {
    SDL_Event event{};
    event.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
    event.button.button = button;
    event.button.down = down;
    return event;
  }

  SDL_Event Motion(
    const SDL_MouseButtonFlags state
  )
  {
    SDL_Event event{};
    event.type = SDL_EVENT_MOUSE_MOTION;
    event.motion.state = state;
    return event;
  }
} // namespace

// A tap queues the press and the release in one pump; SDL's own state then already has the button up. The press must
// still carry it, or FAF's build menu (`modifiers.Left`) ignores the click.
TEST(
  MouseButtonState,
  APressDrainedWithItsReleaseHoldsItsButton
)
{
  CMouseButtonState state;
  const SDL_Event press = Button(SDL_BUTTON_LEFT, true);
  const SDL_Event release = Button(SDL_BUTTON_LEFT, false);

  state.Observe(press);
  EXPECT_EQ(state.Held(), SDL_BUTTON_LMASK);
  state.Observe(release);
  EXPECT_EQ(state.Held(), 0u);
}

TEST(
  MouseButtonState,
  AReleaseKeepsTheOtherButtonsHeld
)
{
  CMouseButtonState state;
  state.Observe(Button(SDL_BUTTON_RIGHT, true));
  state.Observe(Button(SDL_BUTTON_LEFT, true));
  EXPECT_EQ(state.Held(), SDL_BUTTON_LMASK | SDL_BUTTON_RMASK);
  state.Observe(Button(SDL_BUTTON_LEFT, false));
  EXPECT_EQ(state.Held(), SDL_BUTTON_RMASK);
}

// A release the window never saw (it went to another window) is put right by the next motion's own state.
TEST(
  MouseButtonState,
  AMotionEventsStateReplacesTheTrackedOne
)
{
  CMouseButtonState state;
  state.Observe(Button(SDL_BUTTON_LEFT, true));
  state.Observe(Motion(SDL_BUTTON_MMASK));
  EXPECT_EQ(state.Held(), SDL_BUTTON_MMASK);
}

TEST(
  MouseButtonState,
  OtherEventsLeaveTheStateAlone
)
{
  CMouseButtonState state;
  state.Observe(Button(SDL_BUTTON_X1, true));
  SDL_Event key{};
  key.type = SDL_EVENT_KEY_DOWN;
  state.Observe(key);
  EXPECT_EQ(state.Held(), SDL_BUTTON_X1MASK);
}
