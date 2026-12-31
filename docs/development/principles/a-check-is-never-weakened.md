# A check is never weakened

> Checks only become **stricter, finer and faster**. None finds less than before, and **going round one is strictly forbidden, for every agent and every person**. The code is cured in good faith, never the check.

## Why

Each check stands for a fault that has happened or can. A weaker one lets it back in, and nobody sees the day on which that began. One way past a check makes all of it worthless: once somebody gives their own new code a place in a list of exceptions, the check is green and protects nothing, and the next one does the same.

It holds for whatever protects the project, **not only** this: architecture and layers, equal simulation, build settings, speed, memory and threads, the original game's files and mods, versions, workflows, documents, names.

## How

1. **What counts is what it finds.** Every planted fault that was refused before is refused after the change.
2. **Weaker is**
   - a rule, test, assertion or planted fault taken out;
   - fewer files, systems, forms or cases looked at;
   - an error that becomes a warning, or is only shown;
   - a limit, tolerance or reference result moved until it passes;
   - one more exception, suppression, skipped test or retry;
   - a check that runs later, more rarely, or only when asked.
3. **Going round is** another command, language, folder, name or spelling that the check does not see.
4. **Welcome is** all that finds the same or more: exact instead of rough, earlier, only what changed, one check for two, a clearer message.
5. **A check refuses your work?** Read its reason and give the code the form that it asks for, in the same change, also when another part has to change for that.
6. **The check is wrong?** Make it exact, in a change of its own: the right case passes, and each planted fault is still refused.
7. **No right form is found?** The work stops there and says so. It is not finished.
8. **A hole?** It is [closed at once](a-hole-in-a-check-is-closed-at-once.md).

## Example

| | A rule refuses a file that is right | A new file does work outside a function, and its check refuses it |
|---|---|---|
| wrong | an exception for its folder | a row for it in a list of exceptions, "as its neighbours have" |
| right | the rule tells the two cases apart, and both are planted | the work moves into a function that the command calls |

## Guard

- Nothing checks it yet: the review asks for it — whether each planted fault is still refused, that no rule or planted fault was taken out, and that no new code gets a place in a list of exceptions.
- [`pr-guards.js`](../../../.github/scripts/pr-guards.js), from the base branch: a changed check [waits for a maintainer](../../rules/a-change-to-a-check-needs-a-maintainer.md).

## Exception

- Code that is older than the check, entered in the change that brings the check and counted in that change's list of exceptions; after that change the list only loses rows. The age of the code counts, not of the file: a new line in an old file gets none.
- What a check protects is gone from the project. Then both go in one change.
