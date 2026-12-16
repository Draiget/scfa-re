// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "scfa/core/streams/MemBufferStream.h"
#include "legacy/containers/Vector.h"

namespace scfa
{
  class RType;
}

namespace moho
{
  template <typename TUnsigned>
  [[nodiscard]] constexpr TUnsigned DXT_BlockCount(
    const TUnsigned texelCount
  )
  {
    static_assert(std::is_unsigned_v<TUnsigned>, "DXT_BlockCount requires an unsigned integer type");
    return (texelCount + static_cast<TUnsigned>(3)) >> static_cast<TUnsigned>(2);
  }

  struct SBatchTextureData
  {
    static scfa::RType* sType;

    std::uint32_t mWidth = 0;
    std::uint32_t mHeight = 0;
    fa::vector<std::uint8_t> mDxt5Blocks = {};
  };

  /**
   * Builds one `SBatchTextureData` payload from DXT block rows, handling both
   * tightly-packed and caller-pitched sources.
   */
  [[nodiscard]] bool BuildBatchTextureDataFromRows(
    SBatchTextureData& outData,
    std::uint32_t width,
    std::uint32_t height,
    const void* sourceBlocks,
    std::uint32_t sourcePitchBytes
  );

  /**
   * Copies one decoded block byte-range from a temporary mem-buffer into
   * `SBatchTextureData` owned storage.
   */
  [[nodiscard]] bool
  CopyBatchTextureDataFromMemBuffer(SBatchTextureData& outData, const scfa::MemBuffer<char>& sourceBuffer);
} // namespace moho
