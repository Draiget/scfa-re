// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/evidence/linker-names/LinkerNames.h"

#include <algorithm>
#include <cstddef>

namespace architecture_guard
{
  namespace
  {
    constexpr std::string_view kDigits = "0123456789";

    /**
     * `N4pond4OpenEv` is pond::Open: https://itanium-cxx-abi.github.io/cxx-abi/abi.html#mangling
     */
    std::string NameOfItanium(
      std::string_view rest
    )
    {
      std::string name;
      rest.remove_prefix(std::min(rest.find_first_of(kDigits), rest.size()));
      while (!rest.empty() && kDigits.contains(rest.front())) {
        std::size_t size = 0;
        for (; !rest.empty() && kDigits.contains(rest.front()); rest.remove_prefix(1)) {
          size = std::min(size * 10 + static_cast<std::size_t>(rest.front() - '0'), rest.size());
        }
        name += (name.empty() ? "" : "::") + std::string(rest.substr(0, size));
        rest.remove_prefix(std::min(size, rest.size()));
      }
      return name;
    }

    /**
     * `Open@pond@@YAXXZ` is pond::Open: https://learn.microsoft.com/en-us/cpp/build/reference/decorated-names
     */
    std::string NameOfMicrosoft(
      std::string_view rest
    )
    {
      std::string name;
      rest = rest.substr(0, rest.find("@@"));
      while (!rest.empty()) {
        const auto end = std::min(rest.find('@'), rest.size());
        name = std::string(rest.substr(0, end)) + (name.empty() ? "" : "::") + name;
        rest.remove_prefix(std::min(end + 1, rest.size()));
      }
      return name;
    }
  } // namespace

  std::vector<std::string> NamesOfSymbol(
    std::string_view symbol
  )
  {
    // Where the address of a function of a library stands:
    // https://learn.microsoft.com/en-us/cpp/build/importing-function-calls-using-declspec-dllimport
    constexpr std::string_view kAddress = "__imp_";
    std::vector<std::string> names;
    if (symbol.starts_with(kAddress)) { // or something is called so, as the lines below take it
      names = NamesOfSymbol(symbol.substr(kAddress.size()));
    }
    if (symbol.starts_with('?')) {
      return {NameOfMicrosoft(symbol.substr(1))};
    }
    for (const std::string_view sign : {"_Z", "__Z"}) {
      if (symbol.starts_with(sign)) {
        return {NameOfItanium(symbol.substr(sign.size()))};
      }
    }
    symbol = symbol.substr(0, symbol.find('@')); // `f@8`: the bytes that it takes
    names.emplace_back(symbol);
    if (symbol.starts_with('_')) { // some systems put it before each name of C
      names.emplace_back(symbol.substr(1));
    }
    return names;
  }
} // namespace architecture_guard
