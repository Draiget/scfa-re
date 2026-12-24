"""The changelog: one data file per version, and the pages people read made from it.

usage: changelog.py draft [--tag TAG] [--sha REF] [--previous TAG] [--force]
       changelog.py render [--check]
       changelog.py body --tag TAG [--sha REF] [--previous TAG]

docs/changelog/data/<tag>.json is the source: the version, its date and commit, and its entries by area, each with a
type (new, changed, faster, fixed, removed), and a `summary` line for the list of versions. `render` writes
docs/changelog/<tag>.md for every data file and the list of versions, docs/changelog/README.md; with --check it only
says which page is out of step. `draft` makes a version's
data file from the commits since the previous release: each `Player-Note:` line is an entry under its commit's area
(tools/release/changelog_draft.py's headings), typed by the commit (`feat` new, `fix` fixed, `perf` faster) or by a
leading `[changed]`, `[removed]` and so on in the note; each `Api-Note:` line is an entry under "Lua API and mods".
`body` prints a version's entries for its release page, from the data file when there is one and from the commits
otherwise.
"""

import argparse
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "release"))

import changelog_draft  # noqa: E402
import lua_api  # noqa: E402

REPO = "https://github.com/Draiget/scfa-re"
HASH_RE = re.compile(r"^[0-9a-f]{7,40}$")
CHANGELOG_DIR = os.path.join(ROOT, "docs", "changelog")
DATA_DIR = os.path.join(CHANGELOG_DIR, "data")

# The types in the order a page lists them, each with its badge's label and colour.
TYPES = {
    "new": ("New", "1a7f37"),
    "changed": ("Changed", "0969da"),
    "faster": ("Faster", "8250df"),
    "fixed": ("Fixed", "bc4c00"),
    "removed": ("Removed", "cf222e"),
}
# An entry that is a remark on its area, not a change: listed last, without a badge.
NOTE = "note"
COMMIT_TYPES = {"feat": "new", "fix": "fixed", "perf": "faster"}
API_AREA = "Lua API and mods"

NO_NOTE = changelog_draft.NO_NOTE
NOTE_LINE_RE = re.compile(r"^\s*(?P<kind>Player-Note|Api-Note):[ \t]*(?P<text>.*)$", re.IGNORECASE)
HIGHLIGHT_RE = re.compile(r"^\*\*(.+?)\*\*")
TAG_RE = re.compile(r"^\d{4}\.\d{2}\.\d{3,}(?:-nightly)?$")


def entries_from_messages(commits):
    """Areas with entries from (short hash, full message) pairs, oldest first. A note can stand anywhere in a message,
    as a squash merge puts several messages one after another; the same note twice is listed once."""
    areas, seen = {}, set()
    for short, message in commits:
        lines = message.strip().splitlines()
        if not lines:
            continue
        subject = changelog_draft.SUBJECT_RE.match(lines[0])
        default = COMMIT_TYPES.get(subject.group("type"), "changed") if subject else "changed"
        heading = changelog_draft.heading_for(lines[0])
        for line in lines:
            match = NOTE_LINE_RE.match(line)
            note = match.group("text").strip() if match else ""
            if not note or note.lower().rstrip(".") in NO_NOTE or note in seen:
                continue
            seen.add(note)
            kind, text = changelog_draft.split_type(note, default)
            area = API_AREA if match.group("kind").lower() == "api-note" else heading
            areas.setdefault(area, []).append({"type": kind, "text": text, "commits": [short]})
    order = [title for title, _ in changelog_draft.HEADINGS] + [API_AREA, changelog_draft.OTHER]
    return [{"name": name, "entries": areas[name]} for name in order if name in areas]


def from_commits(tag, sha, previous):
    """A version's data from the commits in previous..sha."""
    git = changelog_draft.git
    log = git(
        "log", "--no-merges", "--reverse", "--format=%h%x01%B%x00", "%s..%s" % (previous, sha) if previous else sha
    )
    commits = [tuple(part.strip("\n").split("\x01", 1)) for part in log.split("\0") if "\x01" in part]
    return {
        "version": tag,
        "date": git("log", "-1", "--format=%cs", sha).strip(),
        "previous": previous,
        "commit": git("rev-parse", sha).strip(),
        "areas": entries_from_messages(commits),
    }


