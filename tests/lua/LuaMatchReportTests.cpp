// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The report of a finished match (data/scfa/modules/lua/ui/game/matchanalysis.lua, matchreport.lua) with a small
// stand-in for the glass canvas, and the end-of-game screen that opens it or FAF's own.

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  std::string ReadFile(
    const std::string& path
  )
  {
    std::ifstream in(path, std::ios::binary);
    EXPECT_TRUE(in.good()) << path;
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
  }

  class LuaMatchReport : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      Run(ReadFile(std::string(SCFA_GAME_UI_LUA_DIR) + "/matchanalysis.lua"));
      Run(R"(
        function sample(i)
            return { resources = { massin = { rate = i, total = 10*i, reclaimed = 2*i } },
                general = { kills = { mass = i }, lost = { mass = 2*i } } }
        end
        players, data = {}, { focusArmyIndex = 3, history = {}, current = {}, interval = 30 }
        for i = 1, 16 do
            players[i] = { name = 'Player'..i, team = i <= 3 and 2 or 3, index = i }
        end
        for i = 0, 7 do
            data.history[i+1] = { [3] = sample(i), [4] = i < 4 and sample(i) or nil }
        end
        data.current = { [3] = sample(9), [4] = sample(3) }
        timeline = Timeline(data, 221)
      )");
    }
  };

  TEST_F(
    LuaMatchReport,
    TimesGapsAndSwingsComeFromTheSamples
  )
  {
    Run(R"(
      local p = Select(players, data.focusArmyIndex)
      assert(p[1].index == 3 and p[2].index == 4)
      local v = Series(timeline, p[1], Groups[1][2][1])
      assert(v[1] == 0 and v[9] == 90 and Swing(timeline, v, 180) == 7)
      assert(Window(timeline, 9, 180) == 3 and Nearest(timeline, 219) == 9)
      assert(Series(timeline, p[1], Groups[3][2][1])[9] == -9)
      local share = Series(timeline, p[1], Groups[1][2][5])
      assert(share[1] == nil and share[9] == 20)
      local gap = Series(timeline, p[2], Groups[1][2][1])
      assert(gap[5] == nil and gap[9] == 30 and not Swing(timeline, gap, 180))
      local exact = Timeline(data, 210)
      assert(exact.count == 8 and exact.points[8] == data.current)
      assert(Timeline({current = {}}, 0).count == 1)
    )");
  }

  TEST_F(
    LuaMatchReport,
    AReplayHasTheObserversTicksAndArmies
  )
  {
    Run(R"(
      local a = {index = 7, name = 'Scout', score = sample(1)}
      local b = {index = 2, name = 'Pilot', score = sample(4)}
      local c = {index = 7, name = 'Scout', score = sample(6)}
      local data, roster = Replay({{tick = 17, armies = {a, b}}, {tick = 308, armies = {c}}},
          {{name = 'Pilot', team = '2'}, {name = 'Scout', team = '3'}})
      assert(roster[1].index == 2 and roster[2].team == 3)
      local timeline = Timeline(data, data.seconds)
      assert(timeline.count == 2)
      assert(math.abs(timeline.times[1] - 1.7) < 0.001 and math.abs(timeline.times[2] - 30.8) < 0.001)
      assert(Series(timeline, roster[2], Groups[1][2][1])[2] == 60)
      assert(Series(timeline, roster[1], Groups[1][2][1])[2] == nil)
      local uneven = Timeline({times = {1.4, 182}, history = {{}, {}}, current = {}}, 182)
      assert(Swing(uneven, {1, 9}, 180) == 2 and Window(uneven, 2, 180) == 1)
    )");
  }

  TEST_F(
    LuaMatchReport,
    TheCsvHasEachMeasureAndNoFormula
  )
  {
    const std::string rows = Str(R"(
      players[3].name = '=a,"b"'
      return Export(timeline, {players[3]})
    )");
    EXPECT_TRUE(rows.starts_with("seconds,army,player,category,metric,value\r\n"));
    EXPECT_TRUE(rows.contains("\r\n221,3,\"'=a,\"\"b\"\"\",Mass,Income/s,90\r\n")) << rows;
  }

  TEST_F(
    LuaMatchReport,
    EachControlShowsItsPart
  )
  {
    Run(R"(
      function import(path)
          if string.find(path, 'glass') then return {Argb = tostring, Px = function() return 1 end} end
          if string.find(path, 'vector') then return {Parts = {N = tostring}} end
          return _G
      end
      function ForkThread(f) f() end
      function CopyToClipboard(text) copied = text end
      canvas = {
          T = {}, Text = function() return {GetStringAdvance = function() return 10 end} end,
          Solid = function(x,y,z,w,h) assert(w > 0 and h > 0) end,
          Picture = function(_,x,y,w,h,d,key,body) svg = body() end,
          Chip = function(_,x,y,w,label,on,click) chips[label] = click end,
          Area = function(_,x,y,w,h,d,click) table.insert(areas, click) end
      }
    )");
    Run(ReadFile(std::string(SCFA_GAME_UI_LUA_DIR) + "/matchreport.lua"));
    Run(R"(
      local state = Create(data, players, 221)
      local screen = {report = state, panel = {Left = function() return 0 end}}
      function screen.Repaint()
          chips, areas = {}, {}
          Draw(screen, canvas, players, 40, 170, 1070, 430)
      end
      screen.Repaint()
      assert(string.find(svg, '<path'))
      local click = {Type = 'ButtonPress', Modifiers = {Left = true}, MouseX = 400}
      areas[1](click)
      areas[2](click)
      areas[5](click)
      assert(table.getn(state.selected) == 4 and state.selected[4] == players[2])
      chips['>']()
      assert(state.offset > 0)
      chips['P1 biggest 3m swing  03:00']()
      assert(state.finish == 7)
      areas[table.getn(areas)](click)
      assert(state.finish == 1)
      chips['Full game']()
      assert(state.finish == 9)
      for i, group in ipairs(Groups) do
          chips[group[1]]()
          for j, metric in ipairs(group[2]) do
              chips[metric[1]]()
              assert(state.group == i and state.metric == j)
          end
      end
      chips['Copy selected data (CSV)']()
      assert(string.find(copied, 'Player3'))
    )");
  }

  // FAF's own screen comes for a campaign, without the Remastered look, after a fault, and on the player's word.
  TEST_F(
    LuaMatchReport,
    TheClassicScreenStaysWithinReach
  )
  {
    Run(R"(
      function CreateSkirmishScreen() classic = (classic or 0) + 1 end
      function WARN() end
      function import() return report end
      looks = true
      report = {Enabled = function() return looks end, Close = function() closed = true end, Open = function() error('fail') end}
    )");
    Run(ReadFile(std::string(SCFA_HOOK_LUA_DIR) + "/ui/dialogs/score.lua"));
    Run(R"(
      CreateSkirmishScreen(true, false)
      ScfaUi_Svg = true
      CreateSkirmishScreen(true, true)
      CreateSkirmishScreen(true, false)
      assert(closed and classic == 3)
      report.Open = function(_,_,_,back) goBack = back return {root = 42} end
      CreateSkirmishScreen(true, false)
      assert(dialog == 42)
      goBack()
      assert(not dialog and classic == 4)
      looks, dialog = false, false
      CreateSkirmishScreen(true, false)
      assert(not dialog and classic == 5)
    )");
  }
} // namespace
