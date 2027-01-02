// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation (issue #1503): a console command runs on the thread that owns what it changes,
// whoever calls it: those of the window between two frames, those of a running simulation between two beats.

#include "lua/LuaGcSwitches.h"
#include "lua/LuaObject.h"
#include "moho/console/CConAlias.h"
#include "moho/console/CConCommand.h"
#include "moho/console/CConFunc.h"
#include "moho/console/WindowConsole.h"
#include "moho/sim/Sim.h"
#include "moho/sim/SimConsole.h"
#include "moho/sim/SimThreadRole.h"
#include "scfa/core/utils/SharedSetting.h"

#include <gtest/gtest.h>

#include <atomic>
#include <functional>
#include <map>
#include <sstream>
#include <string>
#include <thread>
#include <type_traits>
#include <utility>
#include <vector>

namespace
{
  using moho::EConOwner;

  std::vector<std::function<void()>> gForWindow;
  std::vector<std::function<void()>> gForSimulation;

  /**
   * While one lives neither owner's thread is the calling one, and what is handed over is kept instead of run.
   */
  class EachOwnerIsElsewhere final
  {
  public:
    EachOwnerIsElsewhere()
      : mWindow(moho::CON_SetOwnerThread(EConOwner::Window, {&IsNotHere, &KeepForWindow}))
      , mSimulation(moho::CON_SetOwnerThread(EConOwner::Simulation, {&IsNotHere, &KeepForSimulation}))
    {
      gForWindow.clear();
      gForSimulation.clear();
    }

    ~EachOwnerIsElsewhere()
    {
      moho::CON_SetOwnerThread(EConOwner::Window, mWindow);
      moho::CON_SetOwnerThread(EConOwner::Simulation, mSimulation);
      gForWindow.clear();
      gForSimulation.clear();
    }

    EachOwnerIsElsewhere(const EachOwnerIsElsewhere&) = delete;
    EachOwnerIsElsewhere& operator=(const EachOwnerIsElsewhere&) = delete;

  private:
    static bool IsNotHere()
    {
      return false;
    }

    static void KeepForWindow(
      std::function<void()> work
    )
    {
      gForWindow.push_back(std::move(work));
    }

    static void KeepForSimulation(
      std::function<void()> work
    )
    {
      gForSimulation.push_back(std::move(work));
    }

    const moho::SConOwnerThread mWindow;
    const moho::SConOwnerThread mSimulation;
  };

  /**
   * Calls `work` on a thread of its own, as the window calls a command while the simulation has another.
   */
  void OnAnotherThread(
    const std::function<void()>& work
  )
  {
    std::thread(work).join();
  }

  scfa::TSharedSetting<int> gOfWindow{0};
  moho::CConSharedText gTextOfWindow{""};
  scfa::TSharedSetting<int> gOfSimulation{0};
  std::vector<int> gSeen; // the simulation's setting at each call of test_OwnerSees

  void See(
    const fa::vector<fa::string>&
  )
  {
    gSeen.push_back(gOfSimulation);
  }

  moho::TConVar<int> gTConVar_test_OwnerWindow(EConOwner::Window, "test_OwnerWindow", "", &gOfWindow);
  moho::TConVar<fa::string> gTConVar_test_OwnerText(EConOwner::Window, "test_OwnerText", "", &gTextOfWindow);
  moho::TConVar<int> gTConVar_test_OwnerSimulation(EConOwner::Simulation, "test_OwnerSimulation", "", &gOfSimulation);
  moho::CConFunc gCConFunc_test_OwnerSees(EConOwner::Simulation, "test_OwnerSees", "", &See);
  moho::CConAlias gCConAlias_test_OwnerBoth("test_OwnerBoth", "", "test_OwnerWindow 5; test_OwnerSimulation 6");

#if SCFA_PLATFORM_WINDOWS
  constexpr int kOfWindow = 1000;
#else
  constexpr int kOfWindow = 200; // the library of the simulation, without the client
#endif
  constexpr int kOfSimulation = 200; // the 32-bit build has the fewest

  class ConsoleOwner : public ::testing::Test
  {
  protected:
    void SetUp() override
    {
      gOfWindow = 0;
      gOfSimulation = 0;
      gSeen.clear();
    }
  };
} // namespace

