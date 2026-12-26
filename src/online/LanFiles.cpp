// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "online/LanFiles.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <optional>
#include <set>
#include <system_error>
#include <utility>

#include "online/Json.h"
#include "online/Url.h"
#include "platform/Http.h"

namespace scfa::online
{
  namespace
  {
    /** The most that an answer to prepare-download may hold: a line for each of a few files. */
    constexpr std::size_t kMostAnswer = 1024 * 1024;
    /** How long that answer may take from its first byte to its last. */
    constexpr std::chrono::seconds kAnswerTime{10};

    std::string Lower(
      const std::string_view text
    )
    {
      std::string lower(text);
      for (char& c : lower) {
        c = c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
      }
      return lower;
    }

    std::optional<std::array<int, 4>> Parts(
      const std::string_view address
    )
    {
      std::array<int, 4> parts{};
      const char* at = address.data();
      const char* const end = at + address.size();
      for (std::size_t i = 0; i < parts.size(); ++i) {
        const auto [next, error] = std::from_chars(at, end, parts[i]);
        if (error != std::errc() || next == at || parts[i] < 0 || parts[i] > 255) {
          return std::nullopt;
        }
        at = next;
        if (i < 3) {
          if (at == end || *at != '.') {
            return std::nullopt;
          }
          ++at;
        }
      }
      return at == end ? std::optional(parts) : std::nullopt;
    }

    /** A name one file or folder may have on every system: Windows reads some as a device or drops their end. */
    bool SafePart(
      const std::string_view part
    )
    {
      if (part.empty() || part.front() == '.' || part.back() == '.' || part.back() == ' ') {
        return false;
      }
      if (std::ranges::any_of(part, [](const char c) {
        return static_cast<unsigned char>(c) < 0x20 ||
          std::string_view("<>:\"/\\|?*").find(c) != std::string_view::npos;
      })) {
        return false;
      }
      // A device on Windows, whatever follows its name after spaces and a dot.
      std::string stem = Lower(part.substr(0, part.find('.')));
      stem.erase(stem.find_last_not_of(' ') + 1);
      constexpr std::string_view kDevices[] = {"con", "prn", "aux", "nul", "conin$", "conout$"};
      if (std::ranges::find(kDevices, stem) != std::ranges::end(kDevices)) {
        return false;
      }
      if (!stem.starts_with("com") && !stem.starts_with("lpt")) {
        return true;
      }
      const std::string_view number = std::string_view(stem).substr(3);
      // The digits, and the small ones above the line, of which Windows takes 1 to 3.
      return !(number.size() == 1 && number[0] >= '0' && number[0] <= '9') && number != "\xC2\xB9" &&
        number != "\xC2\xB2" && number != "\xC2\xB3";
    }

    /** Reads a script of plain assignments with the tokens the game's own reader has (lua/LuaParser.cpp, luaX_lex). */
    class PlainLua
    {
    public:
      explicit PlainLua(
        const std::string_view text
      )
        : mText(text)
      {}

      /** What a value is, as far as it matters here: `text` for a text without an escape. */
      struct Value
      {
        bool isFalse = false; ///< nil or false
        std::optional<std::string> text;
      };

      /** The next `name = value`; nothing at the end, or once something else stands there (Failed). */
      std::optional<std::pair<std::string, Value>> Next()
      {
        Skip();
        if (mFailed || mAt == mText.size()) {
          return std::nullopt;
        }
        std::string name = Name();
        Skip();
        if (name.empty() || !Take('=')) {
          mFailed = true;
          return std::nullopt;
        }
        Value value = Read(0);
        Skip();
        Take(';'); // one ends an assignment; more, or one before the first, is an error in Lua 5.0
        return mFailed ? std::nullopt : std::optional(std::pair(std::move(name), std::move(value)));
      }

      [[nodiscard]] bool Failed() const
      {
        return mFailed;
      }

    private:
      [[nodiscard]] char At(
        const std::size_t ahead = 0
      ) const
      {
        return mAt + ahead < mText.size() ? mText[mAt + ahead] : '\0';
      }

      bool Take(
        const char c
      )
      {
        if (mAt < mText.size() && mText[mAt] == c) {
          ++mAt;
          return true;
        }
        return false;
      }

      static bool IsDigit(
        const char c
      )
      {
        return c >= '0' && c <= '9';
      }

      static bool IsLetter(
        const char c
      )
      {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
      }

      std::string Name()
      {
        const std::size_t from = mAt;
        while (IsLetter(At()) || (mAt > from && IsDigit(At()))) {
          ++mAt;
        }
        return std::string(mText.substr(from, mAt - from));
      }

