// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

// Added in our engine implementation (net_KeepSimulating, docs/network/CARRIED_PLAYERS_LOBBY.md "When the window
// crashes"): the window of the game that a simulating program simulates for. The program outlives a window that
// crashed, goes on simulating, and starts a new one, which joins it as the first did and is shown the whole game.

namespace platform::process
{
  class WatchedProgram;
}

namespace scfa::headless
{
  /** How often a window that crashes is started again: not for good when each new one fails at once. */
  class CWindowRestarts
  {
  public:
    static constexpr int kMostQuick = 3;
    static constexpr double kQuickSeconds = 60.0;

    /** A window ended with an error after `livedSeconds`: whether to start another. */
    [[nodiscard]] bool Again(
      const double livedSeconds
    ) noexcept
    {
      mQuick = livedSeconds < kQuickSeconds ? mQuick + 1 : 0;
      return mQuick < kMostQuick;
    }

  private:
    int mQuick = 0;
  };

  class CGameWindow
  {
  public:
    /**
     * `id`: the window's process now. `startFile`: how to start another, one word a line: the program, then its
     * arguments (`scfa::online::WindowStartText`). Watches nothing where the system can't.
     */
    CGameWindow(unsigned long id, std::string startFile);
    ~CGameWindow();
    CGameWindow(const CGameWindow&) = delete;
    CGameWindow& operator=(const CGameWindow&) = delete;

    enum class ENews
    {
      None,
      Restarted, // it crashed, and a new one was started
      Gone,      // it was closed, or no new one can be had: the player has left
    };

    struct SNews
    {
      ENews what = ENews::None;
      std::string text; // for the log
    };

    /**
     * What happened since the last call. Looks at the window at most four times a second. `cantGoOn` says why the game
     * can't do without the window that ran; empty: it can.
     */
    [[nodiscard]] SNews Look(const std::string& cantGoOn = {});

    /** The arguments in a start file's text, or nothing when it names no program. */
    [[nodiscard]] static std::vector<std::string> Words(const std::string& startText);

  private:
    using Clock = std::chrono::steady_clock;

    std::unique_ptr<platform::process::WatchedProgram> mWindow;
    std::string mStartFile;
    std::string mWhyNot; // why the window isn't watched
    CWindowRestarts mRestarts;
    Clock::time_point mSince = Clock::now();
    Clock::time_point mLookedAt{};
    int mStarted = 0;
  };
} // namespace scfa::headless
