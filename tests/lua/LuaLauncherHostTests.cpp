// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The launcher's Create game dialog and its background battle, without a renderer or a real game server.

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  class LuaLauncherHost : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      LoadLauncherLang();
      Run(R"(
        function noop() end
        LOG, ConExecute, FafOnline_RequestServerGame = noop, noop, noop
        data = {}
        function GetFrontEndData(key) return data[key] end
        function SetFrontEndData(key, value) data[key] = value end
        function SessionIsActive() return session ~= nil end
        function SessionGetScenarioInfo() return { Options = { ScfaMenuBattle = session == 'menu' } } end
        exits, calls = 0, 0
        function ExitGame() exits = exits + 1 end
        function FafOnline_Status() return { serverCount = 1, login = 'Player', loadedMod = 'faf' } end
        function FafOnline_HostServerGame(request)
          calls = calls + 1
          if SessionIsActive() then return false, 'a game is already running' end
          if refusal then return false, refusal end
          hosted = request
          return true
        end

        scenario = '/maps/setons_clutch/setons_clutch_scenario.lua'
        function DiskFindFiles() return { scenario } end
        local edge = { Set = noop }
        local function Control()
          return { Left = edge, Right = edge, Top = edge, Bottom = edge, Width = edge, Height = edge,
                   SetLabel = noop, SetMap = noop, Paint = noop, Quiet = noop, Destroy = noop }
        end
        local theme = { Colors = {}, Low = function() return false end, Scale = function(n) return n end,
          SetVisible = noop, SetColor = noop,
          SetText = noop, Title = Control, Text = Control, Caption = Control, Cell = Control, Panel = Control,
          Tip = Control, Checkbox = Control, Paragraph = function()
            return { Left = edge, Right = edge, Top = edge, SetText = function(self, text) inlineError = text end }
          end }
        function theme.TextField(parent, width, hint)
          local field = Control()
          local text = hint == 'None: anyone signed in can join' and '1234' or ''
          field.edit = { SetText = function(self, value) text = value end, GetText = function() return text end }
          field.Refresh, field.OnChange = noop, noop
          return field
        end
        function theme.Button(parent, name, click) local c = Control() c.onClick = click return c end
        function theme.Choice(parent, name, width, pick) local c = Control() c.onPick = pick return c end
        local widgets = { FrameUnits = function() return 1280, 720 end, MapPicture = noop, LocalScenario = noop,
          Modal = function() return { panel = Control(), Destroy = noop } end,
          Message = function(root, title, text) message = text end }
        function widgets.VirtualList()
          local list = Control()
          function list:SetItems(items) self.items = items end
          function list:Selected() return self.items[1] end
          function list:IndexOf() return 1 end
          list.ScrollSetTop = noop
          return list
        end
        function import(path)
          if path == '/scfa/modules/lua/ui/launcher/lang.lua' then return launcherLang end
          if path == '/scfa/modules/lua/ui/launcher/battle.lua' then return battle end
          if path == '/scfa/modules/lua/ui/launcher/switchmod.lua' then return switchMod end
          if path == '/scfa/modules/lua/ui/launcher/theme.lua' then return theme end
          if path == '/scfa/modules/lua/ui/launcher/widgets.lua' then return widgets end
          if path == '/scfa/modules/lua/ui/launcher/gamecards.lua' then
            return { FeaturedMods = {}, ModName = function(mod) return mod end } end
          -- The dialog's fixed parts are built from layout specs: fields through the theme's stand-in, so the join
          -- code still gets its text, and everything else as a plain control.
          if path == '/scfa/modules/lua/ui/core/ui.lua' then return { Build = function(parent, specs)
            local built = {}
            for _, spec in specs do
              if spec.id then
                built[spec.id] = spec[1] == 'field' and theme.TextField(parent, spec.width, spec.hint) or Control()
              end
            end
            return built
          end } end
          if path == '/lua/maui/layouthelpers.lua' then return { AtLeftTopIn = noop, AtRightTopIn = noop,
            AtTopIn = noop, AtRightIn = noop, AtBottomIn = noop } end
          if path == '/lua/user/prefs.lua' then return { GetFromCurrentProfile = noop, SetToCurrentProfile = noop } end
          if path == '/lua/ui/uimain.lua' then return { SetEscapeHandler = noop } end
          if path == '/lua/ui/maputil.lua' then return { LoadScenario = function()
            return { Configurations = { standard = { teams = { { armies = { 1, 2, 3, 4 } } } } } }
          end } end
          return {}
        end
      )");
      std::ifstream battle(SCFA_LAUNCHER_LUA_DIR "/battle.lua", std::ios::binary);
      std::ifstream launcher(SCFA_LAUNCHER_LUA_DIR "/launcher.lua", std::ios::binary);
      std::ifstream switchMod(SCFA_LAUNCHER_LUA_DIR "/switchmod.lua", std::ios::binary);
      ASSERT_TRUE(battle.good() && launcher.good() && switchMod.good());
      Run(std::string(std::istreambuf_iterator<char>(switchMod), {}) + R"(
        switchMod = { ModForMaps = ModForMaps, Possible = Possible, Switch = Switch, TakeAction = TakeAction })");
      Run(std::string(std::istreambuf_iterator<char>(battle), {}) + R"(
        battle = { Leave = Leave, TakePending = TakePending }
        function StartLoading() loading = true end
      )");
      Run(std::string(std::istreambuf_iterator<char>(launcher), {}) + R"(
        function CreateOnPC()
          current = setmetatable({ page = 'online', Refresh = noop }, Launcher)
          local dialog = OpenHostDialog(current)
          for _, choice in dialog.whereChoices do
            if choice.value == 'own' then choice.onPick(choice) end
          end
          assert(dialog.PickMap('setons_clutch'))
          dialog.SetPlayers(3)
          dialog.createButton.onClick()
        end
        function NewLauncher(fields) return setmetatable(fields, Launcher) end
        function SetCurrent(launcher) current = launcher end
        function Current() return current end
        function Resume()
          session = nil
          local action = Battle.TakePending()
          if action then setmetatable({ Refresh = noop }, Launcher):ResumeAfterBattle(action) end
        end
      )");
    }
  };

  TEST_F(
    LuaLauncherHost,
    StartingAgainOnAnotherModLeavesTheScreenUntilTheCallerIsDone
  )
  {
    // The dialog or page that asked goes on after it, and repaints controls of the launcher's screen.
    Run(R"(
      threads, quits = {}, 0
      function ForkThread(run) table.insert(threads, run) end
      function ExitApplication() quits = quits + 1 end
      function FafOnline_RestartOn(mod, action) restarted = mod .. ' ' .. action.kind return true end
      root = { Destroy = function(self) self.gone = true end }
      launcher = NewLauncher({ page = 'online', root = root, StopSounds = noop })
      assert(launcher:HostRequest({ map = 'scmp_009', mod = 'coop' }))
      assert(restarted == 'coop host')
    )");
    EXPECT_TRUE(Bool("return root.gone == nil"));
    EXPECT_EQ(Num("return quits"), 0.0);
    Run("for _, run in threads do run() end");
    EXPECT_TRUE(Bool("return root.gone == true"));
    EXPECT_EQ(Num("return quits"), 1.0);
  }

  // On co-op's files a skirmish map has no start positions: after a co-op game was joined, the lobby had two closed
  // slots.
  TEST_F(
    LuaLauncherHost,
    ASkirmishLeavesTheFilesOfCoopFirst
  )
  {
    Run(R"(
      ForkThread = noop
      function FafOnline_Status() return { loadedMod = loaded } end
      function FafOnline_RestartOn(mod, action)
        if refusal then return false, refusal end
        restarts, asked = restarts + 1, action
        return mod == 'faf'
      end
      function On(mod)
        loaded, restarts, opened, page = mod, 0, 0, nil
        launcher = NewLauncher({ page = 'online', StopSounds = noop,
          TutorialPrompt = function(self, go) go() end,
          OpenScreen = function(self, name) assert(name == 'Skirmish') opened = opened + 1 end,
          ShowPage = function(self, name) page = name end })
        return launcher
      end)");
    for (const char* const mod : {"coop", "tutorials"}) {
      Run("On('" + std::string(mod) + "'):Skirmish()");
      EXPECT_EQ(Num("return restarts"), 1.0) << mod;
      EXPECT_EQ(Num("return opened"), 0.0) << mod;
    }
    // The new start goes on with it, on the page it was asked for on, without a sign-in to FAF. A join waits for one.
    Run(R"(
      function GetSystemTimeSeconds() return 10 end
      On('faf')
      launcher.resume, launcher.resumeSince = asked, 0
      launcher:ResumeWithoutLobby())");
    EXPECT_EQ(Num("return opened"), 1.0);
    EXPECT_EQ(Num("return restarts"), 0.0);
    EXPECT_EQ(Str("return page"), "online");
    Run(R"(
      launcher.resume = { kind = 'join' }
      launcher:ResumeWithoutLobby())");
    EXPECT_EQ(Str("return launcher.resume.kind"), "join");
    // Any other featured mod keeps its skirmish, and so does co-op when the game can't start again.
    Run("On('nomads'):Skirmish()");
    EXPECT_EQ(Num("return opened + restarts * 10"), 1.0);
    Run("refusal = 'a match is running' On('coop'):Skirmish()");
    EXPECT_EQ(Num("return opened + restarts * 10"), 1.0);
  }

  // The player is signed in already when the menus come up on the other files, so a page asks while it is built: what
  // was asked for waits until they stand.
  TEST_F(
    LuaLauncherHost,
    WhatWasAskedForWaitsUntilTheMenusStand
  )
  {
    Run(R"(
      function GetSystemTimeSeconds() return 10 end
      launcher = NewLauncher({ page = 'online', resume = { kind = 'coopsolo', map = 'm' }, resumeSince = 0,
        resumeHeld = true, PlayCoopAlone = function(self, map) played = map return true end })
      launcher:Resume({ lobby = 'signedin' }))");
    EXPECT_TRUE(Bool("return played == nil and launcher.resume ~= false"));
    Run("launcher.resumeHeld = false launcher:ResumeWithoutLobby()");
    EXPECT_EQ(Str("return played"), "m");
  }

  // The files of the mod it went to are checked before the game is created, as the check before was for the others.
  TEST_F(
    LuaLauncherHost,
    AGameOnAnotherModsFilesIsHostedOnceTheyAreChecked
  )
  {
    Run(R"(
      function GetSystemTimeSeconds() return 10 end
      function FafOnline_Host(request) hosts = (hosts or 0) + 1 hosted = request return true end
      function On(answer, why)
        launcher = NewLauncher({ page = 'online', resume = { kind = 'host', map = 'm', mod = 'coop' }, resumeSince = 0,
          updates = { BeforeMatch = function(self, after) kept = after return answer, why end } })
        launcher:Resume({ lobby = 'signedin' })
      end
      On('later'))");
    EXPECT_TRUE(Bool("return hosts == nil and launcher.lastError == nil"));
    EXPECT_TRUE(Bool("return kept.method == 'HostRequest' and kept.args[1].map == 'm' and kept.args[1].kind == nil"));
    Run("On(nil, 'too new')");
    EXPECT_TRUE(Bool("return hosts == nil and string.find(launcher.lastError, 'too new') ~= nil"));
    Run("On('go')");
    EXPECT_TRUE(Bool("return hosts == 1 and hosted.mod == 'coop'"));
  }

  // Co-op and FAF's usual game change places without a new start: the menus' Lua is made anew on the other files and
  // goes on with what was asked for.
  TEST_F(
    LuaLauncherHost,
    ChangesTheFilesInPlaceWhereItCan
  )
  {
    Run(R"(
      threads, built, texts, loaded = {}, 0, 0, 'faf'
      function ForkThread(run) table.insert(threads, run) end
      function doscript(path) assert(path == '/lua/system/Localization.lua') texts = texts + 1 end
      function DiskForgetFileInfo() forgot = true end
      function EngineStartFrontEndUI() built = built + 1 aliveThen, forgotThen = alive, forgot end
      function ExitApplication() error('the game must not end') end
      function FafOnline_Status() return { loadedMod = loaded } end
      function FafOnline_SwitchTo(mod) if refusal then return false, refusal end loaded = mod return true end
      function FafOnline_RestartOn(mod, action) restarted = mod .. ' ' .. action.kind return true end
      __modules = { lobby = {}, launcher = {} }
      alive = true
      launcher = NewLauncher({ page = 'online', StopSounds = noop })
      SetCurrent({ root = { Destroy = function() alive = false end } })
      assert(launcher:RestartOn('coop', { kind = 'join', uid = 7 })))");
    EXPECT_EQ(Str("return loaded"), "coop");
    // The page that asked still paints itself: its modules go in the next frame.
    EXPECT_EQ(Num("return built"), 0.0);
    EXPECT_TRUE(Bool("return __modules.lobby ~= nil"));
    Run("for _, run in threads do run() end");
    EXPECT_EQ(Num("return built"), 1.0);
    EXPECT_EQ(Num("return texts"), 1.0);
    EXPECT_TRUE(Bool("return next(__modules) == nil and restarted == nil"));
    EXPECT_TRUE(Bool("return forgotThen == true"));
    // The old launcher has ended by then: a thread of its that still waits finds another one, or none, and stops.
    EXPECT_TRUE(Bool("return aliveThen == false and Current() == false and launcher.left == true"));
    // The new menus take the action up, once.
    EXPECT_TRUE(Bool("local a = switchMod.TakeAction() return a.kind == 'join' and a.uid == 7"));
    EXPECT_TRUE(Bool("return switchMod.TakeAction() == nil"));
  }

  TEST_F(
    LuaLauncherHost,
    StartsAgainWhereTheFilesCantChangeInPlace
  )
  {
    Run(R"(
      ForkThread = noop
      function FafOnline_Status() return { loadedMod = 'faf' } end
      function FafOnline_SwitchTo() switches = (switches or 0) + 1 return false, 'a map is loading' end
      function FafOnline_RestartOn(mod, action) restarted = mod .. ' ' .. action.kind return true end
      launcher = NewLauncher({ page = 'online', root = { Destroy = noop }, StopSounds = noop })
      assert(launcher:RestartOn('coop', { kind = 'join' })))");
    EXPECT_EQ(Str("return restarted"), "coop join"); // refused in place
    EXPECT_TRUE(Bool("return switchMod.TakeAction() == nil"));
    // Another mod may hook what the menus' Lua runs only as it is made.
    for (const std::string mod : {"nomads", "tutorials"}) {
      Run("assert(launcher:RestartOn('" + mod + "', { kind = 'join' }))");
      EXPECT_EQ(Str("return restarted"), mod + " join");
    }
    EXPECT_EQ(Num("return switches"), 1.0);
  }

  // After a co-op game the Maps page and the Create game dialog host on FAF's usual files again.
  TEST_F(
    LuaLauncherHost,
    AMapOfThePlayersOwnIsNotHostedOnTheFilesOfCoop
  )
  {
    EXPECT_EQ(Str("return switchMod.ModForMaps({ loadedMod = 'coop' })"), "faf");
    EXPECT_EQ(Str("return switchMod.ModForMaps({ loadedMod = 'tutorials' })"), "faf");
    EXPECT_EQ(Str("return switchMod.ModForMaps({ loadedMod = 'fafbeta' })"), "fafbeta");
    EXPECT_EQ(Str("return switchMod.ModForMaps({ loadedMod = '' })"), "");
  }

  TEST_F(
    LuaLauncherHost,
    EndsTheMenuBattleBeforeHostingOnceWithTheChosenSettings
  )
  {
    Run("session = 'menu' CreateOnPC()");
    EXPECT_EQ(Num("return exits"), 1);
    EXPECT_EQ(Num("return calls"), 0);
    Run("Resume() Resume()");
    EXPECT_EQ(Num("return calls"), 1);
    EXPECT_TRUE(Bool(R"(
      return hosted ~= nil and hosted.map == 'setons_clutch' and hosted.scenario == scenario and
             hosted.name == "Player's game" and hosted.seats == 3 and hosted.code == '1234'
    )"));
  }

  TEST_F(
    LuaLauncherHost,
    AlsoWaitsForALoadingBattleAndReportsALaterRefusal
  )
  {
    Run("StartLoading() CreateOnPC()");
    EXPECT_EQ(Num("return exits"), 1);
    EXPECT_EQ(Num("return calls"), 0);
    Run("refusal = 'port in use' Resume()");
    EXPECT_EQ(Num("return calls"), 1);
    EXPECT_EQ(Str("return message"), "Could not start the server: port in use");
  }

  TEST_F(
    LuaLauncherHost,
    HostsImmediatelyWithoutABattle
  )
  {
    Run("CreateOnPC()");
    EXPECT_EQ(Num("return exits"), 0);
    EXPECT_EQ(Num("return calls"), 1);
    EXPECT_TRUE(Bool("return hosted ~= nil and battle.TakePending() == nil"));
  }

  TEST_F(
    LuaLauncherHost,
    NeverEndsAPlayerGameAndKeepsTheRefusalInTheDialog
  )
  {
    Run("session = 'player' CreateOnPC()");
    EXPECT_EQ(Num("return exits"), 0);
    EXPECT_EQ(Str("return inlineError"), "Could not start the server: a game is already running");
    EXPECT_TRUE(Bool("return hosted == nil and battle.TakePending() == nil"));
  }
} // namespace
