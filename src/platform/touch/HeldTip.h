// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

// Added in our engine implementation (issue #480): a hover tip that a finger held on the screen stays after the lift
// (docs/TOUCH_CONTROLS.md, "Fingers as a mouse"). A finger has no hover: FAF shows a control's tooltip while the finger
// is on it, and the pointer leaves what it is over 300 ms after the last finger lifted (TouchInput::kLeaveMilliseconds,
// moho::touch::mouse::PointerLeaveAfterLift), which took the tip away as soon as the finger no longer covered it. A tip
// that had shown for kReadMilliseconds when the finger lifted was being read: the pointer stays with it, and leaves
// when the next finger comes, ahead of what that finger does, or when the tip goes by itself. A tap's tip goes as
// before, so that a tap on a button leaves none.
//
// FAF's UI says when a tip shows and goes (/scfa/modules/lua/ui/core/touchtips.lua, Touch_TipShown): FAF's tooltips
// and the launcher's tips. On the game's thread.

#include "platform/touch/Numbers.h"

namespace platform::touch
{
  class HeldTip
  {
  public:
    /// How long a tip has to have shown before the finger's lift to stay after it.
    static constexpr Millis kReadMilliseconds = 300;

    /// A tip shows now, or none (`shown`), at `time`: whether the pointer leaves now, as the tip it stayed for went.
    [[nodiscard]] bool Shown(
      const bool shown,
      const Millis time
    ) noexcept
    {
      if (shown && !mShown) {
        mShownAt = time;
      }
      mShown = shown;
      return !shown && Release();
    }

    /// The last finger lifted at `lift`, and the pointer would leave now: whether it stays for the tip.
    [[nodiscard]] bool KeepsPointer(
      const Millis lift
    ) noexcept
    {
      mKeeps = mShown && lift - mShownAt >= kReadMilliseconds;
      return mKeeps;
    }

    /// A finger came: whether the pointer leaves now, as it stayed for a tip.
    [[nodiscard]] bool FingerCame() noexcept
    {
      return Release();
    }

  private:
    [[nodiscard]] bool Release() noexcept
    {
      const bool kept = mKeeps;
      mKeeps = false;
      return kept;
    }

    bool mShown = false;
    Millis mShownAt = 0;
    bool mKeeps = false;
  };
} // namespace platform::touch
