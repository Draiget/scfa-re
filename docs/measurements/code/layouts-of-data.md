# Layouts of data

What another order in memory brings to the same work. It is the proof behind
[laying out data for the processor](../../development/architecture/laying-out-data-for-the-processor.md).

## 26 December 2026: four layouts of 100,000 things

| | |
|---|---|
| Question | how much time does one step take in four implementations of it? |
| Work | one step of movement for each active thing, one in ten is active; a thing has 256 bytes |
| Built | LLVM 23.1.7, `-O3` |
| Machine | Mac with Apple M4, other work beside it; the best of 41 rounds |

The time is divided by all 100,000 in each row, also where only the active ones are looked at.

| Layout | For each of the 100,000 |
|---|---|
| an object for each, reached by a pointer in random order, virtual call | 9.376 ns |
| one array of whole things | 1.477 ns |
| an array for each field, over all of them | 0.117 ns |
| arrays that hold only the 10,124 active ones | 0.004 ns |

## 26 December 2026: loops of the engine that may ask for memory

A search by text over `src/`: 15,140 loops, 3,567 of them with a call that may allocate, 147 with a look-up by name, in 706
files. A rough count: it knows no types, and a call that never allocates counts too. It shows that a ban on such calls in every
loop would hit code where nobody waits.

**Conclusion:** in the first example one array for each field took an eightieth of the time that scattered objects took. Not all of the first is the layout: its rows also differ in the pointers followed in random order, in
the virtual call and in how many entries are looked at. It is made for a large difference, with almost no work on each thing. **What it does not show:** a gain of the game, for which
[what made the game slow](../game/what-made-the-game-slow.md) has the measured ones.

## 26 December 2026: one pass in two layouts, for four levels of processors

| | |
|---|---|
| Question | what do newer instructions bring, and what does the layout bring? |
| Pass | which objects does the camera see: the sphere of each against six planes, as `CGeomSolid3::Intersects` and `MeshRenderer::BatchFromSaved` do it |
| Objects | as today: a list of pointers to objects of 424 bytes, as large as `MeshInstance`, scattered in memory; 16 bytes of each are read |
| Table | four arrays of `float`: place and radius |
| Built | Clang 23.1.7, `-O3`, contraction off, the same source for `x86-64`, `-v2`, `-v3` and `-v4` |
| Machines | six of GitHub's `windows-2022`, all AMD: three EPYC 9V45, two 7763, one 9V74. `v4` ran on the four that have it |
| Checked | every form gives the same list of seen objects; no multiply-and-add in one step in any of them |
| Run | the best of 15 rounds on each machine |

How many times as fast as objects for `x86-64`, the median machine:

| Layout, level | 500 objects | 3,000 | 20,000 |
|---|---|---|---|
| objects, `v3` | 1.1 | 1.1 | 1.0 |
| table, `x86-64` | 2.0 | 2.3 | 3.5 |
| table, `v2` | 2.0 | 2.3 | 3.5 |
| table, `v3` | 4.1 | 4.9 | 7.4 |
| table, `v4` | 5.1 | 6.1 | 8.9 |

**Conclusion:** on the six AMD machines measured (four of them for `v4`; no Intel processor was among them), newer instructions bring next to nothing while the data lie in objects. At the same instruction level the table brings 2 to 3.5 times the objects in this pass, and only then do the instructions roughly double it again. So the layout goes first, and a pass over a table is
what is worth building for several processors. `v2` brings nothing here.

**What it does not show:** the game. The table has to be kept in step with the objects, which costs something at each change and
is not counted here. No Intel processor was among the machines. The objects of the game may lie closer together than these.
