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
            "| `Sky_Set` | Picks the sky, (with brackets, and a comma)<br><sub>Arguments: `name`, `a\\|b`</sub> "
            "| next release |",
            text,
        )
        self.assertNotIn("GetArmy", text.split("## Interface")[1])

    def test_a_state_page_lists_every_function_with_a_method_under_its_class(self):
        data = lua_api.build(functions()[0], {"sim|Unit|GetArmy"}, {}, None)
        text = lua_api.render_state(data, "sim")
        self.assertIn("## Unit", text)
        self.assertIn("| `Unit:GetArmy` | The unit's army, a \"number\"<br><sub>Returns: `army`</sub> |  |", text)

    def test_a_cell_keeps_a_table_whole(self):
        self.assertEqual(lua_api.cell("a|b <c>\n  d & e"), "a\\|b &lt;c&gt; d &amp; e")


def entry(help_text, name="Go", owner=None, state="user"):
    return {"state": state, "class": owner, "name": name, "help": help_text}


class HelpLines(unittest.TestCase):
    def test_a_call_gives_its_arguments_what_it_returns_and_the_text_after_it(self):
        found = lua_api.help_signature(entry("bool, why Go(path [, swaps]) - starts it.", "Go"))
        self.assertEqual(found["arguments"], [{"name": "path"}, {"name": "swaps", "optional": True}])
        self.assertEqual(found["returns"], [{"type": "bool"}, {"name": "why"}])
        self.assertEqual(found["text"], "starts it.")

    def test_an_argument_is_optional_from_its_bracket_on_and_self_is_not_one(self):
        found = lua_api.help_signature(entry("Control:Go(self, a, [b], c?, d|nil) -- text", "Go", "CMauiControl"))
        self.assertEqual(
            found["arguments"],
            [
                {"name": "a"},
                {"name": "b", "optional": True},
                {"name": "c", "optional": True},
                {"name": "d", "or_nil": True},
            ],
        )
        self.assertEqual(lua_api.help_arguments("a [, b [, c]]")[2], {"name": "c", "optional": True})

    def test_a_type_is_read_before_or_after_the_name(self):
        self.assertEqual(
            lua_api.help_arguments("string id, on: boolean, [size: number], bool, entity|nil"),
            [
                {"name": "id", "type": "string"},
                {"name": "on", "type": "boolean"},
                {"name": "size", "type": "number", "optional": True},
                {"type": "bool"},
                {"name": "entity", "or_nil": True},
            ],
        )

    def test_a_call_with_a_table_takes_one_table_with_those_fields(self):
        found = lua_api.help_signature(entry("number Go{page=, list=} - asks.", "Go"))
        self.assertEqual(found["arguments"], [{"name": "options", "type": "table", "fields": ["page", "list"]}])

    def test_a_result_named_before_an_equals_sign_is_a_return_value(self):
        self.assertEqual(lua_api.help_signature(entry("ok = Go(id)", "Go"))["returns"], [{"name": "ok"}])

    def test_a_help_that_is_a_sentence_is_no_call(self):
        self.assertIsNone(lua_api.help_signature(entry("Filter a list of units to those in Go (the category)", "Go")))
        self.assertIsNone(lua_api.help_signature(entry("Go", "Go")))


ANNOTATIONS = """---@meta

--- Restricts the army.
---@param army Army
---@param category? EntityCategory | string
---@param callback fun(ok: boolean, why: string)
---@return boolean ok # whether it did
---@return table<string, number>?
function Restrict(army, category, callback, loose)
end

---@return number
function CMauiText:GetScale()
end
"""


class Annotations(unittest.TestCase):
    def test_an_annotated_function_has_its_arguments_and_return_values_with_types(self):
        found = lua_api.annotated(ANNOTATIONS, "sim")["sim||Restrict"]
        self.assertEqual(
            found["arguments"],
            [
                {"name": "army", "type": "Army"},
                {"name": "category", "type": "EntityCategory | string", "optional": True},
                {"name": "callback", "type": "fun(ok: boolean, why: string)"},
                {"name": "loose"},
            ],
        )
        self.assertEqual(found["returns"], [{"type": "boolean", "name": "ok"}, {"type": "table<string, number>?"}])

    def test_a_method_is_filed_under_the_class_its_file_is_named_after(self):
        found = lua_api.annotated(ANNOTATIONS, "user", "CMauiText")
        self.assertEqual(found["user|CMauiText|GetScale"], {"arguments": [], "returns": [{"type": "number"}]})

    def test_the_annotation_wins_over_the_help_line_and_a_core_one_serves_both_states(self):
        signatures = {"core||Go": {"arguments": [{"name": "id", "type": "number"}], "returns": []}}
        found = lua_api.signature_of(entry("ok = Go(x)", "Go", state="sim"), signatures)
        self.assertEqual((found["from"], found["arguments"]), ("faf", [{"name": "id", "type": "number"}]))
        self.assertEqual(lua_api.signature_of(entry("ok = Go(x)", "Go"), {})["from"], "help")
        self.assertIsNone(lua_api.signature_of(entry("Does a thing", "Go"), {}))


class Cells(unittest.TestCase):
    def data(self, help_text, signatures=None):
        made = [{**entry(help_text), "function": "f", "file": "src/a.cpp"}]
        return lua_api.build(made, set(), {}, None, signatures)["functions"][0]

    def test_types_show_beside_the_names_and_a_bar_in_a_type_stays_in_the_cell(self):
        signatures = {
            "user||Go": {
                "arguments": [{"name": "mode", "type": "boolean | string"}, {"name": "n", "optional": True}],
                "returns": [{"type": "Unit[]", "name": "units"}],
            }
        }
        self.assertEqual(
            lua_api.what(self.data("Go(mode) - sets it", signatures)),
            "Sets it<br><sub>Arguments: `mode: boolean \\| string`, `n` (optional) · Returns: `units: Unit[]`</sub>",
        )

    def test_a_help_that_is_only_a_call_shows_the_call_s_parts_and_one_without_parts_says_so(self):
        self.assertEqual(lua_api.what(self.data("ok = Go(id)")), "Arguments: `id` · Returns: `ok`")
        self.assertEqual(lua_api.what(self.data("Go()")), "Takes no arguments")

    def test_a_help_that_is_no_call_stays_whole(self):
        self.assertEqual(lua_api.what(self.data("Go")), "Go")
        self.assertEqual(lua_api.what(self.data("net_Graph's level")), "net_Graph's level")


if __name__ == "__main__":
    unittest.main()
