// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "platform/PlatformDefines.h"

// Added in our engine implementation: numbers as texts, written and read as on Windows, on every platform.
//
// A script formats numbers with sprintf (tostring's "%.14g", string.format's e/E/f/g/G) and reads them with strtod.
// tools/mathsweep/NumberTextSweep.cpp compared Windows' C library with Linux' on every float, and the probes in that
// tool's notes on the special values: the two agree everywhere but on NaNs.
//   - Writing: the x87 indefinite (0xFFF8000000000000) is "-nan(ind)" ("-NAN(IND)" for the upper-case conversions) on
//     Windows and "-nan" on Linux; every other NaN, the infinities and every number are alike, flags and width
//     included.
//   - Reading: Windows reads "nan" (any case, optional sign) as 0x7FFFFFFFFFFFFFFF with the sign, "nan(ind)" as the
//     indefinite whatever the sign, "nan(snan)" as 0x7FF0000000000001 with the sign, and "nan(other n-chars)" as plain
//     "nan"; Linux gives its default quiet NaN.
//
// A whole number is read into a long, which has 32 bits on Windows and 64 elsewhere: atoi("5000000000") is 2147483647
// there and 705032704 on Linux, and strtoul("-1", nullptr, 16) is 4294967295 or 18446744073709551615.
//
// All of these follow the locale of the process. It stays the C locale, in which every program starts: os.setlocale,
// which the game's start-up file has and no other script, takes no other (src/lua/LuaObjectIoLib.inl), and HoldCLocale
// keeps out what a library sets.

#include "platform/NanSign.h"

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>

#if SCFA_PLATFORM_LINUX // where SDL's X11 part changes the locale
#include <clocale>
#include <locale.h>
#endif

namespace platform
{
  /**
   * Keeps the C locale on this thread, whatever another thread sets for the program: on Linux SDL sets the player's own
   * for a moment on the main thread, whenever an input method starts. For a thread that computes or loads for the
   * simulation, and never for the main thread, whose input method needs the player's.
   */
  inline void HoldCLocale()
  {
#if SCFA_PLATFORM_LINUX // see above; no other system has a library that sets it
    static const locale_t c = ::newlocale(LC_ALL_MASK, "C", static_cast<locale_t>(nullptr));
    if (c != static_cast<locale_t>(nullptr)) {
      ::uselocale(c);
    }
#endif
  }

  /**
   * GUARDED(sim-parity): a NaN reads and prints as on Windows.
   * - **Place:** https://github.com/Draiget/scfa-re/blob/master/docs/platforms/data/text-and-numbers.md#nan-in-a-text
   * - **Differs:** Windows writes -nan(ind) where Linux writes -nan, and reads more spellings.
   * - **Right:** Windows' text and value.
   * - **Use:** platform::WriteNumber and ReadNumber for a script's numbers, NumberText and ReadFloat for the engine's
   * own
   * - **Never:** snprintf with %g for a number of a script; atof, strtod, strtof or sscanf.
   * - **Test:** LuaNanSign.TextAndBytesOfANumberAreThoseOfAPc, NumberText.ANaNIsReadAsOnWindows
   */
  /// snprintf(out, capacity, form, value) for one floating conversion, with Windows' NaN text.
  inline int WriteNumber(
    char* const out,
    const std::size_t capacity,
    const char* const form,
    const double value
  )
  {
#if !SCFA_PLATFORM_WINDOWS
    std::uint64_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    if (bits == 0xFFF8000000000000ull) {
      // "%" flags width [.precision] conversion: Windows pads its longer text like glibc pads
      // "-nan" (spaces, the '-' flag left-aligns, '0' and the precision do not apply).
      const char* cursor = form + 1;
      bool leftAlign = false;
      while (*cursor == '-' || *cursor == '+' || *cursor == ' ' || *cursor == '#' || *cursor == '0') {
        leftAlign = leftAlign || *cursor == '-';
        ++cursor;
      }
      int width = 0;
      while (*cursor >= '0' && *cursor <= '9') {
        width = width * 10 + (*cursor - '0');
        ++cursor;
      }
      if (*cursor == '.') {
        ++cursor;
        while (*cursor >= '0' && *cursor <= '9') {
          ++cursor;
        }
      }
      const bool upper = *cursor == 'E' || *cursor == 'F' || *cursor == 'G';
      return std::snprintf(out, capacity, leftAlign ? "%-*s" : "%*s", width, upper ? "-NAN(IND)" : "-nan(ind)");
    }
#endif
    return std::snprintf(out, capacity, form, value);
  }

  /// The text of one of the engine's own numbers: `form` holds one floating conversion and nothing else.
  [[nodiscard]] inline std::string NumberText(
    const char* const form,
    const float value
  )
  {
    char text[64]; // "%f" of the largest float has 46 characters
    const int length = WriteNumber(text, sizeof(text), form, static_cast<double>(NanToPc(value)));
    return std::string(text, static_cast<std::size_t>(std::clamp(length, 0, static_cast<int>(sizeof(text)) - 1)));
  }

