# Hexagonal architecture with data-oriented design

Use this guide to design a new part or to isolate a part of the existing engine. Hexagonal architecture tells you who owns a decision and which way dependencies point. Data-oriented design tells you what each pass reads and writes, in what order and how often.

**Today most of the game is still organized differently.** The [engine architecture](../ARCHITECTURE.md) describes the existing system. The [architecture guard](../architecture-guard/README.md) has one declared module, [the checker itself](../../../tools/architecture-guard/architecture.module). The design below applies to new and changed code. The game example is a proposed layout.

## From the core outwards

```mermaid
flowchart TD
    assembly[Assembly] --> inbound[Driving adapter]
    assembly --> outbound[Driven adapter]
    assembly --> run[Use-case orchestration]
    inbound --> ports[Core-owned ports]
    outbound --> ports
    run --> ports
    run --> rules[Game rules and passes]
    ports --> data[Core data and values]
    rules --> data
```

Arrows show **source dependencies**. A use case can call out through a port even though its code depends only on that port. The adapter implements the port, and assembly supplies the implementation.

| From inside out | One duty | What it may know |
|---|---|---|
| Core data | Own the values and tables that describe the subject | Domain values and platform-neutral representation |
| Core rules and passes | Decide outcomes and transform specified rows | The data and required inner rules |
| Ports | Define one operation the core offers or needs and its data, ownership and failure contract | Core-owned values and views |
| Use-case orchestration | Order the passes and boundary calls for one operation | Core passes and ports |
| Adapters | Translate one outside protocol, library, system or graphics interface | The port and the dependency it translates |
| Assembly | Select and wire concrete implementations at one place per program | The pieces it wires and their startup requirements |

A **driving adapter** translates an outside request into a call to an offered port. A **driven adapter** implements a needed port, such as submitting a render batch. Both use the core's language at the boundary. Give each peer its own part. Changes to one peer must stay out of the others. See [how to divide and extend modules](dividing-and-extending-hexagonal-modules.md).

## Make the boundary work in batches

Decide the number of rows, fields, passes and crossings before defining a type. Lay out fields together when a pass consumes them together. Keep unrelated fields and cold data out of that pass. Hand off the active rows with a borrowed view and an explicit lifetime, or with a preallocated buffer whose ownership is transferred. Cross a port once per batch. Keep the inner loop on one side.

Choose the join by call frequency and measure it in the released form. A static join can let the compiler inline across files. The code and dependency boundaries stay intact even when the compiler emits a single path across the join. Prepare memory and work outside the frame or simulation beat, and keep allocation and waits out of the hot path. See [designing and proving fast passes](designing-and-proving-fast-passes.md).

## Example: one batch of unit motion for rendering

The renderer already uses batch uploads. Its [caller-facing type](../../../src/moho/render/UnitMotion.h) combines scene collection and GPU buffer ownership.

| Existing part | What it provides |
|---|---|
| [Unit motion grid](../../../src/moho/render/UnitMotionGrid.h) | Numeric motion records and the grid of tiles that refer to them |
| [UnitMotion::Upload](../../../src/moho/render/UnitMotion.cpp) | One buffer update for the whole unit array and one for the whole tile array when there is motion |
| [GPU array stream](../../../src/moho/render/GpuArrayStream.cpp) | Reusable GPU buffer storage, with growth handled by its update operation |

The example sketches a module for just the unit-record batch. It puts packing and GPU submission in separate parts and requires storage to be ready before upload. The current tile path and empty-buffer behavior are outside this example.

Before choosing the types, call the number of active motion records **N** and the reserved output capacity **C**. The packing pass reads the contiguous current-position and previous-position columns in row order and writes N packed entries into caller-provided storage. One upload call receives the resulting N entries when N is nonzero and fits. An empty batch issues no upload. Mismatched column lengths or insufficient capacity fail before any write or upload. The adapter returns success only after it has accepted the batch and reports an unavailable destination at the port. The caller may reuse the packing storage after the call, so an adapter that retains the data needs its own preallocated storage. The existing render loop would drive the use case through the composition selected at startup.

The hypothetical module root is `src/moho/render/motion-upload/`. The example shows all files and all direct includes. Include paths inside the module start at that root.

