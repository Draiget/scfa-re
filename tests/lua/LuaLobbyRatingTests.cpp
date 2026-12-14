// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// The classic lobby's row order (data/scfa/lua/ui/lobby/lobby.lua): humans by rating, then AI, then open seats, then
// hidden rows. Only the rows move on screen; nobody's seat changes.

#include <gtest/gtest.h>

#include "LuaLobbyHookSupport.h"

namespace
{
  class LuaLobbyRating : public scfa_lua_tests::LuaLobbyHookFixture
  {};

  TEST_F(
    LuaLobbyRating,
    HumansGoByRatingThenAiThenOpenSeatsAndHiddenRowsLast
  )
  {
    Run(R"(
      local players = {
        { Human = true, PL = 800 }, { Human = false }, nil, { Human = true, PL = 1500 },
        { Human = true }, { Human = true, PL = '800' }, { Human = true, PL = 2000 },
      }
      local slots = ScfaRatingOrder(players, { [7] = true }, 7)
      for i, slot in slots do slots[i] = tostring(slot) end
      order = table.concat(slots, ',')
    )");
    EXPECT_EQ(Str("return order"), "4,1,6,5,2,3,7");
  }

  TEST_F(
    LuaLobbyRating,
    ARatingThatIsNotANumberCountsAsUnrated
  )
  {
    Run(R"(
      local nan = 0 / 0
      local players = { { Human = true, PL = nan }, { Human = true, PL = 1000 }, { Human = true, PL = 'x' },
        { Human = true, PL = nan }, { Human = true, PL = 1200 } }
      local slots = ScfaRatingOrder(players, {}, 5)
      for i, slot in slots do slots[i] = tostring(slot) end
      order = table.concat(slots, ',')
    )");
    EXPECT_EQ(Str("return order"), "5,2,1,3,4");
  }

  TEST_F(
    LuaLobbyRating,
    AnUpdateMovesTheRowsAndLeavesEverySeatAsItWas
  )
  {
    Run(R"(
      LayoutHelpers = { ScaleNumber = function(n) return n end }
      GUI.labelGroup = { Bottom = function() return 100 end }
      local function Row()
        local row = { Height = function() return 20 end }
        row.Top = { Set = function(_, top) row.top = top end }
        function row:IsHidden() return false end
        return row
      end
      GUI.slots = { Row(), Row(), Row() }
      gameInfo.PlayerOptions[1] = { Human = true, PL = 900, OwnerID = '10' }
      gameInfo.PlayerOptions[3] = { Human = true, PL = 1200, OwnerID = '30' }
      UpdateGame()
    )");
    EXPECT_EQ(Num("return GUI.slots[3].top()"), 100.0);
    EXPECT_EQ(Num("return GUI.slots[1].top()"), 123.0);
    EXPECT_EQ(Num("return GUI.slots[2].top()"), 146.0);
    EXPECT_EQ(Str("return gameInfo.PlayerOptions[1].OwnerID .. gameInfo.PlayerOptions[3].OwnerID"), "1030");
    EXPECT_TRUE(Bool("return gameInfo.PlayerOptions[2] == nil"));
  }
} // namespace
