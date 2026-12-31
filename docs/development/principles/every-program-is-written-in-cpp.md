# Every program is written in cpp

> Whatever is added to the project, engine, tool, check, test or script, is written in **C++**. What only tells the build what to do is CMake. What stands here in another language is a debt: it does not grow, and it moves to C++.

## Why

Each language brings programs, versions, packages, linters and tests on every system. Eight stood beside C++ and none stayed current ([#940](https://github.com/Draiget/scfa-re/issues/940)). Engine code was rewritten, slower.

## How

1. **Search first.**
2. **New: C++,** laid out [by its data](code-is-laid-out-by-its-data.md), started by `scfa`; shell or batch only starts it.
3. **A change to an old script** is a small fix, or the piece touched moves to C++ in the same pull request. It adds no new call site, file or function in the old language — a new Python call site is new code, however small.
4. **Moved means gone:** delete the old file, its packages and linter settings in the same change, after both proved equal on real input.
5. **Unused?** Delete it.
6. **What is there in another language only shrinks:** the review asks that no file, function, call site or language is added there. What a small fix of step 3 changes stays as short as it can be.
7. **A second tool for one task replaces the first.**
8. **Another language, compiler, build system or package manager?** Say in the pull request what C++ and CMake cannot do (measured), who maintains it; its linter, formatter and pinned version; its systems, and why not the others.

## Example

| | A document check |
|---|---|
| wrong | a ten-minute Python script |
| right | a test in C++, as [`GuideRules.cpp`](../../../tests/launch/GuideRules.cpp) |

## Guard

Nothing checks it yet: the review asks for it — that nothing new stands in a shrinking language or in an exception not named below.

## Exception

Only where C++ cannot do it, and only these:

| Stays | Because |
|---|---|
| TypeScript | a browser runs it only |
| command-shell start files | only find CMake before ours runs; the double-click start files wait and report, named here |
| Lua | game and mods are written in it |
| shaders, assembly | card and processor ask |
| Java and Gradle | the system starts apps by them |
| workflow YAML | GitHub reads nothing else; its steps start `scfa` |

Start files in `launch/<system>/`: at most five lines. `launch/double-click.sh` and `launch/double-click.cmd` wait for Return and report the status — the named exception above, counted in review. Foreign builds asking for Python (DXC) keep theirs.

The servers in Go move last. Another exception: an issue first, saying what C++ cannot do; a maintainer decides. For an urgent fix in a language on its way out, a maintainer's label on the pull request is that decision for that change. A script written inside a workflow or a CMake file is no file of its own: the review looks for it there.
