# What is known early is checked first

> A check stands at the **earliest place where its input is known**. One fault stops the work before anything heavy begins. This holds for the game, commands, builds, tests, scripts and workflows.

## Why

A fault that shows after an hour of compiling has cost that hour on every machine, though it was there in the first second. Whoever waits begins something else, and comes back to the wrong thought.

## How

| Phase | What stands there |
|---|---|
| 1. free | what the compiler knows: a type, `static_assert`, a warning that stops |
| 2. cheap | what needs text, versions and settings alone: rules on files, a missing tool |
| 3. shared once | what several steps, programs or jobs need: a library, the engine's objects |
| 4. heavy | what costs minutes: the whole game, all tests, a recorded game |

1. **No heavy step begins while a cheaper one that could stop it is open.** Steps that do not need each other run side by side.
2. **Cheap is known by work done** ([COMMANDS](../COMMANDS.md) owns the definition). A check that costs more than its phase is made faster or moves on.
3. **Shared work is done once,** right after the cheap checks, and used by all.
4. **Who writes a check names the earliest place** that can hold it. Its planted fault shows that it stops there.
5. **Each phase says** its name, what it looked at and how long it took. A program that it starts tells counts alone.

## Example

```cmake
# wrong: the first compile finds it, or the last test
# (a compiler error deep in a build that already started)

# right: at configure, in the toolchain file, before anything is compiled
scfa_at_least(MACOS llvm "${_scfa_clang_version}" "LLVM" "scfa fetch")
```

The right line stands in [`cmake/toolchains/macos-clang-arm64.cmake`](../../../cmake/toolchains/macos-clang-arm64.cmake) today.

## Guard

Nothing checks it yet: the review asks for it — the earliest place that can hold each check, with its planted fault seen stopping there.

## Exception

Early never means less: the whole run at the end stays for what only it can see.
