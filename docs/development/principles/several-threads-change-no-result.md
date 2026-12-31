# Several threads change no result

> Work may run in several threads only where **the result cannot depend on thread count or timing**: every computer has other cores, each run another timing.

## Why

Such a result is another game on another computer: in the sim it ends the match for all, elsewhere a fault that comes and goes.

## How

1. **Simulation:** fixed split rule, merge in index order, ids and random numbers per item, `float` sums in fixed order, nothing from completion order. [SimWorkerPool](../../../src/moho/sim/SimWorkerPool.h) is this shape today; [threads today](../ARCHITECTURE.md#3-threads).
2. **Ownership:** partition by owner; queues or a task graph, not shared state under a lock. One pool per process, sized from the host; nested work joins it or the jobserver.
3. **Waiting:** block on atomic wait/notify, latches, barriers, semaphores. Spin only where measured, bounded, backing off.
4. **Sharing:** writers on separate cache lines; read-mostly data as immutable snapshots; no lock across I/O, allocation, callback or another lock; weakest correct memory order.
5. **Host:** counts at run time (logical CPUs with SMT siblings, core classes, memory); throughput on every core, latency-bound on fastest cores, low priority not confined to efficiency cores.
6. **Traps:** [threads and memory](../../platforms/order/threads-and-memory.md) for layout sizes and CPU counts; [containers and sorting](../../platforms/order/containers-and-sorting.md) for the order of equal items, which the standard leaves open; [math library](../../platforms/math/math-library.md) for random distributions in the sim; the FP environment is set at the start of each thread ([the rounding owner](../../../tools/docs/platforms.py)).
7. **Staying:** a cap, spin or construct stays only with measurement on more than one host kind. A sim change plays the [core replay set](../PR_REPLAY_CHECK.md) at one worker and at host maximum, both matching.

## Example

| | |
|---|---|
| wrong | results taken as workers finish |
| right | each item keeps its index; merged in index order |

## Guard

Nothing checks it yet: the review asks for it. [`ThreadRules`](../../../tests/launch/ThreadRules.cpp) holds every thread start in `src` to its row in `kThreadStarts`; [`SharedFields.h`](../../../cmake/gates/SharedFields.h) refuses a plain assignment under `src/moho` to a field sim workers read. The rest — equal result at every thread count, fixed-order merge, waits — is the review's.

## Exception

None. Step 1 binds every result a player or another computer can see.