def lua_entry(functions):
    """The entry that lists a release's new Lua functions (tools/docs/lua_api.py), or None when there are none."""
    if not functions:
        return None
    names = sorted((lua_api.call(entry) for entry in functions), key=str.lower)
    shown = ", ".join(names[:8]) + (" and %d more" % (len(names) - 8) if len(names) > 8 else "")
    return {
        "type": "new",
        "text": "**%d new Lua function%s** for mods and interface scripts: %s. [What each one does](%s/blob/master/"
        "docs/reference/%s)." % (len(names), "" if len(names) == 1 else "s", shown, REPO, lua_api.ADDED_PAGE),
    }


def add_entry(data, area_name, entry):
    """Puts `entry` first in the area `area_name`, making the area (before "Other changes") when the data has none."""
    for area in data["areas"]:
        if area["name"] == area_name:
            area["entries"].insert(0, entry)
            return
    last = len(data["areas"])
    if last and data["areas"][-1]["name"] == changelog_draft.OTHER:
        last -= 1
    data["areas"].insert(last, {"name": area_name, "entries": [entry]})


def problems(data):
    """What is wrong with a version's data, as a list of sentences; empty when it is sound."""
    found = ["no '%s'" % key for key in ("version", "date", "commit", "areas") if key not in data]
    if found:
        return found
    if not TAG_RE.match(data["version"]):
        found.append("version '%s' is not YYYY.MM.NNN" % data["version"])
    for area in data["areas"]:
        if not area.get("name"):
            found.append("an area without a name")
        for entry in area.get("entries", []):
            if entry.get("type") not in TYPES and entry.get("type") != NOTE:
                found.append(
                    "type '%s' in %s: one of %s, %s" % (entry.get("type"), area.get("name"), ", ".join(TYPES), NOTE)
                )
            if not entry.get("text", "").strip():
                found.append("an entry without text in %s" % area.get("name"))
            found.extend(
                "commit '%s' in %s is not a hash" % (commit, area.get("name"))
                for commit in entry.get("commits", [])
                if not HASH_RE.match(str(commit))
            )
    return found


def load(path):
    with open(path, encoding="utf-8") as f:
        data = json.load(f)
    found = problems(data)
    if found:
        sys.exit("changelog: %s: %s" % (os.path.relpath(path, ROOT), "; ".join(found)))
    return data


def versions():
    """Every version's data, newest first."""
    if not os.path.isdir(DATA_DIR):
        return []
    names = sorted((n for n in os.listdir(DATA_DIR) if n.endswith(".json")), reverse=True)
    return [load(os.path.join(DATA_DIR, name)) for name in names]


def counts(data):
    """{type: number of entries} of a version, in TYPES' order, without the types it has none of."""
    found = [entry["type"] for area in data["areas"] for entry in area.get("entries", [])]
    return {kind: found.count(kind) for kind in TYPES if kind in found}


def highlights(data):
    """What the list of versions says about one: its `summary`, or without one the first bold sentences its entries
    open with."""
    if data.get("summary"):
        return data["summary"]
    leads = []
    for area in data["areas"]:
        for entry in area.get("entries", []):
            match = HIGHLIGHT_RE.match(entry["text"])
            if match and match.group(1).endswith("."):
                leads.append(match.group(1))
    return " ".join(leads[:3])


def local_badge(kind):
    """A badge in a page of the repository. An HTML image, because a Markdown one sits on the text's baseline,
    above the middle of its line: align="absmiddle" centres it on the line, on GitHub and in an editor's preview."""
    return '<img src="badges/%s.svg" alt="%s" height="18" align="absmiddle">' % (kind, TYPES[kind][0])


def web_badge(kind):
    """A badge that shows on a release page, which has no files of the repository beside it. Markdown, not HTML:
    the launcher's What's new reads this text, and launchers already installed would show an HTML tag as it is."""
    label, colour = TYPES[kind]
    return "![%s](https://img.shields.io/badge/%s-%s)" % (label, label, colour)


