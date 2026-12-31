# A test is seen failing before it counts

> A test counts after somebody saw it **fail** on its fault. A rule in [`tests/launch`](../../tests/launch) plants that fault at every run.

## Why

A check that looks at nothing passes too. One passed on a build with the very fault it is for ([#640](https://github.com/Draiget/scfa-re/issues/640)).

## How

1. Run the test without the fix. It fails, and its message names the fault.
2. Run it with the fix.
3. Put the failure into **Evidence** of the pull request.
4. **Name the run that goes through what you changed.** A green run that never reaches it proves nothing. No such run exists? Build it first.

   | Changed | Proven by |
   |---|---|
   | logic | a unit test with its limits and its failures |
   | compiler, linker, settings, package | the packaged program, started and used on each system it is for; for another compiler version, optimisation or floating-point option [recorded games](../development/PR_REPLAY_CHECK.md) too |
   | drawing, sound, input, windows | the running game: pictures or a video from before and after |
   | simulation | [recorded games](../development/PR_REPLAY_CHECK.md) |
   | a command | each way in which a user can start it, on each system |
   | memory, casts, threads | the [builds that look for such errors](../development/BUILDING.md) |
   | a setting asked of the system | the value read back from the system, in a program started as a player starts it |

5. **Test the class, not the one case.** A new test judges results, order and counts, not how long something took.
6. **A test writes to the disk only what it needs,** in an amount that its code limits: writing wears out the disk of whoever runs it. What a run of the game itself writes is not meant.

What you could not run stands in the pull request as not tested.

## Example

```cpp
// wrong alone: passes when the rule reads no file
ExpectKept(PresetsThatDecideAlone);

// right: with this beside it
ExpectFound(PresetsThatDecideAlone, Planted(Checkout(), kPresets, from, to), kPresets, part);
```

## Guard

[`GuideRules.EachRuleIsSeenFailing`](../../tests/launch/GuideRules.cpp) finds a rule without it. For other tests, and for points 4 to 6, the reviewer asks.

## Exception

None.
