# What the project has is used before new code is written

> **Search** before the first line. What is there is called, cured or widened, or cut out into a module that all share. New code comes last.

## Why

Two copies drift apart: a fault is cured in one and stays in the other. FAF's sign-in, the update of the game's files and the check of a release were written twice, in the engine and in the installer. Each change had to be made twice, and a test compared only the release key ([#648](https://github.com/Draiget/scfa-re/issues/648)).

## How

1. **Search** by what it does, its types, its data, its tests, the libraries that the project ships, and open issues and pull requests.
2. **Say in the pull request** what you searched for and what was there, "nothing" too.
3. **Take the first that fits:**
   1. It is there: call it.
   2. It is slow or wrong: cure it where it is.
   3. A library that the project ships has it: use that.
   4. It is buried in a larger file: cut it out with a test, and let the old place call it too.
   5. It is there twice: join the copies first.
   6. It does nearly this, for the same duty: widen it. Its old cases stay as they are.
   7. Nothing fits: write it.
4. **Leave apart what only looks alike.** If one changes, must the other? If not, they stay two.

## Example

| | The installer needs the download that the launcher has |
|---|---|
| wrong | write it again |
| right | move it into a library that both link, as [`src/update`](../../src/update/CMakeLists.txt) is |

## Guard

[`DisplayRules.TheRateOfADisplayHasOneReader`](../../tests/launch/DisplayRules.cpp) holds it for one thing: one more file that reads a display's refresh rate from the system is refused.

**Nothing checks the rest yet.** The review asks for the search and what it found.

## Exception

- Code of the simulation is joined only when [recorded games](../development/PR_REPLAY_CHECK.md) show the same result.
- Code that stands for a function of the original game keeps its form. New code calls it.
