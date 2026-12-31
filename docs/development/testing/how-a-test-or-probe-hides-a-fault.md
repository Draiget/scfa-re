# How a test or a probe hides a fault

A test that cannot fail is worse than none: everybody trusts it. A probe that somebody forgot in the code runs for every player,
and nobody reads what it writes. This page names the patterns, where they were found, and what refuses each of them today — a check where one exists, the review where none does.

The rule behind it: [a fault that can come back is refused by a check](../principles/a-fault-that-can-come-back-is-refused-by-a-check.md).

## What stands today

[`architecture-guard`](../architecture-guard/README.md) judges the modules that declare themselves in `architecture.module`. It reuses the facts of files that have not changed and reevaluates its rules on each run; it has no rule for the patterns below. [`pr-guards.js`](../../../.github/scripts/pr-guards.js) refuses some of them already. In a pull request of somebody without write access it fails, until a maintainer accepts the change, for

- a failure that is swallowed: `|| true`, `|| :`, `continue-on-error: true`,
- a test that is skipped or switched off: `GTEST_SKIP(`, `DISABLED_`, `WILL_FAIL`, `@unittest.skip`, `it.skip(`, and a step with `if: false`,
- a test or an assertion that is taken out, and a line in a list of tests that lets fewer of them run,
- a linter or a warning that is switched off, and options that may give other results.

It sees added and removed lines, not what stands in the tree. The rest of the last column is the review's until a check exists for it.

## Patterns

Read on `master` at `968452f185`, 26 December 2026. *Candidates* were found by their form and are not opened yet.

### Probes that stay in the code

| Pattern | Found | What it hides | Refused today by |
|---|---|---|---|
| writes to a debugger, past the log | 16 calls in 7 files, [#1270](https://github.com/Draiget/scfa-re/issues/1270) | a real failure that no log names | review asks: the call stands in the log and in the platform's layer only |
| throws, and catches it in the same function with an empty handler | 2, [#1261](https://github.com/Draiget/scfa-re/issues/1261) | nothing, it misleads | review asks that the form itself refuses it |
| is switched on by a variable or a file that no page names | 2 seen: `dumpshadow.on`, `SCFA_SHADOW_CASCADE_LOG` | that it exists | review asks: each switch has its row in [`SWITCHES.md`](../../reference/SWITCHES.md) |
| counts by itself how often it may speak | 78 counters, 12 of them traces | why it was added | review asks: one function of the log does it, with the reason |
| traces in a script or workflow: `set -x`, `echo DEBUG`, `debugger`, `breakpoint()` | none | | review asks that the form itself refuses it, in each language |

### Tests that cannot fail

| Pattern | Found | What it hides | Refused today by |
|---|---|---|---|
| expects nothing, or only `SUCCEED()` | 34 candidates of 6,095 test-macro lines (`TEST(`/`TEST_F(`/`TEST_P(` at a line's start in `tests/`, at `968452f185`); most of them hand on to a helper that does expect | that the call may do anything | review asks: an expectation in the test or in what it calls |
| compares a thing with itself or with a constant | 3 candidates | a wrong result that is wrong both times | review asks: the two sides are not the same words |
| expects only inside of a loop or a branch | 43 candidates | that the loop ran zero times | review asks: one expectation outside, or on the number of turns |
| lacks its files, prints a line and passes | 4 files, [#1271](https://github.com/Draiget/scfa-re/issues/1271) | that nothing was tested | review asks: a test leaves early by `GTEST_SKIP` with its reason only, and an added one waits for a maintainer by `pr-guards.js` |
| skips everything and counts as passed | [#889](https://github.com/Draiget/scfa-re/issues/889) | the same | an added skip by `pr-guards.js`. The review asks that the run knows a skip |
| runs on no machine | 13 files in [#1271](https://github.com/Draiget/scfa-re/issues/1271), 21 tests in [#964](https://github.com/Draiget/scfa-re/issues/964), 17 that are switched off by `DISABLED_` (lines naming only a `DISABLED_` test outside `tests/launch`, at `968452f185`) | everything | an added `DISABLED_`, `WILL_FAIL` or `if: false` by `pr-guards.js`. The review asks that each test ran somewhere in the last run of all systems |
| a step that did nothing says "done" | [#1245](https://github.com/Draiget/scfa-re/issues/1245), [#1257](https://github.com/Draiget/scfa-re/issues/1257), [#1260](https://github.com/Draiget/scfa-re/issues/1260), [#1266](https://github.com/Draiget/scfa-re/issues/1266) | a wrong script | review asks: each step ends in a verdict, an unknown one in a failure |
| tests a copy of the code | [#961](https://github.com/Draiget/scfa-re/issues/961) | a change of the original | review asks: the copy is made by the build, or compared with its source |
| a failure is swallowed: `\|\| true`, `\|\| :`, `continue-on-error: true` | not counted | the red step | an added one by `pr-guards.js` |

### Tests that pass or fail by luck

| Pattern | Found | What it hides | Refused today by |
|---|---|---|---|
| takes a pause for the proof that something happened | 62 candidates; [#1102](https://github.com/Draiget/scfa-re/issues/1102), [#1238](https://github.com/Draiget/scfa-re/issues/1238) | the case that it was written for | review asks: a wait for the event, no fixed pause |
| judges by a time | 20 candidates; [#823](https://github.com/Draiget/scfa-re/issues/823) | a slow machine | review asks: counts of work instead |
| needs another test, another folder or another checkout | [#923](https://github.com/Draiget/scfa-re/issues/923), [#996](https://github.com/Draiget/scfa-re/issues/996), [#1096](https://github.com/Draiget/scfa-re/issues/1096) | that alone it fails | review asks: the tests run in an order by chance and each one alone |
| takes another input each time | 1 candidate; [#824](https://github.com/Draiget/scfa-re/issues/824) | which input failed | review asks: a fixed seed that is printed |
| repeats a number of the code | [#1213](https://github.com/Draiget/scfa-re/issues/1213) | that the number was changed on purpose | review asks: the test reads it from its owner |
| expects one system | [#622](https://github.com/Draiget/scfa-re/issues/622), [#1237](https://github.com/Draiget/scfa-re/issues/1237) | the others | review asks: every system runs it |

## State

Today `pr-guards.js` refuses what the list above names when a pull request adds it, and `architecture-guard` holds declared modules to their declarations. Everything else is the review's. This page changes with each rule that is built.
