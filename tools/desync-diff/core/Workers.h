// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once

#include <condition_variable>
#include <cstddef>
#include <functional>
#include <future>
#include <mutex>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace scfa::desync
{
  // One pool per comparison. The caller is one of the workers. A worker may split a job again,
  // but never queues work behind a busy worker that could itself be waiting for the caller.
  class Workers
  {
  public:
    explicit Workers(std::size_t count);
    ~Workers();
    [[nodiscard]] std::size_t Count() const
    {
      return threads_.size() + 1;
    }

    template <class F>
    [[nodiscard]] std::future<std::invoke_result_t<F>> Try(
      F fn
    )
    {
      if (threads_.empty())
        return {};
      std::unique_lock lock(mutex_);
      if (reserved_ == threads_.size())
        return {};
      std::packaged_task<std::invoke_result_t<F>()> work(std::move(fn));
      auto result = work.get_future();
      jobs_.emplace_back(std::move(work));
      ++reserved_;
      lock.unlock();
      wake_.notify_one();
      return result;
    }

    // Join all submitted work before returning, including when the callback throws.
    void For(std::size_t count, const std::function<void(std::size_t)>& run);

  private:
    void Serve();
    void Stop();
    std::mutex mutex_;
    std::condition_variable wake_;
    std::vector<std::thread> threads_;
    std::vector<std::packaged_task<void()>> jobs_;
    std::size_t reserved_ = 0;
    bool stopping_ = false;
  };
} // namespace scfa::desync
