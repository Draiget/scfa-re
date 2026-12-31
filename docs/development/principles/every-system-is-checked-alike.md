# Every system is checked alike

> Whatever one system checks, **every system checks**: Windows x64 and x86, Linux, macOS and Android. A check that is missing on one of them is a fault, unless that system itself cannot do it and a row in the code says why.

## Why

A gap is a door. Somebody builds the game on the system that does not look, the fault goes into a release, and there the game computes something else than on the other players' computers: their match ends in a desynchronisation. The fault itself may be small and found at once elsewhere.

## How

1. **No system named means everywhere.** A new test, gate, setting, linter or step stands in the shared place and names no system.
2. **A system that genuinely cannot do a check has a row, not a silence:** the row stands with the check that owns it and says why the system cannot do it, what covers the check meanwhile, and the probe that shows it. No ability-tag mechanism stands in this tree today; the row travels with the check until one does.
3. **Nobody writes a per-system test list by hand;** a system that cannot run a check gets the row of step 2. The commands and caches are compared pair by pair with the real plans by [`CommandRules.EachSystemHasItOrAReason`](../../../tests/launch/CommandRules.cpp); for each single check the review asks for that comparison.
4. **A gap is closed by whoever sees it,** on the system that lacks the check, never by taking the check from the others.
5. **"Nobody has built it", "it was written for Linux" and "it is slow there"** are no reasons.

## Example

| | The mathematics of the simulation must not come from the system |
|---|---|
| wrong | the gate stands in a file that only Linux and macOS read |
| right | one gate over the objects of every system, and a planted call that each of them refuses |

## Guard

Nothing checks it yet: the review asks for it. [`CommandRules.EachSystemHasItOrAReason`](../../../tests/launch/CommandRules.cpp) holds the commands and caches: a system has what the others have, or a reason with its proof. For each single check, the review asks for the comparison of step 3.

## Exception

Only the stated row of step 2. When its probe shows that the system can do the check, the row ends and the check runs there.
