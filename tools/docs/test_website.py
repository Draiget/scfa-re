"""Tests for website.py: where pages go, how links are rewritten, the card of a Lua function, the dead-link check."""

import os
import tempfile
import unittest

import website

ENTRY = {
    "state": "sim",
    "class": None,
    "name": "CreateLight",
    "help": "id = CreateLight(entity|nil, radius) - a light on an entity",
    "origin": "scfa-re",
    "since": "2026.12.001",
    "file": "src/moho/effects/Lights.cpp",
    "arguments": [
        {"name": "entity", "type": "Entity | nil", "text": "what carries the `light`"},
        {"name": "radius", "type": "number", "optional": True},
    ],
    "returns": [{"name": "id", "type": "number", "text": "the handle"}],
    "example": "local id = CreateLight(unit, 12)\nif id < 1 then return end",
    "warning": "Drawing only.",
}


def site(pages=(), files=()):
    """A Site that knows the given pages and files of docs/ and reads nothing from the disk."""
    made = website.Site.__new__(website.Site)
    made.files = [*pages, *files]
    made.pages = {name: website.out_name(name) for name in pages}
    made.repository = None
    made.copied = set()
    made.missing = []
    made.search = []
    made.abouts = {}
    return made


class Names(unittest.TestCase):
    def test_a_page_keeps_its_place_and_a_readme_becomes_the_index(self):
        self.assertEqual(website.out_name("SWITCHES.md"), "SWITCHES.html")
        self.assertEqual(website.out_name("README.md"), "index.html")
        self.assertEqual(website.out_name("reference/lua/ScfaSave.md"), "reference/lua/ScfaSave.html")
        self.assertEqual(website.out_name("changelog/README.md"), "changelog/index.html")

    def test_a_link_between_pages_is_relative_to_the_page_it_is_on(self):
        self.assertEqual(website.relative("SWITCHES.html", "reference/lua/ScfaSave.html"), "../../SWITCHES.html")
        self.assertEqual(website.relative("reference/index.html", "index.html"), "reference/index.html")


class Links(unittest.TestCase):
    def setUp(self):
        self.site = site(
            pages=["README.md", "SWITCHES.md", "reference/README.md", "reference/switches.md"],
            files=["images/net/sweep.svg", "reference/data/lua-api.json"],
        )

    def test_a_link_to_a_page_of_docs_leads_to_its_html_page_and_keeps_the_heading(self):
        link = self.site.linker("reference/switches.md", "reference/switches.html")
        self.assertEqual(link("../SWITCHES.md#server-mode"), "../SWITCHES.html#server-mode")
        self.assertEqual(link("README.md"), "index.html")

    def test_a_link_to_a_folder_leads_to_the_page_of_its_readme(self):
        self.assertEqual(self.site.linker("README.md", "index.html")("reference/"), "reference/index.html")

    def test_a_file_of_docs_is_copied_and_linked_beside_the_pages(self):
        link = self.site.linker("SWITCHES.md", "SWITCHES.html")
        self.assertEqual(link("images/net/sweep.svg"), "images/net/sweep.svg")
        self.assertEqual(link("reference/data/lua-api.json"), "reference/data/lua-api.json")
        self.assertEqual(self.site.copied, {"images/net/sweep.svg", "reference/data/lua-api.json"})

    def test_a_file_outside_docs_leads_to_the_repository(self):
        link = self.site.linker("reference/switches.md", "reference/switches.html")
        self.assertEqual(link("../../src/moho/sim/Sim.cpp#L10"), website.REPO + "/blob/master/src/moho/sim/Sim.cpp#L10")
        self.assertEqual(link("../../CONTRIBUTING.md"), website.REPO + "/blob/master/CONTRIBUTING.md")
        self.assertEqual(link("../../tools/docs"), website.REPO + "/tree/master/tools/docs")

    def test_a_picture_outside_docs_is_read_from_the_repository_as_a_file(self):
        link = self.site.linker("README.md", "index.html")
        self.assertEqual(link("../data/logo.png"), website.RAW + "/data/logo.png")

    def test_an_address_a_heading_of_the_same_page_and_a_path_above_the_repository_stay(self):
        link = self.site.linker("README.md", "index.html")
        for target in ("https://example.org/a.md", "mailto:a@example.org", "#heading", "../../outside.md"):
            self.assertEqual(link(target), target)

    def test_a_page_of_docs_that_is_not_in_the_repository_is_not_copied(self):
        link = self.site.linker("README.md", "index.html")
        self.assertEqual(link("DRAFT.md"), website.REPO + "/blob/master/docs/DRAFT.md")
        self.assertEqual(self.site.copied, set())

    def test_a_link_to_a_file_the_repository_lacks_is_kept_for_the_report(self):
        link = self.site.linker("SWITCHES.md", "SWITCHES.html")
        link("../CONTRIBUTING.md")
        link("../src/no/such/File.cpp")
        self.assertEqual(self.site.missing, [("SWITCHES.md", "../src/no/such/File.cpp")])


