# Every version stands in one file

> **Every version comes from [`cmake/settings/tools.cmake`](../../cmake/settings/tools.cmake)**: of a tool, a library, a submodule, an image, an SDK and anything else that is downloaded. It stands there with its digest, and **nowhere else**.

## Why

Copies drifted apart unseen ([#825](https://github.com/Draiget/scfa-re/issues/825)), tools came in whatever version was newest that day ([#872](https://github.com/Draiget/scfa-re/issues/872)), and nobody heard of newer libraries ([#1090](https://github.com/Draiget/scfa-re/issues/1090)).

## How

1. Take what is there, by a function that reads the row:

   | You need | Take it with |
   |---|---|
   | a tool | `scfa_tool_of` of [`ScfaTools.cmake`](../../cmake/ScfaTools.cmake), whose head says how a script asks |
   | a library | `scfa_library_of` there; for a build `scfa_dependency_download` |
   | a tool, in a workflow | [this action](../../.github/actions/tools/action.yml) |
   | a number, in Gradle | `releaseOf` |
   | a version, in a document | a link to the file |

2. Something new gets a row: the newest stable release, `NEWEST` for the weekly look, the digest. One that stays behind has its reason in `HELD`.
3. To raise one, change its row: [Changing a version](../development/TOOLCHAINS.md#changing-a-version). What reaches the simulation goes up **alone**, with [recorded games](../development/PR_REPLAY_CHECK.md).

## Example

```cmake
# wrong, wherever it stands
curl -LO https://example.org/lib-1.2.3.tar.xz

# right: tools.cmake
scfa_library(lib RELEASE 1.2.3
  NEWEST github:example/lib
  LICENSE "MIT"
  FOR "what it does here"
  URL https://example.org/lib-<release>.tar.xz
  SHA256 any <digest>)
```

## Guard

[`VersionRules.EachVersionHasOneHome`](../../tests/launch/VersionRules.cpp) finds each declaration and each new way to declare or download, and says which row to write.

## Exception

- **Lists of packages and actions that [Dependabot](../../.github/dependabot.yml) raises.** The test fails for one that it does not read.
- **A copy that Docker, Go or a workflow [must have](workflows-take-versions-and-settings-from-their-source.md).** A test compares it with the row.
