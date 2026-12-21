// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// The launcher's Replays page (data/scfa/modules/lua/ui/launcher/replays.lua) without the launcher: sorting the local
// list by a replay's own facts reads the uncached headers eight a frame, whichever rows are cached already.

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  using LuaLauncherReplays = scfa_lua_tests::LuaFixture;

  TEST_F(
    LuaLauncherReplays,
    CachedEighthRowsCannotSkipEveryYield
  )
  {
    const std::string path = std::string(SCFA_LAUNCHER_LUA_DIR) + "/replays.lua";
    std::ifstream in(path, std::ios::binary);
    ASSERT_TRUE(in.good()) << path;
    const std::string source{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    LoadLauncherLang();
    Run(R"(
      local function Noop() end
      local edge = setmetatable({ Set = Noop }, { __call = function() return 100 end })
      local function Control()
          return { Left = edge, Right = edge, Top = edge, Bottom = edge, Width = edge, Height = edge,
                   edit = { SetText = Noop, GetText = function() return '' end }, OnChange = Noop, SetOn = Noop, SetLabel = Noop,
                   Refresh = Noop, SetText = Noop, DisableHitTest = Noop, Set = Noop }
      end
      local ui = { Colors = {}, Scale = function(n) return n end, GetFromCurrentProfile = Noop,
                   Low = function() return false end, Upper = launcherLang.Upper, Clicks = launcherLang.T }
      setmetatable(ui, { __index = function() return Control end })
      function import(path)
        if path == '/scfa/modules/lua/ui/launcher/lang.lua' then return launcherLang end
        return ui
      end
      function LOG() end
      function IsDestroyed() return false end
      function ForkThread(fn) fn() end
      reads, yields, paints = 0, {}, 0
      function FafLibrary_ReplayInfo(path) reads = reads + 1 return {} end
      function WaitFrames(n) assert(n == 1) table.insert(yields, reads) end
    )");
    Run(source);
    Run(R"(
      view = Build({}, {})
      function view.localList:Arrange(force) assert(force) end
      function view.localList:Paint() paints = paints + 1 end
      view.localItems = {}
      for i = 1, 24 do
          view.localItems[i] = { path = i }
          if math.mod(i, 8) == 0 then view.infos[i] = false end
      end
      view:Known(view.localItems[1])
      view:Known(view.localItems[2])
    )");
    EXPECT_EQ(Num("return reads"), 21);
    EXPECT_EQ(Num("return table.getn(yields)"), 2);
    EXPECT_TRUE(Bool("return yields[1] == 8 and yields[2] == 16"));
    EXPECT_TRUE(Bool("return paints == 1 and not view.readingAll"));
  }
} // namespace
