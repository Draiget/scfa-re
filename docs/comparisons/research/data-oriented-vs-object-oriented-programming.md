# Data-oriented vs object-oriented programming

**Start with what a computation reads, writes and can skip.** This is data-oriented programming (DOP). Object-oriented programming (OOP) groups state and behavior behind operations. A method can work on tightly packed data. A free function can chase pointers through scattered records. The useful comparison holds the result constant and changes one decision at a time.

## Where data orientation wins

Suppose we need the sum of two unsigned values in each of 1,024 records. Each record holds eight bytes of values and 56 bytes of detail that this sum never uses. Keep all the detail available, indexed by the same row number. Move it out of the scan.

| Layout | First pair | All pairs | First field of every pair |
|---|---:|---:|---:|
| 64-byte records | 1 | 1,024 | 1,024 |
| Packed 8-byte pairs | 1 | 128 | 128 |
| Two separate arrays of 4-byte values | 2 | 128 | 64 |

The numbers count **distinct 64-byte memory blocks containing the requested fields**. Each array starts on a block boundary. The two separate arrays occupy disjoint blocks. Each record starts with the two values.

- A full record puts one useful pair in each block. Packed pairs put eight there. The same sum now spans **one eighth as many blocks**, from 64 KiB of covered blocks to 8 KiB. The total payload in storage stays the same.
- When only the first field matters, a column fits 16 values per block. One column covers 4 KiB. The other column can stay untouched.
- Reading both values of just one row favors a pair. Separate columns touch two blocks. When nearly every operation also uses the detail, keeping the record together can be better.

For a different block size, divide each requested byte address by the block size, round down and count distinct results. With 128-byte blocks the full scan covers 512 blocks for the original records and 64 for packed pairs. Alignment can change the count. Starting the packed array eight bytes into a 128-byte block raises its count to 65.

This is a footprint model. Cache hits, prefetch, writes and actual memory traffic depend on execution. An eightfold reduction in covered blocks does **not** predict an eightfold speedup. If one pass must first read all the records to pack them, count that read, the writes and the subsequent scan. Prefer producing the desired layout directly when possible.

## Two controlled comparisons

The following C++ example keeps the operation and order the same. The first two functions isolate a method call. The next two scans use that same method with different storage. The last scan reads separate columns. Each sum wraps modulo 2³².

```cpp
#include <cstddef>
#include <cstdint>

using Word = std::uint32_t;

struct Pair {
  Word a, b;
  constexpr Word sum() const { return a + b; }
};

struct Record {
  Pair values;
  std::byte detail[56];
};

Word by_method(const Pair& p) { return p.sum(); }
Word by_fields(const Pair& p) { return p.a + p.b; }

Word scan_records(const Record* rows, std::size_t n) {
  Word total = 0;
  for (std::size_t i = 0; i < n; ++i)
    total += rows[i].values.sum();
  return total;
}

Word scan_pairs(const Pair* pairs, std::size_t n) {
  Word total = 0;
  for (std::size_t i = 0; i < n; ++i)
    total += pairs[i].sum();
  return total;
}

Word scan_columns(const Word* a, const Word* b, std::size_t n) {
  Word total = 0;
  for (std::size_t i = 0; i < n; ++i)
    total += a[i] + b[i];
  return total;
}
```

### What changed in the generated code

On 28 December 2026 (UTC) we compiled the example with the [pinned macOS Clang](../../../cmake/settings/tools.cmake) on an Apple M4, targeting Apple M1 (ARM64).

| Comparison | Observed result |
|---|---|
| Method vs direct fields | Both functions loaded two words, added them and returned (`ldp`, `add`, `ret`). |
| Full records vs packed pairs | The full scan loaded scalar pairs 64 bytes apart. The packed loop used vector loads and arithmetic on four values at a time. |
| Packed pairs vs columns | Both compact loops vectorized with width four. The compiler could load adjacent pairs and separate their fields as it loaded them. |

