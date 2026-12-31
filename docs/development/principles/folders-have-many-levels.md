# Folders have many levels

> Each level of folders answers **one question**, and there are as many levels as questions: three, four or more.

## Why

In a flat folder everything lies beside everything. Nobody sees what belongs together, where the next file goes, or that a file has two duties.

## How

1. **Each level answers one question,** the same for all its neighbours: which layer, then which topic, then which part.
2. **A folder whose files answer two questions** gets one more level.
3. **One file has one duty.** A second duty is a second file, not a wider name.
4. **A design shows the tree** with the question of each level before the first folder is made.
5. **Its names** follow [every name is specific](every-name-is-specific.md).

## Example

| | Path |
|---|---|
| wrong | `cmake/checks/ninja.cmake` |
| right | `cmake/checks/before-configure/tools/ninja-is-new-enough.cmake` |

The levels of the right one answer: which part of the project, which kind of file, before which event, what it looks at.

## Guard

Nothing checks it yet: the review asks for it — that each level answers one question.

## Exception

A place that a tool prescribes, such as [`.github/workflows`](../../../.github/workflows), and a folder whose files all answer the same one question.
