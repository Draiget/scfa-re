# What differs between platforms

> Each place where the system, the processor, the compiler or a library could change a result, with the one way to write it.

All players compute the whole game, and one other bit on one computer ends it for all ([Sim parity](../../CONTRIBUTING.md#sim-parity-the-rule-that-decides-most-reviews)). So each such difference has one owner in the code, with a mark, and these pages are made from the marks:

- **You write or change code:** open the page of its class and take what stands behind **Use**.
- **You add a branch for one platform:** [the rule](../rules/every-platform-difference-has-one-owner-and-a-mark.md) says which mark it needs.
- **A gap** is a known place without a test, or without an owner. Its issue says what is left to do.
- **A test shows the systems it runs on.** The table below counts them. Where it says 0, only recorded and played games can show a fault.

<!-- Below: made by tools/docs/platforms.py from the marks in the code. Change a mark and run `render`, don't edit. -->

## Classes

| Layer | Class | Places | Gaps |
|---|---|---:|---:|
| Math | [Rounding](math/rounding.md) | 4 | 0 |
| Math | [NaN and zero](math/nan-and-zero.md) | 3 | 0 |
| Math | [Math library](math/math-library.md) | 4 | 0 |
| Math | [Conversions](math/conversions.md) | 2 | 1 |
| Math | [SIMD](math/simd.md) | 2 | 0 |
| Data | [Types and layout](data/types-and-layout.md) | 4 | 0 |
| Data | [Text and numbers](data/text-and-numbers.md) | 3 | 0 |
| Order | [Containers and sorting](order/containers-and-sorting.md) | 5 | 0 |
| Order | [Threads and memory](order/threads-and-memory.md) | 2 | 0 |
| System | [Files and paths](system/files-and-paths.md) | 2 | 0 |
| System | [Time](system/time.md) | 1 | 1 |
| System | [Window and input](system/window-and-input.md) | 0 | 0 |
| Build | [The compiler's options](../../cmake/settings/exact.cmake) | | |

## Where GitHub runs the tests

The marks name 43 tests.

| System | Tests |
|---|---:|
| Linux x64 | 43 |
| Android x64 | 26 |
| ARM64 with Android's C library | 23 |
| Windows x64 | 9 |
| Windows x64 on demand | 3 |
| Windows x86 on demand | 3 |
| macOS ARM64 | 39 |

## Branches without a mark

`#if` and `#elif` in the simulation's code that ask for the system, processor, compiler or library. A new one needs a mark, and [the count of each file](branches.json) only falls.

| Folder | Branches |
|---|---:|
| `src/legacy/containers` | 3 |
| `src/legacy/math` | 61 |
| `src/legacy/thread` | 27 |
| `src/lua` | 53 |
| `src/moho/ai` | 47 |
| `src/moho/animation` | 88 |
| `src/moho/app` | 1 |
| `src/moho/collision` | 10 |
| `src/moho/console` | 1 |
| `src/moho/containers` | 1 |
| `src/moho/core` | 20 |
| `src/moho/effects` | 1 |
| `src/moho/entity` | 50 |
| `src/moho/math` | 6 |
| `src/moho/misc` | 34 |
| `src/moho/net` | 12 |
| `src/moho/path` | 21 |
| `src/moho/projectile` | 3 |
| `src/moho/render` | 10 |
| `src/moho/script` | 11 |
| `src/moho/sim` | 148 |
| `src/moho/task` | 33 |
| `src/moho/unit` | 77 |
| `src/scfa` | 10 |
| **all** | **728** |

## Raw forms without a mark

What a class forbids in a decision, in the simulation's files: a clock for a measurement is no fault, and no program can tell. So each file has [its count](branches.json) here, too, and a new one needs a mark. For texts and numbers it counts the programs around the simulation: its own files may have none.

| Class | Places |
|---|---:|
| [`data/text-and-numbers`](data/text-and-numbers.md) | 87 |
| [`math/math-library`](math/math-library.md) | 6 |
| [`math/simd`](math/simd.md) | 44 |
| [`order/containers-and-sorting`](order/containers-and-sorting.md) | 50 |
| [`system/files-and-paths`](system/files-and-paths.md) | 7 |
| [`system/time`](system/time.md) | 135 |