      /** Spaces, a byte-order mark, and comments: from # or -- to the line's end, and --[[ ]]. */
      void Skip()
      {
        while (mAt < mText.size() && !mFailed) {
          if (std::string_view(" \t\n\v\f\r").find(At()) != std::string_view::npos) {
            ++mAt;
          } else if (mText.substr(mAt).starts_with("\xEF\xBB\xBF")) {
            mAt += 3;
          } else if (mText.substr(mAt).starts_with("--[[")) {
            mAt += 4;
            Long();
          } else if (At() == '#' || mText.substr(mAt).starts_with("--")) {
            mAt = std::min(mText.find('\n', mAt), mText.size());
          } else {
            return;
          }
        }
      }

      /** The rest of a [[text]] after its brackets; brackets within it count, as in Lua 5.0. */
      std::string Long()
      {
        const std::size_t from = mAt;
        for (int open = 1; mAt < mText.size();) {
          const std::string_view two = mText.substr(mAt, 2);
          mAt += two == "[[" || two == "]]" ? 2 : 1;
          open += two == "[[" ? 1 : two == "]]" ? -1 : 0;
          if (open == 0) {
            return std::string(mText.substr(from, mAt - 2 - from));
          }
        }
        mFailed = true;
        return {};
      }

      Value Quoted()
      {
        const char quote = mText[mAt++];
        const std::size_t from = mAt;
        bool escaped = false;
        for (; mAt < mText.size() && At() != '\n'; ++mAt) {
          if (At() == quote) {
            const std::string_view text = mText.substr(from, mAt++ - from);
            return {.text = escaped ? std::nullopt : std::optional(std::string(text))};
          }
          if (At() == '\\') {
            escaped = true;
            ++mAt;
          }
        }
        mFailed = true;
        return {};
      }

      std::size_t Digits()
      {
        const std::size_t from = mAt;
        while (IsDigit(At())) {
          ++mAt;
        }
        return mAt - from;
      }

      /**
       * Digits, a point, an exponent, and then something that no reader takes for more of the number: the game's has
       * 0x and after it any one character, so that 0x0ui_only is the number 0 and the name ui_only there.
       */
      void Number()
      {
        std::size_t digits = Digits();
        digits += Take('.') ? Digits() : 0;
        mFailed = digits == 0;
        if (At() == 'e' || At() == 'E') {
          mAt += At(1) == '+' || At(1) == '-' ? 2 : 1;
          mFailed = Digits() == 0 || mFailed;
        }
        mFailed =
          mFailed || (mAt < mText.size() && std::string_view(" \t\n\v\f\r,;]}-#").find(At()) == std::string_view::npos);
      }

      void Table(
        const int depth
      )
      {
        for (Skip(); !mFailed && !Take('}'); Skip()) {
          const std::size_t from = mAt;
          if (Take('[')) {
            if (At() == '[') {
              mAt = from; // a [[text]] of the list, no key
            } else {
              Read(depth);
              Skip();
              mFailed = mFailed || !Take(']');
              Skip();
              mFailed = mFailed || !Take('=');
            }
          } else if (!Name().empty()) {
            Skip();
            if (!Take('=')) {
              mAt = from; // a value: true, false or nil
            }
          }
          Read(depth);
          Skip();
          mFailed = mFailed || (!Take(',') && !Take(';') && At() != '}');
        }
      }

      Value Read(
        const int depth
      )
      {
        Skip();
        if (mFailed || depth > 20) {
          mFailed = true;
        } else if (At() == '"' || At() == '\'') {
          return Quoted();
        } else if (mText.substr(mAt).starts_with("[[")) {
          mAt += 2;
          const std::string text = Long();
          return {.text = text.starts_with('\n') ? text.substr(1) : text};
        } else if (Take('{')) {
          Table(depth + 1);
        } else if (IsLetter(At())) {
          const std::string word = Name();
          mFailed = word != "true" && word != "false" && word != "nil";
          Value value;
          value.isFalse = word != "true";
          return value;
        } else {
          if (Take('-')) {
            Skip();
          }
          Number();
        }
        return {};
      }

      std::string_view mText;
      std::size_t mAt = 0;
      bool mFailed = false;
    };
  } // namespace

  bool OnLocalNetwork(
    const std::string_view address
  )
  {
    const auto parts = Parts(address);
    if (!parts) {
      return false;
    }
    const int first = (*parts)[0];
    const int second = (*parts)[1];
    return first == 10 || first == 127 || (first == 172 && second >= 16 && second <= 31) ||
      (first == 192 && second == 168) || (first == 169 && second == 254);
  }

