// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once
#include "ports/Ports.h"

#include <iosfwd>

namespace scfa::desync
{
  class Text final : public Sink
  {
  public:
    explicit Text(
      std::ostream& out
    )
      : out_(out)
    {}
    Sections Render(const Dump& a, const Dump& b, const Pair& pair, int start, Options options) const override;
    std::expected<void, std::string> Write(
      std::span<const Dump> dumps,
      const Report& report,
      Options options,
      std::span<const Sections> ready = {}
    ) const override;

  private:
    std::ostream& out_;
  };
} // namespace scfa::desync
