// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once

#include "core/Compare.h"

#include <expected>
#include <memory>
#include <string>

namespace scfa::desync
{
  struct Options
  {
    int context = 10;
    int states = 20;
  };

  struct Source
  {
    virtual ~Source() = default;
    // An independent input buffer sharing the batch's member cache.
    virtual std::unique_ptr<Source> Fork() const = 0;
    virtual std::expected<Dump, std::string> Read(const std::string& path, DumpRead mode = DumpRead::Full) = 0;
  };

  // Per-pair sections can be rendered before releasing the second dump. Only Write publishes the report.
  struct Sections
  {
    std::string logs;
    std::string state;
    std::string error;
  };

  struct Sink
  {
    virtual ~Sink() = default;
    // May run concurrently for separate peers. Write runs once on the calling thread.
    virtual Sections Render(const Dump& a, const Dump& b, const Pair& pair, int start, Options options) const = 0;
    virtual std::expected<void, std::string> Write(
      std::span<const Dump> dumps,
      const Report& report,
      Options options,
      std::span<const Sections> ready = {}
    ) const = 0;
  };
} // namespace scfa::desync
