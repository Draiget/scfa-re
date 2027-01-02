// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <memory>
#include <mutex>

#include "legacy/containers/String.h"

namespace moho
{
  /**
   * Added in our engine implementation (issue #1503): a text that a console command sets, exchanged whole: who reads
   * it keeps the one that it got, on any thread. A read takes a lock: once a frame, not once a unit.
   */
  class CConSharedText
  {
  public:
    explicit CConSharedText(
      const char* const text
    )
      : mText(std::make_shared<const fa::string>(text))
    {}

    void Set(
      const char* const text
    )
    {
      auto next = std::make_shared<const fa::string>(text);
      const std::lock_guard lock(mLock);
      mText.swap(next);
    }

    [[nodiscard]] std::shared_ptr<const fa::string> Get() const
    {
      const std::lock_guard lock(mLock);
      return mText;
    }

  private:
    mutable std::mutex mLock;
    std::shared_ptr<const fa::string> mText;
  };
} // namespace moho