TEST_F(
  ConsoleOwner,
  EachCommandGoesToTheThreadOfItsOwnerAlone
)
{
  const EachOwnerIsElsewhere elsewhere;
  fa::string names;
  moho::CON_GetCommandList(names, false);
  std::istringstream lines(names.c_str());
  int window = 0;
  int simulation = 0;
  for (std::string name; std::getline(lines, name);) {
    name = name.substr(0, name.find_first_of(" \r"));
    const moho::CConCommand* const command = moho::CON_FindCommand(name.c_str());
    if (command == nullptr || command->mOwner == EConOwner::Caller) {
      continue;
    }
    gForWindow.clear();
    gForSimulation.clear();
    moho::CON_Execute(name.c_str());
    const bool ofWindow = command->mOwner == EConOwner::Window;
    ++(ofWindow ? window : simulation);
    EXPECT_EQ(gForWindow.size(), ofWindow ? 1u : 0u) << name;
    EXPECT_EQ(gForSimulation.size(), ofWindow ? 0u : 1u) << name;
  }
  // Near what a build has: a registration that no longer reaches this list is noticed.
  EXPECT_GT(window, kOfWindow);
  EXPECT_GT(simulation, kOfSimulation);
}

/**
 * A command says by the beginning of its name what it belongs to. One with another owner would change what the other
 * thread has in hand, and no other test would show it.
 */
TEST_F(
  ConsoleOwner,
  TheOwnerIsTheOneThatTheNameSays
)
{
  struct Part
  {
    const char* begins;
    EConOwner owner;
  };
  constexpr Part kParts[] = {
    {"sim_Fix", EConOwner::Window}, // the fixes of the next game, which the lobby and the start of a game read
    {"sim_", EConOwner::Simulation},  {"path_", EConOwner::Simulation}, {"ai_", EConOwner::Simulation},
    {"task_", EConOwner::Simulation}, {"efx_", EConOwner::Simulation},  {"rule_", EConOwner::Simulation},
    {"lua_", EConOwner::Simulation},  {"ren_", EConOwner::Window},      {"ui_", EConOwner::Window},
    {"wld_", EConOwner::Window},      {"cam_", EConOwner::Window},      {"d3d_", EConOwner::Window},
    {"wnd_", EConOwner::Window},      {"snd_", EConOwner::Window},      {"fog_", EConOwner::Window},
    {"shadow_", EConOwner::Window},   {"graphics_", EConOwner::Window}, {"con_", EConOwner::Window},
  };
  const std::map<std::string, const char*> kOthers = {
    {"sim_IssueThreadDebugLevel", "the thread that gives the beats their orders is not the simulation's"},
    {"sim_LeadOnSchedule", "the window decides how far the simulation may run ahead"},
    {"sim_LocalLead", "the same"},
    {"sim_ReplayLead", "the same"},
    {"sim_Probe", "asks a simulation that stands still, from outside"},
    {"ren_Steering", "the simulation itself draws these lines"},
    {"lua_IncrementalGC", "the scripts of the interface alone, read when they start"},
    {"lua_SessionSharedBlueprints", "the same"},
    {"path_FlowField", "the lobby and the start of a game read it, no beat does"},
    {"sim_FafGameVersion", "the same"},
  };
  fa::string names;
  moho::CON_GetCommandList(names, false);
  std::istringstream lines(names.c_str());
  int asked = 0;
  for (std::string name; std::getline(lines, name);) {
    name = name.substr(0, name.find_first_of(" \r"));
    const moho::CConCommand* const command = moho::CON_FindCommand(name.c_str());
    if (command == nullptr || command->mOwner == EConOwner::Caller) {
      continue;
    }
    for (const Part& part : kParts) {
      if (!name.starts_with(part.begins)) {
        continue;
      }
      ++asked;
      EXPECT_EQ(command->mOwner == part.owner, !kOthers.contains(name)) << name;
      break; // the first that fits: sim_Fix before sim_
    }
  }
  EXPECT_GT(asked, kOfSimulation);
}

TEST_F(
  ConsoleOwner,
  AnAliasIsReadWhereItIsCalledAndItsCommandsGoToTheirOwners
)
{
  const EachOwnerIsElsewhere elsewhere;
  moho::CON_Execute("test_OwnerBoth");
  ASSERT_EQ(gForWindow.size(), 1u);
  ASSERT_EQ(gForSimulation.size(), 1u);
  EXPECT_EQ(gOfWindow, 0);
  EXPECT_EQ(gOfSimulation, 0);

  gForWindow[0]();
  EXPECT_EQ(gOfWindow, 5);
  EXPECT_EQ(gOfSimulation, 0);
  gForSimulation[0]();
  EXPECT_EQ(gOfSimulation, 6);
}

