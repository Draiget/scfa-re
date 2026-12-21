// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  class LuaLauncherReplays : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      const std::string path = std::string(SCFA_LAUNCHER_LUA_DIR) + "/replays.lua";
      std::ifstream in(path, std::ios::binary);
      ASSERT_TRUE(in.good()) << path;
      LoadLauncherLang();
      Run(
        R"(
        ui = { Colors = {}, Scale = function(n) return n end, Upper = launcherLang.Upper, Clicks = launcherLang.T,
               GetOption = function() return 0 end }
        widgets = { MapTitle = function(map) return map == 'scmp_007' and 'Open Palms' or map end }
        function import(path)
            if path == '/scfa/modules/lua/ui/launcher/lang.lua' then return launcherLang end
            if path == '/scfa/modules/lua/ui/launcher/widgets.lua' then return widgets end
            return ui
        end
        function ui.Group() return Control() end)"
      );
      Run(std::string{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()});
      Run(R"(
      local function Noop() end
      local edge = setmetatable({ Set = Noop }, { __call = function() return 100 end })
      function Control()
        return { Left = edge, Right = edge, Top = edge, Bottom = edge, Width = edge, Height = edge,
                 edit = { SetText = Noop, GetText = function() return '' end }, OnChange = Noop,
                 SetText = Noop, SetLabel = Noop, SetOn = Noop, SetEnabled = Noop, SetMap = Noop, Set = Noop,
                 SetIconName = Noop, SetBusy = Noop,
                 DisableHitTest = Noop, Refresh = Noop, GetStringAdvance = function() return 1 end }
      end
      setmetatable(ui, { __index = function() return Control end })
      ui.GetFromCurrentProfile = Noop
      function ui.Low() return false end
      function ui.SetVisible(control, visible) control.visible = visible end
      function ui.SetText(control, text) control.text = text end
      function widgets.VirtualList(parent, columns)
        return { columns = columns,
                 SetItems = function(self, items) self.items = items end }
      end
      widgets.MapPicture, widgets.Tabs, widgets.PlayerTag = Noop, Control, Control
      function widgets.Heading() return edge end
      function widgets.ListAndDetails() return Control(), Control() end
      function GetSystemTimeSeconds() return 1 end
      function LOG() end
      view = Build({}, Control())
    )");
    }
  };

  TEST_F(
    LuaLauncherReplays,
    CachedEighthRowsCannotSkipEveryYield
  )
  {
    Run(R"(
      function IsDestroyed() return false end
      function ForkThread(fn) fn() end
      reads, yields, paints = 0, {}, 0
      function FafLibrary_ReplayInfo(path) reads = reads + 1 return {} end
      function WaitFrames(n) assert(n == 1) table.insert(yields, reads) end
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

  TEST_F(
    LuaLauncherReplays,
    LocalSearchReusesTheSortedInputUntilAHeaderOrMapTitleChanges
  )
  {
    Run(R"(
      reads, dates = 0, 0
      function FafLibrary_LocalReplays()
          return { { path = 'a', time = 20, file = '100%.fafreplay' }, { path = 'b', time = 10, file = 'b' } }
      end
      function FafLibrary_ReplayInfo(path)
          reads = reads + 1
          return { uid = path, title = 'Evening', map = 'scmp_007',
                   players = { { name = 'Pilot', team = 3 }, { name = 'Scout', team = 2 } } }
      end
      function FafLibrary_LocalTime(time) dates = dates + 1 return 'date ' .. time end
      view:ScanLocal()
      a, b = view.localItems[1], view.localItems[2]
      assert(dates == 0 and table.getn(view:LocalRows('%')) == 1)
      assert(view.localList.columns[4][3](a) == 'date 20' and view.localList.columns[4][3](a) == 'date 20')
      assert(dates == 1 and table.getn(view:LocalRows('scout')) == 0 and reads == 0)
      view:Info(a)
      view.search.edit.GetText = function() return 'ScOuT' end
      view:Refresh()
      firstRows = view.localList.items
      assert(table.getn(firstRows) == 1 and firstRows[1] == a)
      view:Refresh()
      assert(firstRows == view.localList.items)
      view:Info(b)
      view:Refresh()
      assert(table.getn(view.localList.items) == 2 and view.localList.items[2] == b)
      assert(table.getn(view:LocalRows('evening')) == 2 and table.getn(view:LocalRows('scmp')) == 2)
      assert(table.getn(view:LocalRows('open palms')) == 2)
      widgets.MapTitle = function(map) return map end
      assert(table.getn(view:LocalRows('open palms')) == 0)
      assert(view:LocalRows('') == view.localItems and view.localFilter == nil)
      assert(view:TeamsText(a) == 'Scout  vs  Pilot')
      view.lookups.a = { players = { { name = 'Scout', team = 2, result = 'VICTORY' } } }
    )");
    EXPECT_EQ(Num("return reads"), 2);
    EXPECT_EQ(Str("return view:TeamsText(a)"), "Scout (won)");
    Run("ui.GetOption = function() return 1 end");
    EXPECT_EQ(Str("return view:TeamsText(a)"), "Scout");
    Run("view.peeked[a.path] = true");
    EXPECT_EQ(Str("return view:TeamsText(a)"), "Scout (won)");
  }

  TEST_F(
    LuaLauncherReplays,
    RescanningReleasesRemovedAndReplacedHeadersAndStopsTheOldReader
  )
  {
    Run(R"(
      reads, size, count = 0, 1, 10
      function FafLibrary_LocalReplays()
          local list = {}
          for i = 1, count do
              table.insert(list, { path = 'p' .. i, file = 'f' .. i, time = 100 - i, size = i == 2 and size or 1 })
          end
          return list
      end
      function FafLibrary_ReplayInfo(path)
          reads = reads + 1
          return { uid = path, title = 'version ' .. size }
      end
      function ForkThread(fn) fn() end
      function IsDestroyed() return false end
      function WaitFrames(n)
          assert(reads == 8 and n == 1)
          view.lookups.p1, view.lookups.p2, view.lookups.p3 = {}, {}, {}
          view.lengths.p1, view.lengths.p2, view.lengths.p3 = 1, 2, 3
          size, count = 2, 2
          view:ScanLocal()
      end
      view:ScanLocal()
      view.selected = view.localItems[3]
      view:Known(view.localItems[1])
      assert(reads == 8 and not view.readingAll and not view.selected)
      assert(view.lengths.p1 == 1 and view.lookups.p1)
      assert(not view.lengths.p2 and not view.lookups.p2 and not view.infos.p2)
      assert(not view.lengths.p3 and not view.lookups.p3 and not view.infos.p3 and not view.infos.p9)
      assert(view:Title(view.localItems[1]) == 'version 1' and view:Title(view.localItems[2]) == 'version 2')
    )");
    EXPECT_EQ(Num("return reads"), 9);
  }
} // namespace
