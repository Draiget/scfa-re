// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <condition_variable>
#include <cstdint>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <thread>

#include "online/PortMapping.h"

// Added in our engine implementation (issue #1516): a temporary forward for the port of one link to another player.

namespace scfa::online
{
  /**
   * Runs jobs one after another on a thread of its own, which starts with the first.
   */
  class RouterJobs
  {
  public:
    RouterJobs() = default;
    ~RouterJobs();
    RouterJobs(const RouterJobs&) = delete;
    RouterJobs& operator=(const RouterJobs&) = delete;

    /**
     * Never waits for a job.
     */
    void Post(std::function<void()> job);
    /**
     * Runs what was posted and ends the thread. One caller at a time.
     */
    void End();

  private:
    void Run();

    std::mutex mLock;
    std::condition_variable mChanged;
    std::deque<std::function<void()>> mJobs;
    std::thread mThread;
    bool mEnding = false;
  };

  /**
   * A router can take seconds to answer, and links are closed on the game's thread: the forward is asked for and given
   * back on a thread of its own. The last copy of the pointer gives it back.
   */
  class LinkForward
  {
  public:
    /**
     * nullptr in a build that maps no ports.
     */
    [[nodiscard]] static std::shared_ptr<const LinkForward> Start(std::uint16_t port);

    /**
     * Pending until the router has answered.
     */
    [[nodiscard]] SPortMappingResult Result() const;

  private:
    LinkForward() = default;

    mutable std::mutex mLock;
    std::unique_ptr<PortMapping> mMapping;
  };

  /**
   * When the program ends, after the last link: waits until the router was asked to remove what is left.
   */
  void EndLinkForwards();
} // namespace scfa::online
