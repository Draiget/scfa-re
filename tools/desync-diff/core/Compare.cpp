// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "core/Compare.h"
#include "core/Workers.h"

#include <algorithm>
#include <map>
#include <set>
#include <string_view>

namespace scfa::desync
{
  namespace
  {
    Reason SwitchReason(
      std::string_view name,
      bool oneReplay
    )
    {
      if (oneReplay && name == "sim_LeadOnSchedule") {
        return Reason::Replay;
      }
      for (const auto prefix : {"ren_", "ui_", "range_", "cam_", "user_", "sys_"}) {
        if (name.starts_with(prefix)) {
          return Reason::Client;
        }
      }
      return Reason::Difference;
    }

    std::vector<Change> CompareHeader(
      const Dump& a,
      const Dump& b
    )
    {
      std::vector<Change> changes;
      for (const auto* name :
           {"build.commit",
            "build.arch",
            "build.dirty",
            "game.faf_game_version",
            "game.sim_fixes",
            "game.map",
            "game.game_mods_md5",
            "settings.sim_ChecksumPeriod",
            "settings.sim_workers_in_use",
            "settings.sse2",
            "settings.x87_control",
            "settings.mxcsr",
            "settings.x87_control_at_start",
            "settings.mxcsr_at_start"}) {
        const auto left = a.fields.find(name);
        const auto right = b.fields.find(name);
        const bool hasA = left != a.fields.end();
        const bool hasB = right != b.fields.end();
        if (hasA != hasB || (hasA && left->second != right->second)) {
          changes.push_back(
            {name,
             hasA ? left->second.json : "null",
             hasB ? right->second.json : "null",
             hasA && hasB ? Reason::Difference : Reason::Missing,
             false}
          );
        }
      }
      std::set<std::string> names;
      for (const auto* dump : {&a, &b}) {
        for (const auto& [name, value] : dump->switches) {
          names.insert(name);
        }
      }
      for (const auto& name : names) {
        if (name == "sim_DesyncRecorder" || name == "sim_DesyncRecorderMB" || name == "sim_DesyncDumpBeat") {
          continue;
        }
        const auto value = [&](const Dump& dump) {
          const auto it = dump.switches.find(name);
          return it == dump.switches.end() ? std::string("(absent)") : it->second;
        };
        const auto left = value(a);
        const auto right = value(b);
        if (left != right) {
          changes.push_back({name, left, right, SwitchReason(name, a.replay != b.replay), true});
        }
      }
      return changes;
    }

    Hashes CompareHashes(
      std::span<const Dump> dumps
    )
    {
      Hashes result;
      std::map<int, std::map<std::string, std::string>> table;
      for (const auto& dump : dumps) {
        if (!dump.hashError.empty()) {
          result.error = dump.hashError;
          return result;
        }
        for (const auto& hash : dump.hashes) {
          auto& row = table[hash.beat];
          row[hash.name] = hash.reported;
          if (dump.replay) {
            row[dump.label + " (this run)"] = hash.ours;
          }
        }
      }
      for (const auto& [beat, row] : table) {
        if (row.size() < 2) {
          continue;
        }
        if (std::ranges::all_of(row, [&](const auto& item) {
          return item.second == row.begin()->second;
        })) {
          result.agreed = beat;
          continue;
        }
        result.split = beat;
        // The first player of each group breaks a tie between groups of equal size.
        std::map<std::string, std::size_t> indices;
        for (const auto& [name, digest] : row) {
          const auto [it, added] = indices.emplace(digest, result.groups.size());
          if (added) {
            result.groups.push_back({digest, {}});
          }
          result.groups[it->second].names.push_back(name);
        }
        std::ranges::stable_sort(result.groups, [](const auto& x, const auto& y) {
          return x.names.size() > y.names.size();
        });
        break;
      }
      return result;
    }

    Logs CompareLogs(
      const Dump& a,
      const Dump& b,
      int start
    )
    {
      Logs result;
      for (auto i = a.logs.lower_bound(start); i != a.logs.end(); ++i) {
        const auto& [beat, log] = *i;
        const auto other = b.logs.find(beat);
        if (other == b.logs.end()) {
          result.missing.push_back(beat);
          continue;
        }
        result.common.push_back(beat);
        if (result.first || log == other->second)
          continue;
        const auto first = log.Text();
        const auto second = other->second.Text();
        auto left = first;
        auto right = second;
        for (std::size_t line = 0; !left.empty() || !right.empty(); ++line) {
          const auto offsetA = first.size() - left.size();
          const auto offsetB = second.size() - right.size();
          const bool endedA = left.empty();
          if (endedA || right.empty() || NextLine(left) != NextLine(right)) {
            result.first =
              LogDifference{beat, line, endedA ? Locate(second, offsetB) : Locate(first, offsetA), offsetA, offsetB};
            break;
          }
        }
      }
      for (auto i = b.logs.lower_bound(start); i != b.logs.end(); ++i) {
        if (!a.logs.contains(i->first)) {
          result.missing.push_back(i->first);
        }
      }
      std::ranges::sort(result.missing);
      return result;
    }

