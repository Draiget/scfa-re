# Reusing what the project has

What to do when something like it is there already, in order. The rule: [What the project has is used before new code is written](../principles/what-the-project-has-is-used-before-new-code-is-written.md).

For the order of an isolation change, see [Move an existing part](hexagonal-architecture-with-data-oriented-design.md#move-an-existing-part).

**Cutting out shared code is a duty, not a wish.** Whoever needs what is there already makes one owner of it, in the same pull request or in one before it. "It was quicker to write anew" is no reason, and neither is "that file is not mine".

## Search

One search by one word shows little. Look by all of these:

| By | How |
|---|---|
| what it does | `git grep -n -i -E 'word\|other word'` with the words of the thing, of its opposite and of its data |
| its type or format | `git grep -n 'TypeName'`, a header that has the type often has the function too |
| its subject | [the list of all pages](../../README.md), then the folder that the page names |
| its data | `git grep -l` by ending, magic number or the name of its file: whoever reads the data has to name it |
| its tests | `git grep -n -i 'word' tests`: a test shows what is there, and how it is used |
| the libraries | `cmake/settings/tools.cmake`, `dependencies/`, the C++ standard library |
| other people's work | open and closed issues and pull requests, by symptom and by file |

Say in the pull request what you searched for and what you found, "nothing" too.

## What you found, what you do

Take the **first** row that fits.

| | You found | Do | Why not simply a new one |
|---|---|---|---|
| 1 | exactly this, within reach | call it | two owners of one fact drift apart |
| 2 | this, but slow or wrong | cure it where it is, with a test | all its users win, a better twin helps one |
| 3 | this in the standard library or in one that we ship | use that, delete ours if it gives the same result | somebody else tests it for us |
| 4 | this, in a layer or folder that you may not use | move it down to the lowest layer that all its users see, as a commit of its own | a copy "because I may not include it" hides a fault of the layers |
| 5 | this, buried in a larger function or file | cut it out as a module: core, port, adapter; the old place calls it too | the next one would have to dig again |
| 6 | this, for one system or library only | there is a port: write an adapter. There is none: make the port from what the game needs, then two adapters | an `if` for each system spreads through the code |
| 7 | nearly this, and the new case belongs to the same duty | widen the owner by a parameter, a type or a row of its table; the old cases stay as they are | - |
| 8 | the same thing twice or more | join them into one owner first, then use it | a third copy makes it harder for everybody |
| 9 | this in another language (script, CMake, C++) | one owner; the others start it or read what it makes | the same logic in two languages is never equal for long |
| 10 | this, in an open pull request or a claimed issue | build on it, or offer the missing part there | two answers to one question meet in a conflict |
| 11 | a pattern, but no code: the third case of its kind | make the owner now, from three real cases | with one case you guess what will differ |
| 12 | nothing | a new module by [the rule on architecture](joining-layers-without-lost-time.md), in the lowest layer it fits, named so that the next search finds it | - |

## What the shared module has to be

Whatever row you took, the result is a module by [the whole list there](joining-layers-without-lost-time.md#what-every-module-has-to-have), and [no change makes it worse](joining-layers-without-lost-time.md#a-change-never-makes-a-module-worse). For shared code this counts above all:

1. **The best design, not the nearest.** Moving poor code to a shared place spreads it. First it is made good, then it is shared.
2. **One source of truth.** After the change a search finds one owner, and every older copy is gone in the same pull request; a side-by-side period is the exception in [Moving without breaking](#moving-without-breaking), with its issue and end date.
3. **Made for the next user too:** the next case is a new adapter, type or row. Only for what is known to come; nothing is built for a guess.
4. **Guarded from the first day:** its test, its place in the layers, and a check that finds a second copy, where one can.
5. **No way round.** No flag "for this caller", no second entrance past the port, no exception in a rule to make it pass.

## What must not be joined

| It looks alike, but | Do |
|---|---|
| **it changes for another reason.** Ask: if one changes, must the other? | leave both, no word needed; joined, each change for one breaks the other |
| **the owner would need a switch for each user** | it is the wrong owner: put it back into its users, then cut anew |
| **one of them sets the simulation** | join only with recorded games on every system; until then a comment at both names the other |
| **one of them has the address of a function of the original game** | it stays as the original has it; new code calls it |
| **joining costs time in a loop** | [another way to join](joining-layers-without-lost-time.md#which-way-to-join) first; two copies only with a measurement |

## Moving without breaking

1. First a commit that only moves or cuts out (its own pull request where the extraction is the whole change): nothing behaves differently. Before it, the old tests at the edges of the moved piece pass — that baseline stands in the pull request.
2. Then the change itself.
3. Old and new for a while side by side: one place chooses, and an issue with its end date says when the old one goes.
