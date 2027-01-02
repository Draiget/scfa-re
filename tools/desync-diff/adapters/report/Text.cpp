// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "adapters/report/Text.h"

#include <algorithm>
#include <charconv>
#include <format>
#include <ostream>
#include <sstream>
#include <utility>
#include <string_view>

namespace scfa::desync
{
  namespace
  {
    std::string Join(
      const Lines& values,
      std::string_view separator = ", "
    )
    {
      std::string text;
      for (std::size_t i = 0; i < values.size(); ++i) {
        if (i)
          text += separator;
        text += values[i];
      }
      return text;
    }

    std::string Quote(
      std::string_view value
    )
    {
      const char quote = value.contains('\'') && !value.contains('"') ? '"' : '\'';
      std::string text(1, quote);
      for (char ch : value) {
        if (ch == quote || ch == '\\')
          text += '\\';
        if (ch == '\n')
          text += "\\n";
        else if (ch == '\t')
          text += "\\t";
        else if (ch == '\r')
          text += "\\r";
        else if (static_cast<unsigned char>(ch) < 32)
          text += std::format("\\x{:02x}", static_cast<unsigned char>(ch));
        else
          text += ch;
      }
      return text + quote;
    }

    std::string List(
      const Lines& values,
      bool tuple = false
    )
    {
      Lines items;
      for (const auto& value : values)
        items.push_back(Quote(value));
      if (tuple)
        return "(" + Join(items) + (items.size() == 1 ? ",)" : ")");
      return "[" + Join(items) + "]";
    }

    std::expected<void, std::string> CheckGame(
      std::ostream& out,
      const Report& report
    )
    {
      Lines warnings;
      if (report.gameIds.size() > 1)
        warnings.push_back("the dumps come from different FAF games: " + Join(report.gameIds));
      if (report.maps.size() > 1 || report.players.size() > 1) {
        Lines players;
        for (const auto& names : report.players)
          players.push_back(List(names, true));
        warnings.push_back("the dumps differ in map or players: " + List(report.maps) + " / [" + Join(players) + "]");
      }
      for (const auto& message : warnings) {
        if (report.refused)
          return std::unexpected(message + " (--force compares them anyway)");
        out << "warning: " << message << '\n';
      }
      return {};
    }

    std::expected<std::string, std::string> ArmyName(
      const Dump& dump,
      int index
    )
    {
      const auto it = dump.armies.find(index);
      if (it == dump.armies.end())
        return std::to_string(index);
      if (!it->second.player)
        return std::unexpected("a dump is damaged (KeyError: 'player')");
      if (!it->second.name)
        return std::unexpected("a dump is damaged (KeyError: 'army')");
      return std::format("{} {} [{}]", index, *it->second.player, *it->second.name);
    }

    void Header(
      std::ostream& out,
      const std::vector<Change>& changes
    )
    {
      bool found = false;
      for (const auto& change : changes) {
        out << "  " << (change.setting ? "switch " : "") << change.name << ": " << change.left << " | " << change.right;
        switch (change.reason) {
        case Reason::Missing:
          out << " (missing in one dump, not counted)";
          break;
        case Reason::Client:
          out << " (render, UI or thread setting, not counted)";
          break;
        case Reason::Replay:
          out << " (set by the replay runner, not counted)";
          break;
        case Reason::Difference:
          found = true;
          break;
        }
        out << '\n';
      }
      if (!found)
        out << "  no difference\n";
    }

    void Groups(
      std::ostream& out,
      const Hashes& hashes
    )
    {
      out << "  last beat every hash matched: "
          << (hashes.agreed ? std::to_string(*hashes.agreed) : "none in the dumps") << '\n';
      if (!hashes.split) {
        out << "  no beat with differing hashes\n";
        return;
      }
      const auto& groups = hashes.groups;
      std::string shape = std::format("a split into {} groups", groups.size());
      if (groups.size() == 2 && groups.back().names.size() == 1) {
        shape = groups.front().names.size() == 1 ? "the two differ" : "one off, the rest agree";
      }
      out << "  first beat with differing hashes: " << *hashes.split << " (" << shape << ")\n";
      for (const auto& group : groups)
        out << "    " << group.digest << ": " << Join(group.names) << '\n';
    }

    std::string Compact(
      const std::vector<int>& beats
    )
    {
      Lines runs;
      for (std::size_t i = 0; i < beats.size();) {
        const int first = beats[i++];
        while (i < beats.size() && static_cast<long long>(beats[i - 1]) + 1 == beats[i])
          ++i;
        const int last = beats[i - 1];
        runs.push_back(first == last ? std::to_string(first) : std::format("{}-{}", first, last));
      }
      return Join(runs);
    }