  /// strtod(text, end), with Windows' NaN spellings and values: a number as a script holds it.
  inline double ReadNumber(
    const char* const text,
    char** const end = nullptr
  )
  {
#if !SCFA_PLATFORM_WINDOWS
    const char* cursor = text;
    while (*cursor == ' ' || (*cursor >= '\t' && *cursor <= '\r')) {
      ++cursor;
    }
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
      negative = *cursor == '-';
      ++cursor;
    }
    const auto lower = [](const char c) {
      return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + 32) : c;
    };
    if (lower(cursor[0]) == 'n' && lower(cursor[1]) == 'a' && lower(cursor[2]) == 'n') {
      cursor += 3;
      std::uint64_t bits = 0x7FFFFFFFFFFFFFFFull;
      if (*cursor == '(') {
        const char* close = cursor + 1;
        while ((*close >= '0' && *close <= '9') || (*close >= 'a' && *close <= 'z') ||
               (*close >= 'A' && *close <= 'Z') || *close == '_') {
          ++close;
        }
        if (*close == ')') {
          const std::size_t length = static_cast<std::size_t>(close - cursor - 1);
          const char* const inner = cursor + 1;
          const auto is = [&](const char* word) {
            for (std::size_t at = 0; at < length; ++at) {
              if (word[at] == '\0' || lower(inner[at]) != word[at]) {
                return false;
              }
            }
            return word[length] == '\0';
          };
          if (is("ind")) {
            bits = 0xFFF8000000000000ull;
            negative = false;
          } else if (is("snan")) {
            bits = 0x7FF0000000000001ull;
          }
          cursor = close + 1;
        }
      }
      if (negative) {
        bits |= 0x8000000000000000ull;
      }
      if (end != nullptr) {
        *end = const_cast<char*>(cursor);
      }
      double value = 0.0;
      std::memcpy(&value, &bits, sizeof(value));
      return value;
    }
#endif
    return std::strtod(text, end);
  }

  /// atof(text) as the engine holds it.
  [[nodiscard]] inline float ReadFloat(
    const char* const text
  )
  {
    return NanFromPc(static_cast<float>(ReadNumber(text)));
  }

  /**
   * GUARDED(sim-parity): a whole number in a text has 32 bits, and one outside them becomes the nearest.
   * - **Place:**
   *   https://github.com/Draiget/scfa-re/blob/master/docs/platforms/data/text-and-numbers.md#whole-number-in-a-text
   * - **Differs:** atoi, strtol and strtoul read into a long, which has 64 bits on Linux, macOS and Android.
   * - **Right:** Windows' 32 bits: 5000000000 is 2147483647, and "-1" without a sign is 4294967295.
   * - **Use:** platform::ReadInt, platform::ReadUnsigned
   * - **Never:** atoi, atol, strtol, strtoul, std::stoi or std::stoul; strtoll, atoll and std::from_chars have one size
   *   everywhere.
   * - **Test:** NumberText.AWholeNumberHas32Bits
   */
  /// Whether `text` starts with 0b, which newer C libraries take to the base 2 and Windows does not: it reads the 0.
  [[nodiscard]] inline bool StartsWithBinaryPrefix(
    const char* text,
    const int base
  )
  {
    if (base != 2) {
      return false;
    }
    while (*text == ' ' || (*text >= '\t' && *text <= '\r')) {
      ++text;
    }
    text += *text == '+' || *text == '-' ? 1 : 0;
    return text[0] == '0' && (text[1] == 'b' || text[1] == 'B');
  }

  /// The end of that 0.
  inline void EndBehindTheZero(
    const char* const text,
    char** const end
  )
  {
    if (end != nullptr) {
      *end = const_cast<char*>(std::strchr(text, '0')) + 1;
    }
  }

  /// strtol(text, end, base) with a long of 32 bits. errno is ERANGE for a number outside them, or stays.
  inline std::int32_t ReadInt(
    const char* const text,
    char** const end = nullptr,
    const int base = 10
  )
  {
    if (StartsWithBinaryPrefix(text, base)) {
      EndBehindTheZero(text, end);
      return 0;
    }
    const long long value = std::strtoll(text, end, base);
    const long long read =
      std::clamp<long long>(value, std::numeric_limits<std::int32_t>::min(), std::numeric_limits<std::int32_t>::max());
    if (read != value) {
      errno = ERANGE;
    }
    return static_cast<std::int32_t>(read);
  }

  /// strtoul(text, end, base) with a long of 32 bits. errno is ERANGE for a number outside them, or stays.
  inline std::uint32_t ReadUnsigned(
    const char* const text,
    char** const end = nullptr,
    const int base = 10
  )
  {
    if (StartsWithBinaryPrefix(text, base)) {
      EndBehindTheZero(text, end);
      return 0u;
    }
    const char* sign = text;
    while (*sign == ' ' || (*sign >= '\t' && *sign <= '\r')) {
      ++sign;
    }
    const int before = errno;
    errno = 0;
    const unsigned long long value = std::strtoull(text, end, base);
    const unsigned long long size = *sign == '-' ? 0ull - value : value;
    if (errno == ERANGE || size > std::numeric_limits<std::uint32_t>::max()) {
      errno = ERANGE;
      return std::numeric_limits<std::uint32_t>::max();
    }
    errno = before;
    return static_cast<std::uint32_t>(value);
  }
} // namespace platform
