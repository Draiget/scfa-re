// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/evidence/linker-names/LinkerNames.h"

#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace architecture_guard;

TEST(
  ArchitectureGuardLinkerNames,
  LeadBackToWhatTheCodeSays
)
{
  using Names = std::vector<std::string>;
  const std::pair<std::string_view, Names> cases[]{
    {"pond_open", {"pond_open"}},
    {"_pond_open", {"_pond_open", "pond_open"}}, // with the sign of macOS and of Windows on 32 bits, or named so
    {"_pond_open@8", {"_pond_open", "pond_open"}},
    {"_Z4Openv", {"Open"}},
    {"_ZN4pond4OpenEv", {"pond::Open"}},
    {"__ZN4pond5water4OpenEi", {"pond::water::Open"}},
    {"_ZNK4pond4Fish4NameEv", {"pond::Fish::Name"}},
    {"?Open@@YAXXZ", {"Open"}},
    {"?Open@water@pond@@YAXXZ", {"pond::water::Open"}},
    // The address of a function of a library on Windows, or something that is called so.
    {"__imp__pond_open@8", {"_pond_open", "pond_open", "__imp__pond_open", "_imp__pond_open"}},
    {"__imp__ZN4pond4OpenEv", {"pond::Open", "__imp__ZN4pond4OpenEv", "_imp__ZN4pond4OpenEv"}},
    {"__imp_?Open@pond@@YAXXZ", {"pond::Open", "__imp_?Open", "_imp_?Open"}},
    // None of these is whole, and none may lead past its end.
    {"__imp_", {"", "__imp_", "_imp_"}},
    {"", {""}},
    {"_Z", {""}},
    {"_Z99Open", {"Open"}},
    {"_Z99999999999999999999999999Open", {"Open"}},
    {"_ZN4pond", {"pond"}},
    {"?", {""}},
    {"?Open", {"Open"}},
  };
  for (const auto& [symbol, names] : cases) {
    EXPECT_EQ(NamesOfSymbol(symbol), names) << symbol;
  }
}