    std::expected<std::string, std::string> Subject(
      const Dump& a,
      const Dump& b,
      const Location& where
    )
    {
      if (!where.economy.empty())
        return "army " + where.economy + " (economy)";
      if (where.entity.empty())
        return "no entity or army (sim-wide line)";
      std::string text = "entity " + where.entity;
      unsigned int id = 0;
      std::from_chars(where.entity.data() + 2, where.entity.data() + where.entity.size(), id, 16);
      std::string blueprint = where.blueprint;
      std::optional<int> army;
      for (const auto* dump : {&a, &b}) {
        if (const auto it = dump->state.entities.find(id); it != dump->state.entities.end()) {
          if (blueprint.empty())
            blueprint = it->second.blueprint;
          army = it->second.army;
          break;
        }
      }
      if (!blueprint.empty())
        text += " bp=" + blueprint;
      if (army) {
        const auto name = ArmyName(a, *army);
        if (!name)
          return std::unexpected(name.error());
        return text + " army " + *name;
      }
      const auto source = (id >> 20) & 0xff;
      return text + (source == 0xff ? " army none" : std::format(" army {} (from its id)", source));
    }

    std::string_view FirstLine(
      std::string_view text
    )
    {
      return NextLine(text);
    }

    std::expected<void, std::string> BeatLogs(
      std::ostream& out,
      const Logs& logs,
      const Dump& a,
      const Dump& b,
      int start,
      std::size_t context
    )
    {
      if (logs.common.empty()) {
        out << "  no beat log in both dumps from beat " << start << " on\n";
        return {};
      }
      if (!logs.missing.empty())
        out << "  beats in one dump only (not compared): " << Compact(logs.missing) << '\n';
      out << "  comparing beats " << logs.common.front() << ".." << logs.common.back() << '\n';
      if (!logs.first) {
        out << "  no difference in " << logs.common.size() << " beats\n";
        return {};
      }
      const auto& [beat, index, where, offsetA, offsetB] = *logs.first;
      const auto subject = Subject(a, b, where);
      if (!subject)
        return std::unexpected(subject.error());
      out << "  first difference: beat " << beat << ", line " << index + 1 << "\n  about: " << *subject
          << "\n  field: ";
      if (where.after)
        out << "the running hash after " << Quote(*where.after) << ": a value hashed but not printed in full";
      else
        out << where.field;
      out << "\n\n";
      const auto log = a.logs.at(beat).Text();
      auto prefix = log.substr(0, offsetA);
      for (std::size_t i = 0; i < context && !prefix.empty(); ++i)
        PreviousLine(prefix);
      auto previous = log.substr(prefix.size(), offsetA - prefix.size());
      while (!previous.empty())
        out << "    " << NextLine(previous) << '\n';

      auto left = log.substr(offsetA);
      auto right = b.logs.at(beat).Text().substr(offsetB);
      const auto current = [](std::string_view& text) {
        return text.empty() ? std::string_view("(end of log)") : NextLine(text);
      };
      out << "  A " << current(left) << "\n  B " << current(right) << '\n';
      const auto after = [&](char side, std::string_view lines) {
        if (context == 0 || lines.empty())
          return;
        out << "    -- then on " << side << ":\n";
        for (std::size_t i = 0; i < context && !lines.empty(); ++i)
          out << "    " << NextLine(lines) << '\n';
      };
      after('A', left);
      after('B', right);
      return {};
    }

    auto CountEntities(
      const Snapshot::Keys& keys
    )
    {
      return std::ranges::count_if(keys, [](const auto& key) {
        return key.entity;
      });
    }

    void Only(
      std::ostream& out,
      char side,
      const Snapshot::Keys& keys,
      const Snapshot& snapshot,
      std::size_t limit
    )
    {
      if (keys.empty())
        return;
      Lines headings;
      for (std::size_t i = 0; i < std::min(limit, keys.size()); ++i) {
        headings.emplace_back(Trim(FirstLine(snapshot.At(keys[i]).text)));
      }
      out << "  in " << side << " only: " << Join(headings, "; ") << '\n';
    }

