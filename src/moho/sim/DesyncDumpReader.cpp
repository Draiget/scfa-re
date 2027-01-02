// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "moho/sim/DesyncDumpReader.h"

#include <algorithm>
#include <charconv>
#include <format>
#include <locale>
#include <stdexcept>
#include <string_view>
#include <utility>

#include "moho/sim/DesyncDumpArchive.h"
#include "moho/sim/DesyncDumpLine.h"
#include "online/Json.h"

namespace scfa::desync
{
  namespace
  {
    using Json = online::JsonNode;
    using Kind = Json::Kind;

    std::optional<int> Integer(
      std::string_view text
    )
    {
      if (text.starts_with('+'))
        text.remove_prefix(1);
      if (text.empty())
        return {};
      int value = 0;
      const auto end = text.data() + text.size();
      const auto [ptr, ec] = std::from_chars(text.data(), end, value);
      if (ec != std::errc{} || ptr != end)
        return {};
      return value;
    }

    const Json& Member(
      const Json& object,
      const std::string& name
    )
    {
      static const Json missing;
      const auto* value = object.Get(name);
      return value ? *value : missing;
    }

    std::string Value(
      const Json& value
    )
    {
      switch (value.kind) {
      case Kind::Null:
        return "None";
      case Kind::Bool:
        return value.boolean ? "True" : "False";
      case Kind::String:
      case Kind::Number:
        return value.text;
      default:
        return online::ToJson(value);
      }
    }

    bool Set(
      const Json& value
    )
    {
      switch (value.kind) {
      case Kind::Bool:
        return value.boolean;
      case Kind::Number:
        return value.number != 0;
      case Kind::String:
        return !value.text.empty();
      default:
        return !value.items.empty() || !value.members.empty();
      }
    }

    // Keep the recorder's spelling for the header, and a separate, case-insensitive map path for the game check.
    // Use the system's Unicode tables without changing the game's process-wide locale.
    const std::locale& TextLocale()
    {
      static const auto locale = [] {
        for (const auto* name : {"C.UTF-8", "en_US.UTF-8", ".UTF-8"}) {
          try {
            return std::locale(name);
          } catch (const std::runtime_error&) {
            // Locale names differ between the C libraries on our three desktop systems.
          }
        }
        return std::locale::classic();
      }();
      return locale;
    }

    using Utf8 = std::codecvt<wchar_t, char, std::mbstate_t>;

    std::wstring Wide(
      const std::string& text
    )
    {
      std::wstring result(text.size(), L'\0');
      const auto& codec = std::use_facet<Utf8>(TextLocale());
      std::mbstate_t state{};
      const char* next = nullptr;
      wchar_t* end = nullptr;
      if (
        codec.in(
          state, text.data(), text.data() + text.size(), next, result.data(), result.data() + result.size(), end
        ) != Utf8::ok
      )
        return {};
      result.resize(static_cast<std::size_t>(end - result.data()));
      return result;
    }

    std::string MapKey(
      std::string text
    )
    {
      auto wide = Wide(text);
      if (wide.empty())
        return text;
      const auto& locale = TextLocale();
      std::use_facet<std::ctype<wchar_t>>(locale).tolower(wide.data(), wide.data() + wide.size());
      const auto& codec = std::use_facet<Utf8>(locale);
      std::mbstate_t state{};
      const wchar_t* next = nullptr;
      char* end = nullptr;
      std::string result(4 * wide.size(), '\0');
      if (
        codec.out(
          state, wide.data(), wide.data() + wide.size(), next, result.data(), result.data() + result.size(), end
        ) != Utf8::ok
      )
        return text;
      result.resize(static_cast<std::size_t>(end - result.data()));
      return result;
    }

    // The original report prints JSON strings as ASCII, including UTF-16 surrogate pairs.
    std::string HeaderValue(
      const Json& value
    )
    {
      auto text = online::ToJson(value);
      if (std::ranges::none_of(text, [](unsigned char ch) {
        return ch > 127;
      }))
        return text;
      const auto wide = Wide(text);
      if (wide.empty())
        return text;
      text.clear();
      for (const auto ch : wide) {
        const auto code = static_cast<unsigned int>(ch);
        if (code < 128)
          text += static_cast<char>(code);
        else if (code < 0x10000)
          text += std::format("\\u{:04x}", code);
        else {
          const auto pair = code - 0x10000;
          text += std::format("\\u{:04x}\\u{:04x}", 0xd800 + (pair >> 10), 0xdc00 + (pair & 1023));
        }
      }
      return text;
    }

