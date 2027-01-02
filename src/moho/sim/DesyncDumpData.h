// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once

#include "scfa/core/streams/SharedBytes.h"

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace scfa::desync
{
  using Lines = std::vector<std::string>;

  struct Field
  {
    std::string json;
    std::optional<double> number;

    bool operator==(
      const Field& other
    ) const
    {
      return number && other.number ? number == other.number : json == other.json;
    }
  };

  struct Hash
  {
    int beat;
    std::string name;
    std::string reported;
    std::string ours;
  };

  struct Army
  {
    std::optional<std::string> player;
    std::optional<std::string> name;
  };

  struct Block
  {
    // A key normally occupies one contiguous run. Repeated keys append runs in input order.
    std::string_view text;
    std::vector<std::string_view> repeated;
    std::string_view blueprint;
    std::optional<int> army;
  };

  struct Snapshot
  {
    // Own the immutable state.txt bytes behind every view, including across copies and moves of a dump.
    std::shared_ptr<const SharedBytes> storage;
    std::optional<std::string_view> heading;
    // Keep all 32 bits of an entity id. Army labels have a separate namespace and retain leading zeros.
    struct Key
    {
      std::uint32_t id;
      bool entity;
      bool operator==(const Key&) const = default;
    };

    using Keys = std::vector<Key>;
    Keys order;
    std::unordered_map<std::uint32_t, Block> entities;
    Lines armyNames;
    std::unordered_map<std::string, Block> armies;

    const Block& At(
      Key key
    ) const
    {
      return key.entity ? entities.at(key.id) : armies.at(armyNames.at(key.id));
    }

    Block& Entity(
      std::uint32_t id
    )
    {
      const auto [it, added] = entities.try_emplace(id);
      if (added)
        order.push_back({id, true});
      return it->second;
    }

    Block& ArmyBlock(
      const std::string& name
    )
    {
      const auto [it, added] = armies.try_emplace(name);
      if (added) {
        order.push_back({static_cast<std::uint32_t>(armyNames.size()), false});
        armyNames.push_back(name);
      }
      return it->second;
    }
  };

  // Identical logs can share immutable storage across players. In-memory comparisons still use value equality.
  class BeatLog
  {
  public:
    BeatLog() = default;
    BeatLog(
      const char* text
    )
      : BeatLog(std::string(text))
    {}
    BeatLog(
      std::string text
    )
      : BeatLog(std::make_shared<const SharedBytes>(std::move(text)))
    {}
    explicit BeatLog(
      std::shared_ptr<const SharedBytes> bytes
    )
      : bytes_(std::move(bytes))
    {}
    [[nodiscard]] std::string_view Text() const
    {
      return bytes_ ? std::string_view(bytes_->Get()) : std::string_view{};
    }
    [[nodiscard]] bool Materialized() const
    {
      return !bytes_ || bytes_->Materialized();
    }
    bool operator==(
      const BeatLog& other
    ) const
    {
      return bytes_ == other.bytes_ || Text() == other.Text();
    }

  private:
    std::shared_ptr<const SharedBytes> bytes_;
  };

  // A metadata pass locates the common hash window. Only a full read validates every member.
  enum class DumpRead
  {
    Full,
    Metadata
  };

  // No archive or JSON objects escape the reader.
  struct Dump
  {
    // Compressed and expanded input sizes, including files skipped during a metadata pass.
    std::uint64_t inputBytes = 0;
    std::string label;
    std::string identity;
    std::string gameId;
    std::string map;
    bool replay = false;
    int localArmy = -1;
    std::string dumpBeat;
    std::string firstMismatch;
    std::map<int, Army> armies;
    std::map<int, std::string> sources;
    std::map<std::string, Field> fields;
    std::map<std::string, std::string> switches;
    std::vector<Hash> hashes;
    std::string hashError;
    // The first beat can span hundreds of thousands of lines outside the comparison window.
    std::map<int, BeatLog> logs;
    Snapshot state;
  };
} // namespace scfa::desync
