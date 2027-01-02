# A fault that can come back is refused by a check

> A fault that somebody could **make again** is not cured by its fix alone. The same change adds a check that refuses its whole class.

## Why

The next person, or the next AI model, copies what stands in the project. That documents link a fact and do not copy it was written down already, but no check read the documents: the README alone had 17 copied versions ([#1092](https://github.com/Draiget/scfa-re/issues/1092)).

## How

1. **Ask it at each fault:** could somebody make it again without noticing?
2. **Name the pattern, not the place.** Search for its other cases, and cure them too.
3. **Say it as a property** of every file, call or setting of that kind, not as a list of places.
4. **Check it as early as it can be seen:** a type that does not compile, then a compiler's warning, then a rule in [`tests/launch`](../../tests/launch), then a test that runs the program.
5. **Plant it:** the old fault and the other ways to make it [are seen refused](a-test-is-seen-failing-before-it-counts.md), and right code beside them passes.
6. **Let the message teach:** what was found, what harm it does, what to do instead.

## Example

| | A document repeats the versions of the libraries |
|---|---|
| wrong | correct the versions |
| right | link their source, and [`GuideRules.NoDocumentRepeatsASource`](../../tests/launch/GuideRules.cpp) finds the next copy in any document |

## Guard

[`GuideRules.EachRuleHasItsGuard`](../../tests/launch/GuideRules.cpp) holds it for these pages: a rule that links no check is refused.

**Nothing checks the rest yet.** The review asks for the new check, or for the reason why the fault cannot come back.

## Exception

- A fault that cannot be made again. The pull request says why.
- A pattern that no check can decide gets a test of its effect.
