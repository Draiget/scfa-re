// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// What a linker calls a function or variable, led back to what the code calls it.
#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace architecture_guard
{
  /**
   * The names of the code that `symbol` can stand for, with their namespaces. For C++ this knows the two ways in which
   * compilers write them, and no constructor, destructor or operator.
   */
  std::vector<std::string> NamesOfSymbol(std::string_view symbol);
} // namespace architecture_guard
