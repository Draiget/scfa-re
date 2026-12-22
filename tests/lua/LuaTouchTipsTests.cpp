// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// What FAF's tooltips say to a touch screen (data/scfa/modules/lua/ui/core/touchtips.lua, and the end of the hook
// data/scfa/lua/ui/game/tooltip.lua): that one shows, and whether its control's right click does something of its own.
// The engine appends the hook to FAF's file, so the test runs a stand-in for it with the hook after it.

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  std::string Text(
    const std::string& path
  )
  {
    std::ifstream in(path, std::ios::binary);
    EXPECT_TRUE(in.good()) << path;
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
  }

  class LuaTouchTips : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      Run(R"(
        said = 'nothing yet'
        function Touch_TipShown(shown, rightClicks)
          said = (shown and 'a tip' or 'none') .. (rightClicks and ', right clicks' or '')
        end)");
      Run(Text(std::string(SCFA_HOOK_LUA_DIR) + "/../modules/lua/ui/core/touchtips.lua"));
      // FAF's tooltip.lua, as far as its hover tooltips go through the functions the hook takes.
      Run(
        R"(
        local touchtips = {Watch = Watch, Shows = Shows, RightClicks = RightClicks}
        function import(name)
          return name == '/scfa/modules/lua/ui/core/touchtips.lua' and touchtips or {}
        end
        local function Tip()
          return {OnDestroy = function(self) end, Destroy = function(self) self:OnDestroy() end}
        end
        local display = false
        off = false
        function CreateToolTip(parent, text) return Tip() end
        function CreateExtendedToolTip(parent, text, desc) return Tip() end
        function DestroyMouseoverDisplay()
          if display then display:Destroy() end
          display = false
        end
        function CreateMouseoverDisplay(parent, ID, delay, extended, width)
          DestroyMouseoverDisplay()
          if off then return end
          widthSeen = width
          display = extended and CreateExtendedToolTip(parent, ID, '') or CreateToolTip(parent, ID)
        end
        )" +
        Text(std::string(SCFA_HOOK_LUA_DIR) + "/ui/game/tooltip.lua")
      );
    }

    /// What the engine heard as the tooltip `key`, a Lua value, came.
    std::string Said(
      const std::string& key
    )
    {
      Run("CreateMouseoverDisplay({}, " + key + ", nil, true)");
      return Str("return said");
    }
  };
} // namespace

TEST_F(
  LuaTouchTips,
  ATooltipSaysWhenItShowsAndGoes
)
{
  EXPECT_EQ(Said("'stop'"), "a tip");
  Run("DestroyMouseoverDisplay()");
  EXPECT_EQ(Str("return said"), "none");
  // FAF's option without tooltips makes none.
  Run("off = true said = 'nothing'");
  EXPECT_EQ(Said("'stop'"), "nothing");
}

TEST_F(
  LuaTouchTips,
  AControlWithARightClickOfItsOwnSaysSo
)
{
  EXPECT_EQ(Said("'overcharge'"), "a tip, right clicks");
  // The next tooltip is another control's.
  EXPECT_EQ(Said("'move'"), "a tip");
  // An order in its automatic mode has a tooltip of its own.
  EXPECT_EQ(Said("'overcharge_auto'"), "a tip, right clicks");
  EXPECT_EQ(Said("'build_tactical_auto'"), "a tip, right clicks");
  Run("DestroyMouseoverDisplay()");
  EXPECT_EQ(Str("return said"), "none");
  // The lobby's and the options' tooltips can be texts of their own.
  EXPECT_EQ(Said("{text = 'overcharge', body = ''}"), "a tip");
}

// They make their tooltip without the function the others go through.
TEST_F(
  LuaTouchTips,
  AnAvatarHasItsTooltipsKeyItself
)
{
  Run("CreateMouseoverDisplay({}, 'stop') DestroyMouseoverDisplay()");
  Run("tip = CreateExtendedToolTip({tooltipKey = 'mfd_idle_engineer'}, 'Idle engineers', '')");
  EXPECT_EQ(Str("return said"), "a tip, right clicks");
  Run("tip:Destroy() CreateExtendedToolTip({}, 'Reclaim', '')");
  EXPECT_EQ(Str("return said"), "a tip");
}

TEST_F(
  LuaTouchTips,
  FafGetsEveryArgumentOfItsTooltip
)
{
  Run("CreateMouseoverDisplay({}, 'stop', nil, true, 320)");
  EXPECT_EQ(Num("return widthSeen"), 320);
}
