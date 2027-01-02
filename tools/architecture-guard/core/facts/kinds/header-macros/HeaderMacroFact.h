// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// A macro that stands for a header, or for what an include may make one of.
#pragma once

#include "core/model/names/NamePool.h"

#include <string_view>
#include <tuple>

namespace architecture_guard
{
  struct HeaderMacroFact
  {
    static constexpr std::string_view kKind = "header-macro";

    Name macro;
    Name path; ///< As it is written. Empty when the macro is neither a header alone nor another macro alone.
    int line;
    bool angled = false;
    bool through = false; ///< `path` is another macro.

    auto Fields()
    {
      return std::tie(macro, path, line, angled, through);
    }
  };
} // namespace architecture_guard
