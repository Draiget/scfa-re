# A hole in a check is closed at once

> Whoever finds a way past a check, or a fault that no check sees, closes it **in the same change**, for its **whole class**.

## Why

A known hole is used soon, mostly by mistake. Later nobody remembers it, and the faults that came through stand in many files.

## How

1. **Show it:** plant the fault. That the check passes is the proof of the hole.
2. **Name the class:** which other files, languages, systems and spellings get past in the same way?
3. **Close it in the layer that owns it,** at the earliest existing check that can decide the property ([a rule is held by code](a-rule-is-held-by-code.md)). What the project's files can show and a family of [`architecture-guard`](../../../tools/architecture-guard) covers goes there as one of its rules, for the modules it declares. What only a compiler or a running program can show: a warning, a sanitizer, a test. A second check stands only where the first is blind, and both name each other.
4. **As early as it can be known,** by [what is known early is checked first](what-is-known-early-is-checked-first.md).
5. **At no cost that is not needed:** it takes the facts that are read already, and looks only at what changed ([a check runs only for what changed](a-check-runs-only-for-what-changed.md)).
6. **Keep the planted fault,** and one for each other way of the class.
7. **Cure what it finds today** in the same change.

Not possible in this change? The planted fault and its class go into an issue at once, the hole is named in the change, and the issue is the next work. A hole through which a stranger could harm players goes to the maintainers in private, never into a public issue.

## Example

A file could include what its part may not use: `#include_next` leads to another file than the path behind it says, and the check read that path.

| | |
|---|---|
| wrong | refuse the one file that did it |
| right | refuse every include whose file cannot be told from its line: `#include_next` and a path out of a macro, with one of each planted |

## Guard

Nothing checks it yet: the review asks for it — the planted fault of each way past.

## Exception

Only the paragraph under How: a hole that cannot be closed in this change is planted, named in the change, and issued at once as the next work; a hole a stranger could use goes to the maintainers in private.
