// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// The launcher's icons (data/scfa/modules/lua/ui/launcher/icons.lua): every icon launcher.lua names is drawn, and
// leaving the game doesn't use the sign-out icon.

#include <fstream>
#include <iterator>
#include <regex>
#include <set>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  std::string ReadLauncherFile(
    const std::string& name
  )
  {
    std::ifstream in(std::string(SCFA_LAUNCHER_LUA_DIR) + "/" + name, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
  }

  class LuaLauncherIcons : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      const std::string icons = ReadLauncherFile("icons.lua");
      ASSERT_FALSE(icons.empty());
      Run(icons);
    }
  };

  TEST_F(
    LuaLauncherIcons,
    EveryIconTheLauncherNamesIsDrawn
  )
  {
    const std::string launcher = ReadLauncherFile("launcher.lua");
    ASSERT_FALSE(launcher.empty());
    // A button's icon option, a Theme.Icon and a rail entry ({ 'icon', 'Label', ... }).
    const std::regex uses(
      R"(icon = '([A-Za-z]+)'|Theme\.Icon\([A-Za-z.]+, '([A-Za-z]+)'|\{ '([A-Za-z]+)', '[A-Z][A-Za-z ]*', function)"
    );
    std::set<std::string> names;
    for (std::sregex_iterator it(launcher.begin(), launcher.end(), uses), end; it != end; ++it) {
      for (std::size_t group = 1; group <= 3; ++group) {
        if ((*it)[group].matched) {
          names.insert((*it)[group].str());
        }
      }
    }
    ASSERT_GT(names.size(), 10u);
    for (const std::string& name : names) {
      EXPECT_TRUE(Bool("return type(Icons['" + name + "']) == 'string'")) << name;
    }
  }

  TEST_F(
    LuaLauncherIcons,
    ExitUsesThePowerIconNotSignOuts
  )
  {
    const std::string launcher = ReadLauncherFile("launcher.lua");
    EXPECT_NE(launcher.find("launcher:Exit() end, 'ghost', { icon = 'power'"), std::string::npos);
    EXPECT_NE(launcher.find("{ 'power', 'Exit', function() launcher:Exit() end }"), std::string::npos);
    EXPECT_TRUE(Bool("return Icons.power ~= nil and Icons.power ~= Icons.logout"));
  }
} // namespace
