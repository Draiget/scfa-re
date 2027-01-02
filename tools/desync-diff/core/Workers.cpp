// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "core/Workers.h"

#include <algorithm>
#include <atomic>
#include <exception>

namespace scfa::desync
{
  Workers::Workers(
    std::size_t count
  )
  {
    try {
      for (std::size_t i = 1; i < count; ++i)
        threads_.emplace_back([this] {
          Serve();
        });
    } catch (...) {
      Stop();
      throw;
    }
  }

  Workers::~Workers()
  {
    Stop();
  }

  void Workers::Stop()
  {
    {
      std::lock_guard lock(mutex_);
      stopping_ = true;
    }
    wake_.notify_all();
    for (auto& thread : threads_)
      thread.join();
  }

  void Workers::Serve()
  {
    std::unique_lock lock(mutex_);
    for (;;) {
      wake_.wait(lock, [this] {
        return stopping_ || !jobs_.empty();
      });
      if (jobs_.empty())
        return;
      auto job = std::move(jobs_.back());
      jobs_.pop_back();
      lock.unlock();
      job();
      lock.lock();
      --reserved_;
    }
  }

  void Workers::For(
    std::size_t count,
    const std::function<void(std::size_t)>& run
  )
  {
    if (count < 2 || threads_.empty()) {
      for (std::size_t i = 0; i < count; ++i)
        run(i);
      return;
    }
    std::atomic<std::size_t> next{0};
    const auto consume = [&] {
      for (;;) {
        const auto index = next.fetch_add(1, std::memory_order_relaxed);
        if (index >= count)
          return;
        run(index);
      }
    };
    std::vector<std::future<void>> helpers;
    const auto limit = std::min(count - 1, threads_.size());
    helpers.reserve(limit);
    try {
      for (std::size_t i = 0; i < limit; ++i) {
        auto job = Try(consume);
        if (!job.valid())
          break;
        helpers.push_back(std::move(job));
      }
      consume();
      for (auto& helper : helpers)
        helper.get();
    } catch (...) {
      for (auto& helper : helpers)
        if (helper.valid())
          helper.wait();
      throw;
    }
  }
} // namespace scfa::desync
