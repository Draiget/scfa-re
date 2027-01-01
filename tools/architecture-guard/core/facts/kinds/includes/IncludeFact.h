// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// One line of a source that takes in another file.
#pragma once

#include "core/model/names/NamePool.h"

#include <string_view>
#include <tuple>

namespace architecture_guard
{
  struct IncludeFact
  {
    static constexpr std::string_view kKind = "include";

    Name path; ///< As it is written. Empty when the line names no file that could be read from it.
    int line;
    bool angled = false;  ///< In `<>`: the compiler does not look beside the file then.
    bool next = false;    ///< `#include_next`: which file it is depends on the folders that the compiler searches.
    bool byMacro = false; ///< `path` is a macro, or empty when more than one name stands there.

    auto Fields()
    {
      return std::tie(path, line, angled, next, byMacro);
    }
  };
} // namespace architecture_guard
