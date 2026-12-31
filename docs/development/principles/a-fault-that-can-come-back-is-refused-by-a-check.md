# A fault that can come back is refused by a check

> A fault that a person or an AI could **make again** is not cured by its fix alone. The same change adds a check that refuses its **whole class** by itself, in every place and on every system.

## Why

The next person copies what stands in the project, as it looks right. A review sees what one person looks for on one day; a check looks at every change.

## How

1. **Ask it at each problem:** a bug, bad code, a wrong layer, a slow way, a misleading name, a doubled fact, a gap on one system: could somebody do it again without noticing?
2. **Name the pattern, not the place.** Search for all other cases and cure them in the same change.
3. **Say it as a property that holds everywhere:** "no file of a lower layer calls a higher one". Decided for every file, call and target there is, never for a list of places. State it for every case: list each dimension (event order, full range, values outside the intended domain included); segments and boundaries are hypotheses, checked across, with the nearest case on each side; a boundary only in the requirement or only in the solution is a defect.
4. **At the earliest place that can hold it:** [a rule is held by code](a-rule-is-held-by-code.md) gives the order of places.
5. **As cheap as it can be:** it judges only what changed, by [a check runs only for what changed](a-check-runs-only-for-what-changed.md) and [an architecture guard reads words](an-architecture-guard-reads-words.md).
6. **Planted:** the old fault and each other way to make it are seen refused, right code beside them is seen passing.
7. **The fault teaches:** what was found, what is needed, the harm, what to do instead.

A check with a hole: [a hole in a check is closed at once](a-hole-in-a-check-is-closed-at-once.md).

## Example

| | A loop over a list that nobody has set ran zero times, in silence, and tests were gone |
|---|---|
| wrong | the list is set again, and the change is done |
| right | and every loop over a list that is not set stops the configure |

## Guard

Nothing checks it yet: the review asks for it — the new check, or why the fault cannot come back.

## Exception

A fault that cannot be made again, such as a wrong word in a text, says so in the pull request. A pattern that no check can decide gets a test of its effect, and the reason stands there.
