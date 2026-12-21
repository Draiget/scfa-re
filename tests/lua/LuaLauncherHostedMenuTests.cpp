// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// The main menu opened from a FAF lobby (data/scfa/modules/lua/ui/room/hostbrowser.lua and launcher.lua's
// OpenHostedMenu) without a launcher or a live FAF session: returning keeps the room, leaving and switching games ask
// first, and the menu's own actions can't start a second session. Each test appends its checks to the module's source
// and runs them as one chunk, so they can replace the module's local window builders.

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  using LuaLauncherHostedMenu = scfa_lua_tests::LuaFixture;

  [[nodiscard]] std::string ReadLuaFile(
    const std::string& path
  )
  {
    std::ifstream in(path, std::ios::binary);
    EXPECT_TRUE(in.good()) << path;
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
  }

  TEST_F(
    LuaLauncherHostedMenu,
    ReturningKeepsTheRoomAndLeavingAsksFirst
  )
  {
    Run(R"LUA(
      local function noop() end
      local function control()
          return { Depth = { Set = noop }, Destroy = function(self) if self.OnDestroy then self.OnDestroy() end end,
                   SetLabel = function(_, s) returnLabel = s end }
      end
      buttons, escapes, exits = {}, 1, 0
      local ui = setmetatable({
          Group = control, Rect = control, Colors = {}, Cell = control,
          FrameUnits = function() return 1280, 720 end,
          Button = function(_, label, click) buttons[label] = click return control() end,
          Modal = function() return { panel = {}, Destroy = noop } end,
          PushEscapeHandler = function() escapes = escapes + 1 end,
          PopEscapeHandler = function() escapes = escapes - 1 end,
          OpenHostedMenu = function(_, back, confirm) switch = confirm end,
          ReturnToMenu = function() exits = exits + 1 end,
          FindListedGame = function(uid) return { uid = uid } end,
      }, { __index = function() return noop end })
      function import() return ui end
      function FafOnline_Status() return { lobby = 'signedin', match = 'running', matchGame = '1' } end
      function SetFrontEndData(_, target) pending = target end
      local players = { { Human = true, PlayerName = 'Host' }, { Human = true, PlayerName = 'Guest' }, { Human = false } }
      local info = { PlayerOptions = { pairs = function() return ipairs(players) end },
                     Observers = { pairs = function() return ipairs({ { PlayerName = 'Observer' } }) end } }
      view = { root = control(), title = { shown = 'Game' }, match = { state = 'open' }, api = {
          IsHost = function() return host end, IsSinglePlayer = function() return false end,
          GameInfo = function() return info end, NumSlots = function() return 12 end } }
      host = false
    )LUA");
    Run(ReadLuaFile(std::string(SCFA_LAUNCHER_LUA_DIR) + "/../room/hostbrowser.lua") + R"LUA(
      -- A guest: two players of twelve slots, Return keeps the room, Leave asks and Cancel stays.
      Open(view)
      assert(returnLabel == 'Return to Lobby (2/12)' and not buttons['Close lobby'])
      buttons['Leave lobby']()
      buttons.Cancel()
      buttons['Return to Lobby']()
      assert(not view.browser and exits == 0 and escapes == 1 and not pending)
      -- The host launches while the guest browses: the menu goes, the room stays.
      Open(view)
      view.browser:Destroy()
      assert(not view.browser and exits == 0 and escapes == 1)
      -- A confirmed switch leaves the room and keeps the game to join for the launcher.
      Open(view)
      switch({ uid = '2', source = 'faf', title = 'Next', host = 'Other' })
      buttons['Leave and join']()
      assert(exits == 1 and escapes == 0 and pending.uid == '2')
      -- The host closes the lobby only after confirming it.
      host, escapes, pending, buttons = true, 1, nil, {}
      Open(view)
      assert(buttons['Close lobby'] and not buttons['Leave lobby'])
      buttons['Close lobby']()
      buttons['Close lobby']()
      assert(exits == 2 and escapes == 0 and not pending)
    )LUA");
  }

  TEST_F(
    LuaLauncherHostedMenu,
    TheMenuKeepsTheRoomAndRoutesSwitchesThroughConfirmation
  )
  {
    Run(R"LUA(
      function import(path)
          if string.find(path, 'gamecards.lua', 1, true) then
              return { WhyNotJoinable = function(g) if g.full then return 'Full' end end }
          end
          return { Low = function() return false end, Message = function(_, title) said = title end }
      end
      function FafOnline_Status() return { match = 'running', matchGame = '1', lobby = 'signedin' } end
      function FafOnline_Games() return { { uid = '2', password = true } } end
      function FafOnline_ServerGames() return { { key = '2', name = 'Server game', state = 'lobby' } } end
      function LOG() end
    )LUA");
    Run(ReadLuaFile(std::string(SCFA_LAUNCHER_LUA_DIR) + "/launcher.lua") + R"LUA(
      local returned, switched = 0, 0
      -- Only the window construction and painting are replaced; selection and joins are the launcher's own.
      Build = function(menu)
          assert(menu.hosted and menu.root)
          menu.low, menu.online = false, {}
          menu.ShowPage = function(self, page) self.page = page self:Refresh() end
      end
      RefreshOnline = function(menu) assert(menu.hosted) end
      Launcher.TakePendingJoin = function() error('must not consume a join while hosting') end
      local menu = OpenHostedMenu({}, function() returned = returned + 1 end,
          function(game) assert(game.uid == '2') switched = switched + 1 end)
      assert(menu.page == 'online' and menu.lastStatus.match == 'running')
      assert(not menu:WatchReplay('example') and not menu:HostRequest({}))
      -- A co-op mission alone and a restart on another featured mod would end the room too.
      said = nil
      assert(not menu:PlayCoopAlone('coop_mission') and said == 'In a lobby')
      said = nil
      assert(not menu:RestartOn('coop', 'join') and said == 'In a lobby')
      -- A full game neither switches nor returns.
      menu:JoinGame({ uid = '3', full = true })
      assert(switched == 0 and returned == 0)
      -- A listed FAF game (through the list's Join, password and all) and a game on our servers both ask to switch.
      menu.online.selected = FindListedGame('2', false)
      assert(menu.online.selected.password)
      menu:JoinSelected()
      menu:JoinGame(FindListedGame('2', true))
      assert(switched == 2 and returned == 0)
      -- The player's own game returns to the room.
      menu:JoinGame({ uid = '1' })
      assert(returned == 1)
    )LUA");
  }

  TEST_F(
    LuaLauncherHostedMenu,
    AConfirmedSwitchWaitsForTheRoomToCloseAndSurvivesANewLauncher
  )
  {
    Run(R"LUA(
      function import(path)
          if string.find(path, 'gamecards.lua', 1, true) then
              return { WhyNotJoinable = function() end }
          end
          return { Low = function() return false end, Message = function() end }
      end
      frontEnd = { scfaHostedRoomJoin = { uid = '2', server = false } }
      function GetFrontEndData(key) return frontEnd[key] end
      function SetFrontEndData(key, value) frontEnd[key] = value end
      function FafOnline_Games() return { { uid = '2' } } end
      function FafOnline_ServerGames() return {} end
      function LOG() end
    )LUA");
    Run(ReadLuaFile(std::string(SCFA_LAUNCHER_LUA_DIR) + "/launcher.lua") + R"LUA(
      local joined = {}
      local function NewLauncher(match)
          local menu = setmetatable({ lastStatus = { lobby = 'signedin', match = match } }, Launcher)
          menu.JoinGame = function(self, game) table.insert(joined, game.uid) end
          return menu
      end
      -- The room is still closing: nothing is taken, and the switch stays for the next launcher.
      NewLauncher('running'):TakePendingJoin()
      assert(table.getn(joined) == 0 and frontEnd.scfaHostedRoomJoin.uid == '2')
      -- A launcher built again once the room has closed joins the chosen game, once.
      local menu = NewLauncher('idle')
      menu:TakePendingJoin()
      menu:TakePendingJoin()
      assert(table.getn(joined) == 1 and joined[1] == '2' and not frontEnd.scfaHostedRoomJoin)
    )LUA");
  }
} // namespace
