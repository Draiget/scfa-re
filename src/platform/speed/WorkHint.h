// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <chrono>
#include <vector>

#include "platform/PlatformDefines.h"

/**
 * Added in our engine implementation: tells the system how long a piece of work that comes again and again takes, and
 * how long it may take, so that the processor is fast enough in time and no faster than needed. Android alone takes
 * such hints ([Performance Hint API](https://developer.android.com/games/optimize/adpf/performance-hint-api)).
 *
 * A hint changes how fast the threads run, never what they compute or how many there are. The simulation doesn't
 * include this file: whoever starts it hands over its threads and the time of its ticks.
 */
namespace platform::speed
{
  using WorkTime = std::chrono::nanoseconds;

  /** What a WorkHint calls: the system's functions, or a test's. `Session` is the system's own object. */
  struct WorkHintCalls
  {
    /// A session for these threads of this process; nullptr when the system has none to give.
    void* (*open)(const std::vector<int>& threads, WorkTime target) = nullptr;
    /// Both return false when the session is of no more use.
    bool (*target)(void* session, WorkTime target) = nullptr;
    bool (*report)(void* session, WorkTime work) = nullptr;
    void (*close)(void* session) = nullptr;
  };

  /** This system's calls; none of them set where it takes no hints. */
  [[nodiscard]] WorkHintCalls SystemWorkHints() noexcept;

  /** This thread's number as the system's hints take it; 0 where there are none. */
  [[nodiscard]] int ThisThreadForHints() noexcept;

  /** The processor time this thread has used, without its waits; zero where there are no hints. */
  [[nodiscard]] WorkTime ThisThreadsWork() noexcept;

  /**
   * @brief How long a frame may take.
   * @param frameLimit The game's own limit in frames a second; 0 is none.
   * @param refreshHz The display's rate; 0 when it is unknown.
   * @return The longer of both frames; zero when neither is known, which ends a hint.
   */
  [[nodiscard]] constexpr WorkTime FrameTarget(
    const float frameLimit,
    const double refreshHz
  ) noexcept
  {
    const double limit = frameLimit > 0.0f ? 1e9 / static_cast<double>(frameLimit) : 0.0;
    const double refresh = refreshHz > 0.0 ? 1e9 / refreshHz : 0.0;
    return WorkTime(static_cast<WorkTime::rep>(limit > refresh ? limit : refresh));
  }

  /**
   * One periodic work: the frame, or the simulation's tick.
   *
   * @invariant Used by one thread, which need not be one of those that do the work.
   */
  class WorkHint
  {
  public:
    explicit WorkHint(
      const WorkHintCalls& calls = SystemWorkHints()
    ) noexcept
      : mCalls(calls)
    {}
    ~WorkHint()
    {
      Stop();
    }
    WorkHint(const WorkHint&) = delete;
    WorkHint& operator=(const WorkHint&) = delete;

    /**
     * @brief The work has begun, or its threads or its time have changed. Costs nothing when all is as before.
     * @param threads From ThisThreadForHints, each called on its own thread; none ends the hint.
     * @param target How long one round may take. Not above zero: the work has no such time now, and the hint ends.
     */
    void Follow(const std::vector<int>& threads, WorkTime target);

    /** One round took `work`, without what it waited for others. */
    void Report(WorkTime work);

    /** The work rests: a menu, a paused game, the app in the background, the phone's battery saver. */
    void Stop() noexcept;

    /** Whether this system has such hints at all. */
    [[nodiscard]] bool Known() const noexcept
    {
      return mCalls.open != nullptr;
    }

    /** Whether the system takes the reports now. */
    [[nodiscard]] bool Active() const noexcept
    {
      return mSession != nullptr;
    }

  private:
    WorkHintCalls mCalls;
    void* mSession = nullptr;
    std::vector<int> mThreads; ///< of the session, or of the last try that got none
    WorkTime mTarget{0};
  };
} // namespace platform::speed
