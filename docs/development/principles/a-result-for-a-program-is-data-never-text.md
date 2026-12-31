# A result for a program is data, never text

> What one program hands to another is **fields with one final record**. A message for people is made from the same fields, and no program reads it back.

## Why

- A reworded message changes no fact, but a pattern that no longer fits finds nothing, and nothing looks like success: [games out of sync passed](https://github.com/Draiget/scfa-re/issues/1292), [twice](https://github.com/Draiget/scfa-re/pull/864).
- Searching each line of a log costs time for every line, also when there is nothing to find.

## How

1. Hand the fact over where it is found, as fields. Make the sentence for people beside it.
2. End with **one final record** that says how it went. Whoever reads it verifies all of it first, and fails when it is missing, broken or of an unknown version.
3. Decide on fields. Never search what a program of ours prints or logs, and never let code listen to its own log.
4. Of another's program take the form for machines: `--json`, `--porcelain`, a file, the exit code.
5. No such form: one reader at the border, tested with a real sample, that stops at what it does not know. The fields have one schema, owned where they are made; whoever reads them verifies them first — final record present, version known, values in range — and fails at what it does not know.

## Example

| | A check on a recorded game |
|---|---|
| wrong | it searches the output for `checksum does not match`, finds nothing, and passes |
| right | one reader at the border parses the final `VERDICT` line of the headless runner ([`HeadlessMain.cpp`](../../../src/headless/HeadlessMain.cpp): `ended=`, `mismatches=`, `crash=`) into fields; the check fails when `mismatches` is above 0, `crash` is true, or the line is missing |

## Guard

Nothing checks it yet: the review asks for it — that no program of ours decides on words another program prints.

## Exception

- Text that is the subject itself: source code, a document, a page.
- The original game writes only a log: `Beat N checksum does not match`. Its one reader stands at that border and turns the first such line into the beat it names ([the runner's watch](../../../tools/replay-parity/README.md)); the game itself never reads its own log back.
