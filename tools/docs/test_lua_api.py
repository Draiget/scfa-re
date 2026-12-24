"""Tests for lua_api.py: reading the engine's Lua function registrations and writing the reference from them."""

import unittest

import lua_api

SOURCE = r"""
namespace {
  constexpr const char* kUnitGetArmyName = "GetArmy";
  const char kUnitClass[] = "Unit";
  constexpr const char* kUnitGetArmyHelp = "army = unit:GetArmy() "
    "- the unit's army, a \"number\"";
}
CScrLuaInitForm* func_UnitGetArmy_LuaFuncDef()
{
  static CScrLuaBinder binder(
    moho::SCR_SimLuaInitSet(), kUnitGetArmyName, &moho::cfunc_UnitGetArmy,
    &CScrLuaMetatableFactory<Unit>::Instance(), kUnitClass, kUnitGetArmyHelp
  );
  return &binder;
}
static CScrLuaBinder sky(
  moho::SCR_UserLuaInitSet(), "Sky_Set", &Binding<&SkyBody>, nullptr, "<global>",
  "Sky_Set(name, a|b) - picks the sky, (with brackets, and a comma)"
);
#if SCFA_PLATFORM_WINDOWS
static CScrLuaBinder sky2(moho::SCR_UserLuaInitSet(), "Sky_Set", &Binding<&OtherBody>, nullptr, "<global>", "twice");
#endif
static CScrLuaBinder lost(moho::SCR_CoreLuaInitSet(), kNowhere, &cfunc_X, nullptr, "<global>", "no name to read");
"""


def functions():
    return lua_api.extract([("src/a.cpp", SOURCE)])


class Extract(unittest.TestCase):
    def test_a_registration_is_read_with_its_constants_followed(self):
        found, _ = functions()
        unit = next(entry for entry in found if entry["name"] == "GetArmy")
        self.assertEqual((unit["state"], unit["class"], unit["file"]), ("sim", "Unit", "src/a.cpp"))
        self.assertEqual(unit["help"], "army = unit:GetArmy() - the unit's army, a \"number\"")
        self.assertEqual(unit["function"], "cfunc_UnitGetArmy")

    def test_a_global_function_has_no_class_and_commas_in_its_help_stay(self):
        found, _ = functions()
        sky = next(entry for entry in found if entry["name"] == "Sky_Set")
        self.assertIsNone(sky["class"])
        self.assertEqual(sky["state"], "user")
        self.assertEqual(sky["help"], "Sky_Set(name, a|b) - picks the sky, (with brackets, and a comma)")

    def test_a_function_registered_once_per_platform_is_listed_once(self):
        found, _ = functions()
        self.assertEqual([entry["name"] for entry in found], ["GetArmy", "Sky_Set"])

    def test_a_name_that_cannot_be_read_is_reported(self):
        self.assertEqual(functions()[1], [("src/a.cpp", "kNowhere", '"<global>"')])


class Build(unittest.TestCase):
    def data(self, known=None, release=None):
        return lua_api.build(functions()[0], {"sim|Unit|GetArmy"}, known or {}, release)["functions"]

    def test_a_function_the_game_had_is_the_games_and_another_is_ours(self):
        unit, sky = self.data()
        self.assertEqual(unit["origin"], "game")
        self.assertNotIn("since", unit)
        self.assertEqual((sky["origin"], sky["since"]), ("scfa-re", "next release"))

    def test_a_release_stamps_what_was_unreleased_and_keeps_the_older_ones(self):
        self.assertEqual(self.data(release="2026.12.005")[1]["since"], "2026.12.005")
        known = {"user||Sky_Set": "2026.12.001"}
        self.assertEqual(self.data(known, "2026.12.005")[1]["since"], "2026.12.001")


class Pages(unittest.TestCase):
    def test_the_added_page_lists_only_ours_under_its_family_with_table_marks_escaped(self):
        data = lua_api.build(functions()[0], {"sim|Unit|GetArmy"}, {}, None)
        text = lua_api.render_added(data)
        self.assertIn("1 of the engine's 2 Lua functions", text)
        self.assertIn("### `Sky_` functions", text)
        self.assertIn(
            "| `Sky_Set` | Sky_Set(name, a\\|b) - picks the sky, (with brackets, and a comma) | next release |", text
        )
        self.assertNotIn("GetArmy", text.split("## Interface")[1])

    def test_a_state_page_lists_every_function_with_a_method_under_its_class(self):
        data = lua_api.build(functions()[0], {"sim|Unit|GetArmy"}, {}, None)
        text = lua_api.render_state(data, "sim")
        self.assertIn("## Unit", text)
        self.assertIn("| `Unit:GetArmy` | army = unit:GetArmy() - the unit's army, a \"number\" |  |", text)

    def test_a_cell_keeps_a_table_whole(self):
        self.assertEqual(lua_api.cell("a|b <c>\n  d & e"), "a\\|b &lt;c&gt; d &amp; e")


if __name__ == "__main__":
    unittest.main()
