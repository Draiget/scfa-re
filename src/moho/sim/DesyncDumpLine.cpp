// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "moho/sim/DesyncDumpLine.h"
#include "platform/PlatformDefines.h"

#include <bit>
#if SCFA_ARCH_ARM64
#include <arm_neon.h>
#else
#include <emmintrin.h>
#endif

namespace scfa::desync
{
  namespace
  {
    constexpr std::string_view kBreaks = "\r\n\v\f\x1c\x1d\x1e";

    // Most state and log bytes are printable. Skip 16 at a time, then check the exact delimiter.
    std::size_t LineLength(
      std::string_view text
    )
    {
      std::size_t i = 0;
      while (text.size() - i >= 16) {
        // GUARDED(platform): equal results, shown by DesyncCompare.FindsEveryLineBreakAtVectorBoundaries.
#if SCFA_ARCH_ARM64
        const auto bytes = vld1q_u8(reinterpret_cast<const unsigned char*>(text.data() + i));
        const uint8x16_t offsets = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
        const auto first = vminvq_u8(vorrq_u8(offsets, vcgtq_u8(bytes, vdupq_n_u8(30))));
        if (first < 16) {
          i += first;
          break;
        }
#else
        const auto bytes = _mm_loadu_si128(reinterpret_cast<const __m128i*>(text.data() + i));
        const auto low = _mm_subs_epu8(bytes, _mm_set1_epi8(30));
        const auto mask = static_cast<unsigned>(_mm_movemask_epi8(_mm_cmpeq_epi8(low, _mm_setzero_si128())));
        if (mask) {
          i += static_cast<std::size_t>(std::countr_zero(mask));
          break;
        }
#endif
        i += 16;
      }
      const auto end = text.find_first_of(kBreaks, i);
      return end == text.npos ? text.size() : end;
    }

    struct BlockCursor
    {
      const Block& block;
      std::string_view text = block.text;
      std::size_t index = 0;

      std::optional<std::string_view> Next()
      {
        while (text.empty()) {
          if (index == block.repeated.size())
            return {};
          text = block.repeated[index++];
        }
        return NextLine(text);
      }
    };
  } // namespace

  std::string_view NextLine(
    std::string_view& remaining
  )
  {
    const auto line = remaining.substr(0, LineLength(remaining));
    remaining.remove_prefix(line.size());
    if (!remaining.empty())
      remaining.remove_prefix(remaining.starts_with("\r\n") ? 2 : 1);
    return line;
  }

  std::optional<StateDifference> FirstStateDifference(
    const Block& a,
    const Block& b
  )
  {
    if (a.text == b.text && a.repeated == b.repeated)
      return {};

    BlockCursor left{a};
    BlockCursor right{b};
    for (;;) {
      StateDifference lines{left.Next(), right.Next()};
      if (lines.left != lines.right)
        return lines;
      if (!lines.left)
        return {};
    }
  }

  std::string_view PreviousLine(
    std::string_view& prefix
  )
  {
    if (prefix.empty())
      return {};
    if (kBreaks.contains(prefix.back()))
      prefix.remove_suffix(prefix.ends_with("\r\n") ? 2 : 1);
    const auto last = prefix.find_last_of(kBreaks);
    const auto line = prefix.substr(last == prefix.npos ? 0 : last + 1);
    prefix.remove_suffix(line.size());
    return line;
  }

  Lines SplitLines(
    std::string_view text
  )
  {
    Lines lines;
    while (!text.empty())
      lines.emplace_back(NextLine(text));
    return lines;
  }
  std::string_view Trim(
    std::string_view value
  )
  {
    constexpr auto spaces = " \t\r\n\v\f\x1c\x1d\x1e\x1f";
    const auto start = value.find_first_not_of(spaces);
    return start == value.npos ? std::string_view{} : value.substr(start, value.find_last_not_of(spaces) - start + 1);
  }

  namespace
  {
    constexpr auto digits = "0123456789abcdef";
    constexpr std::string_view word = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789";

