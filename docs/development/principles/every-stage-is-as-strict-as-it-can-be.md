# Every stage is as strict as it can be

> Whatever is doubtful **stops**, at every stage and in every form of a build: configure, compiler, linker, tests, scripts, documents, workflows. **Nothing asked for is only shown**; what a form leaves out is named there, not hidden.

## Why

What is only shown is passed by, by people and by AI assistants. The daily form let warnings through until the pull request, where they cost a whole run ([#1076](https://github.com/Draiget/scfa-re/issues/1076)).

## How

1. A new check stops from its first day. Is the code not ready for it? Correct the code in the same change.
2. The strictest level that the tool offers. What is left out has its reason beside it, in the tool's one place.
3. The same strictness in daily work as in the pull request, so that green here is green there — except the one stated gap: the `DEV` form in [`modes.cmake`](../../../cmake/settings/modes.cmake) leaves compiler warnings through on purpose ("they show, and the build goes on"), and `check`, the tests and each pull request build with `WARNINGS`.
4. A failure that is caught is told and ends the step. No retry, default or `|| true` hides it.
5. You met something that only warns and was not named as left out? Make it stop. A part nobody asked for, left out and named, follows [a check fails first](a-check-fails-first-and-says-what-it-left-out.md).

## Example

```cmake
# wrong: the daily form shows a warning and nobody is told it was left out
scfa_mode(DEV Release "daily work" LINE_TABLES)

# right: the pull-request form stops at it
scfa_mode(PLAIN Release "optimized, and quick to build; the default" WARNINGS)
```

## Guard

Nothing checks it yet: the review asks for it. [`OptimizeRules.EachPresetStopsAtAWarningOfCMake`](../../../tests/launch/OptimizeRules.cpp) finds a preset that lets a warning of CMake pass; [a warning stops the build](../../rules/a-warning-stops-the-build.md) holds the compiler and the linker in the forms that take `WARNINGS` — the `DEV` gap above is the stated exception. For scripts and workflows, [`check-files.cmake`](../../../cmake/launch/check-files.cmake) refuses what hides a failure.

## Exception

Third-party code. The `DEV` gap of step 3. A check that is wrong is made exact, [never weaker](a-check-is-never-weakened.md).
