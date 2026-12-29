# Threads and memory

> The number of threads and the place of an object change no result.

## Standard

- **Use:** [`CSimWorkerPool`](../../../src/moho/sim/SimWorkerPool.h) and [`CSimJobStream`](../../../src/moho/sim/SimJobStream.h): each job writes what is its own, and the results are taken in the order of the items.
- **Never:** a thread of its own for the simulation, or a comparison with the address of an object that may be gone.
- **Why:** every computer has other cores and other memory, and each run another timing.
- **Check:** [`SharedFields.h`](../../../cmake/gates/SharedFields.h) refuses a direct write to a field that several threads read.

<!-- Below: made by tools/docs/platforms.py from the marks in the code. Change a mark and run `render`, don't edit. -->

## Places

### Memory that comes back

Whether a unit's formation is "the same" as one that is gone does not depend on memory.

| | |
|---|---|
| **Place** | [`SimBlockLane.h`](../../../src/moho/sim/SimBlockLane.h) |
| **Differs** | the 32-bit game compares addresses, and its allocator gives a freed one out again. Every other allocator does so in its own way. |
| **Right** | the 32-bit game's answer. |
| **Use** | moho::SimBlockLane's numbers. |
| **Never** | a comparison with the address of an object that may be gone. |
| **Test** | [`BlockLane.TheNextFormationCountsAsTheOneFreedLast`](../../../tests/sim/SimBlockLaneTests.cpp). GitHub runs it on Linux x64, Android x64, ARM64 with Android's C library, macOS ARM64 |

### Work on several threads

The result does not depend on the number of threads.

| | |
|---|---|
| **Place** | [`SimWorkerPool.h`](../../../src/moho/sim/SimWorkerPool.h) |
| **Differs** | each computer has another number of cores, and a thread stops at another moment in each run. |
| **Right** | the result of one thread. |
| **Use** | moho::CSimWorkerPool and moho::CSimJobStream: a job writes only what is its own, and the results are taken in the order of the items. |
| **Never** | a std::thread of its own for the simulation. |
| **Test** | [`WorkerPoolCounts.AnyNumberOfHelpersInEitherPoolGivesTheSerialResult`](../../../tests/sim/WorkerPoolStartTests.cpp), [`SimJobStream.EveryJobRunsOnceWithFinishFinishAllAndCloseAmongTheJobs`](../../../tests/sim/JobStreamTests.cpp). GitHub runs `WorkerPoolCounts.AnyNumberOfHelpersInEitherPoolGivesTheSerialResult` on Linux x64, macOS ARM64; `SimJobStream.EveryJobRunsOnceWithFinishFinishAllAndCloseAmongTheJobs` on Linux x64, Android x64, ARM64 with Android's C library, macOS ARM64 |

## Gaps

None known.
