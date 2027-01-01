// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// For tests of what sim workers do ahead: the workers stand at a known point, however busy the machine is.
#pragma once

#include <atomic>
#include <cstdint>
#include <thread>
#include <vector>

#include "moho/sim/SimJobStream.h"
#include "moho/sim/SimWorkerPool.h"

namespace scfa::tests
{
  /**
   * Once this is there, every job queued before has ended, and no worker begins one that is queued later. The workers
   * go on when this goes, or when the sim thread finishes all jobs: then it runs the last one of these, which frees
   * them, before it waits for any.
   */
  class HeldWorkers
  {
  public:
    HeldWorkers()
    {
      moho::CSimJobStream& stream = moho::CSimJobStream::Get();
      const int workers =
        moho::CSimWorkerPool::ParallelEnabled() ? static_cast<int>(moho::CSimWorkerPool::Get().WantedWorkerCount()) : 0;
      for (int i = 0; i < workers; ++i) {
        mTickets.push_back(stream.Enqueue([](void* const context) {
          auto& held = *static_cast<HeldWorkers*>(context);
          ++held.mStanding;
          while (!held.mFree) {
            std::this_thread::yield();
          }
        }, this));
      }
      stream.Publish();
      while (mStanding != workers) { // each stands in a job of its own, so nobody is left in an earlier one
        std::this_thread::yield();
      }
      mTickets.push_back(stream.Enqueue([](void* const context) {
        static_cast<HeldWorkers*>(context)->mFree = true;
      }, this));
    }

    HeldWorkers(const HeldWorkers&) = delete;
    HeldWorkers& operator=(const HeldWorkers&) = delete;

    ~HeldWorkers()
    {
      mFree = true;
      for (const std::int32_t ticket : mTickets) {
        moho::CSimJobStream::Get().Finish(ticket);
      }
    }

  private:
    std::vector<std::int32_t> mTickets;
    std::atomic<int> mStanding{0};
    std::atomic<bool> mFree{false};
  };

  /**
   * Waits until the workers have run every job queued so far.
   */
  inline void WaitForTheWorkers()
  {
    const HeldWorkers all;
  }
} // namespace scfa::tests
