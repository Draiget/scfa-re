// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// The headers that every compiler brings along, by the standards of C and C++.
#pragma once

#include <string_view>

namespace architecture_guard
{
  /**
   * Whether `header` is, letter for letter, one that the standard of C++ or of C names:
   * [the headers of C++](https://eel.is/c++draft/headers), [those of C](https://en.cppreference.com/w/c/header).
   */
  bool IsOfTheStandardLibrary(std::string_view header);
} // namespace architecture_guard
