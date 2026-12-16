// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iterator>
#include <limits>
#include <type_traits>
#include <utility>

#include "moho/containers/BVIntSet.h"

namespace scfa
{
  class RType;
}

namespace moho
{
  /**
   * Layout (1:1 with binary at every specialization):
   *   +0x00  U mUniverse;        // typed universe value (4 bytes on x86)
   *   +0x04  uint32 mReserved04; // gap (binary always-zero observed)
   *   +0x08  BVIntSet mBits;     // word-bitset payload (size 0x20)
   *
   * The `T` template parameter is a value-type marker only; it does not
   * appear in the layout. The `U` parameter must fit a native pointer and be a trivially
   * copyable type that names the universe lane (e.g. EntityCategoryHelper,
   * EntIdUniverse, uint32_t).
   *
   * Convenience accessors below mirror the legacy EntityCategorySet API
   * so all category/word-range call sites operate on a single canonical type.
   */
  /**
   * Eight-byte aligned, which is what makes `mReserved04` a hole rather than a
   * field and puts this record on an eight-byte boundary inside everything that
   * embeds it. Read off `EntityCategoryLookupTable` (RRuleGameRules.h). The
   * same alignment is why that map's nodes put their value at `node+0x10`
   * rather than `node+0x0C` and come out 0x60 bytes rather than 0x54.
   *
   * The alignment is `BVIntSet`'s, whose words are an 8-aligned
   * `scfa::fastvector_n`. (`SoundHandleIdPool`, `{BVIntSet, std::uint32_t}`,
   * is 0x28 for the same reason.)
   */
  template <class T, class U>
  struct BVSet
  {
    // `EntIdUniverse` is empty (sizeof 1); `mReserved04` keeps `mBits` at
    // +0x08 either way.
    static_assert(sizeof(U) <= sizeof(void*), "BVSet<T,U>::U must fit the native universe lane.");

    /**
     * The value iterator (0x0C): a copy of the set's universe, then the
     * `BVIntSetIndex` walk over `mBits`. The universe turns an index back into
     * a `T`; for `EntIdUniverse` it is empty, so copying it emits nothing -
     * which is why `begin`/`end` store only +0x04/+0x08 and `Add`'s +0x00 store
     * copies an undefined lane.
     */
    class const_iterator
    {
    public:
      const_iterator(
        const U& universe,
        const BVIntSetIndex& index
      ) noexcept
        : mUniverse(universe)
        , mIndex(index)
      {}

      [[nodiscard]] T operator*() const
      {
        return mUniverse.FromIndex(mIndex.mValue);
      }

      const_iterator& operator++()
      {
        mIndex.mValue = mIndex.mOwnerSet->GetNext(mIndex.mValue);
        return *this;
      }

      [[nodiscard]] bool operator!=(
        const const_iterator& rhs
      ) const noexcept
      {
        return mIndex.mValue != rhs.mIndex.mValue;
      }
      [[nodiscard]] bool operator==(
        const const_iterator& rhs
      ) const noexcept
      {
        return mIndex.mValue == rhs.mIndex.mValue;
      }

    private:
      U mUniverse;          // +0x00
      BVIntSetIndex mIndex; // +0x04
    };

    static scfa::RType* sType;

    U mUniverse{};               // +0x00
    std::uint32_t mReserved04{}; // +0x04 (binary-facing gap)
    BVIntSet mBits{};            // +0x08 (size 0x20)

    BVSet() noexcept = default;

    BVSet(
      const BVSet& other
    )
      : mUniverse(other.mUniverse)
      , mReserved04(other.mReserved04)
      , mBits(other.mBits)
    {}

    BVSet& operator=(
      const BVSet& other
    )
    {
      if (this != &other) {
        mUniverse = other.mUniverse;
        mReserved04 = other.mReserved04;
        mBits = other.mBits;
      }
      return *this;
    }

    BVSet(
      BVSet&& other
    ) noexcept
      : mUniverse(other.mUniverse)
      , mReserved04(other.mReserved04)
      , mBits(other.mBits)
    {
      other.mUniverse = U{};
      other.mReserved04 = 0u;
    }

    BVSet& operator=(
      BVSet&& other
    ) noexcept
    {
      if (this != &other) {
        mUniverse = other.mUniverse;
        mReserved04 = other.mReserved04;
        mBits = other.mBits;
        other.mUniverse = U{};
        other.mReserved04 = 0u;
      }
      return *this;
    }

    ~BVSet() = default;

