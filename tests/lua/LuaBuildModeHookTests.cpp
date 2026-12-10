// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. No license is granted; see LEGAL.md.
// The engine's hook of FAF's /lua/ui/game/buildmodedata.lua (data/scfa/lua/ui/game/buildmodedata.lua): build mode
// keys for the UEF commander's and support commander's engineering drones (issue #555). The engine appends the hook to
// FAF's file, so each test runs a stand-in for FAF's file with the hook's source after it, in one chunk.

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  class LuaBuildModeHook : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      const std::string path = std::string(SCFA_HOOK_LUA_DIR) + "/ui/game/buildmodedata.lua";
      std::ifstream in(path, std::ios::binary);
      ASSERT_TRUE(in.good()) << path;
      hook_.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    }

    /** Runs `fafFile` with the hook appended, as the engine mounts it. */
    void RunWithHook(
      const std::string& fafFile
    )
    {
      Run(fafFile + "\n" + hook_);
    }

    std::string hook_;
  };

  // FAF's file as it is: commander and T3 engineer entries share the tech tables, no drone entries.
  const char* const kFafFile = R"(
    local UEFT1Eng = { ['E'] = 'ueb1103', ['P'] = 'ueb1101' }
    local UEFT2Eng = { ['P'] = 'ueb1201' }
    local UEFT3Eng = { ['P'] = 'ueb1301' }
    local UEFT4Eng = { ['Z'] = 'uel0401' }
    buildModeKeys = {
      ['uel0001'] = { [1] = UEFT1Eng, [2] = UEFT2Eng, [3] = UEFT3Eng, [4] = UEFT4Eng },
      ['uel0105'] = { [1] = UEFT1Eng },
      ['uel0309'] = { [1] = UEFT1Eng, [2] = UEFT2Eng, [3] = UEFT3Eng, [4] = UEFT4Eng },
    })";

  TEST_F(
    LuaBuildModeHook,
    TheDronesGetTheKeysOfWhatTheyBuildLike
  )
  {
    RunWithHook(kFafFile);
    EXPECT_TRUE(Bool("return buildModeKeys['uea0001'] == buildModeKeys['uel0001']"));
    EXPECT_TRUE(Bool("return buildModeKeys['uea0003'] == buildModeKeys['uel0309']"));
    // buildmode.lua reads bmdata[bpid][techLevel][key]: the mass extractor of the issue's picture.
    EXPECT_EQ(Str("return buildModeKeys['uea0001'][1]['E']"), "ueb1103");
    EXPECT_EQ(Str("return buildModeKeys['uea0003'][3]['P']"), "ueb1301");
  }

  TEST_F(
    LuaBuildModeHook,
    AnEntryFafAlreadyHasIsKept
  )
  {
    RunWithHook(std::string(kFafFile) + R"(
      buildModeKeys['uea0001'] = { [1] = { ['E'] = 'own' } })");
    EXPECT_EQ(Str("return buildModeKeys['uea0001'][1]['E']"), "own");
    EXPECT_TRUE(Bool("return buildModeKeys['uea0003'] == buildModeKeys['uel0309']"));
  }

  TEST_F(
    LuaBuildModeHook,
    AFileWithoutTheBuildersAddsNothing
  )
  {
    RunWithHook("buildModeKeys = { ['uel0105'] = { [1] = {} } }");
    EXPECT_TRUE(Bool("return buildModeKeys['uea0001'] == nil and buildModeKeys['uea0003'] == nil"));
  }
} // namespace