Here **changing the layout enabled vectorization while the method stayed in place**. Removing the method alone changed no instruction. A virtual call with an unknown target can still require an indirect branch. When one implementation is known, [a compiler may resolve the call](https://llvm.org/doxygen/WholeProgramDevirt_8cpp_source.html). Check the generated code for the target you ship.

### Reproduce the comparison

1. Save the example as `layout.cpp`. Check the sizes of `Word`, `Pair` and `Record` on the target. Here they were 4, 8 and 64 bytes.
2. For the same target, compile to assembly with the pinned Clang that [`tools.cmake`](../../../cmake/settings/tools.cmake) names — brought by `scfa fetch`, the compiler the tree's toolchain file for the system selects — with `-std=c++23 -O3 -mcpu=apple-m1 -Rpass=loop-vectorize -Rpass-missed=loop-vectorize -S layout.cpp`. On another architecture use its normal processor target. Inspect the loop bodies as well as the [vectorizer remarks](https://llvm.org/docs/Vectorizers.html). The table above is the saved result for the recorded build (28 December 2026, Apple M4 targeting Apple M1); a repeat on another compiler or target is a new measurement, not this one.
3. To verify the results, fill all three layouts with the same values. For zero-based index `i` we used `a = Word(379 * i + 3812)` and `b = ~Word(i * i)`. All three sums matched a running unsigned reference for all 1,025 prefix lengths from 0 through 1,024. Changing one bit of the first column alone made the full sums disagree.

These are correctness and code generation results. A runtime comparison also needs representative data sizes, the actual read and update mix, matching results and repeated measurements on the same target. Measure the complete operation, including preparation and conversion. Report latency and throughput separately.

## Choosing a layout

| Access pattern | Start with | What to check |
|---|---|---|
| Each operation needs most of one record | Array of structures (AoS) | Bytes used together, padding, copies |
| One pass scans a few fields across many records | Structure of arrays (SoA) | Contiguous reads, unused columns, cost of keeping rows aligned |
| Several fields are reused in small groups | Blocks of arrays (AoSoA) | Block size, partial blocks and code for the last few values |
| Most values rarely change | Compact active set or change list | Cost of detecting changes, invalidation and order |
| Repeated traversal follows references | Dense storage with indices or ranges | Dependent loads, lifetime and stale indices |
| One operation needs a small part of an existing buffer | Borrowed view | Lifetime of the owner, retained storage and accidental copies |

First ask whether the pass can disappear. If only three records changed, recomputing those three can save more work than vectorizing the whole collection. Include the cost of tracking changes. A dependent load can also dominate a small calculation because the next address is unknown until the previous read completes. See [Intel on layout transformations](https://www.intel.com/content/www/us/en/developer/articles/technical/memory-layout-transformations.html) and [Abseil on memory indirection](https://abseil.io/fast/83).

## What transfers across languages

The access pattern transfers. The representation depends on the language and runtime.

- In [Rust, a vector](https://doc.rust-lang.org/std/vec/struct.Vec.html) stores its elements contiguously. When elements are references, only the references have that guarantee.
- In [.NET arrays](https://learn.microsoft.com/en-us/dotnet/standard/design-guidelines/choosing-between-class-and-struct), value types are stored inline and reference types leave references in the array. A large value can incur [copying when passed by value](https://learn.microsoft.com/en-us/dotnet/csharp/advanced-topics/performance/).
- In [JavaScript, typed arrays](https://developer.mozilla.org/en-US/docs/Web/JavaScript/Guide/Typed_arrays) provide numeric views over a buffer. A view can share the bytes. A copy moves them and has a different lifetime.

Keep ownership, update order and observable behavior intact. When several workers write independently, check for [false sharing](https://docs.kernel.org/kernel-hacking/false-sharing.html) before packing their writes together. When order is observable, preserve it. Waiting to fill a batch may improve throughput while increasing the latency of the first item.
