# Code is laid out by its data

> **Use data-oriented programming by default.** Start with the work, its inputs and the result. Choose how to store the data from how it is used.

## Why

Work that can be skipped and bytes that never need to move cost less than any optimization of the same work.

## How

1. Describe what each operation reads and writes, how often, in what order and at what scale. Identify who owns the data and how long each view stays valid.
2. Eliminate repeated work. Count what happens when nothing changes, when one value changes and when everything changes.
3. Keep fields used together close. Separate rarely used values when doing so reduces traffic. Include the cost of preparing, maintaining and converting the representation.
4. In a loop over many things: no allocation, virtual call, lock or look-up by text. Review searches `virtual`, `std::function`, `shared_ptr`/`unique_ptr` in a container, `std::map`/`std::set`, `std::string` member or key, `push_back` without known size, `new`, a lock, `strcmp`, a loop over the same table inside the loop. For frequent work on one resource, count per event — unchanged, changed and failed apart, ownership in its adapter; a class-to-struct syntax change alone proves no gain.
5. Preserve ordering, lifetimes and observable results. Verify equivalent results and compare work on representative inputs. Measure the complete operation before claiming a speedup; [the detailed proof](../architecture/designing-and-proving-fast-passes.md) shows the counts a pull request brings, and a simulation change is proved by recorded games.

## Example

[Data-oriented vs object-oriented programming](../../comparisons/research/data-oriented-vs-object-oriented-programming.md)

[Designing and proving fast passes](../architecture/designing-and-proving-fast-passes.md)

## Guard

Nothing checks it yet: the review asks for it. Review each change for avoidable work and protect a measured gain with a [regression test](../../rules/a-test-is-seen-failing-before-it-counts.md).

## Exception

A required representation or a better measured result can decide the layout. Explain the constraint or evidence. A single value used once may already need no extra storage.