    void State(
      std::ostream& out,
      const States& states,
      const Snapshot& a,
      const Snapshot& b,
      std::size_t limit
    )
    {
      if (a.order.empty() && b.order.empty()) {
        out << "  no state.txt in the dumps\n";
        return;
      }
      if (states.headingsDiffer) {
        const auto heading = [](const Snapshot& s) {
          return s.heading ? "[" + Quote(*s.heading) + "]" : "[]";
        };
        out << "  snapshots taken at different beats: " << heading(a) << " | " << heading(b) << '\n';
      }
      out << "  entities: " << a.entities.size() << " in A, " << b.entities.size() << " in B; "
          << CountEntities(states.changed) << " differ, " << CountEntities(states.leftOnly) << " in A only, "
          << CountEntities(states.rightOnly) << " in B only\n";
      Lines armies;
      for (const auto& key : states.changed) {
        if (!key.entity)
          armies.push_back(a.armyNames.at(key.id));
      }
      if (!armies.empty())
        out << "  armies that differ: " << Join(armies) << '\n';
      Only(out, 'A', states.leftOnly, a, limit);
      Only(out, 'B', states.rightOnly, b, limit);
      for (std::size_t i = 0; i < std::min(limit, states.changed.size()); ++i) {
        const auto key = states.changed[i];
        const auto& left = a.At(key);
        const auto& right = key.entity ? b.entities.at(key.id) : b.armies.at(a.armyNames.at(key.id));
        const auto first = FirstStateDifference(left, right);
        if (!first)
          continue;
        if (key.entity)
          out << "  " << left.text.substr(0, 10) << ' ' << Trim(FirstLine(left.text).substr(10));
        else
          out << "  " << a.armyNames.at(key.id) << ' ';
        out << "\n    A " << Trim(first->left.value_or("(none)")) << "\n    B " << Trim(first->right.value_or("(none)"))
            << '\n';
      }
      if (states.changed.size() > limit)
        out << "  ... " << states.changed.size() - limit << " more\n";
    }
  } // namespace

  Sections Text::Render(
    const Dump& a,
    const Dump& b,
    const Pair& pair,
    int start,
    Options options
  ) const
  {
    std::ostringstream logs;
    std::ostringstream state;
    const auto status = BeatLogs(logs, pair.logs, a, b, start, static_cast<std::size_t>(std::max(options.context, 0)));
    if (status)
      State(state, pair.states, a.state, b.state, static_cast<std::size_t>(std::max(options.states, 0)));
    return {std::move(logs).str(), std::move(state).str(), status ? std::string{} : status.error()};
  }

  std::expected<void, std::string> Text::Write(
    std::span<const Dump> dumps,
    const Report& report,
    Options options,
    std::span<const Sections> ready
  ) const
  {
    if (const auto result = CheckGame(out_, report); !result)
      return result;
    out_ << "Dumps (A is the first; every other is B against it):\n";
    for (const auto& dump : dumps) {
      std::string who = "observer";
      if (dump.localArmy >= 0) {
        const auto name = ArmyName(dump, dump.localArmy);
        if (!name)
          return std::unexpected(name.error());
        who = *name;
      }
      out_ << "  " << dump.label << ": " << dump.identity << ", " << who << ", "
           << (dump.replay ? "replay run" : "live game") << ", dump at beat " << dump.dumpBeat << ", first mismatch "
           << dump.firstMismatch << '\n';
    }
    const auto label = [&](std::size_t index) {
      if (dumps.size() > 2)
        out_ << " " << dumps[index].label << ":\n";
    };
    out_ << "\n== 1. Header\n";
    for (std::size_t i = 1; i < dumps.size(); ++i) {
      label(i);
      Header(out_, report.pairs[i - 1].header);
    }
    out_ << "\n== 2. Hashes\n";
    if (!report.hashes.error.empty())
      return std::unexpected("a dump is damaged (" + report.hashes.error + ")");
    Groups(out_, report.hashes);
    out_ << "\n== 3. Beat logs\n";
    for (std::size_t i = 1; i < dumps.size(); ++i) {
      label(i);
      if (!ready.empty()) {
        const auto& section = ready[i - 1];
        out_ << section.logs;
        if (!section.error.empty())
          return std::unexpected(section.error);
        continue;
      }
      const auto result = BeatLogs(
        out_,
        report.pairs[i - 1].logs,
        dumps.front(),
        dumps[i],
        report.hashes.agreed.value_or(0),
        static_cast<std::size_t>(std::max(options.context, 0))
      );
      if (!result)
        return result;
    }
    out_ << "\n== 4. State snapshot\n";
    for (std::size_t i = 1; i < dumps.size(); ++i) {
      label(i);
      if (!ready.empty()) {
        out_ << ready[i - 1].state;
        continue;
      }
      State(
        out_,
        report.pairs[i - 1].states,
        dumps.front().state,
        dumps[i].state,
        static_cast<std::size_t>(std::max(options.states, 0))
      );
    }
    out_ << "\nResult: " << (report.different ? "the dumps differ" : "no difference between the dumps") << '\n';
    return {};
  }
} // namespace scfa::desync
