# Dividing and extending hexagonal modules

The [architecture guide](hexagonal-architecture-with-data-oriented-design.md) shows the whole module. Use this page to decide where a duty belongs and how another system, rule or caller can be added.

## Give every independent duty a boundary

Begin with the work and the owner of each fact. At every level, divide the work as far as there are distinct duties. A layer groups parts at the same distance from the core and establishes which direction a dependency may go. A part owns one duty within that layer. Parts in the same layer that can evolve independently have no edges to one another. A folder boundary earns its place by naming a duty and what its code may know.

Two duties are mixed when there are two independent reasons to change the same part. A policy change and a platform upgrade should lead to different folders. A name that needs “and,” tests that need a graphics device to exercise a decision, a library type in a public port, and a platform branch in a core loop are signs to split. If two parts require each other's implementation, move the shared fact or decision to its one inner owner, and have both use its contract.

| Question | Where the answer belongs |
|---|---|
| What outcome does the game require? | A core rule and its domain data |
| Which steps run and in what order for this use case? | The use-case part |
| What must a caller supply, what comes back, and who owns it? | The core-owned port |
| What does this API, file format or system call need? | The adapter for that dependency |
| Which implementation is available and which one will this program use? | Assembly |

A part can be one header or a set of files with the same duty. Keep multiple independent policies in separate parts. Keep an operation that must maintain one invariant under one owner, even when it has several internal passes. A port can be a header with types and functions. A layer boundary alone requires neither a runtime object nor another call. Give each folder its specific subject and each file its concept. See [the naming rule](../principles/every-name-is-specific.md) and [the folder rule](../principles/folders-have-many-levels.md).

## Extend at the owning boundary

Keep other parts and existing callers independent by making the new case speak the existing contract. The assembly that enables it is the only existing wiring that needs to name its implementation. Neither sibling adapters nor the rest of the program should gain a branch for the new case.

| Need | New part | What connects it |
|---|---|---|
| Another operating system | An adapter translating that system's facilities | The same system port, selected by the build or assembly |
| Another graphics interface | An adapter owning its resources and API types | The same render port and assembly |
| Another library with the same role | An adapter owning its calls, types and lifetime | The same port, with only that adapter's build target linked to the library |
| Another gameplay rule | A core part owning the new rule and its data or registration | The existing rule contract and its explicit ordering or registration point |
| Another user of the module | A driving adapter or a separate caller module | The existing public offered port, with its own wiring |

When the need changes the behavior promised by a contract, design that change at its owner and check its callers. If an old consumer still needs the old behavior, keep its contract and offer the new operation separately. An adapter for an equivalent service should require no contract change. A genuine new gameplay feature must still follow [simulation parity](../../../CONTRIBUTING.md#sim-parity-the-rule-that-decides-most-reviews).

## Keep the module usable by itself

- Keep public headers narrow and complete. A consumer gets just the port and the types it needs. Keep implementation headers private. Specify the lifetime of every borrowed view, who may write it, and what a caller can retain.
- Build the core and its ports without a window, GPU, network, filesystem, process globals or live clock. Give external facts as data. Test core results with ordinary values and the use case with an in-memory adapter. Test real translations at the edge.
- Declare each part's direct edges, keep the include and link sets narrow, and test that a forbidden edge is refused. Cover the public path with a clean case and plant a fault in the matching check. See [how a test earns its place](../../rules/a-test-is-seen-failing-before-it-counts.md).
- Review types, globals, shared writable state and name-based dependencies as well as includes. Check consumers outside declared modules and cross-module public visibility. The guard's [known holes](../architecture-guard/README.md#known-holes) describe which edges still need other evidence.

Where a part already exists, use the [reuse and migration guide](reusing-what-the-project-has.md#moving-without-breaking). Apply the [full-isolation rule](../../rules/every-layer-and-module-is-fully-isolated.md) to each changed boundary.
