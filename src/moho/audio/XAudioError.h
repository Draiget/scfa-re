// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <stdexcept>

namespace moho
{
  class XAudioError : public std::runtime_error
  {
  public:
    using std::runtime_error::runtime_error;

    /**
     * Runs deleting-style teardown inherited from `std::runtime_error`.
     */
    ~XAudioError() override;
  };

  static_assert(sizeof(XAudioError) == sizeof(std::runtime_error), "XAudioError size must match std::runtime_error");
} // namespace moho
