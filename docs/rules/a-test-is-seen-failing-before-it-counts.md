# A test is seen failing before it counts

> A test counts after somebody saw it **fail** on its fault. A rule in [`tests/launch`](../../tests/launch) plants that fault at every run.

## Why

A check that looks at nothing passes too. One passed on a build with the very fault it is for ([#640](https://github.com/Draiget/scfa-re/issues/640)).

## How

1. Run the test without the fix. It fails, and its message names the fault.
2. Run it with the fix.
3. Put the failure into **Evidence** of the pull request.

Proof by reach: logic by unit edges and failures; compiler/linker/settings/packaging by the shipped form itself, started and used on each system; the game beyond sim by the shipped client loading a map, drawing, playing a recorded game and quitting; sim by recorded games; casts/vtables/memory/threads by that class's sanitizer; a command by every user way on each system; a system request by the effective value read back, started as the user starts it. A green check that never enters the changed path proves nothing: name the path run through; none existing means building it is the first work. The test covers the class, not the case; it judges results, order and counts, never wall-clock, and writes to a disk only what its purpose needs, in an amount that its code bounds: each written byte wears out the disk of whoever runs it. What a run of the game itself writes is not meant.

## Example

```cpp
// wrong alone: passes when the rule reads no file
ExpectKept(PresetsThatDecideAlone);

// right: with this beside it
ExpectFound(PresetsThatDecideAlone, Planted(Checkout(), kPresets, from, to), kPresets, part);
```

## Guard

[`GuideRules.EachRuleIsSeenFailing`](../../tests/launch/GuideRules.cpp) finds a rule without it. For other tests the reviewer asks.

## Exception

None.
