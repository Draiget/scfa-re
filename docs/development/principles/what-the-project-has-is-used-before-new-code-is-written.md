# What the project has is used before new code is written

> Before the first line, **search**. What is there already is used, cured, widened or **cut out into a module of its own that all share**. New code is the last choice. Cutting out shared code is a duty.

## Why

The same thing written twice drifts apart: a fault is cured in one copy and stays in the other, and nobody knows which one is right. Every contributor and every AI assistant that did not search adds one more.

## How

1. **Search** by what it does, its types, its subject, its data, its tests, the libraries and other people's work: [the ways to search](../architecture/reusing-what-the-project-has.md#search). Say in the pull request what you looked for and what was there.
2. **Take the first row that fits** in [the ordered list](../architecture/reusing-what-the-project-has.md#what-you-found-what-you-do): call it, cure it, take the library's, move it down, cut it out, add an adapter, widen it, join the copies; only then write anew.
3. **What is shared is built** by [Architecture comes before code](architecture-comes-before-code.md): core, ports, adapters, one source of truth, room for the next case, guards.
4. **A good module is never bent to fit.** Its layers, checks and old results stay. A poor one is made good first, then shared.
5. **Do not join what only looks alike.** If one changes, must the other? No: [they stay two](../architecture/reusing-what-the-project-has.md#what-must-not-be-joined).
6. No flag for one caller, no copy "because I may not include it", no exception to pass a check.

## Example

| | A second place needs the function that is buried in a large file |
|---|---|
| wrong | copy it |
| right | a commit that cuts it out into its own module with a test, both places call it; then the new feature |

## Guard

Nothing checks it yet: the review asks for it — the search and what it found, said in the pull request.

## Exception

Code of the simulation is joined only with recorded games that show equal results on every system. Code with an address of the original game stays as the original has it and is called by new code, not joined or copied ([what must not be joined](../architecture/reusing-what-the-project-has.md#what-must-not-be-joined)).