    // The receiver quotes one character, even when the rest of the input is malformed.
    std::string QuotedCharacter(
      std::string_view tail
    )
    {
      const auto byte = static_cast<unsigned char>(tail.front());
      switch (byte) {
      case '\'':
        return "\\'";
      case '\\':
        return "\\\\";
      case '\a':
        return "\\a";
      case '\b':
        return "\\b";
      case '\v':
        return "\\v";
      case '\f':
        return "\\f";
      default:
        break;
      }
      if (byte >= 32 && byte < 127)
        return std::string(1, tail.front());
      if (byte >= 0xc2 && byte <= 0xf4) {
        const std::size_t length = byte < 0xe0 ? 2 : byte < 0xf0 ? 3 : 4;
        const std::string character(tail.substr(0, length));
        const auto wide = Wide(character);
        if (!wide.empty()) {
          const auto& category = std::use_facet<std::ctype<wchar_t>>(TextLocale());
          if (
            wide.size() == 1 &&
            (!category.is(std::ctype_base::print, wide[0]) || category.is(std::ctype_base::space, wide[0]))
          )
            return std::format("\\u{:04x}", static_cast<unsigned int>(wide[0]));
          return character;
        }
      }
      return std::format("\\x{:02x}", byte);
    }

    // Match the dump receiver's diagnostics without changing errors shown by other users of the engine reader.
    std::string HeaderError(
      std::string_view text,
      const online::JsonErrorLocation& failure,
      const std::string& message
    )
    {
      using Context = online::JsonErrorLocation::Context;
      if (failure.offset == text.size())
        return text.find_first_not_of(" \n\r\t") == text.npos ? "EOF" : "unexpected EOF";
      std::string_view where;
      switch (failure.context) {
      case Context::AfterDocument:
        return "extra data after the JSON value";
      case Context::AfterElement:
        where = "after array element";
        break;
      case Context::AfterMember:
        where = "after object key:value pair";
        break;
      case Context::AfterKey:
        where = "after object key";
        break;
      case Context::ObjectKey:
        where = "looking for beginning of object key string";
        break;
      case Context::Value:
        where = "looking for beginning of value";
        break;
      case Context::Other:
        return message;
      }
      return std::format("invalid character '{}' {}", QuotedCharacter(text.substr(failure.offset)), where);
    }

    std::optional<std::string> Header(
      Dump& dump,
      const Json& header
    )
    {
      const auto& game = Member(header, "game");
      const auto& desync = Member(header, "desync");
      dump.identity = Value(Member(Member(header, "build"), "identity"));
      dump.dumpBeat = Value(Member(desync, "dump_beat"));
      dump.firstMismatch = Value(Member(desync, "first_mismatched_beat"));
      if (const auto& id = Member(game, "faf_game_id"); Set(id))
        dump.gameId = Value(id);
      dump.map = MapKey(game.String("map"));
      dump.replay = Set(Member(game, "replay"));
      dump.localArmy = Integer(header.String("local_army")).value_or(-1);
      for (const auto* group : {"build", "game", "settings"}) {
        for (const auto& [name, value] : Member(header, group).members) {
          if (value.kind == Kind::Null || name == "switches")
            continue;
          Field field{HeaderValue(value), std::nullopt};
          if (value.kind == Kind::Number)
            field.number = value.number;
          if (value.kind == Kind::Bool)
            field.number = value.boolean ? 1 : 0;
          dump.fields[std::string(group) + "." + name] = std::move(field);
        }
      }
      for (const auto& line : SplitLines(Member(header, "settings").String("switches"))) {
        const auto at = line.find('=');
        if (at != line.npos)
          dump.switches[line.substr(0, at)] = line.substr(at + 1);
      }
      for (const auto* section : {"armies", "command_sources"}) {
        for (const auto& item : Member(header, section).items) {
          const auto index = Integer(item.String("index"));
          if (!index || Member(item, "index").kind != Kind::Number)
            return "KeyError: 'index'";
          if (std::string_view(section) == "armies") {
            Army& army = dump.armies[*index];
            if (const auto* player = item.Get("player"))
              army.player = Value(*player);
            if (const auto* name = item.Get("army"))
              army.name = Value(*name);
          } else {
            dump.sources[*index] = Value(Member(item, "name"));
          }
        }
      }
      return {};
    }