    /**
     * Both are zero-caller and unreachable, and both were transcribed as free functions over a deleted overlay reach-in
     * in moho/containers/BVIntSet.cpp.
     */
    [[nodiscard]] const BVIntSet& Bits() const noexcept
    {
      return mBits;
    }
    [[nodiscard]] BVIntSet& Bits() noexcept
    {
      return mBits;
    }

    /**
     * What `Add` returns: the set the value now sits in, its position there,
     * and whether it was newly inserted (0x10 bytes). The set pointer is
     * `&mBits`, stored twice: once for the set, once inside the position.
     */
    struct AddResult
    {
      BVIntSet* mSet;          // +0x00
      BVIntSetIndex mPosition; // +0x04
      bool mWasInserted;       // +0x0C
    };

    /**
     * Inserts `value` into the set.
     */
    AddResult Add(
      const T value
    )
    {
      const BVIntSetAddResult added = mBits.Add(static_cast<unsigned int>(value));
      return AddResult{added.mOwnerSet, added, added.mWasInserted};
    }

    /**
     * Iterates every set value in `mBits` and invokes `fn(value)` for each. Mirrors the legacy `BVSet::ForEachValue`
     * API used across sim/UI code that walks selection/category sets.
     */
    template <class F>
    void ForEachValue(
      F&& fn
    ) const
    {
      mBits.ForEachValue(std::forward<F>(fn));
    }

    // ---- legacy EntityCategorySet API surface (delegated to mBits) ----

    void ResetToEmpty(
      const U& universe
    ) noexcept
    {
      mUniverse = universe;
      mReserved04 = 0u;
      mBits = BVIntSet{};
    }

    [[nodiscard]] std::size_t WordCount() const noexcept
    {
      const auto* const begin = mBits.mWords.start_;
      const auto* const end = mBits.mWords.end_;
      if (!begin || !end || end < begin) {
        return 0u;
      }
      return static_cast<std::size_t>(end - begin);
    }

    [[nodiscard]] bool Empty() const noexcept
    {
      return WordCount() == 0u;
    }

    [[nodiscard]] const std::uint32_t* WordData() const noexcept
    {
      return mBits.mWords.start_;
    }
    [[nodiscard]] std::uint32_t* WordData() noexcept
    {
      return mBits.mWords.start_;
    }
    [[nodiscard]] const std::uint32_t* WordEnd() const noexcept
    {
      return mBits.mWords.end_;
    }

    [[nodiscard]] const_iterator begin() const
    {
      return const_iterator(mUniverse, const_cast<BVIntSet&>(mBits).BeginIndex());
    }

    [[nodiscard]] const_iterator end() const
    {
      return const_iterator(mUniverse, const_cast<BVIntSet&>(mBits).EndIndex());
    }

    /**
     * The storage word holding absolute word index `absoluteWordIndex`, or
     * `WordEnd()` when the set does not cover it.
     */
    [[nodiscard]] const std::uint32_t* FindWord(
      const std::uint32_t absoluteWordIndex
    ) const noexcept
    {
      if (absoluteWordIndex < mBits.mFirstWordIndex) {
        return WordEnd();
      }

      const std::size_t localWordIndex = static_cast<std::size_t>(absoluteWordIndex - mBits.mFirstWordIndex);
      if (localWordIndex >= WordCount()) {
        return WordEnd();
      }

      return WordData() + localWordIndex;
    }

    [[nodiscard]] bool ContainsBit(
      const std::uint32_t categoryBitIndex
    ) const noexcept
    {
      const std::uint32_t* const wordIt = FindWord(categoryBitIndex >> 5u);
      if (wordIt == WordEnd()) {
        return false;
      }
      return (((*wordIt) >> (categoryBitIndex & 0x1Fu)) & 1u) != 0u;
    }
  };

  template <class T, class U>
  scfa::RType* BVSet<T, U>::sType = nullptr;

  using BVSetWord32 = BVSet<std::uint32_t, std::uint32_t>;
  SCFA_LAYOUT_ASSERT(offsetof(BVSetWord32, mUniverse) == 0x00, "BVSet::mUniverse offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(BVSetWord32, mReserved04) == 0x04, "BVSet::mReserved04 offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(BVSetWord32, mBits) == 0x08, "BVSet::mBits offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(BVSetWord32) == 0x28, "BVSet size must be 0x28");
  static_assert(alignof(BVSetWord32) == 8, "BVSet must be 8-aligned");
  SCFA_LAYOUT_ASSERT(sizeof(BVSetWord32::const_iterator) == 0x0C, "BVSet::const_iterator size must be 0x0C");
} // namespace moho
