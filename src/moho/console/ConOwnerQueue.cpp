// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/console/ConOwnerQueue.h"

#include <utility>

namespace moho
{
  void CConOwnerQueue::Open()
  {
    const std::lock_guard lock(mLock);
    mOpen.fetch_add(1, std::memory_order_release);
  }

  void CConOwnerQueue::Close()
  {
    RunAll(true);
  }

  void CConOwnerQueue::CloseAndForget()
  {
    Work forgotten;
    while (Take(forgotten, true)) {}
  }

  void CConOwnerQueue::Hand(
    std::function<void()> work
  )
  {
    {
      const std::lock_guard lock(mLock);
      if (mOpen.load(std::memory_order_relaxed) != 0) {
        mWaiting.push_back(std::move(work));
        mHasWaiting.store(true, std::memory_order_relaxed);
        return;
      }
    }
    work();
  }

  void CConOwnerQueue::RunWaiting()
  {
    if (HasWaiting()) {
      RunAll(false);
    }
  }

  /**
   * Takes what waits. False where nothing does, with one Open less when `closes`.
   */
  bool CConOwnerQueue::Take(
    Work& taken,
    const bool closes
  )
  {
    const std::lock_guard lock(mLock);
    taken.clear();
    taken.swap(mWaiting);
    mHasWaiting.store(false, std::memory_order_relaxed);
    if (taken.empty() && closes) {
      mOpen.fetch_sub(1, std::memory_order_release);
    }
    return !taken.empty();
  }

  void CConOwnerQueue::RunAll(
    const bool closes
  )
  {
    Work taken;
    while (Take(taken, closes)) {
      for (const std::function<void()>& work : taken) {
        work();
      }
    }
  }
} // namespace moho
