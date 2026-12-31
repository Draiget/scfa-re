# Every layer and module is fully isolated

> Always isolate every layer, part and module in source and dependencies, including its dependencies on libraries and systems.

## Why

A part that knows its surroundings changes with them and cannot be used or tested alone.

## How

1. Keep dependencies inward. Inner code has no include, call, type, global, shared state or name from an outer layer. The inner owner defines a port and the outer adapter fulfils it.
2. Use another module only through its public headers. Keep library and system dependencies in the adapters that own them. Keep ownership of mutable data explicit and hand it over by contract.
3. Declare the boundaries in [`architecture.module`](../development/architecture-guard/RULES.md), require the module in the check and verify its permitted build dependencies. Follow [the declaration rule](a-module-stays-within-its-declared-architecture.md) for conformance.

## Example

| | A renderer submits a batch |
|---|---|
| Wrong | Its core names a graphics API handle. |
| Right | The core owns a batch port. One adapter translates it to the API. |

## Guard

[`Check.cmake`](../../tools/architecture-guard/Check.cmake) checks declared C++ files and include edges. It cannot verify cross-module public visibility, all calls declared by hand, or runtime lookup by name. Review these edges and use separate link targets to catch undeclared calls. See [known holes](../development/architecture-guard/README.md#known-holes).

## Exception

None. A [measured cost](../development/principles/architecture-comes-before-code.md) can change how the compiler joins parts. Source and dependency boundaries still hold.
