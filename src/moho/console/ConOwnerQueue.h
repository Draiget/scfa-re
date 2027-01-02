// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation (issue #1503): where the commands of one owner (EConOwner) wait until its thread
// has nothing in hand that they could change.

#include <atomic>
#include <functional>
#include <mutex>
#include <vector>

namespace moho
{
  class CConOwnerQueue
  {
  public:
    /**
     * From here on a command waits for RunWaiting. May be called more than once; the last Close counts.
     */
    void Open();

    /**
     * By the owner's thread: runs what still waits, so that no command is lost, and then a command runs where it is
     * called.
     */
    void Close();

    /**
     * The same without running what waits: for an owner whose things are gone.
     */
    void CloseAndForget();

    [[nodiscard]] bool IsOpen() const noexcept
    {
      return mOpen.load(std::memory_order_acquire) != 0;
    }

    /**
     * Whether a command waits: one relaxed load.
     */
    [[nodiscard]] bool HasWaiting() const noexcept
    {
      return mHasWaiting.load(std::memory_order_relaxed);
    }

    /**
     * Keeps `work` for the owner's thread, or runs it here when the queue was closed in the meantime.
     */
    void Hand(std::function<void()> work);

    /**
     * By the owner's thread: runs what waits, in the order it came.
     */
    void RunWaiting();

  private:
    using Work = std::vector<std::function<void()>>;

    [[nodiscard]] bool Take(Work& taken, bool closes);
    void RunAll(bool closes);

    std::mutex mLock;
    Work mWaiting;                        // under mLock
    std::atomic<bool> mHasWaiting{false}; // written under mLock
    std::atomic<int> mOpen{0};            // written under mLock
  };
} // namespace moho