def commit_links(commits):
    """An entry's commits as its page links them: the GitHub mark for one commit, the mark and each short hash for
    several, so a reader can tell them apart."""
    if not commits:
        return ""
    mark = '<img src="badges/commit.svg" alt="commit %s" height="14" align="absmiddle">'
    if len(commits) == 1:
        return ' <a href="%s/commit/%s" title="Commit %s">%s</a>' % (
            REPO,
            commits[0],
            commits[0][:7],
            mark % commits[0][:7],
        )
    hashes = ", ".join("[`%s`](%s/commit/%s)" % (commit[:7], REPO, commit) for commit in commits)
    return " %s %s" % (mark % "list", hashes)


def area_lines(data, badge, with_commits):
    lines = []
    order = [*TYPES, NOTE]
    for area in data["areas"]:
        lines += ["### " + area["name"], ""]
        if area.get("intro"):
            lines += [area["intro"], ""]
        for entry in sorted(area.get("entries", []), key=lambda e: order.index(e["type"])):
            text = entry["text"]
            if with_commits:
                text += commit_links(entry.get("commits", []))
            lines.append("- %s" % text if entry["type"] == NOTE else "- %s %s" % (badge(entry["type"]), text))
        lines.append("")
    if not data["areas"]:
        lines += ["No player-facing changes.", ""]
    return lines


def summary_line(data, badge):
    return " &nbsp; ".join("%s %d" % (badge(kind), number) for kind, number in counts(data).items())


def render_page(data):
    """docs/changelog/<tag>.md."""
    tag, previous = data["version"], data.get("previous")
    facts = [
        "Released %s" % data["date"],
        "built from [`%s`](%s/commit/%s)" % (data["commit"][:7], REPO, data["commit"]),
    ]
    if previous:
        known = os.path.isfile(os.path.join(DATA_DIR, previous + ".json"))
        facts.append("changes since " + ("[%s](%s.md)" % (previous, previous) if known else previous))
        facts.append("[every commit](%s/compare/%s...%s)" % (REPO, previous, tag))
    facts.append("[downloads](%s/releases/tag/%s)" % (REPO, tag))
    lines = [
        "<!-- Made by tools/docs/changelog.py from data/%s.json: change that file, then run `changelog.py render`. -->"
        % tag,
        "",
        "# scfa-re %s" % tag,
        "",
        " · ".join(facts),
        "",
    ]
    if counts(data):
        lines += [summary_line(data, local_badge), ""]
    lines += [
        line.replace("### ", "## ", 1) if line.startswith("### ") else line
        for line in area_lines(data, local_badge, True)
    ]
    lines += ["[All versions](README.md)", ""]
    return "\n".join(lines)


def render_index(all_versions):
    """docs/changelog/README.md: every version, newest first."""
    lines = [
        "<!-- Made by tools/docs/changelog.py from the files in data/: run its `render` after changing one. -->",
        "",
        "# Changelog",
        "",
        "What changed in each release, newest first. Every entry has a type:",
        "",
        "| | |",
        "|---|---|",
        "| %s | something the game didn't have before |" % local_badge("new"),
        "| %s | something that works differently now |" % local_badge("changed"),
        "| %s | the same result in less time |" % local_badge("faster"),
        "| %s | something that was broken and works now |" % local_badge("fixed"),
        "| %s | something the game no longer has |" % local_badge("removed"),
        "",
        (
            'The mark <img src="badges/commit.svg" alt="commit" height="14" align="absmiddle"> after an entry '
            "opens the commit that made the change. An entry that sums up several commits lists their hashes "
            "instead, and one without a mark is in the release's list of every commit, linked at the top of its "
            "page."
        ),
        "",
        "The data behind each page is in [data/](data/), one JSON file per version: programs and agents read those.",
        "",
        "| Version | Date | %s | Highlights |" % " | ".join(label for label, _ in TYPES.values()),
        "|---|---|%s---|" % ("---:|" * len(TYPES)),
    ]
    for data in all_versions:
        found = counts(data)
        cells = " | ".join(str(found[kind]) if kind in found else "" for kind in TYPES)
        lines.append(
            "| [**%s**](%s.md) | %s | %s | %s |"
            % (data["version"], data["version"], data["date"], cells, highlights(data))
        )
    lines.append("")
    return "\n".join(lines)


