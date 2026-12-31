# Designing and proving fast passes

Design source boundaries and hot loops together. Start with the work the program must do, then use the [architecture guide](hexagonal-architecture-with-data-oriented-design.md) for the dependency graph and [the layout guide](laying-out-data-for-the-processor.md) for the tables.

## Inventory the work before writing the first type

Write down each row's owner, the largest population the feature must handle, who supplies it, and its lifetime. For each pass, name the fields read and written, the rows visited, their order, the number of traversals and the crossings per frame, beat or request. Record the work for empty, normal and full inputs. Tie limits to the feature's source of truth and make failures explicit at the boundary.

| Decision | What to show in the design | What checks it |
|---|---|---|
| Table layout | Fields used together, fields used rarely, alignment and the index or key used to address rows | Compare real traversal workloads and check the output |
| Passes | The ordered reads and writes, which can share a traversal, and which need completed earlier output | Test the result and count visits and boundary calls with representative batches |
| Storage | Who owns each buffer, how much is reserved, the view lifetime and the handoff | Check zero and full capacity, one row beyond capacity, reuse and errors before partial publication |
| Outside work | Who prepares resources and what happens if a result is late or unavailable | Exercise failure, retry and teardown at the boundary and check that the hot path does no allocation or wait |
| Joining | Which dependency the compiler can see, where runtime selection happens, and how often it is called | Check source and link boundaries and measure the same work in the released form |

Lay out each pass around the columns it actually uses. Visit contiguous rows where possible, reuse the same storage, and publish whole batches. Keep simulation data separate from presentation data. A boundary should expose ranges or buffers in domain types. Every copy, conversion and synchronization point needs an owner and a place in the inventory. Use [the fastest right way](../principles/the-fastest-right-way-is-taken.md) and the [available joining methods and their expected costs](joining-layers-without-lost-time.md#which-way-to-join).

## Keep frames and beats moving

- Allocate and reserve at startup, loading or another point outside the hot path. Validate counts before writing. Give the owner a specified outcome when a buffer fills. A renderer may use a previously valid snapshot when its contract permits. A simulation must follow the same deterministic outcome across machines.
- Keep the working set compact. Use a direct, CMake-selected implementation or a compile-time join where it fits, and batch dynamic dispatch when the implementation is selected at runtime.
- Prepare asynchronous work ahead. Use a bounded handoff with an owner for each buffer, a defined order and a policy for late results. A frame or beat does no allocation, blocking wait or repeated work. For simulation, worker completion order must never decide which result is published.
- If a border still costs measurable time in the released game, move the crossing outside the hot loop or let the compiler inline or specialize the join inside the adapter. Measure the same scenario again. The [source and dependency boundaries](../../rules/every-layer-and-module-is-fully-isolated.md) still hold.

## Prove identical simulation results

Track every place that could change bits. At the changed code, prove the local invariant and compare the replay checksums required by [the replay procedure](../PR_REPLAY_CHECK.md). When work runs in parallel, exercise one worker and the supported maximum and compare the results.

| What could differ | Required evidence for the changed path |
|---|---|
| Floating-point operations, rounding, conversions, SIMD or compiler options | Matching boundary cases and replay checksums across supported systems and relevant x86 and x64 builds, under [the compiler rule](../../rules/no-compiler-option-may-change-simulation-results.md) |
| Iteration and order of ties, reductions, or random draws | Canonical ordering or results independent of order, with fixtures that vary order and replay comparisons |
| Job count, scheduling, shared writes or message arrival | Stable partition and merge order or order-independent results, with the same checksums under different scheduling and worker counts |
| Clock, locale, system API, file order or platform library behavior | Explicit normalized input at the port, one owner for each difference under [the platform rule](../../rules/every-platform-difference-has-one-owner-and-a-mark.md), and the same fixtures and replays |
| Width, padding, byte order or serialization | Explicit encodings and comparison of bytes at the boundary, with replay evidence where they affect simulation |

A deliberate gameplay change follows the project's [version gate for simulation](../../../CONTRIBUTING.md#sim-parity-the-rule-that-decides-most-reviews). Performance is measured against the old path on the same input and under the same settings. Record the build and workload, output equality, structural counts and the performance result. The guard holds declared modules to their declared source rules. The tests and measurements prove results and cost.