TEST_F(
  ConsoleOwner,
  WithoutAGameTheCommandsOfTheSimulationRunWhereTheyAreCalled
)
{
  OnAnotherThread([] {
    moho::CON_Execute("test_OwnerSimulation 3");
  });
  EXPECT_EQ(gOfSimulation, 3);
  EXPECT_FALSE(moho::SIMCON_HasWaiting());
}

TEST_F(
  ConsoleOwner,
  InAGameTheyWaitForThePlaceBetweenTwoBeatsInTheirOrder
)
{
  const moho::CSimConsoleOpen open;
  OnAnotherThread([] {
    moho::CON_Execute("test_OwnerSimulation 1; test_OwnerSees; test_OwnerSimulation 2");
    moho::CON_Execute("test_OwnerSees");
  });
  EXPECT_TRUE(moho::SIMCON_HasWaiting());
  EXPECT_EQ(gOfSimulation, 0);
  EXPECT_TRUE(gSeen.empty());

  moho::SIMCON_RunWaiting();
  EXPECT_EQ(gOfSimulation, 2);
  EXPECT_EQ(gSeen, (std::vector<int>{1, 2}));
  EXPECT_FALSE(moho::SIMCON_HasWaiting());
}

TEST_F(
  ConsoleOwner,
  WhatAScriptOfTheSimulationCallsTakesEffectAtOnce
)
{
  const moho::CSimConsoleOpen open;
  {
    const moho::CSimConsoleBeat beat;
    moho::CON_Execute("test_OwnerSimulation 4");
    EXPECT_EQ(gOfSimulation, 4);
    {
      const moho::CSimConsoleBeat within;
    }
    moho::CON_Execute("test_OwnerSimulation 5");
    EXPECT_EQ(gOfSimulation, 5);
  }
  moho::CON_Execute("test_OwnerSimulation 6");
  EXPECT_EQ(gOfSimulation, 5) << "the beat is over";
  moho::SIMCON_RunWaiting();
  EXPECT_EQ(gOfSimulation, 6);
}

/**
 * SCFA_GC_AB gives each of the simulation's collections its own settings this way, just before it runs.
 */
TEST_F(
  ConsoleOwner,
  ASettingOfTheCollectorCountsForTheCollectionThatFollows
)
{
  const int before = moho::lua_GcMarkBatch;
  const moho::CSimConsoleOpen open;
  {
    const moho::CSimConsoleBeat beat;
    moho::CON_Execute("lua_GcMarkBatch 3");
    EXPECT_EQ(moho::lua_GcMarkBatch, 3);
    moho::CON_Execute("lua_GcMarkBatch 5");
    EXPECT_EQ(moho::lua_GcMarkBatch, 5);
  }
  EXPECT_FALSE(moho::SIMCON_HasWaiting());
  moho::lua_GcMarkBatch = before;
}

TEST_F(
  ConsoleOwner,
  AScriptReadsWhatItSetInItsNextLine
)
{
  const moho::CSimConsoleOpen open;
  const moho::CSimConsoleBeat beat;
  LuaPlus::LuaState state(LuaPlus::LuaState::LIB_BASE);
  lua_register(state.m_state, "SimConExecute", &moho::cfunc_SimConExecute);
  lua_register(state.m_state, "Setting", +[](lua_State* const luaContext) {
    lua_pushnumber(luaContext, static_cast<float>(gOfSimulation));
    return 1;
  });
  ASSERT_EQ(
    lua_dostring(
      state.m_state,
      "SimConExecute('test_OwnerSimulation 8')\n"
      "first = Setting()\n"
      "SimConExecute('test_OwnerSimulation 9; test_OwnerSimulation += 1')\n"
      "second = Setting()\n"
    ),
    0
  );
  EXPECT_EQ(state.GetGlobal("first").GetInteger(), 8);
  EXPECT_EQ(state.GetGlobal("second").GetInteger(), 10);
}

TEST_F(
  ConsoleOwner,
  TheFrameReadsATextAndANumberWhileTheSimulationChangesThem
)
{
  // Both texts have a block of their own, which a change frees. ThreadSanitizer reports a command that runs at once.
  constexpr const char* kTexts[] = {"1000,100,100,100", "1000,100,100,1000"};
  constexpr int kCalls = 500;
  const moho::CWindowConsoleOpen window;
  gTextOfWindow.Set(kTexts[0]);
  std::atomic<bool> done{false};
  std::thread simulation([&] {
    for (int call = 0; call < kCalls; ++call) {
      const std::string text = std::string("test_OwnerText ") + kTexts[call % 2];
      moho::CON_Execute(text.c_str());
      moho::CON_Execute("test_OwnerWindow += 1");
    }
    done.store(true);
  });
  int others = 0;
  int last = 0;
  for (bool ends = false; !ends;) {
    ends = done.load();
    moho::WINCON_RunWaiting();
    const std::string read = gTextOfWindow.Get()->c_str(); // what a frame does with ui_SafeArea
    others += read != kTexts[0] && read != kTexts[1];
    EXPECT_GE(gOfWindow, last);
    last = gOfWindow;
  }
  simulation.join();
  EXPECT_EQ(others, 0);
  EXPECT_EQ(gOfWindow, kCalls);
  EXPECT_STREQ(gTextOfWindow.Get()->c_str(), kTexts[1]);
}