def render_body(data, room=None):
    """A version's entries as its release page shows them: with badges that need no file of the repository, and
    without the counts, which the launcher's "What's new" would show as a line of words. Past `room` characters the
    list stops and links its page."""
    title = "## What changed since %s" % data["previous"] if data.get("previous") else "## What changed"
    lines = [title, "", *area_lines(data, web_badge, False)]
    text = "\n".join(lines)
    if room is None or len(text) <= room:
        return text
    kept, size = [], 0
    for line in lines:
        size += len(line) + 1
        if size > room:
            break
        kept.append(line)
    rest = sum(1 for line in lines[len(kept) :] if line.startswith("- "))
    kept += ["", "%d more in [the changelog](%s/blob/master/docs/changelog/%s.md)." % (rest, REPO, data["version"]), ""]
    return "\n".join(kept)


def pages(all_versions):
    """{path: text} of every page the data makes."""
    made = {os.path.join(CHANGELOG_DIR, data["version"] + ".md"): render_page(data) for data in all_versions}
    made[os.path.join(CHANGELOG_DIR, "README.md")] = render_index(all_versions)
    return made


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def render(check):
    stale = []
    for path, text in pages(versions()).items():
        current = None
        if os.path.isfile(path):
            # Read as text: a Windows checkout may hold the page with its own line ends.
            with open(path, encoding="utf-8") as f:
                current = f.read()
        if current == text:
            continue
        stale.append(os.path.relpath(path, ROOT))
        if not check:
            write(path, text)
    if check and stale:
        print(
            "out of step with docs/changelog/data: %s; run `python tools/docs/changelog.py render`" % ", ".join(stale)
        )
        return 1
    print("%d changelog pages %s" % (len(stale), "to write" if check else "written"))
    return 0


def data_for(tag, sha, previous):
    """A version's data: its file when there is one, otherwise from the commits."""
    path = os.path.join(DATA_DIR, tag + ".json")
    if os.path.isfile(path):
        return load(path)
    sha = changelog_draft.git("rev-parse", sha).strip()
    return from_commits(tag, sha, previous or changelog_draft.previous_release(sha))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    draft = commands.add_parser("draft", help="make a version's data file from the commits since the previous release")
    body = commands.add_parser("body", help="print a version's entries for its release page")
    for command in (draft, body):
        command.add_argument("--tag", required=command is body, help="the version (default: this month's next number)")
        command.add_argument(
            "--sha", default="origin/master", help="the commit the release builds (default origin/master)"
        )
        command.add_argument("--previous", help="the release to list changes since (default: the newest one --sha has)")
    draft.add_argument("--force", action="store_true", help="replace an existing data file")
    commands.add_parser("render", help="write the pages from the data files").add_argument(
        "--check", action="store_true", help="write nothing; fail when a page is out of step"
    )
    args = parser.parse_args(argv)

    if args.command == "render":
        return render(args.check)
    if args.command == "body":
        # As UTF-8 whatever the console's code page is: a note may hold any letter.
        sys.stdout.buffer.write(render_body(data_for(args.tag, args.sha, args.previous)).encode())
        return 0
    tag = args.tag or changelog_draft.next_tag(changelog_draft.git("tag", "--list").split())
    path = os.path.join(DATA_DIR, tag + ".json")
    if os.path.exists(path) and not args.force:
        sys.exit("changelog: %s exists; edit it, or pass --force to draft it again" % os.path.relpath(path, ROOT))
    sha = changelog_draft.git("rev-parse", args.sha).strip()
    data = from_commits(tag, sha, args.previous or changelog_draft.previous_release(sha))
    new_functions = lua_entry(lua_api.unreleased(lua_api.commit_sources(sha)))
    if new_functions:
        add_entry(data, API_AREA, new_functions)
    write(path, json.dumps(data, indent=2, ensure_ascii=False) + "\n")
    print(
        "%s: %d entries since %s"
        % (os.path.relpath(path, ROOT), sum(counts(data).values()), data["previous"] or "the start")
    )
    return render(check=False)


if __name__ == "__main__":
    sys.exit(main())
