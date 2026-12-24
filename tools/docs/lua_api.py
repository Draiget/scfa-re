#!/usr/bin/env python3
"""The engine's Lua functions, read from the source: every function the engine gives to the game's Lua, with the state
it lives in, its class, its help text and whether the original game has it or this engine added it.

    lua_api.py extract [--root <checkout> | --ref <tag>] [--out <file>]   the functions as JSON
    lua_api.py render [--check]                docs/reference/data/lua-api.json and the pages made from it
    lua_api.py release <tag>                   the same, and <tag> becomes the "since" of each unreleased function

The engine registers a function with one `CScrLuaBinder name(set, "Name", &function, class, "group", "help")`. This
reads those six values, following a named constant to its text. Which functions the original game has is the list
docs/reference/data/lua-original.json: a function that is not on it was added by this engine.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import tarfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
DATA = os.path.join(ROOT, "docs", "reference", "data")
ORIGINAL = os.path.join(DATA, "lua-original.json")
API = os.path.join(DATA, "lua-api.json")

BINDER_RE = re.compile(r"\bCScrLuaBinder\s+\w+\s*[({]")
STRING_RE = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
# `kName = "text" "more";`, with any type before the name and `[]` after it
CONSTANT_RE = re.compile(r'\b(k\w+)\s*(?:\[\s*\])?\s*=\s*((?:"(?:[^"\\\n]|\\.)*"\s*)+);')
ESCAPES = {"n": "\n", "t": "\t", '"': '"', "\\": "\\", "'": "'", "r": ""}
# The three sets a function is registered in, by the state that gets it.
STATES = (("Sim", "sim"), ("User", "user"), ("Core", "core"), ("Unsafe", "init"))
GLOBAL = "<global>"


def unescape(text):
    return re.sub(r"\\(.)", lambda m: ESCAPES.get(m.group(1), m.group(1)), text)


def literal(text):
    """The text of one or more adjacent C string literals, or None when `text` is something else."""
    parts = STRING_RE.findall(text)
    if not parts or STRING_RE.sub("", text).strip():
        return None
    return unescape("".join(parts))


def skip_string(text, at):
    """The index just past the string literal that opens at `at`."""
    at += 1
    while text[at] != '"':
        at += 2 if text[at] == "\\" else 1
    return at + 1


def arguments(text, at):
    """The top-level arguments of the call whose opening bracket is just before `at`."""
    found, current, depth = [], [], 1
    while at < len(text):
        char = text[at]
        if char == '"':
            end = skip_string(text, at)
            current.append(text[at:end])
            at = end
            continue
        if char in "({[<":
            depth += 1
        elif char in ")}]>":
            depth -= 1
            if depth == 0:
                break
        if char == "," and depth == 1:
            found.append("".join(current).strip())
            current = []
        else:
            current.append(char)
        at += 1
    found.append("".join(current).strip())
    return found


SOURCE_ENDS = (".cpp", ".h", ".hpp", ".inl", ".mm")


def checkout_sources(root):
    """(path from the checkout's root, text) of every source file under its src/."""
    for folder, _, names in os.walk(os.path.join(root, "src")):
        for name in sorted(names):
            if name.endswith(SOURCE_ENDS):
                path = os.path.join(folder, name)
                with open(path, encoding="utf-8", errors="replace") as handle:
                    yield os.path.relpath(path, root).replace("\\", "/"), handle.read()


def commit_sources(ref):
    """The same for a commit or tag, read from git without a checkout."""
    archive = subprocess.Popen(["git", "-C", ROOT, "archive", "--format=tar", ref, "src"], stdout=subprocess.PIPE)
    with tarfile.open(fileobj=archive.stdout, mode="r|") as tar:
        for member in tar:
            if member.isfile() and member.name.endswith(SOURCE_ENDS):
                yield member.name, tar.extractfile(member).read().decode("utf-8", errors="replace")
    archive.wait()


def state_of(expression):
    for word, state in STATES:
        if word + "LuaInitSet" in expression:
            return state
    return expression


def extract(files):
    """Every function registered in `files`, (path, text) pairs: {state, class, name, help, function, file}, and the
    registrations whose name or class could not be read."""
    calls, constants = [], {}
    for path, text in files:
        if '= "' in text or '=\n' in text:
            for name, value in CONSTANT_RE.findall(text):
                constants.setdefault(name, literal(value))
        if "CScrLuaBinder" not in text:
            continue
        for match in BINDER_RE.finditer(text):
            values = arguments(text, match.end())
            if len(values) == 6:
                calls.append((path, values))

    def text_of(value):
        found = literal(value)
        if found is None:
            found = constants.get(value.split("::")[-1].strip())
        return found

    functions, unread = [], []
    for path, (init_set, name, function, _, group, doc) in calls:
        entry = {
            "state": state_of(init_set),
            "class": text_of(group),
            "name": text_of(name),
            "help": text_of(doc),
            "function": re.sub(r"[&\s]", "", function).split("::")[-1],
            "file": path,
        }
        if entry["name"] is None or entry["class"] is None:
            unread.append((path, name, group))
            continue
        if entry["class"] == GLOBAL:
            entry["class"] = None
        entry["help"] = (entry["help"] or "").strip()
        functions.append(entry)
    functions.sort(key=lambda e: (e["state"], e["class"] or "", e["name"]))
    # A function registered once per platform, each behind its own guard, is one function.
    seen, once = set(), []
    for entry in functions:
        if key(entry) not in seen:
            seen.add(key(entry))
            once.append(entry)
    return once, unread


def key(entry):
    return "%s|%s|%s" % (entry["state"], entry["class"] or "", entry["name"])


STATE_TITLES = {
    "sim": ("Simulation", "the game's rules: units, armies, AI. Mods that change gameplay call these."),
    "user": ("Interface", "the player's side: the screen, the launcher, the lobby, replays. UI mods call these."),
    "core": ("Both", "available in the simulation and in the interface."),
    "init": ("Start-up", "the script that mounts the game's files before anything else runs."),
}
UNRELEASED = "next release"
PAGES = {"sim": "lua-sim.md", "user": "lua-interface.md", "core": "lua-both.md", "init": "lua-startup.md"}
ADDED_PAGE = "lua-added.md"
REFERENCE = os.path.dirname(DATA)
MADE = "<!-- Made by tools/docs/lua_api.py from the source and data/lua-api.json: run its `render`, don't edit. -->"


def load(path, default):
    if not os.path.isfile(path):
        return default
    with open(path, encoding="utf-8") as handle:
        return json.load(handle)


def build(functions, original, known, release=None):
    """The reference data: each function with where it comes from. `original` is the set of keys the game had before
    this engine, `known` the {key: since} of the data written last time; a function new since then is unreleased,
    and `release` names the version that ships everything unreleased."""
    listed = []
    for entry in functions:
        made = {"state": entry["state"], "class": entry["class"], "name": entry["name"], "help": entry["help"]}
        if key(entry) in original:
            made["origin"] = "game"
        else:
            made["origin"] = "scfa-re"
            since = known.get(key(entry)) or UNRELEASED
            made["since"] = release if release and since == UNRELEASED else since
        made["file"] = entry["file"]
        listed.append(made)
    return {
        "about": "Every Lua function the engine registers. origin: 'game' = the 2007 game or FAF's patches to it, "
        "'scfa-re' = added by this engine, with the release it first shipped in. Made by tools/docs/lua_api.py.",
        "functions": listed,
    }


def unreleased(files):
    """The functions of `files` that this engine added and no release has yet, by the data written last time."""
    functions, _ = extract(files)
    original = set(load(ORIGINAL, {"functions": []})["functions"])
    released = {
        key(entry)
        for entry in load(API, {"functions": []})["functions"]
        if entry.get("since") not in (None, UNRELEASED)
    }
    return [entry for entry in functions if key(entry) not in original and key(entry) not in released]


def cell(text):
    """Text as one cell of a Markdown table."""
    text = re.sub(r"\s+", " ", text).strip()
    return text.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;").replace("|", "\\|")


def family(entry):
    """The heading a function is listed under: its class, or for a global function its name up to the underscore."""
    if entry["class"]:
        return entry["class"]
    return entry["name"].split("_")[0] + "_" if "_" in entry["name"] else ""


def family_title(name):
    return "`%s` functions" % name if name.endswith("_") else (name or "Global functions")


def call(entry):
    return "`%s%s`" % (entry["class"] + ":" if entry["class"] else "", entry["name"])


def grouped(entries):
    """[(family, entries)], global functions first, then families by name."""
    groups = {}
    for entry in entries:
        groups.setdefault(family(entry), []).append(entry)
    return sorted(groups.items(), key=lambda item: (item[0] != "", item[0].lower()))


def render_added(data):
    added = [entry for entry in data["functions"] if entry["origin"] == "scfa-re"]
    lines = [
        MADE,
        "",
        "# Lua functions this engine adds",
        "",
        "%d of the engine's %d Lua functions are not in the original game or in FAF's patches to it: mods and FAF's "
        "Lua can call them only on scfa-re. A script that must also run on FAF's game checks first, for example "
        "`if rawget(_G, 'GetRenderFeatures') then ... end`, or for a method "
        "`if unit.SetSelectionBracketPositionOverride then ... end`." % (len(added), len(data["functions"])),
        "",
        "*Since* is the first release that has the function; *%s* means it is on master and not in a release yet. "
        "The full lists, with the game's own functions: %s."
        % (
            UNRELEASED,
            ", ".join("[%s](%s)" % (STATE_TITLES[state][0].lower(), PAGES[state]) for state in PAGES),
        ),
        "",
    ]
    for state in PAGES:
        mine = [entry for entry in added if entry["state"] == state]
        if not mine:
            continue
        lines += [
            "## %s (%d)" % (STATE_TITLES[state][0], len(mine)),
            "",
            STATE_TITLES[state][1][0].upper() + STATE_TITLES[state][1][1:],
            "",
        ]
        for name, entries in grouped(mine):
            lines += ["### " + family_title(name), "", "| Function | What it does | Since |", "|---|---|---|"]
            lines += [
                "| %s | %s | %s |" % (call(entry), cell(entry["help"]), entry["since"])
                for entry in sorted(entries, key=lambda e: e["name"].lower())
            ]
            lines.append("")
    return "\n".join(lines)


def render_state(data, state):
    mine = [entry for entry in data["functions"] if entry["state"] == state]
    added = sum(1 for entry in mine if entry["origin"] == "scfa-re")
    title, about = STATE_TITLES[state]
    lines = [
        MADE,
        "",
        "# Lua functions: %s" % title.lower(),
        "",
        "%s: %s %d functions, %d of them added by this engine ([only those](%s)). The text beside each is the "
        "engine's own help line, as the console command `LUADOC` prints it."
        % (title, about, len(mine), added, ADDED_PAGE),
        "",
    ]
    for name, entries in grouped(mine):
        lines += ["## " + family_title(name), "", "| Function | Help | Added |", "|---|---|---|"]
        lines += [
            "| %s | %s | %s |" % (call(entry), cell(entry["help"]), entry.get("since", ""))
            for entry in sorted(entries, key=lambda e: e["name"].lower())
        ]
        lines.append("")
    return "\n".join(lines)


def pages(data):
    """{path: text} of every page the data makes, the data file among them."""
    made = {API: json.dumps(data, indent=1, ensure_ascii=False) + "\n"}
    made[os.path.join(REFERENCE, ADDED_PAGE)] = render_added(data)
    for state, name in PAGES.items():
        if any(entry["state"] == state for entry in data["functions"]):
            made[os.path.join(REFERENCE, name)] = render_state(data, state)
    return made


def render(check, release=None, files=None):
    functions, unread = extract(files if files is not None else checkout_sources(ROOT))
    if unread:
        print("not read: %s" % ", ".join("%s %s" % (path, name) for path, name, _ in unread))
        return 1
    original = set(load(ORIGINAL, {"functions": []})["functions"])
    known = {key(entry): entry["since"] for entry in load(API, {"functions": []})["functions"] if "since" in entry}
    stale = []
    for path, text in pages(build(functions, original, known, release)).items():
        current = None
        if os.path.isfile(path):
            with open(path, encoding="utf-8") as handle:  # as text: a Windows checkout may hold its own line ends
                current = handle.read()
        if current == text:
            continue
        stale.append(os.path.relpath(path, ROOT).replace("\\", "/"))
        if not check:
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, "w", encoding="utf-8", newline="\n") as handle:
                handle.write(text)
    if check and stale:
        print("out of step with the source: %s; run `python tools/docs/lua_api.py render`" % ", ".join(stale))
        return 1
    print("%d Lua reference files %s" % (len(stale), "to write" if check else "written"))
    return 0


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    commands = parser.add_subparsers(dest="command", required=True)
    extracting = commands.add_parser("extract")
    extracting.add_argument("--root", default=ROOT)
    extracting.add_argument("--ref", help="a commit or tag to read instead of the checkout")
    extracting.add_argument("--out")
    rendering = commands.add_parser("render")
    rendering.add_argument("--check", action="store_true")
    releasing = commands.add_parser("release")
    releasing.add_argument("tag")
    options = parser.parse_args(argv)
    if options.command == "render":
        return render(options.check)
    if options.command == "release":
        return render(False, release=options.tag)
    if options.command == "extract":
        functions, unread = extract(commit_sources(options.ref) if options.ref else checkout_sources(options.root))
        for path, name, group in unread:
            print("not read: %s %s %s" % (path, name, group), file=sys.stderr)
        if options.out:
            with open(options.out, "w", encoding="utf-8", newline="\n") as handle:
                json.dump(functions, handle, indent=1, ensure_ascii=False)
                handle.write("\n")
        print("%d functions, %d not read" % (len(functions), len(unread)))
        return 1 if unread else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
