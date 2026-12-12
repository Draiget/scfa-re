// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
// The mouse buttons a button event carries to the engine (src/platform/sdl/MouseButtonState.h).

#include "platform/sdl/MouseButtonState.h"

#include <gtest/gtest.h>

using platform::window::sdl::ButtonsHeldAt;

// A tap queues the press and the release in one pump, so SDL's state at its end already has the button up. The press
// must still carry it, or FAF's build menu (`modifiers.Left`) ignores the click.
TEST(
  MouseButtonState,
  APressDrainedWithItsReleaseHoldsItsButton
)
{
  EXPECT_EQ(ButtonsHeldAt(0, SDL_BUTTON_LMASK, true), SDL_BUTTON_LMASK);
}

// A release keeps SDL's state, as before: another device may still hold the button.
TEST(
  MouseButtonState,
  AReleaseKeepsSdlsState
)
{
  EXPECT_EQ(ButtonsHeldAt(SDL_BUTTON_LMASK, SDL_BUTTON_LMASK, false), SDL_BUTTON_LMASK);
  EXPECT_EQ(ButtonsHeldAt(SDL_BUTTON_RMASK, SDL_BUTTON_LMASK, false), SDL_BUTTON_RMASK);
}

TEST(
  MouseButtonState,
  TheOtherButtonsAreAsSdlReportsThem
)
{
  EXPECT_EQ(ButtonsHeldAt(SDL_BUTTON_RMASK, SDL_BUTTON_LMASK, true), SDL_BUTTON_LMASK | SDL_BUTTON_RMASK);
  EXPECT_EQ(ButtonsHeldAt(SDL_BUTTON_MMASK, SDL_BUTTON_RMASK, true), SDL_BUTTON_MMASK | SDL_BUTTON_RMASK);
}
