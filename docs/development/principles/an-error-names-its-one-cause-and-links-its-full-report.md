# An error names its one cause and links its full report

> Every error of ours is **short, structured and specific**: the name of this one cause, what was found, what is needed, what to do. The full words of whatever failed are kept in a file, and the error links it.

## Why

A person looks for the one line that counts, and an AI assistant pays for each line again with every step. A configure that failed for its compiler once printed a long compiler output under the name `program-end`; the cause stood deep in it.

## How

1. **The name is the cause,** never the place that noticed it: `compiler-too-old`, not `program-end`, `error` or `failed`. Two causes have two names, and a search for the name finds its one owner.
2. **The first line is enough alone:** name, value found, value needed.
3. **Then only what one acts on:** the file with its line, and one command or one change. No reason, no list of calls: they stand behind the link.
4. **The words of another program are wrapped, not repeated.** Shown is its first real fault in its own words. Everything that it said goes unchanged into the report.
5. **The cause is not known?** Say so and show that first fault. Never guess.
6. **One cause is told once,** without the faults that only follow from it. Several causes: a line for each, and their number.
7. **The report is linked:** a path on a computer; on GitHub a link that opens it.

Shorter never means less: a lost fault is worse than a long text.

## Example

| | Output |
|---|---|
| wrong | `program-end: 1`, then 180 lines of a compiler |
| right | `compiler-too-old: /usr/bin/c++ is GCC <found>, needed: LLVM <release> or newer`<br>`do: scfa fetch — report: build/dev/faults/compiler-too-old.txt` |

## Guard

Nothing checks it yet: the review asks for it. [`PartRules.OutputIsShort`](../../../tests/launch/PartRules.cpp) counts the lines of a failure for the outputs it covers (two lines for one failure); no check judges the cause names yet.

## Exception

Messages of the game to its players: they are written for people who play.
