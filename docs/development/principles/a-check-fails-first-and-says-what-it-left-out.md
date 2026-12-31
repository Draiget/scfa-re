# A check fails first and says what it left out

> A command that cannot do what it was asked **stops before it downloads or builds**, with a status that is not 0. One that did only a part names the rest in its **last line**.

## Why

A late error costs the whole build. "Passed" after two of six targets is read as: the engine is fine everywhere.

## How

1. Look at arguments, tools and files first. Then work.
2. An error has three parts: what was asked, why not here, what to do instead.
3. Something was left out. A part the caller asked for is never only warned about; a part nobody asked for, left out openly, is not a failure:

   | It was | Then |
   |---|---|
   | asked for by its name | an error |
   | not asked for: only "what is possible here" was asked | a warning before the work, and named in the last line |

   A part that was asked for and left out in silence is an error, not a warning.

4. Never name a part "all".

## Example

| | Last line |
|---|---|
| wrong | `Passed.` |
| right | `Passed: 2 of 6 targets. Not tested here: linux-x64, macos-arm64, android-arm64, android-x64.` |

## Guard

Nothing checks it yet: the review asks for it — that a command stops before heavy work on a missing named part, and that its last line names what it left out.

## Exception

None.
