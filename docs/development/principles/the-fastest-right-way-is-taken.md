# The fastest right way is taken

> Speed is a purpose of this project, not a finish. Of all ways that keep the simulation equal for every player, **the fastest one is taken**: in the algorithm, the layout of the data, the code, the compiler's options, the build and the checks.

## Why

Large games are slow today, and one slow player holds up all others. What is written slowly is copied, and nobody comes back to it.

## How

1. **Equal results stand above it.** No gain is taken that changes the simulation by one bit on any system.
2. **Look for every way** before the first line: does the work have to be done at all, for all, now? Then [the layout](../architecture/laying-out-data-for-the-processor.md), the processor's wide instructions, threads.
3. **Every option that helps is on** for everybody: [every possible optimization is on by default](../../rules/every-possible-optimization-is-on-by-default.md).
4. **Count and compare.** What is meant to be faster is shown by counts and by a fair comparison; both sides built alike, each with its own fresh profile.
5. **A loss is told, never swallowed:** its size, its cause and the ways out stand in the pull request, and a maintainer decides.
6. **Speed and a clean design together.** Where they seem to exclude each other, [the best design comes before a trade](../../rules/the-best-design-comes-before-a-trade.md).

## Example

| | A list of units is searched for each unit |
|---|---|
| wrong | the search is written a little faster |
| right | an index is kept, so nothing is searched |

## Guard

Nothing checks it yet: the review asks for it. [`OptimizeRules.NothingThatMakesTheGameFastIsLeftOut`](../../../tests/launch/OptimizeRules.cpp) holds the options; code that has become slower is not held by it — the review asks for the comparison of recorded games in the pull request.

## Exception

What runs once and takes no part in a game, a build or a check that people wait for: there the clearest way is right.
