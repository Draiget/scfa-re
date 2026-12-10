// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
// The Visual preset of Options > Video and the lighter first-start defaults on weak graphics cards (issue #553):
// the hook data/scfa/lua/options/optionslogic.lua, appended to a small stand-in for FAF's optionslogic.lua that has
// what the hook uses of it (its locals Prefs and optionItemMap, GetOptionsData, GetCurrent, SetValue).

#include <fstream>
#include <iterator>
#include <string>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  class LuaVisualPreset : public scfa_lua_tests::LuaFixture
  {
  protected:
    void SetUp() override
    {
      std::ifstream in(SCFA_OPTIONSLOGIC_HOOK_LUA, std::ios::binary);
      ASSERT_TRUE(in.good()) << SCFA_OPTIONSLOGIC_HOOK_LUA;
      const std::string hook{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
      // The engine appends the hook to FAF's file, so it sees that file's locals: one chunk here too.
      Run(R"(
        function LOG() end
        function SavePreferences() end
        lowPower = false
        profile = {}
        pending = {}
        function GetRenderFeatures()
          return { api = 'd3d12', rayTracing = true, lowPowerGpu = lowPower, lowPowerReason = 'test', features = {} }
        end
        function ConExecute() end
        local Prefs = {
          GetFromCurrentProfile = function(name) return profile[name] end,
          SetToCurrentProfile = function(name, value) profile[name] = value end,
        }
        local options
        local optionItemMap
        local function Toggle(key, default, states)
          local list = {}
          for _, state in states do
            table.insert(list, { text = tostring(state), key = state })
          end
          return { key = key, type = 'toggle', default = default, custom = { states = list } }
        end
        function GetOptionsData()
          if not options then
            local preset = Toggle('scfa_visual_preset', 'enhanced', { 'original', 'balanced', 'enhanced', 'custom' })
            preset.update = function(control, value)
              if value ~= 'custom' then
                ScfaApplyVisualPreset(value)
              end
            end
            options = { video = { items = {
              Toggle('graphics_api', 'auto', { 'auto', 'd3d12' }),
              preset,
              Toggle('ambient_occlusion', -1, { 0, -1, 'low' }),
              Toggle('water_sim', 1, { 1, 0 }),
              Toggle('water_reflections', 1, { 0, 1 }),
              Toggle('shadow_filtering', 'low', { 'off', 'low', 'medium' }),
              Toggle('texture_anisotropy', 2, { 0, 1, 2, 3 }),
            } } }
            optionItemMap = {}
            for _, section in options do
              for _, item in section.items do
                optionItemMap[item.key] = item
                -- what the options screen does when it opens (the launcher's Options page)
                local this = item
                this.control = true
                this.change = function(control, value) pending[this.key] = value end
              end
            end
          end
          return options
        end
        function GetCurrent()
          local current = Prefs.GetFromCurrentProfile('options') or {}
          for _, section in GetOptionsData() do
            for _, item in section.items do
              if current[item.key] == nil then
                current[item.key] = item.default
              end
            end
          end
          Prefs.SetToCurrentProfile('options', current)
          return current
        end
        function FindOptionItem(key)
          for _, section in GetOptionsData() do
            for _, item in section.items do
              if item.key == key then
                return item
              end
            end
          end
        end
        function SetValue(key, value, skipUpdate)
          local item = FindOptionItem(key)
          if item and item.change and item.control then
            item.change(item.control, value, skipUpdate)
          end
        end
        -- The options screen: a value picked by the player (its update runs, as on the launcher's page).
        function Pick(key, value)
          pending[key] = value
          local item = FindOptionItem(key)
          if item.update then
            item.update(nil, value)
          end
        end
        function Saved(key) return tostring(GetCurrent()[key]) end
        function Pending(key) return tostring(pending[key]) end
      )" + hook);
    }
  };

  TEST_F(
    LuaVisualPreset,
    AFirstStartOnAStrongCardKeepsEveryAdditionAtItsDefault
  )
  {
    EXPECT_EQ(Str("return Saved('scfa_visual_preset')"), "enhanced");
    EXPECT_EQ(Str("return Saved('water_sim')"), "1");
    EXPECT_EQ(Str("return Saved('ambient_occlusion')"), "-1");
    EXPECT_EQ(Str("return Saved('water_reflections')"), "1");
  }

  TEST_F(
    LuaVisualPreset,
    AFirstStartOnAWeakCardStartsOnBalanced
  )
  {
    Run("lowPower = true");
    EXPECT_EQ(Str("return Saved('scfa_visual_preset')"), "balanced");
    EXPECT_EQ(Str("return Saved('water_sim')"), "0");
    EXPECT_EQ(Str("return Saved('ambient_occlusion')"), "0");
    EXPECT_EQ(Str("return Saved('water_reflections')"), "0");
    EXPECT_EQ(Str("return Saved('shadow_filtering')"), "low");
    EXPECT_EQ(Str("return Saved('texture_anisotropy')"), "1");
    // Enhanced still gives the engine's own defaults, not the lowered ones.
    Run("Pick('scfa_visual_preset', 'enhanced')");
    EXPECT_EQ(Str("return Pending('water_sim')"), "1");
    EXPECT_EQ(Str("return Pending('ambient_occlusion')"), "-1");
    EXPECT_EQ(Str("return Pending('texture_anisotropy')"), "2");
  }

  TEST_F(
    LuaVisualPreset,
    AWeakCardNeverChangesValuesAProfileHolds
  )
  {
    Run("lowPower = true profile.options = { water_sim = 1, ambient_occlusion = -1 }");
    EXPECT_EQ(Str("return Saved('water_sim')"), "1");
    EXPECT_EQ(Str("return Saved('ambient_occlusion')"), "-1");
    // the options it lacks start lighter, so the profile matches no preset
    EXPECT_EQ(Str("return Saved('water_reflections')"), "0");
    EXPECT_EQ(Str("return Saved('scfa_visual_preset')"), "custom");
  }

  TEST_F(
    LuaVisualPreset,
    OriginalTurnsEveryAdditionOff
  )
  {
    Run("GetCurrent() Pick('scfa_visual_preset', 'original')");
    EXPECT_EQ(Str("return Pending('water_sim')"), "0");
    EXPECT_EQ(Str("return Pending('ambient_occlusion')"), "0");
    EXPECT_EQ(Str("return Pending('shadow_filtering')"), "off");
    EXPECT_EQ(Str("return Pending('texture_anisotropy')"), "0");
    EXPECT_EQ(Str("return Pending('scfa_visual_preset')"), "original");
  }

  TEST_F(
    LuaVisualPreset,
    AHandMadeChangeMakesThePresetCustom
  )
  {
    Run("GetCurrent() Pick('water_sim', 0)");
    EXPECT_EQ(Str("return Pending('scfa_visual_preset')"), "custom");
  }

  // The options.lua hook lists the Visual preset after the Graphics API entry and Water Simulation after the water
  // entries, when the engine has the commands.
  TEST_F(
    LuaVisualPreset,
    TheVideoTabListsThePresetAndTheWaterSimulation
  )
  {
    std::ifstream in(SCFA_OPTIONS_HOOK_LUA, std::ios::binary);
    ASSERT_TRUE(in.good()) << SCFA_OPTIONS_HOOK_LUA;
    const std::string hook{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    Run(R"(
      function ConTextMatches(command) return { command } end
      options = { video = { items = { { key = 'vsync' }, { key = 'texture_level' } } }, sound = { items = {} } }
    )" + hook);
    EXPECT_EQ(
      Str(R"(
        local keys = ''
        for _, item in options.video.items do
          if item.key == 'graphics_api' or item.key == 'scfa_visual_preset' or item.key == 'water_caustics'
            or item.key == 'water_sim' then
            keys = keys .. item.key .. ' '
          end
        end
        return keys
      )"),
      "graphics_api scfa_visual_preset water_caustics water_sim "
    );
  }

  // The Defaults button sets the preset entry first, then every option to its default: the preset stays.
  TEST_F(
    LuaVisualPreset,
    DefaultsKeepTheDefaultPreset
  )
  {
    Run("GetCurrent() Pick('scfa_visual_preset', 'original')");
    Run(R"(
      for _, item in GetOptionsData().video.items do
        Pick(item.key, item.default)
      end
    )");
    EXPECT_EQ(Str("return Pending('scfa_visual_preset')"), "enhanced");
    EXPECT_EQ(Str("return Pending('water_sim')"), "1");
  }
} // namespace