TEST_F(
  ConsoleOwner,
  TheWindowsCommandsWaitForTheNextFrameAndRunAtOnceOnItsOwnThread
)
{
  {
    const moho::CWindowConsoleOpen open;
    OnAnotherThread([] {
      moho::CON_Execute("test_OwnerWindow 1; test_OwnerText first");
      moho::CON_Execute("test_OwnerWindow += 1");
    });
    EXPECT_EQ(gOfWindow, 0);
    moho::CON_Execute("test_OwnerWindow 5");
    EXPECT_EQ(gOfWindow, 5);
    moho::WINCON_RunWaiting();
    EXPECT_EQ(gOfWindow, 2);
    EXPECT_STREQ(gTextOfWindow.Get()->c_str(), "first");

    OnAnotherThread([] {
      moho::CON_Execute("test_OwnerWindow 7");
    });
  }
  EXPECT_EQ(gOfWindow, 2) << "nothing of the window is left that the last one could change";
  OnAnotherThread([] {
    moho::CON_Execute("test_OwnerWindow 8");
  });
  EXPECT_EQ(gOfWindow, 8) << "without a window a command runs where it is called";
}

TEST_F(
  ConsoleOwner,
  NoCommandIsLostWhenTheGameEnds
)
{
  {
    const moho::CSimConsoleOpen open;
    moho::CON_Execute("test_OwnerSimulation 7");
    EXPECT_EQ(gOfSimulation, 0);
  }
  EXPECT_EQ(gOfSimulation, 7);
  EXPECT_FALSE(moho::SIMCON_HasWaiting());
}

TEST_F(
  ConsoleOwner,
  CommandsFromManyThreadsAllArriveWhileTheSimulationRuns
)
{
  constexpr int kThreads = 4;
  constexpr int kCalls = 200;
  {
    const moho::CSimConsoleOpen open;
    std::vector<std::thread> callers;
    for (int i = 0; i < kThreads; ++i) {
      callers.emplace_back([] {
        for (int call = 0; call < kCalls; ++call) {
          moho::CON_Execute("test_OwnerSimulation += 1");
        }
      });
    }
    for (int i = 0; i < 100; ++i) {
      moho::SIMCON_RunWaiting();
      std::this_thread::yield();
    }
    for (std::thread& caller : callers) {
      caller.join();
    }
  }
  EXPECT_EQ(gOfSimulation, kThreads * kCalls);
}

TEST(
  SharedSetting,
  TakesNoMoreRoomThanItsValueAndIsNotCopied
)
{
  static_assert(sizeof(scfa::TSharedSetting<bool>) == sizeof(bool));
  static_assert(sizeof(scfa::TSharedSetting<int>) == sizeof(int));
  static_assert(sizeof(scfa::TSharedSetting<float>) == sizeof(float));
  static_assert(!std::is_copy_constructible_v<scfa::TSharedSetting<int>>);

  scfa::TSharedSetting<int> setting{3};
  EXPECT_EQ(setting, 3);
  setting = 4;
  EXPECT_EQ(setting, 4);
  EXPECT_EQ(setting.Exchange(5), 4);
  int expected = 4;
  EXPECT_FALSE(setting.SetIfStill(expected, 6));
  EXPECT_EQ(expected, 5);
  EXPECT_TRUE(setting.SetIfStill(expected, 6));
  EXPECT_EQ(
    setting.GetOrUsual([] {
    return 9;
  }),
    6
  );
  setting = -1;
  EXPECT_EQ(
    setting.GetOrUsual([] {
    return 9;
  }),
    9
  );
  EXPECT_EQ(setting, 9);
  // A command sets it while the usual value is worked out: the command counts.
  setting = -1;
  const int found = setting.GetOrUsual([&setting] {
    setting = 2;
    return 9;
  });
  EXPECT_EQ(found, 2);
  EXPECT_EQ(setting, 2);
}
