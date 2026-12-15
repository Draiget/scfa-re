// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace moho
{
  /**
   * Packed bit storage using 32-bit words.
   *
   * Layout matches multiple binary-facing containers that store:
   * - bit count
   * - reserved base-word metadata
   * - begin/end/capacity word pointers
   */
  struct SBitStorage32
  {
    std::uint32_t mBitCount;          // +0x00
    std::uint32_t mReservedWordBase;  // +0x04
    std::uint32_t* mWords;            // +0x08
    std::uint32_t* mWordsEnd;         // +0x0C
    std::uint32_t* mWordsCapacityEnd; // +0x10

    /**
     * Releases word storage and clears all metadata lanes.
     */
    void Reset();

    /**
     * Resizes packed storage for `bitCount` bits and initializes payload words.
     */
    void Resize(std::uint32_t bitCount, bool setBits);

    /**
     * Returns whether one bit is set.
     */
    [[nodiscard]]
    bool TestBit(std::uint32_t bitIndex) const;

    /**
     * Sets or clears one bit.
     */
    void SetBit(std::uint32_t bitIndex, bool enabled);
  };

  SCFA_LAYOUT_ASSERT(offsetof(SBitStorage32, mBitCount) == 0x00, "SBitStorage32::mBitCount offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(SBitStorage32, mReservedWordBase) == 0x04,
    "SBitStorage32::mReservedWordBase offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SBitStorage32, mWords) == 0x08, "SBitStorage32::mWords offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SBitStorage32, mWordsEnd) == 0x0C, "SBitStorage32::mWordsEnd offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SBitStorage32, mWordsCapacityEnd) == 0x10,
    "SBitStorage32::mWordsCapacityEnd offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SBitStorage32) == 0x14, "SBitStorage32 size must be 0x14");
} // namespace moho