    void CompareRange(
      const Snapshot& a,
      const Snapshot& b,
      std::span<const Snapshot::Key> left,
      std::span<const Snapshot::Key> right,
      States& result
    )
    {
      const auto find = [](const auto& blocks, const auto& id) -> const Block* {
        const auto it = blocks.find(id);
        return it == blocks.end() ? nullptr : &it->second;
      };
      for (const auto key : left) {
        const auto* other = key.entity ? find(b.entities, key.id) : find(b.armies, a.armyNames.at(key.id));
        if (!other)
          result.leftOnly.push_back(key);
        else if (FirstStateDifference(a.At(key), *other))
          result.changed.push_back(key);
      }
      for (const auto key : right) {
        if (key.entity ? !a.entities.contains(key.id) : !a.armies.contains(b.armyNames.at(key.id)))
          result.rightOnly.push_back(key);
      }
    }

    States CompareStates(
      const Snapshot& a,
      const Snapshot& b,
      Workers* workers
    )
    {
      States result;
      result.headingsDiffer = (!a.order.empty() || !b.order.empty()) && a.heading != b.heading;
      constexpr std::size_t minimum = 4096;
      const auto count = workers ? std::min(workers->Count(), std::max(a.order.size(), b.order.size()) / minimum) : 1;
      if (count < 2) {
        CompareRange(a, b, a.order, b.order, result);
        return result;
      }
      // Preserve the order on each side independently, including unmatched keys and repeated blocks.
      std::vector<States> parts(count);
      workers->For(count, [&](std::size_t i) {
        const auto slice = [&](std::span<const Snapshot::Key> keys) {
          const auto begin = keys.size() * i / count;
          return keys.subspan(begin, keys.size() * (i + 1) / count - begin);
        };
        CompareRange(a, b, slice(a.order), slice(b.order), parts[i]);
      });
      for (const auto member : {&States::leftOnly, &States::rightOnly, &States::changed}) {
        auto& keys = result.*member;
        std::size_t total = 0;
        for (const auto& part : parts)
          total += (part.*member).size();
        keys.reserve(total);
        for (const auto& part : parts)
          keys.insert(keys.end(), (part.*member).begin(), (part.*member).end());
      }
      return result;
    }

    template <class T>
    void Unique(
      std::vector<T>& items
    )
    {
      std::ranges::sort(items);
      const auto tail = std::ranges::unique(items);
      items.erase(tail.begin(), tail.end());
    }
  } // namespace

  int SearchStart(
    std::span<const Dump> dumps
  )
  {
    return CompareHashes(dumps).agreed.value_or(0);
  }

  Report Group(
    std::span<const Dump> dumps,
    bool force
  )
  {
    Report result;
    for (const auto& dump : dumps) {
      if (!dump.gameId.empty())
        result.gameIds.push_back(dump.gameId);
      if (!dump.map.empty())
        result.maps.push_back(dump.map);
      Lines& names = result.players.emplace_back();
      for (const auto& [source, name] : dump.sources)
        names.push_back(name);
      std::ranges::sort(names);
    }
    Unique(result.gameIds);
    Unique(result.maps);
    Unique(result.players);
    result.refused = !force && (result.gameIds.size() > 1 || result.maps.size() > 1 || result.players.size() > 1);
    if (!result.refused)
      result.hashes = CompareHashes(dumps);
    return result;
  }

  Pair ComparePair(
    const Dump& a,
    const Dump& b,
    int start,
    Workers* workers
  )
  {
    Pair pair;
    pair.header = CompareHeader(a, b);
    if (workers && !a.logs.empty() && (!a.state.order.empty() || !b.state.order.empty())) {
      workers->For(2, [&](std::size_t i) {
        if (i == 0)
          pair.logs = CompareLogs(a, b, start);
        else
          pair.states = CompareStates(a.state, b.state, workers);
      });
    } else {
      pair.logs = CompareLogs(a, b, start);
      pair.states = CompareStates(a.state, b.state, workers);
    }
    return pair;
  }

  bool Pair::Different() const
  {
    const bool headerDiffers = std::ranges::any_of(header, [](const Change& change) {
      return change.reason == Reason::Difference;
    });
    return headerDiffers || logs.first || states.headingsDiffer || !states.leftOnly.empty() ||
      !states.rightOnly.empty() || !states.changed.empty();
  }

  Report Compare(
    std::span<const Dump> dumps,
    bool force,
    Workers* workers
  )
  {
    auto result = Group(dumps, force);
    if (!result.refused) {
      for (std::size_t i = 1; i < dumps.size(); ++i) {
        auto& pair =
          result.pairs.emplace_back(ComparePair(dumps.front(), dumps[i], result.hashes.agreed.value_or(0), workers));
        result.different |= pair.Different();
      }
    }
    return result;
  }
} // namespace scfa::desync