    bool IsHash(
      std::string_view text
    )
    {
      const auto value = Trim(text);
      return value.size() == 32 && text.size() > 32 && text.ends_with(value) &&
        value.find_first_not_of(digits) == value.npos;
    }

    std::string_view FieldName(
      std::string_view text
    )
    {
      if (auto at = text.find("'s "); at != text.npos) {
        const auto rest = text.substr(at + 3);
        const auto end = rest.find_first_not_of(word);
        if (end != 0 && end != rest.npos && rest.substr(end).starts_with(" tick"))
          return rest.substr(0, end + 5);
      }
      text = Trim(text);
      const auto field = text.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_0123456789[]");
      constexpr std::string_view initial = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_";
      if (field != 0 && field != text.npos && initial.contains(text.front())) {
        const auto suffix = Trim(text.substr(field));
        if (suffix.starts_with(':') || suffix.starts_with('='))
          return text.substr(0, field);
      }
      const auto arrow = text.find("->");
      const auto call = arrow == text.npos ? text : text.substr(arrow + 2);
      const auto end = call.find_first_not_of(word);
      return end != 0 && end != call.npos && call[end] == '(' ? call.substr(0, end) : text;
    }

    bool Section(
      std::string_view text
    )
    {
      return text == "Dirty Entities" || text == "Armies" || text.starts_with("********** beat ");
    }

    bool Dirty(
      std::string_view line
    )
    {
      return line.size() == 12 && line.starts_with("  0x") && line.find_first_not_of(digits, 4) == line.npos;
    }

    std::string_view Entity(
      std::string_view line
    )
    {
      if (Dirty(line))
        return line.substr(2);
      for (auto at = line.find("0x"); at != line.npos; at = line.find("0x", at + 2)) {
        const auto id = line.substr(at, 10);
        if (id.size() != 10 || id.find_first_not_of(digits, 2) != id.npos)
          continue;
        const auto before = line.substr(0, at);
        const auto after = line.substr(at + 10);
        if (
          (before.ends_with("for ") && (before.size() == 4 || !word.contains(before[before.size() - 5])) &&
           (after.empty() || !word.contains(after.front()))) ||
          (Trim(before).empty() && (after.starts_with("'s ") || after.starts_with("->"))) ||
          (after.starts_with(']') &&
           (before.ends_with("Entity[") || before.ends_with("Unit[") || before.ends_with("Projectile[") ||
            before.ends_with("Weapon[")))
        )
          return id;
      }
      return {};
    }
  } // namespace

  Location Locate(
    std::string_view log,
    std::size_t offset
  )
  {
    Location result;
    auto before = log.substr(0, offset);
    auto after = log.substr(offset);
    auto line = NextLine(after);
    if (IsHash(line)) {
      auto back = before;
      for (int i = 1; i < 20 && !back.empty(); ++i) {
        const auto previous = PreviousLine(back);
        if (!IsHash(previous)) {
          result.after = Trim(previous);
          break;
        }
      }
      result.field = "running hash";
    } else
      result.field = FieldName(line);

    for (;;) {
      if (const auto id = Entity(line); !id.empty()) {
        result.entity = id;
        if (Dirty(line)) {
          for (int i = 0; i < 11 && !after.empty(); ++i) {
            const auto next = NextLine(after);
            if (Dirty(next) || Section(next))
              break;
            if (const auto text = Trim(next); text.starts_with("bp:"))
              result.blueprint = text.substr(3);
          }
        }
        break;
      }
      if (line.starts_with("  \"") && line.ends_with(']')) {
        const auto split = line.rfind("\" [");
        if (split != line.npos && split >= 3) {
          result.economy = std::string(line.substr(3, split - 3)) + std::string(line.substr(split + 1));
          break;
        }
      }
      if (before.empty())
        break;
      after = log.substr(before.size());
      line = PreviousLine(before);
      if (Section(line))
        break;
    }
    return result;
  }
} // namespace scfa::desync