  bool LanFileKind(
    const std::string_view name
  )
  {
    constexpr std::string_view kKinds[] = {".lua", ".scmap", ".bp",  ".dds", ".png", ".jpg", ".jpeg",
                                           ".tga", ".bmp",   ".txt", ".md",  ".scm", ".sca", ".xwb",
                                           ".xsb", ".xgs",   ".fx",  ".sfd", ".ttf", ".csv", ".json"};
    const std::string lower = Lower(name.substr(name.find_last_of('/') + 1));
    return std::ranges::any_of(kKinds, [&lower](const std::string_view kind) {
      return lower.size() > kind.size() && lower.ends_with(kind);
    });
  }

  std::expected<std::string, std::string> CheckLanFiles(
    const std::vector<ZipEntry>& entries,
    const LanKind kind,
    const std::string& folder
  )
  {
    if (entries.empty()) {
      return std::unexpected(std::string("there are no files in it"));
    }
    if (entries.size() > kLanMostFiles) {
      return std::unexpected("it has more than " + std::to_string(kLanMostFiles) + " files and folders");
    }
    std::string root;
    std::set<std::string> names; // the files, and every folder that one is in
    std::uint64_t total = 0;
    bool whole = false;
    for (const ZipEntry& entry : entries) {
      if (entry.name.size() > kLanMostPath) {
        return std::unexpected("the name of " + entry.name.substr(0, kLanMostPath) + "... is too long");
      }
      const bool isFolder = entry.name.ends_with("/");
      const std::string name = Lower(entry.name);
      const std::string_view path = std::string_view(entry.name).substr(0, entry.name.size() - (isFolder ? 1 : 0));
      std::size_t depth = 0;
      for (std::size_t from = 0, to = std::string_view::npos; to != path.size(); from = to + 1, ++depth) {
        to = std::min(path.find('/', from), path.size());
        const std::string_view part = path.substr(from, to - from);
        if (!SafePart(part)) {
          return std::unexpected("the name of " + entry.name + " isn't taken over the network");
        }
        if (depth == 0 && root.empty()) {
          root = part;
        } else if (depth == 0 && part != root) {
          return std::unexpected("it has more than one folder (" + root + ", " + std::string(part) + ")");
        }
        if (!names.insert(name.substr(0, to)).second && !isFolder && to == path.size()) {
          return std::unexpected("it has " + entry.name + " twice");
        }
        if (names.size() > kLanMostFiles) {
          return std::unexpected("it has more than " + std::to_string(kLanMostFiles) + " files and folders");
        }
      }
      if (isFolder) {
        continue;
      }
      if (depth < 2) {
        return std::unexpected(entry.name + " is outside its folder");
      }
      if (!LanFileKind(entry.name)) {
        return std::unexpected(entry.name + " is of a kind that isn't taken over the network");
      }
      // At a script's start, or after a first line that is a comment (#); source has no such byte anywhere.
      if (
        name.ends_with(".lua") || name.ends_with(".bp") ? entry.data.contains('\x1B') : entry.data.starts_with('\x1B')
      ) {
        return std::unexpected(entry.name + " is compiled Lua, which isn't taken over the network");
      }
      total += entry.data.size();
      if (total > kLanMostBytes) {
        return std::unexpected("it is larger than " + std::to_string(kLanMostBytes >> 20) + " MB");
      }
      const bool here =
        kind == LanKind::Map ? depth == 2 && name.ends_with("_scenario.lua") : name == Lower(root) + "/mod_info.lua";
      if (kind == LanKind::Mod && !here && name.ends_with("mod_info.lua")) {
        return std::unexpected(entry.name + " would be a second mod in it");
      }
      whole = whole || here;
    }
    if (kind == LanKind::Map && Lower(root) != Lower(folder)) {
      return std::unexpected("it is another map (" + root + ")");
    }
    if (!whole) {
      return std::unexpected(root + (kind == LanKind::Map ? " has no scenario" : " has no mod_info.lua"));
    }
    return root;
  }

  std::expected<LanModInfo, std::string> ReadModInfo(
    const std::string_view text
  )
  {
    if (text.size() > kLanMostModInfo) {
      return std::unexpected("its mod_info.lua is larger than " + std::to_string(kLanMostModInfo >> 10) + " KB");
    }
    LanModInfo info;
    PlainLua script(text);
    while (auto line = script.Next()) {
      auto& [name, value] = *line;
      if (name == "uid") {
        info.uid = value.text.value_or("");
      } else if (name == "name") {
        info.name = value.text.value_or("");
      } else if (name == "ui_only") {
        info.uiOnly = !value.isFalse;
      }
    }
    if (script.Failed()) {
      return std::unexpected(std::string("its mod_info.lua holds more than plain values"));
    }
    if (info.uid.empty() || info.name.empty()) {
      return std::unexpected(std::string("its mod_info.lua has no plain uid and name"));
    }
    return info;
  }

