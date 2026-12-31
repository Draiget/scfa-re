# Everything is built with the pinned tools or not at all

> Whatever we compile, except the small programs of step 5, is built with tools **inside the pinned range**: at or above the version [`tools.cmake`](../../../cmake/settings/tools.cmake) names, the exact released versions where release packaging asks for them. One is missing or too old? The build **stops before its first step**. It never takes a tool below its minimum.

## Why

A machine without our compiler built the checker of the architecture with the one that lay there. That one was years older, did not know today's C++, and the build failed far from the cause. Where it does not fail, it is worse: a program with other bytes, other warnings and other faults than everybody else's.

## How

1. **One source:** [`tools.cmake`](../../../cmake/settings/tools.cmake) names every tool. Its number is [the oldest that builds](../../rules/a-version-is-a-minimum.md); newer is welcome, older never.
2. **What we can fetch is fetched,** by that row and its digest, on every system. An ordinary build takes any tool at or above its minimum; release packaging through the package command asks for the exact released versions (`SCFA_TOOLS_OF_RELEASE` in the toolchain files).
3. **Look before the first step.** A light script asks whether the computer has all that a build needs: compiler, libraries of the system, SDK, programs. It downloads nothing and builds nothing.
4. **It names everything that is missing at once:** what was found, what is needed, the line that brings it.
5. **No second way in the build of the game.** "Any compiler of this computer", the first one in `PATH`, an older one "for this helper only": none of them. The one stated exception is each small program of ours that runs before the game is built: the gates, the architecture guard and its tests, the replay tool and the release check. [`ScfaSmallTool.cmake`](../../../cmake/ScfaSmallTool.cmake) configures them with the project toolchain and, when that fails, once more with any C++23 compiler of the computer. It says nothing about this second try when it succeeds; only when both fail does it show what each lacked.
6. **A program of the machine itself,** such as `sh`, has a row or a reason like every other one.

This look is the one place where a shell script is right: CMake may not be there yet.

## Example

| | The machine has GCC and no LLVM |
|---|---|
| wrong | the game is built with GCC |
| right | the toolchain stops with what was found and what is needed (`scfa_at_least` in the toolchain files), and nothing was built |

## Guard

Nothing checks it yet: the review asks for it. [`scfa_at_least`](../../../cmake/ScfaTools.cmake) refuses a too-old compiler, SDK or NDK in the toolchain files today; tools beyond those, the range above the minimum, and the second try of step 5 are the review's.

## Exception

Only the second try of step 5, for the small programs named there. A system for which no pinned tool exists is not supported yet, and says so.
