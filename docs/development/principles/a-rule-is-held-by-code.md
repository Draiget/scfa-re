# A rule is held by code

> A rule, a promise or an agreement exists **only when something refuses its breach**. A sentence in a document, a comment or somebody's memory holds nothing.

## Why

The next person has not read the sentence. The rule is broken without anybody noticing, and the text goes on saying that it holds, which is worse than no text.

## How

1. **A new rule comes with its guard** and the planted breach that the guard was seen refusing, in the same change.
2. **At the earliest place that can see it:**

   | Layer | Sees | Runs |
   |---|---|---|
   | type/layout that will not compile wrong | a wrong use | with each compile of that file |
   | `static_assert`, `constexpr`, warning-as-error | a wrong value, size or warning | with each compile of that file |
   | an architecture-module rule (never runtime values, algorithm correctness or formatter style) | names, includes, links and starts | all rules on each run; only the facts of files that have not changed are kept |
   | a gate on the finished object | instructions and imports | after the link of that program |
   | a test | behaviour | when what it is built from has changed |
   | a recorded game | the shipped game's behaviour | last, in the recorded-game run |
3. **An exception is a row in the code,** with its reason and what ends it, and is refused when the reason is gone.
4. **What is not held yet** says so where the rule stands, with its design.
5. **The fault teaches:** what was found, what is needed, which risk it is and the next step.
6. **Say in one line** what is wrong, what to write instead, and which page explains it.

First row that can decide. The protection protects itself: removed, switched off, unregistered, given nothing to read or reading zero files is refused or red; one property one owner, a second check only where the first is blind, both naming each other.

## Example

| | "Windows runs the same tests" |
|---|---|
| wrong | it stands in a guide, and nobody has counted |
| right | the plans of all systems are compared, and the build stops at a gap |

## Guard

Nothing checks it yet: the review asks for it — the guard and its planted breach in the same change. [`GuideRules.EachRuleHasItsGuard`](../../../tests/launch/GuideRules.cpp) holds each page of [`docs/rules`](../../rules) to a guard it links, whose message names the page; this page stands among the principles until its own check does the same.

## Exception

None. A rule that cannot be held says under "Guard" that it is not held yet and what the review asks instead. What only a reader can judge, such as whether a name is good, says so here.
