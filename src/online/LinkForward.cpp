// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "online/LinkForward.h"

#include <utility>

// Added in our engine implementation: see LinkForward.h.

namespace scfa::online
{
  namespace
  {
    RouterJobs& Jobs()
    {
      // Stopped before the end by `EndLinkForwards`.
      [[clang::no_destroy]] static RouterJobs jobs;
      return jobs;
    }
  } // namespace

  RouterJobs::~RouterJobs()
  {
    End();
  }

  void RouterJobs::Post(
    std::function<void()> job
  )
  {
    {
      const std::lock_guard<std::mutex> lock(mLock);
      mJobs.push_back(std::move(job));
      if (!mThread.joinable() && !mEnding) {
        mThread = std::thread([this] {
          Run();
        });
      }
    }
    mChanged.notify_all();
  }

  void RouterJobs::End()
  {
    std::unique_lock<std::mutex> lock(mLock);
    if (!mThread.joinable()) {
      return;
    }
    std::thread ended = std::move(mThread);
    mEnding = true;
    lock.unlock();
    mChanged.notify_all();
    ended.join();
    // What was posted after the thread had gone: Post starts no other one while mEnding.
    lock.lock();
    while (!mJobs.empty()) {
      const std::function<void()> job = std::move(mJobs.front());
      mJobs.pop_front();
      lock.unlock();
      job();
      lock.lock();
    }
    mEnding = false;
  }

  void RouterJobs::Run()
  {
    std::unique_lock<std::mutex> lock(mLock);
    while (true) {
      mChanged.wait(lock, [this] {
        return mEnding || !mJobs.empty();
      });
      if (mJobs.empty()) {
        return;
      }
      const std::function<void()> job = std::move(mJobs.front());
      mJobs.pop_front();
      lock.unlock();
      job();
      lock.lock();
    }
  }

  std::shared_ptr<const LinkForward> LinkForward::Start(
    const std::uint16_t port
  )
  {
#if defined(SCFA_PORT_MAPPING)
    std::shared_ptr<LinkForward> made(new LinkForward(), [](LinkForward* const forward) {
      Jobs().Post([forward] {
        delete forward;
      });
    });
    // The job that deletes it comes after this one.
    Jobs().Post([forward = made.get(), port] {
      std::unique_ptr<PortMapping> mapping = PortMapping::Start(port, true);
      const std::lock_guard<std::mutex> lock(forward->mLock);
      forward->mMapping = std::move(mapping);
    });
    return made;
#else
    (void)port;
    return nullptr;
#endif
  }

  SPortMappingResult LinkForward::Result() const
  {
    const std::lock_guard<std::mutex> lock(mLock);
    return mMapping ? mMapping->Result() : SPortMappingResult{EPortMapping::Pending, {}, {}, 0};
  }

  void EndLinkForwards()
  {
    Jobs().End();
  }
} // namespace scfa::online
