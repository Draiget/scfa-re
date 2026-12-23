// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// Where the chat's window stands (data/scfa/modules/lua/ui/game/chatplace.lua): at the design's place until the player
// drags it, and with the drag from its first move on.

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

  class LuaChatPlace : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      Run(Text(std::string(SCFA_HOOK_LUA_DIR) + "/../modules/lua/ui/game/chatplace.lua"));
      // FAF's Window as far as a drag of its title goes (window.lua), and the hook's OnMoveSet.
      Run(R"(
        local function Edge(value)
          return setmetatable({Set = function(self, to) value = to end}, {__call = function() return value end})
        end
        place = {500, 700}
        win = {Top = Edge(500), Bottom = Edge(700), _scfaWanted = function() return place[1], place[2] end}
        function DragTo(top)
          local height = win.Bottom() - win.Top()
          win.Top:Set(top)
          win.Bottom:Set(top + height)
          win._sizeLock = true
        end
        function Release()
          win._sizeLock = false
          saved = win.Top()
          win._scfaWanted = nil
        end
        function Cancel()
          win._sizeLock = false
        end)");
    }
  };
} // namespace

TEST_F(
  LuaChatPlace,
  FollowsTheDesignsPlace
)
{
  Run(R"(
    assert(not Follow(win) and win.Top() == 500)
    place = {450, 650}
    assert(not Follow(win), 'moved, its height kept')
    assert(win.Top() == 450 and win.Bottom() == 650)
    place = {520, 650}
    assert(Follow(win), 'under the opened minimap it is lower, and is drawn again')
    assert(win.Top() == 520 and win.Bottom() == 650))");
}

TEST_F(
  LuaChatPlace,
  TheFirstDragTakesIt
)
{
  Run(R"(
    for _, top in {490, 300, 120} do
      DragTo(top)
      assert(not Follow(win) and win.Top() == top, 'a frame in the middle of the drag')
    end
    Release()
    assert(saved == 120, 'what the profile keeps')
    assert(not Follow(win) and win.Top() == 120))");
}

TEST_F(
  LuaChatPlace,
  ADragGivenUpPutsItBack
)
{
  Run(R"(
    DragTo(300)
    Cancel()
    assert(not Follow(win))
    assert(win.Top() == 500 and win.Bottom() == 700))");
}
