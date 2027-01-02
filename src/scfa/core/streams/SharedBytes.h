// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once

#include <atomic>
#include <functional>
#include <mutex>
#include <string>
#include <utility>

namespace scfa
{
  // Immutable file contents. A deferred producer owns its input until the first successful read.
  class SharedBytes
  {
  public:
    explicit SharedBytes(
      std::string bytes
    )
      : bytes_(std::move(bytes))
    {}
    explicit SharedBytes(
      std::function<std::string()> load
    )
      : load_(std::move(load))
      , ready_(false)
    {}

    [[nodiscard]] const std::string& Get() const
    {
      if (Materialized())
        return bytes_;
      std::call_once(once_, [this] {
        bytes_ = load_();
        load_ = {};
        ready_.store(true, std::memory_order_release);
      });
      return bytes_;
    }

    [[nodiscard]] bool Materialized() const
    {
      return ready_.load(std::memory_order_acquire);
    }

  private:
    mutable std::once_flag once_;
    mutable std::string bytes_;
    mutable std::function<std::string()> load_;
    mutable std::atomic<bool> ready_{true};
  };
} // namespace scfa