    // Quoted player names can contain a comma or a doubled quote. Older recorders also left bare quotes in names.
    Lines Columns(
      std::string_view line
    )
    {
      Lines columns(1);
      bool quoted = false;
      for (std::size_t i = 0; i < line.size(); ++i) {
        if (!quoted && line[i] == ',') {
          columns.emplace_back();
        } else if (line[i] == '"' && !quoted && columns.back().empty()) {
          quoted = true;
        } else if (quoted && line[i] == '"' && (i + 1 == line.size() || line[i + 1] == ',')) {
          quoted = false;
        } else {
          if (quoted && line.substr(i).starts_with("\"\""))
            ++i;
          columns.back() += line[i];
        }
      }
      return columns;
    }

    std::optional<std::string_view> BeatNumber(
      std::string_view name
    )
    {
      constexpr std::string_view prefix = "beats/beat";
      constexpr std::string_view suffix = ".log";
      if (!name.starts_with(prefix) || !name.ends_with(suffix))
        return {};
      return name.substr(prefix.size(), name.size() - prefix.size() - suffix.size());
    }

    std::string ReadHashes(
      Dump& dump,
      std::string_view text
    )
    {
      std::map<std::string, std::size_t> indices;
      for (const auto& line : SplitLines(text)) {
        if (line.empty())
          continue;
        const auto row = Columns(line);
        if (indices.empty()) {
          for (std::size_t i = 0; i < row.size(); ++i)
            indices.emplace(row[i], i);
          for (const auto* name : {"beat", "source", "name", "reported", "ours"}) {
            if (!indices.contains(name))
              return std::string("KeyError: '") + name + "'";
          }
          continue;
        }
        const auto field = [&](const std::string& name) {
          const auto i = indices.at(name);
          return i < row.size() ? row[i] : std::string();
        };
        const auto raw = field("beat");
        const auto from = raw.find_first_not_of(" \t");
        const auto beat = from == raw.npos
          ? std::nullopt
          : Integer(std::string_view(raw).substr(from, raw.find_last_not_of(" \t") - from + 1));
        if (!beat)
          return "ValueError: invalid literal for int() with base 10: '" + raw + "'";
        const auto name = field("name");
        dump.hashes.push_back(
          {*beat, name.empty() ? "source " + field("source") : name, field("reported"), field("ours")}
        );
      }
      return {};
    }

    void State(
      Snapshot& state,
      std::shared_ptr<const SharedBytes> storage
    )
    {
      state.storage = std::move(storage);
      std::string_view bytes = state.storage->Get();
      enum class Part
      {
        Head,
        Armies,
        Entities
      };
      Part part = Part::Head;
      // Start a run at its header and trim it at the next header. The final run ends at EOF.
      std::string_view* run = nullptr;
      const auto finish = [&](std::string_view next) {
        if (run)
          run->remove_suffix(next.size());
        run = nullptr;
      };
      const auto begin = [&](Block& block, std::string_view from) {
        finish(from);
        run = block.text.empty() ? &block.text : &block.repeated.emplace_back();
        *run = from;
      };
      while (!bytes.empty()) {
        const auto from = bytes;
        const auto view = NextLine(bytes);
        if (view == "Armies" || view == "Entities") {
          part = view == "Armies" ? Part::Armies : Part::Entities;
          finish(from);
          continue;
        }
        if (part == Part::Armies && view.starts_with("  ")) {
          const auto at = view.find_first_not_of("0123456789", 2);
          if (at != view.npos && at > 2 && view.substr(at).starts_with(" \""))
            begin(state.ArmyBlock("army " + std::string(view.substr(2, at - 2))), from);
        }
        if (
          part == Part::Entities && view.starts_with("0x") && view.size() >= 14 &&
          view.substr(2, 8).find_first_not_of("0123456789abcdef") == view.npos && view.substr(10).starts_with(" bp=")
        ) {
          const auto end = view.find(' ', 14);
          if (end != view.npos && view.substr(end).starts_with(" army=")) {
            const auto rest = view.substr(end + 6);
            if (const auto index = Integer(rest.substr(0, rest.find(' ')))) {
              std::uint32_t id = 0;
              std::from_chars(view.data() + 2, view.data() + 10, id, 16);
              auto& block = state.Entity(id);
              begin(block, from);
              if (!block.army) {
                block.blueprint = view.substr(14, end - 14);
                block.army = index;
              }
            }
          }
        }
        if (!run && !state.heading)
          state.heading = view;
      }
    }
  } // namespace