| File | Direct includes |
|---|---|
| `architecture.module` | — |
| `core/records/MotionBatch.h` | `<span>` |
| `core/packing/PackMotion.h` | `"core/records/MotionBatch.h"` |
| `core/packing/PackMotion.cpp` | `"core/packing/PackMotion.h"` |
| `ports/upload/MotionUpload.h` | `"core/records/MotionBatch.h"` |
| `application/upload/UploadMotion.h` | `"ports/upload/MotionUpload.h"` |
| `application/upload/UploadMotion.cpp` | `"application/upload/UploadMotion.h"`, `"core/packing/PackMotion.h"` |
| `adapters/vulkan/VulkanMotionUpload.h` | `"ports/upload/MotionUpload.h"` |
| `adapters/vulkan/VulkanMotionUpload.cpp` | `"adapters/vulkan/VulkanMotionUpload.h"`, `<vulkan/vulkan.h>` |
| `assembly/renderer/RendererMotionUpload.cpp` | `"adapters/vulkan/VulkanMotionUpload.h"`, `"application/upload/UploadMotion.h"` |

```text
module motion-upload
duty   Prepares and submits a batch of unit motion for drawing.

layer  core/records
duty   Describes motion batches.
avoid  vulkan direct3d windows
part   core/records
duty   Defines borrowed views of motion records.
public MotionBatch.h
header span

layer  core/packing
duty   Transforms motion records for upload.
avoid  vulkan direct3d windows
part   core/packing
duty   Packs the active rows into supplied storage.
public PackMotion.h
use    core/records

layer  ports
parts  apart
duty   States the contracts of the module.
avoid  vulkan direct3d windows
part   ports/upload
duty   Defines the contract for submitting a batch.
public MotionUpload.h
use    core/records

layer  application
duty   Runs the use cases of the module.
part   application/upload
duty   Orders capacity validation, packing and submission.
public UploadMotion.h
use    core/packing ports/upload

layer  adapters
parts  apart
duty   Submits batches on the available graphics interfaces.
part   adapters/vulkan
duty   Implements the upload port with Vulkan.
public VulkanMotionUpload.h
use    ports/upload
header vulkan/vulkan.h

layer  assembly
duty   Supplies the adapter to the upload operation.
part   assembly/renderer
duty   Wires the selected graphics implementation.
use    adapters/vulkan application/upload
```

[Declaration reference](../architecture-guard/RULES.md) gives the meaning of every word above. To check these files as a module, add `--needs=motion-upload` to the [check entry point](../../../tools/architecture-guard/Check.cmake). The declaration covers the shown includes. Tests of capacity, batch order, storage lifetime and upload outcomes belong to the module. The guard checks neither the packing result nor the running upload.

## Start a new part

1. Write its duty, owner, inputs, outputs and limits. Search for the existing owner and [reuse it where it fits](reusing-what-the-project-has.md).
2. Draw the inward edges. Divide every independent duty into its own part and put the changing outside details behind core-owned ports. Name the assembly point.
3. Write the data and pass inventory, the expected work at empty and full load, and the checks that protect correctness and speed.
4. Declare the parts and permissions, require the module in the check, and give each part only its needed build dependencies. Prove both the correct path and a forbidden dependency. Follow [how a module joins](../architecture-guard/README.md#how-a-module-joins).

## Move an existing part

1. Trace current callers, data owners, hidden dependencies and the order of work. Capture current behavior and performance at the real entry point.
2. Pick one duty. Place a port in the owning module and translate the existing system at the edge. Keep existing callers on the same behavior through that adapter.
3. Move the policy and its data behind the port. Convert repeated per-item calls to one batch where measured work warrants it. Move the wiring to assembly.
4. Add the declaration and checks with the isolated slice. If untouched neighbors still depend on its internals, record the callers and route the changed ones through the public headers. Check the remaining incoming edges during review until the guard can see them.
5. Compare old and new through the same tests and entry points, including parity for simulation. Remove superseded paths and repeat for the next duty.

The [design-first rule](../principles/architecture-comes-before-code.md) owns the order of work. The [full-isolation rule](../../rules/every-layer-and-module-is-fully-isolated.md) owns dependency boundaries. The [module declaration rule](../../rules/a-module-stays-within-its-declared-architecture.md) owns conformance to declared parts.
