// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation: FAF's grid of the build menu (/lua/ui/controls/specialgrid.lua) as scfa-lua.nx2
// ships it (data/fa-lua, the patch ui-specialgrid-holes). A selection whose buttons don't all fit, after one whose
// buttons did, destroys the first button that doesn't fit and hides the rest. FAF's own grid then went over the rest up
// to table.getsize, met the hole the destroyed button left, and stopped the selection change with an error: the build
// menu stayed half filled, and the selection's sound and rally points were skipped. Each replacement the manifest lists
// for that file runs the same selections, with stand-ins for the controls and their layout.

#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  const std::filesystem::path kFaLuaDir = SCFA_FA_LUA_DIR;

  /// The replacements of FAF's grid that the manifest lists, relative to data/fa-lua.
  [[nodiscard]] std::vector<std::string> GridReplacements()
  {
    std::ifstream manifest(kFaLuaDir / "manifest.txt");
    std::vector<std::string> files;
    std::string line;
    while (std::getline(manifest, line)) {
      std::istringstream fields(line);
      std::string hash;
      std::string path;
      std::string file;
      if (fields >> hash >> path >> file && path == "/lua/ui/controls/specialgrid.lua") {
        files.push_back(file);
      }
    }
    return files;
  }

  [[nodiscard]] std::string Contents(
    const std::filesystem::path& path
  )
  {
    std::ifstream in(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
  }

  // A control's lazy values are calls that give a number; Set takes a number or a function. The grid's buttons are laid
  // out from its left, each right of the one before, and are as wide as their data's type makes them.
  constexpr const char* kStandIns = R"(
    local function Var(value)
      local var = {}
      function var:Set(given)
        if type(given) == 'function' then
          self.get = given
        else
          self.get = function() return given end
        end
      end
      setmetatable(var, {__call = function(self) return self.get() end})
      var:Set(value)
      return var
    end
    local function Sized(control)
      for _, name in {'Left', 'Right', 'Top', 'Bottom', 'Width', 'Height'} do
        control[name] = Var(0)
      end
      return control
    end
    local Group = {__init = function(self, parent) Sized(self) end}
    local layout = {}
    function layout.AtLeftIn(control, parent)
      control.Left:Set(function() return parent.Left() end)
      control.Right:Set(function() return control.Left() + control.Width() end)
    end
    function layout.RightOf(control, other)
      control.Left:Set(function() return other.Right() end)
      control.Right:Set(function() return control.Left() + control.Width() end)
    end
    function layout.AtVerticalCenterIn() end
    function import(path)
      if path == '/lua/maui/layouthelpers.lua' then
        return layout
      elseif path == '/lua/maui/group.lua' then
        return {Group = Group}
      end
      return {}
    end
    function ClassUI(base)
      return function(class)
        class.__index = class
        return setmetatable(class, {
          __index = base,
          __call = function(self, parent, vertical)
            local object = setmetatable({}, class)
            class.__init(object, parent, vertical)
            return object
          end,
        })
      end
    end
    if not table.getsize then
      function table.getsize(t)
        local count = 0
        for _ in t do
          count = count + 1
        end
        return count
      end
    end
  )";

  // The build menu's grid, 100 wide: a narrow button is 10 wide, a wide one 30. It runs in the chunk of the stand-ins
  // and the grid, after them.
  constexpr const char* kGrid = R"(
    grid = SpecialGrid({}, false)
    grid.Left:Set(0)
    grid.Right:Set(100)
    grid.CreateElement = function()
      local button = Sized({shown = true})
      function button:Show() self.shown = true end
      function button:Hide() self.shown = false end
      function button:Destroy() self.destroyed = true end
      return button
    end
    grid.SetControlToType = function(button, type)
      button.Width:Set(type == 'wide' and 30 or 10)
    end
    function Data(type, count)
      local data = {}
      for i = 1, count do
        data[i] = {type = type}
      end
      return data
    end
    -- The buttons from `from` on: none shows, and none is left that reaches past the grid's right.
    function NoneShownFrom(from)
      for index, button in grid.Items do
        if index >= from and (button.shown or button.Right() > grid.Right()) then
          return false
        end
      end
      return true
    end
    function ShownUpTo(last)
      for index = 1, last do
        local button = grid.Items[index]
        if not button or not button.shown or button.destroyed then
          return false
        end
      end
      return true
    end
  )";

  class LuaSpecialGrid : public scfa_lua_tests::LuaFixture
  {};

  TEST_F(
    LuaSpecialGrid,
    ASelectionWhoseButtonsDontAllFitAfterOneWhoseDidHidesTheRest
  )
  {
    const std::vector<std::string> replacements = GridReplacements();
    ASSERT_FALSE(replacements.empty()) << "no replacement of /lua/ui/controls/specialgrid.lua in the manifest";
    for (const std::string& file : replacements) {
      SCOPED_TRACE(file);
      const std::string grid = Contents(kFaLuaDir / file);
      ASSERT_FALSE(grid.empty()) << file;
      Run(std::string(kStandIns) + grid + kGrid);
      // Eight narrow buttons fit.
      Run("grid:Refresh(Data('narrow', 8))");
      EXPECT_TRUE(Bool("return ShownUpTo(8)"));
      // Three wide ones fit: the fourth is destroyed, and the four after it, made for the narrow ones, go too.
      Run("grid:Refresh(Data('wide', 8))");
      EXPECT_TRUE(Bool("return ShownUpTo(3)"));
      EXPECT_TRUE(Bool("return grid.Items[4] == nil"));
      EXPECT_TRUE(Bool("return NoneShownFrom(4)"));
      // The narrow ones again fill the holes with new buttons.
      Run("grid:Refresh(Data('narrow', 8))");
      EXPECT_TRUE(Bool("return ShownUpTo(8)"));
      EXPECT_TRUE(Bool("return NoneShownFrom(9)"));
    }
  }
} // namespace