  std::expected<Dump, std::string> DumpReader::Read(
    const std::string& path,
    const std::string& bytes,
    DumpRead mode
  )
  {
    const auto invalid = [&](const std::string& why) {
      return std::unexpected(path + ": not a desync dump (" + why + ")");
    };
    Dump dump;
    // DesyncDump writes hashes before logs. A later hash makes an earlier log a candidate for deferral.
    // Only Compare can determine the agreed beat across all players. This hint never removes a log.
    std::shared_ptr<const SharedBytes> parsed;
    int lastHash = 0;
    const auto readHashes = [&](const Entries& files) {
      const auto found = files.find("hashes.csv");
      if (found == files.end() || found->second == parsed)
        return;
      parsed = found->second;
      dump.hashes.clear();
      dump.hashError = ReadHashes(dump, parsed->Get());
      lastHash = 0;
      if (!dump.hashError.empty())
        return;
      // A mismatch can end the search window even if more hashes follow in the same file.
      const auto split = std::ranges::find_if(dump.hashes, [](const Hash& hash) {
        return hash.reported != hash.ours;
      });
      for (const auto& hash : dump.hashes) {
        if (split == dump.hashes.end() || hash.beat < split->beat)
          lastHash = std::max(lastHash, hash.beat);
      }
    };
    auto entries = ReadArchive(
      path,
      bytes,
      batch_,
      mode == DumpRead::Metadata,
      dump.inputBytes,
      [&](std::string_view name, const Entries& seen) {
      const auto number = BeatNumber(name);
      if (!number)
        return false;
      readHashes(seen);
      return Integer(*number).value_or(lastHash) < lastHash;
    }
    );
    if (!entries)
      return invalid(entries.error());
    dump.inputBytes += bytes.size();
    auto& files = *entries;
    if (!files.contains("header.json"))
      return invalid("'header.json'");
    const auto& text = files.at("header.json")->Get();
    if (text.size() > 4 * 1024 * 1024)
      return invalid("header.json exceeds 4 MiB");
    online::JsonErrorLocation failure;
    auto header = online::ParseJsonWithLocation(text, failure);
    if (!header)
      return invalid(HeaderError(text, failure, header.error()));
    if (header->kind != Kind::Object)
      return invalid("header.json is not an object");
    const auto& format = Member(*header, "format");
    if (format.kind != Kind::Number || format.number != 1) {
      return std::unexpected(
        path + ": unknown dump format " + (format.kind == Kind::String ? "'" + format.text + "'" : Value(format))
      );
    }
    dump.label = path.substr(path.find_last_of("/\\") + 1);
    if (auto error = Header(dump, *header))
      return std::unexpected("a dump is damaged (" + *error + ")");
    readHashes(files);
    if (auto it = files.find("state.txt"); it != files.end())
      State(dump.state, std::move(it->second));
    for (auto& [name, data] : files) {
      const auto number = BeatNumber(name);
      if (!number)
        continue;
      const auto beat = Integer(*number);
      if (!beat)
        return std::unexpected("a dump is damaged (ValueError: beat log name '" + name + "')");
      dump.logs.insert_or_assign(*beat, BeatLog(std::move(data)));
    }
    return dump;
  }
} // namespace scfa::desync
