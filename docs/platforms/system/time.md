# Time

> No clock decides anything in the simulation.

## Standard

- **Use:** the number of the tick; `GetGameTick` in a script.
- **Never:** a clock of the system in a decision of the simulation.
- **Why:** every computer has its own, and each run another. [Nothing local reaches the simulation](../../../CONTRIBUTING.md#sim-parity-the-rule-that-decides-most-reviews).
- **Check:** nothing refuses the raw form yet: [#1087](https://github.com/Draiget/scfa-re/issues/1087).

<!-- Below: made by tools/docs/platforms.py from the marks in the code. Change a mark and run `render`, don't edit. -->

## Places

None yet.

## Gaps

### Clock in a script

A script of the simulation can read the clock, to measure.

| | |
|---|---|
| **Place** | [`SimLuaGetters.cpp`](../../../src/moho/sim/SimLuaGetters.cpp) |
| **Differs** | every computer, at every run. |
| **Right** | nothing of the game follows from it. |
| **Use** | it to print how long something took. |
| **Never** | a decision by it: GetGameTick has the time of the game. |
| **Gap** | [#1087](https://github.com/Draiget/scfa-re/issues/1087) |
