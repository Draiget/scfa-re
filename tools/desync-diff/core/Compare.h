// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once

#include "moho/sim/DesyncDumpData.h"
#include "moho/sim/DesyncDumpLine.h"

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace scfa::desync
{
  class Workers;
  enum class Reason
  {
    Difference,
    Missing,
    Client,
    Replay
  };
  struct Change
  {
    std::string name;
    std::string left;
    std::string right;
    Reason reason;
    bool setting;
  };

  struct HashGroup
  {
    std::string digest;
    Lines names;
  };

  struct Hashes
  {
    std::optional<int> agreed;
    std::optional<int> split;
    std::vector<HashGroup> groups;
    std::string error;
  };

  struct LogDifference
  {
    int beat;
    std::size_t line;
    Location location;
    // Byte offsets in the original logs. Line endings need not have the same width.
    std::size_t leftOffset;
    std::size_t rightOffset;
  };

  struct Logs
  {
    std::vector<int> common;
    std::vector<int> missing;
    std::optional<LogDifference> first;
  };

  struct States
  {
    bool headingsDiffer = false;
    Snapshot::Keys leftOnly;
    Snapshot::Keys rightOnly;
    Snapshot::Keys changed;
  };

  struct Pair
  {
    std::vector<Change> header;
    Logs logs;
    States states;
    [[nodiscard]] bool Different() const;
  };

  struct Report
  {
    Lines gameIds;
    Lines maps;
    std::vector<Lines> players;
    Hashes hashes;
    std::vector<Pair> pairs;
    bool refused = false;
    bool different = false;
  };

  [[nodiscard]] int SearchStart(std::span<const Dump> dumps);
  [[nodiscard]] Report Group(std::span<const Dump> dumps, bool force);
  [[nodiscard]] Pair ComparePair(const Dump& a, const Dump& b, int start, Workers* workers = nullptr);

  /**
   * Compare every later dump with the first. Unrelated games yield only the conflicting identifiers unless forced.
   * A split reported by the players narrows the search, even when the two archives are identical.
   */
  [[nodiscard]] Report Compare(std::span<const Dump> dumps, bool force = false, Workers* workers = nullptr);
} // namespace scfa::desync
