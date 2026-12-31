# Architecture comes before code

> First the design, then the code. Every part is built as **a core with ports and adapters** (hexagonal architecture), with source boundaries and a measured join.

## Why

Code that is written first decides the architecture by accident: the core learns of a system, a library or a file, each new platform adds an `if` everywhere, and nothing can be tested alone. Layers have a bad name for being slow; where the compiler sees through a border, the expected cost is none ([the joining table](../architecture/joining-layers-without-lost-time.md#which-way-to-join)).

## How

1. **Design first:** purpose, core, ports, adapters, how often each border is crossed, states and failures, guards. [The design guide](../architecture/hexagonal-architecture-with-data-oriented-design.md).
2. **Join by how often the border is crossed:** [the table of ways and their expected costs](../architecture/joining-layers-without-lost-time.md#which-way-to-join). Never a call through a border for each unit, vertex or pixel.
3. **Every module has** [all ten things](../architecture/joining-layers-without-lost-time.md#what-every-module-has-to-have): one duty, one source of truth, room to grow, guards.
4. **[A change never makes a module worse](../architecture/joining-layers-without-lost-time.md#a-change-never-makes-a-module-worse):** its layers, checks and speed stay or get better.
5. **A measured loss can change how the compiler joins parts inside an adapter.** Keep the port and the [source and dependency boundaries](../../rules/every-layer-and-module-is-fully-isolated.md). Record the measurement beside the join.

## Example

| | A second sound system |
|---|---|
| wrong | `if (isLinux)` at each place that plays a sound |
| right | the game calls its port `Sound`; one adapter for each system; the build or the start chooses |

## Guard

Nothing checks it yet: the review asks for it. For a declared module, [`architecture-guard`](../../../tools/architecture-guard) holds its parts to `architecture.module` ([`use-points-inwards` and `include-follows-its-direction`](../architecture-guard/RULES.md)): an inner part may use only what stands further inside. The design itself is judged in review.

## Exception

Code that calls an original-game function by address keeps the original calling shape and bit-for-bit results at its isolated boundary.
