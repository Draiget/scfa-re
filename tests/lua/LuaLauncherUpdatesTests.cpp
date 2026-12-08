// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Vladislav Smetannikov and contributors. No license is granted; see LEGAL.md.
// The launcher's update notice (data/scfa/modules/lua/ui/launcher/updates.lua) without the launcher: which
// releases a build is offered, and whether it installs them by itself or only shows the download page (issue #525).

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  class LuaLauncherUpdates : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      std::ifstream in(FAF_LAUNCHER_UPDATES_LUA, std::ios::binary);
      ASSERT_TRUE(in.good()) << FAF_LAUNCHER_UPDATES_LUA;
      const std::string source{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
      // What the file imports and calls, and the engine's side of updates as a test sets it.
      Run(R"(
        option = true
        function LOG() end
        function WARN() end
        function HasCommandLineArg() return false end
        function GetSystemTimeSeconds() return 0 end
        function import(path)
          if path == '/lua/user/prefs.lua' then
            return { GetOption = function() return option end, GetFromCurrentProfile = function() end,
                     SetToCurrentProfile = function() end }
          elseif path == '/lua/version.lua' then
            return { GetVersion = function() return '3840' end }
          end
          return {}
        end
        function GetEngineInfo() return { Version = running } end
        system = { canInstall = true, why = '' }
        function ScfaUpdate_System() return system end
        started = {}
        function ScfaUpdate_Start(release) table.insert(started, release.tag_name) return true end
        state = { state = 'idle', key = '' }
        function ScfaUpdate_State() return state end
        installs = {}
        function ScfaUpdate_Install(restart) table.insert(installs, restart) return installOk ~= false, 'no setup' end
        notes = {}
        launcher = { notify = { Add = function(self, kind, title) table.insert(notes, title) end } }
        function Signed(tag)
          return { tag_name = tag, assets = { { name = 'release.json' }, { name = 'release.json.sig' } } }
        end
        function NewerTags(version, tags)
          local list = {}
          for _, tag in tags do
            table.insert(list, { tag_name = tag })
          end
          local out = ''
          for _, release in Newer(list, version) do
            out = out .. release.tag_name .. ' '
          end
          return out
        end)");
      Run(source);
    }
  };

  TEST_F(
    LuaLauncherUpdates,
    AReleaseBuildIsOfferedNewerReleasesOnly
  )
  {
    const std::string tags =
      "{'2026.11.015', '2026.11.017', '2026.12.001', '2026.11.018-nightly', '2026.11.016', 'v1.1.2'}";
    EXPECT_EQ(Str("return NewerTags('2026.11.016', " + tags + ")"), "2026.12.001 2026.11.017 ");
    EXPECT_EQ(Str("return NewerTags('2026.12.001', " + tags + ")"), "");
  }

  TEST_F(
    LuaLauncherUpdates,
    ANightlyTakesNightliesAndTheReleaseOfItsNumber
  )
  {
    EXPECT_EQ(
      Str("return NewerTags('2026.11.016-nightly', {'2026.11.016', '2026.11.017-nightly', '2026.11.015'})"),
      "2026.11.017-nightly 2026.11.016 "
    );
  }

  // 2026.11.016's players are told about 017 although their build can't install it.
  TEST_F(
    LuaLauncherUpdates,
    ADirtyBuildIsStillOfferedNewerReleases
  )
  {
    EXPECT_EQ(Str("return NewerTags('2026.11.016-51b37d2-dirty', {'2026.11.016', '2026.11.017'})"), "2026.11.017 ");
    EXPECT_EQ(Str("return NewerTags('51b37d2-dirty', {'2026.11.017'})"), "");
    EXPECT_EQ(Str("return NewerTags('', {'2026.11.017'})"), "");
  }

  TEST_F(
    LuaLauncherUpdates,
    DraftsAndPreReleasesAreLeftOut
  )
  {
    EXPECT_EQ(
      Num(R"(return table.getn(Newer({{ tag_name = '2026.11.017', draft = true },
                                      { tag_name = '2026.11.018', prerelease = true }}, '2026.11.016')))"),
      0.0
    );
    EXPECT_EQ(Num("return table.getn(Newer(nil, '2026.11.016'))"), 0.0);
  }

  TEST_F(
    LuaLauncherUpdates,
    ASignedReleaseDownloadsAndInstallsWhenTheGameCloses
  )
  {
    Run(R"(
      running = '2026.11.016'
      updates = Create(launcher)
      updates:Offer(Signed('2026.11.017'))
      updates:Offer(Signed('2026.11.017')))");
    EXPECT_EQ(Str("return started[1]"), "2026.11.017");
    EXPECT_EQ(Str("return notes[1]"), "Downloading 2026.11.017");
    Run("state = { state = 'ready', key = '2026.11.017' } updates:PollStaging() updates:PollStaging()");
    EXPECT_EQ(Num("return table.getn(installs)"), 1.0); // set up once, whatever the polls
    EXPECT_FALSE(Bool("return installs[1]"));
    EXPECT_EQ(Str("return notes[table.getn(notes)]"), "2026.11.017 is ready");
  }

  TEST_F(
    LuaLauncherUpdates,
    ABuildThatCannotInstallGetsTheDownloadPageAndWhy
  )
  {
    Run(R"(
      running = '2026.11.016-51b37d2-dirty'
      system = { canInstall = false, why = 'this is a development build' }
      updates = Create(launcher)
      updates:Offer(Signed('2026.11.017'))
      updates:Offer(Signed('2026.11.017')))");
    EXPECT_EQ(Num("return table.getn(started)"), 0.0);
    EXPECT_EQ(Num("return table.getn(notes)"), 1.0); // told once
    EXPECT_EQ(Str("return notes[1]"), "Update available: 2026.11.017");
    EXPECT_EQ(Str("return updates.autoWhy"), "This build can't update itself: this is a development build.");
  }

  TEST_F(
    LuaLauncherUpdates,
    UnsignedReleasesAndTheOptionOffInstallNothing
  )
  {
    Run(R"(
      running = '2026.11.016'
      updates = Create(launcher)
      updates:Offer({ tag_name = '2026.11.017', assets = { { name = 'release.json' } } }))");
    EXPECT_EQ(Num("return table.getn(started)"), 0.0);
    Run("option = false updates:Offer(Signed('2026.11.018'))");
    EXPECT_EQ(Num("return table.getn(started)"), 0.0);
    EXPECT_EQ(Str("return updates.autoWhy"), "Automatic updates are off (Options).");
  }

  TEST_F(
    LuaLauncherUpdates,
    AFailedDownloadOrSetupIsSaidOnce
  )
  {
    Run(R"(
      running = '2026.11.016'
      updates = Create(launcher)
      updates:Offer(Signed('2026.11.017'))
      state = { state = 'failed', key = '2026.11.017', message = 'broke off' }
      updates:PollStaging()
      updates:PollStaging())");
    EXPECT_EQ(Num("return table.getn(notes)"), 2.0);
    EXPECT_EQ(Str("return notes[2]"), "Update not downloaded");
    Run(R"(
      installOk = false
      state = { state = 'ready', key = '2026.11.017' }
      updates:PollStaging()
      updates:PollStaging())");
    EXPECT_EQ(Num("return table.getn(installs)"), 1.0);
    EXPECT_EQ(Str("return notes[3]"), "Update not installed");
    // The same release again an hour later fails again: not said again.
    Run(R"(
      installOk = nil
      state = { state = 'failed', key = '2026.11.017', message = 'broke off' }
      updates:Offer(Signed('2026.11.017'))
      updates:PollStaging())");
    EXPECT_EQ(Num("return table.getn(notes)"), 4.0); // "Downloading" once more, no second failure
    // The next release starts over.
    Run(R"(
      state = { state = 'idle', key = '' }
      updates:Offer(Signed('2026.11.018'))
      state = { state = 'failed', key = '2026.11.018', message = 'broke off' }
      updates:PollStaging()
      updates:PollStaging())");
    EXPECT_EQ(Num("return table.getn(notes)"), 6.0);
    EXPECT_EQ(Str("return notes[6]"), "Update not downloaded");
  }

  // ScfaUpdate_Start refuses a second release once setup waits to install the first.
  TEST_F(
    LuaLauncherUpdates,
    ALaterReleaseWaitsForTheOneSetupInstalls
  )
  {
    Run(R"(
      running = '2026.11.016'
      updates = Create(launcher)
      updates:Offer(Signed('2026.11.017'))
      state = { state = 'ready', key = '2026.11.017' }
      updates:PollStaging()
      function ScfaUpdate_Start() return false end
      updates:Offer(Signed('2026.11.018'))
      updates:PollStaging())");
    EXPECT_EQ(Str("return updates.staging"), "2026.11.017");
    EXPECT_EQ(Str("return updates.armed"), "exit");
    EXPECT_EQ(Num("return table.getn(installs)"), 1.0);
    EXPECT_EQ(Str("return notes[table.getn(notes)]"), "2026.11.017 is ready");
    // The launcher made again after a match.
    Run("updates = Create(launcher) updates:Offer(Signed('2026.11.018')) updates:PollStaging()");
    EXPECT_EQ(Str("return updates.staging"), "2026.11.017");
  }

  // FAF's game files (updates.lua PollGameFiles): checked once signed in; staged ones are offered as a restart, and
  // a start whose apply was refused doesn't send the player round again.
  class LuaLauncherGameFiles : public LuaLauncherUpdates
  {
  protected:
    void SetUp() override
    {
      LuaLauncherUpdates::SetUp();
      Run(R"(
        status = { signIn = 'signedin', loadedMod = 'faf' }
        function FafOnline_Status() return status end
        checks = 0
        function FafGameFiles_Update() checks = checks + 1 return true, '' end
        files = { state = 'working' }
        function FafGameFiles_UpdateState() return files end
        restarts = {}
        function launcher:RestartOn(mod, action) table.insert(restarts, mod .. ' ' .. action.kind) return true end
        updates = Create(launcher))");
    }
  };

  TEST_F(
    LuaLauncherGameFiles,
    NoCheckBeforeSignIn
  )
  {
    Run("status.signIn = 'signedout' updates:PollGameFiles() updates:PollGameFiles()");
    EXPECT_EQ(Num("return checks"), 0.0);
    Run("status.signIn = 'signedin' updates:PollGameFiles() updates:PollGameFiles()");
    EXPECT_EQ(Num("return checks"), 1.0); // one check runs; polls follow it
  }

  TEST_F(
    LuaLauncherGameFiles,
    StagedFilesAreOfferedAsARestart
  )
  {
    Run(R"(
      updates:PollGameFiles()
      files = { state = 'ready', result = 'staged 3842', applyRefused = '' }
      updates:PollGameFiles()
      updates:PollGameFiles())");
    EXPECT_EQ(Num("return updates.stagedGameVersion"), 3842.0);
    EXPECT_EQ(Num("return table.getn(notes)"), 1.0);
    EXPECT_EQ(Str("return notes[1]"), "FAF game version 3842 downloaded");
    Run("updates:RestartForGameFiles()");
    EXPECT_EQ(Str("return restarts[1]"), "faf gamefiles");
    EXPECT_EQ(Num("return checks"), 1.0); // the next check is an hour away
  }

  TEST_F(
    LuaLauncherGameFiles,
    CurrentFilesChangeNothing
  )
  {
    Run("updates:PollGameFiles() files = { state = 'ready', result = 'current 3842' } updates:PollGameFiles()");
    EXPECT_TRUE(Bool("return updates.stagedGameVersion == nil"));
    EXPECT_EQ(Num("return table.getn(notes)"), 0.0);
  }

  TEST_F(
    LuaLauncherGameFiles,
    ARefusedApplyDoesNotRestartAgain
  )
  {
    Run(R"(
      updates:PollGameFiles()
      files = { state = 'ready', result = 'staged 3842', applyRefused = 'lua.nx2 can not be replaced' }
      updates:PollGameFiles())");
    EXPECT_TRUE(Bool("return updates.stagedGameVersion == nil"));
    EXPECT_EQ(Str("return notes[1]"), "FAF game version 3842 not installed");
    EXPECT_EQ(Num("return table.getn(restarts)"), 0.0);
  }

  TEST_F(
    LuaLauncherGameFiles,
    AStartWithoutFafFilesStopsChecking
  )
  {
    Run(R"(
      function FafGameFiles_Update() checks = checks + 1 return false, "the game runs on a replay's own game files" end
      updates:PollGameFiles()
      updates:PollGameFiles())");
    EXPECT_EQ(Num("return checks"), 1.0);
  }
  // Every launcher file compiles in the game's Lua: one that doesn't takes the whole launcher with it.
  class LuaLauncherFiles : public scfa_lua_tests::LuaFixture
  {};

  TEST_F(
    LuaLauncherFiles,
    EveryLauncherFileCompiles
  )
  {
    int files = 0;
    for (const auto& entry : std::filesystem::directory_iterator(SCFA_LAUNCHER_LUA_DIR)) {
      if (entry.path().extension() != ".lua") {
        continue;
      }
      std::ifstream in(entry.path(), std::ios::binary);
      const std::string source{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
      std::string message;
      EXPECT_EQ(Load(source, &message), 0) << entry.path().filename().string() << ": " << message;
      ++files;
    }
    EXPECT_GT(files, 20);
  }

  // The battle behind the launcher (battle.lua): silent unless Options > Battle sound plays it, and the player's
  // volumes back once it ends.
  class LuaLauncherBattleSound : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      std::ifstream in(std::string(SCFA_LAUNCHER_LUA_DIR) + "/battle.lua", std::ios::binary);
      ASSERT_TRUE(in.good());
      const std::string source{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
      Run(R"(
        function LOG() end
        function WARN() end
        function HasCommandLineArg() return false end
        options = {}
        music = { NotifyBattle = 'faf', StartBattleMusic = 'faf', StartPeaceMusic = 'faf', PlayMusic = 'faf' }
        function import(path)
          if path == '/lua/user/prefs.lua' then
            return { GetOption = function(key) return options[key] end }
          elseif path == '/lua/UserMusic.lua' then
            return music
          end
          return {}
        end
        volumes = { World = 0.8, VO = 0.6, Music = 0.5, Interface = 0.7 }
        function GetVolume(category) return volumes[category] end
        function SetVolume(category, value) volumes[category] = value end
        frontEnd = {}
        function GetFrontEndData(key) return frontEnd[key] end
        function SetFrontEndData(key, value) frontEnd[key] = value end
        -- Forked threads run one wait at a time: Step() resumes each live one once.
        threads = {}
        function ForkThread(fn) table.insert(threads, coroutine.create(fn)) end
        function WaitSeconds() coroutine.yield() end
        function Step()
          for _, thread in threads do
            if coroutine.status(thread) ~= 'dead' then
              local ok, why = coroutine.resume(thread)
              if not ok then error(why) end
            end
          end
        end
        function Alive()
          for _, thread in threads do
            if coroutine.status(thread) ~= 'dead' then return true end
          end
          return false
        end
        inBattle = true
        function SessionIsActive() return inBattle end
        function SessionGetScenarioInfo() return { Options = { FafreMenuBattle = true } } end
        function ExitGame() end)");
      Run(source);
    }
  };

  TEST_F(
    LuaLauncherBattleSound,
    SilentByDefaultAndBackAfterwards
  )
  {
    Run("SilenceBattle()");
    EXPECT_EQ(Num("return volumes.World"), 0.0);
    EXPECT_EQ(Num("return volumes.VO"), 0.0);
    EXPECT_EQ(Num("return volumes.Music"), 0.5);                      // the launcher's own menu music
    EXPECT_NEAR(Num("return volumes.Interface"), 0.7, 1e-6);          // its clicks
    EXPECT_EQ(Str("return type(music.StartPeaceMusic)"), "function"); // FAF's game music no longer plays
    Run("SilenceBattle()"); // a second build of the game's UI keeps the player's values, not the zeros
    Run("RestoreSound()");
    EXPECT_NEAR(Num("return volumes.World"), 0.8, 1e-6);
    EXPECT_NEAR(Num("return volumes.VO"), 0.6, 1e-6);
    Run("volumes.World = 0.3 RestoreSound()"); // nothing kept any more: nothing changes
    EXPECT_NEAR(Num("return volumes.World"), 0.3, 1e-6);
  }

  TEST_F(
    LuaLauncherBattleSound,
    TheOptionPlaysTheBattle
  )
  {
    Run("options.scfa_menu_battle_sound = true SilenceBattle()");
    EXPECT_NEAR(Num("return volumes.World"), 0.8, 1e-6);
    EXPECT_EQ(Str("return music.StartPeaceMusic"), "faf");
    EXPECT_TRUE(Bool("return frontEnd.scfa_battle_volumes == nil"));
  }

  TEST_F(
    LuaLauncherBattleSound,
    TheFrontEndPutsTheVolumesBack
  )
  {
    // The battle ended some other way (the game closed it): the front end's launcher restores them.
    Run("SilenceBattle() FrontEnd()");
    EXPECT_NEAR(Num("return volumes.World"), 0.8, 1e-6);
    EXPECT_NEAR(Num("return volumes.VO"), 0.6, 1e-6);
  }

  TEST_F(
    LuaLauncherBattleSound,
    TheWatchFollowsTheOptionsPage
  )
  {
    Run("SilenceBattle() Step()"); // the watch waits its first second
    // Options > Apply during the battle sets the effects volume again (and saves it): down again at once.
    Run("options.fx_volume = 50 volumes.World = 0.5 Step()");
    EXPECT_EQ(Num("return volumes.World"), 0.0);
    EXPECT_NEAR(Num("return frontEnd.scfa_battle_volumes.World"), 0.5, 1e-6);
    // Battle sound turned on while the battle runs: sound and FAF's music come back at once.
    Run("options.scfa_menu_battle_sound = true Step()");
    EXPECT_NEAR(Num("return volumes.World"), 0.5, 1e-6);
    EXPECT_NEAR(Num("return volumes.VO"), 0.6, 1e-6);
    EXPECT_EQ(Str("return music.StartPeaceMusic"), "faf");
    // And off again: silent again.
    Run("options.scfa_menu_battle_sound = false Step()");
    EXPECT_EQ(Num("return volumes.World"), 0.0);
    EXPECT_EQ(Str("return type(music.StartPeaceMusic)"), "function");
  }

  TEST_F(
    LuaLauncherBattleSound,
    AMatchEndsTheWatch
  )
  {
    // A FAF match ends the battle: silent while its session closes, the watch stops, and the match's UI (the
    // gamemain hook) puts the player's volumes and FAF's music back.
    Run("SilenceBattle() Step() EndForMatch() Step()");
    EXPECT_EQ(Num("return volumes.World"), 0.0);
    EXPECT_FALSE(Bool("return Alive()"));
    Run("OnOtherGameUI()");
    EXPECT_NEAR(Num("return volumes.World"), 0.8, 1e-6);
    EXPECT_NEAR(Num("return volumes.VO"), 0.6, 1e-6);
    EXPECT_EQ(Str("return music.StartPeaceMusic"), "faf");
  }

  TEST_F(
    LuaLauncherBattleSound,
    AZeroSetDuringTheBattleStays
  )
  {
    // The player turns effects off in Options while the battle runs: 0 is what comes back, not the old 0.8.
    Run("SilenceBattle() Step() options.fx_volume = 0 options.vo_volume = 40 Step() Leave('Join') Step()");
    EXPECT_EQ(Num("return volumes.World"), 0.0);
    Run("FrontEnd()");
    EXPECT_EQ(Num("return volumes.World"), 0.0);
    EXPECT_NEAR(Num("return volumes.VO"), 0.4, 1e-6);
  }

  TEST_F(
    LuaLauncherBattleSound,
    NoSoundGivesNoVolumes
  )
  {
    // With /nosound the engine's GetVolume pushes nothing and hands back its argument.
    Run("function GetVolume(category) return category end SilenceBattle() Step() Step() RestoreSound()");
    EXPECT_EQ(Num("return volumes.World"), 0.0); // the stub keeps the last SetVolume: never a string
    EXPECT_TRUE(Bool("return frontEnd.scfa_battle_volumes == false"));
    EXPECT_TRUE(Bool("return Alive()"));
  }

  TEST_F(
    LuaLauncherFiles,
    TheOptionsFileCompiles
  )
  {
    std::ifstream in(std::string(SCFA_LAUNCHER_LUA_DIR) + "/../../../../lua/options/options.lua", std::ios::binary);
    ASSERT_TRUE(in.good());
    const std::string source{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    std::string message;
    EXPECT_EQ(Load(source, &message), 0) << message;
  }
} // namespace