class Repository(unittest.TestCase):
    def test_a_site_of_this_repository_links_a_file_of_docs_beside_its_pages(self):
        made = website.Site("")
        link = made.linker("SWITCHES.md", "SWITCHES.html")
        self.assertEqual(link("reference/data/lua-api.json"), "reference/data/lua-api.json")
        self.assertEqual(made.copied, {"reference/data/lua-api.json"})


class Written(unittest.TestCase):
    def test_a_file_the_site_writes_is_remembered_under_its_name(self):
        with tempfile.TemporaryDirectory() as folder:
            made = site()
            made.out, made.made = folder, set()
            made.data("search.js", "SCFA_SEARCH", [])
            path = made.place("reference/data/a.json")
            self.assertTrue(os.path.isdir(os.path.dirname(path)))
            self.assertTrue(os.path.isfile(os.path.join(folder, "assets", "search.js")))
            self.assertEqual(made.made, {"assets/search.js", "reference/data/a.json"})


class Function(unittest.TestCase):
    def test_the_call_marks_types_names_and_optional_arguments(self):
        made = website.signature_html(ENTRY)
        self.assertTrue(made.startswith('<span class="ty">number</span> <span class="fn">CreateLight</span>('))
        self.assertIn('<span class="ty">Entity | nil</span> <span class="an">entity</span>', made)
        self.assertIn('<span class="op">[<span class="ty">number</span> <span class="an">radius</span>]</span>', made)

    def test_a_method_shows_its_class_and_a_function_without_arguments_empty_brackets(self):
        made = website.signature_html({"class": "UserUnit", "name": "Clear", "arguments": [], "returns": []})
        self.assertEqual(made, '<span class="cl">UserUnit</span>:<span class="fn">Clear</span>()')

    def test_a_card_has_the_call_the_source_line_each_part_and_escaped_code(self):
        made = site(pages=["reference/lua/globals-simulation.md"]).function_html(
            ENTRY, "createlight", "reference/lua/globals-simulation.md", "reference/lua/globals-simulation.html", 2799
        )
        self.assertIn('<section class="function state-sim" id="createlight">', made)
        self.assertIn(website.REPO + '/blob/master/src/moho/effects/Lights.cpp#L2799">View source</a>', made)
        self.assertIn('<span class="chip added">Added in 2026.12.001</span>', made)
        self.assertIn("<p>A light on an entity</p>", made)
        self.assertIn('<blockquote class="alert warning">', made)
        self.assertIn('<div class="about">what carries the <code>light</code></div>', made)
        self.assertIn('<span class="note">optional</span>', made)
        self.assertIn("<h3>Returns</h3>", made)
        self.assertIn("if id &lt; 1 then return end</code></pre>", made)

    def test_only_long_code_may_break_inside_a_table_cell(self):
        made = website.breakable("<td><code>sim_Workers</code> <code>/con name=value;name2=value2;name3=3</code></td>")
        self.assertIn("<code>sim_Workers</code>", made)
        self.assertIn('<code class="long">/con name=value;name2=value2;name3=3</code>', made)

    def test_a_function_not_released_yet_says_so_in_words(self):
        self.assertEqual(website.since_text("2026.12.004"), "Added in 2026.12.004")
        self.assertEqual(website.since_text("next release"), "Added in the next release")


class Broken(unittest.TestCase):
    def write(self, folder, name, text):
        path = os.path.join(folder, name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)

    def test_a_missing_page_and_a_missing_heading_are_found_and_the_rest_is_not(self):
        with tempfile.TemporaryDirectory() as folder:
            self.write(
                folder,
                "index.html",
                '<a href="a/b.html#here">1</a><a href="a/b.html#gone">2</a><a href="none.html">3</a>'
                '<a href="https://example.org/x">4</a><a href="#top">5</a><a href="a/b.html?q=sim_">6</a>'
                '<a href="older.html">7</a>',
            )
            self.write(folder, "older.html", "")  # of an earlier build into the same folder
            self.write(folder, "a/b.html", '<h2 id="here">x</h2><a href="../index.html">up</a>')
            self.assertEqual(
                website.broken(folder, {"index.html", "a/b.html"}),
                [
                    ("index.html", "a/b.html#gone"),
                    ("index.html", "none.html"),
                    ("index.html", "#top"),
                    ("index.html", "older.html"),
                ],
            )

    def test_a_link_that_differs_only_in_capitals_leads_nowhere(self):
        with tempfile.TemporaryDirectory() as folder:
            self.write(folder, "index.html", '<a href="a/switches.html">1</a><a href="a/SWITCHES.html#x">2</a>')
            self.write(folder, "a/SWITCHES.html", '<h2 id="x">x</h2>')
            found = website.broken(folder, {"index.html", "a/SWITCHES.html"})
            self.assertEqual(found, [("index.html", "a/switches.html")])


if __name__ == "__main__":
    unittest.main()
