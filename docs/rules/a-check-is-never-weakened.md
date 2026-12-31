# A check is never weakened

> A check becomes stricter, more exact or faster. It never finds **less** than before, and nobody goes round it: neither a person nor an AI model. The code is cured, not the check.

## Why

A check that finds less stays green, so nobody learns of it. The tests of our changes to FAF's effect files ran on no machine of the workflows, and four of their thirteen files counted as passed ([#1271](https://github.com/Draiget/scfa-re/issues/1271)).

## How

1. **What counts is what it finds.** A planted fault that was refused before is refused after the change.
2. **Weaker is:**
   - a test, a rule or a planted fault taken out;
   - fewer files, systems or cases looked at;
   - an error that becomes a warning;
   - a limit, tolerance or reference result moved until it passes;
   - one more exception, suppression, skipped test or retry;
   - a check that runs later, more rarely or only when asked.
3. **Going round is** another command, folder, name or spelling that the check does not see.
4. **It refuses your work?** Read its reason, and give the code the form that it asks for.
5. **The check is wrong?** Make it exact, in a change of its own: the right case passes, each planted fault is still refused.
6. **No right form is found?** Stop, and say so in the pull request.

## Example

| | A rule refuses a file that is right |
|---|---|
| wrong | an exception for its folder |
| right | the rule tells the two cases apart, and a test plants both |

## Guard

- [`LintRules.NoCheckIsSwitchedOffForAllFiles`](../../tests/launch/LintRules.cpp) holds one part: no further check of the script linters goes off for all files.
- [`pr-guards.js`](../../.github/scripts/pr-guards.js) lists the changes to checks, as [this rule](a-change-to-a-check-needs-a-maintainer.md) says.

**Nothing checks the rest yet.** The review asks: is each planted fault still refused?

## Exception

- Code older than the check may stand in its list of exceptions, entered in the change that brings the check. From then on the list only gets shorter.
- What the check protects is gone. Then both go in one change.
- A fault without a known cure: [the smallest part goes off, with its issue](every-gain-stays-and-the-cause-is-cured.md).
