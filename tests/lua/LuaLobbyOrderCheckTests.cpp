// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The classic lobby's order stream check box (data/scfa/lua/ui/lobby/lobby.lua): the player's choice is saved, and a
// saved "off" sets net_CheckOrderStreams 0 when a later classic multiplayer lobby opens; a profile that never chose, or
// chose "on", keeps the engine's startup value (2 from /con stays 2).

#include <gtest/gtest.h>

#include "LuaLobbyHookSupport.h"

namespace
{
  class LuaLobbyOrderCheck : public scfa_lua_tests::LuaLobbyHookFixture
  {};

  TEST_F(
    LuaLobbyOrderCheck,
    ASavedChoiceIsSetWhenAMultiplayerLobbyOpens
  )
  {
    Run("lobbyPrefs.scfa_lobby_check_order_streams = false CreateUI(8)");
    EXPECT_EQ(Str("return table.concat(lobbyCommands, ',')"), "net_CheckOrderStreams 0");
  }

  TEST_F(
    LuaLobbyOrderCheck,
    WithoutAChoiceASavedOnOrInSinglePlayerTheEngineSettingStays
  )
  {
    Run("CreateUI(8)");
    EXPECT_EQ(Num("return table.getn(lobbyCommands)"), 0.0);
    Run("lobbyPrefs.scfa_lobby_check_order_streams = true CreateUI(8)");
    EXPECT_EQ(Num("return table.getn(lobbyCommands)"), 0.0);
    Run("singlePlayer = true lobbyPrefs.scfa_lobby_check_order_streams = false CreateUI(8)");
    EXPECT_EQ(Num("return table.getn(lobbyCommands)"), 0.0);
  }

  TEST_F(
    LuaLobbyOrderCheck,
    TheOptionsBoxStartsTickedAndSavesAndSetsTheChoice
  )
  {
    Run(R"(
      local function Size(value)
        local size = { value = value }
        function size:Set(v) self.value = v end
        return setmetatable(size, { __call = function(self) return self.value end })
      end
      GUI.lobbyOptionsDialog = { content = { Height = Size(310) }, Height = Size(310) }
      LayoutHelpers = { ScaleNumber = function(n) return n end, AtLeftIn = function() end, AtBottomIn = function() end }
      Tooltip = { AddCheckboxTooltip = function() end }
      UIUtil = { CreateCheckbox = function(parent, texture, label)
        box = { label = label }
        function box:SetCheck(checked) self.checked = checked end
        return box
      end }
      ShowLobbyOptionsDialog()
    )");
    EXPECT_TRUE(Bool("return box.checked == true"));
    EXPECT_EQ(Num("return GUI.lobbyOptionsDialog.content.Height()"), 342.0);
    Run("box:OnCheck(false)");
    EXPECT_TRUE(Bool("return lobbyPrefs.scfa_lobby_check_order_streams == false"));
    EXPECT_EQ(Str("return table.concat(lobbyCommands, ',')"), "net_CheckOrderStreams 0");
  }
} // namespace
