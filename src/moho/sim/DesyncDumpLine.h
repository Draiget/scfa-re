// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once
#include "moho/sim/DesyncDumpData.h"

#include <cstddef>
#include <string_view>

namespace scfa::desync
{
  struct Location
  {
    std::string entity;
    std::string blueprint;
    std::string economy;
    std::string field;
    std::optional<std::string> after;
  };

  /**
   * The log refers to its subject in earlier lines. Resolve those once, at the first difference.
   */
  [[nodiscard]] Location Locate(std::string_view log, std::size_t offset);
  // Both cursors consume a single line, including its terminator. A CRLF is one terminator.
  std::string_view NextLine(std::string_view& remaining);
  std::string_view PreviousLine(std::string_view& prefix);
  [[nodiscard]] std::string_view Trim(std::string_view value);
  [[nodiscard]] Lines SplitLines(std::string_view text);

  struct StateDifference
  {
    std::optional<std::string_view> left;
    std::optional<std::string_view> right;
  };

  // Compare runs byte-for-byte first, then account for line endings and report the first unequal line.
  [[nodiscard]] std::optional<StateDifference> FirstStateDifference(const Block& a, const Block& b);
} // namespace scfa::desync