  std::uint32_t LanKib(
    const std::uint64_t bytes
  )
  {
    return static_cast<std::uint32_t>(std::min(bytes, 2 * kLanMostBytes) / 1024 + (bytes % 1024 != 0 ? 1 : 0));
  }

  std::uint64_t LanBytes(
    const double kib
  )
  {
    constexpr double kMost = static_cast<double>(kLanMostBytes / 1024);
    return kib >= 1.0 && kib <= kMost ? static_cast<std::uint64_t>(kib) * 1024 : 0;
  }

  std::expected<LanContent, std::string> OpenLanArchive(
    const std::string& zip,
    const LanWanted& wanted,
    const std::atomic<bool>* const stop
  )
  {
    auto entries = ReadZip(zip, wanted.most, stop);
    if (!entries) {
      return std::unexpected(entries.error());
    }
    const bool map = wanted.kind == LanKind::Map;
    auto root = CheckLanFiles(*entries, wanted.kind, map ? wanted.name : std::string());
    if (!root) {
      return std::unexpected(root.error());
    }
    std::string modInfo;
    if (!map) {
      const auto file = std::ranges::find_if(*entries, [&root](const ZipEntry& entry) {
        return Lower(entry.name) == Lower(*root) + "/mod_info.lua";
      });
      const auto info = ReadModInfo(file->data); // CheckLanFiles has found it
      if (!info) {
        return std::unexpected(info.error());
      }
      if (info->uid != wanted.name || info->name.substr(0, kLanNameBytes) != wanted.title) {
        return std::unexpected("it is another mod than the host said (" + info->name + ", " + info->uid + ")");
      }
      if (info->uiOnly) {
        return std::unexpected(std::string("it is a UI mod, which nobody needs from the host"));
      }
      modInfo = file->data;
    }
    return LanContent{std::move(*root), std::move(*entries), std::move(modInfo)};
  }

  std::expected<LanFile, std::string> AskForLanFile(
    const std::string& address,
    const std::uint16_t port,
    const std::string& key,
    const std::string& name,
    const std::atomic<bool>* const stop
  )
  {
    const std::string base = "http://" + address + ":" + std::to_string(port) + "/api/localsend/v2/";
    platform::http::Call call;
    call.method = "POST";
    call.url = base + "prepare-download?pin=" + UrlEncode(key);
    call.idleTimeoutMs = static_cast<int>(std::chrono::milliseconds(kAnswerTime).count());
    call.followRedirects = false;
    call.direct = true;
    platform::http::Stream stream;
    const auto status = stream.Open(call);
    if (!status) {
      return std::unexpected("the host's computer can't be reached: " + status.error());
    }
    if (*status != 200) {
      return std::unexpected("the host's computer answered HTTP " + std::to_string(*status));
    }
    std::string body;
    const auto until = std::chrono::steady_clock::now() + kAnswerTime;
    for (;;) {
      if ((stop != nullptr && stop->load()) || std::chrono::steady_clock::now() > until) {
        return std::unexpected(std::string("the host's answer took too long"));
      }
      const auto piece = stream.Read();
      if (!piece) {
        return std::unexpected("the host's answer broke off: " + piece.error());
      }
      if (piece->empty()) {
        break;
      }
      body += *piece;
      if (body.size() > kMostAnswer) {
        return std::unexpected(std::string("the host's answer is too long"));
      }
    }
    const auto answer = ParseJson(body);
    const JsonNode* const files = answer ? answer->Get("files") : nullptr;
    const std::string session = answer ? answer->String("sessionId") : std::string();
    if (files == nullptr || files->kind != JsonNode::Kind::Object || session.empty()) {
      return std::unexpected(std::string("the host's answer isn't a list of files"));
    }
    for (const auto& [id, file] : files->members) {
      if (file.String("fileName") != name) {
        continue;
      }
      const double size = file.Number("size", -1.0);
      if (!(size > 0.0) || size > static_cast<double>(kLanMostBytes)) {
        return std::unexpected("the host's " + name + " is more than " + std::to_string(kLanMostBytes >> 20) + " MB");
      }
      return LanFile{
        base + "download?sessionId=" + UrlEncode(session) + "&fileId=" + UrlEncode(id), static_cast<std::uint64_t>(size)
      };
    }
    return std::unexpected("the host doesn't give " + name);
  }
} // namespace scfa::online
