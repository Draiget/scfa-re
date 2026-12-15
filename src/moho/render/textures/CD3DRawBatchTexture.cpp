// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/textures/CD3DRawBatchTexture.h"

#include <algorithm>

#include "moho/render/textures/DXTCodec.h"
#include "moho/render/textures/SBatchTextureData.h"

namespace moho
{
  CD3DRawBatchTexture::CD3DRawBatchTexture(
    const DataHandle& data,
    const std::uint32_t border
  )
    : CD3DBatchTexture(data->mWidth - (2u * border), data->mHeight - (2u * border), border)
    , mData(data)
  {}

  CD3DRawBatchTexture::~CD3DRawBatchTexture()
  {
    mData.reset();
  }

  void CD3DRawBatchTexture::BuildTextureData(
    void* const destination,
    const std::uint32_t destinationPitchBytes
  )
  {
    if (destination == nullptr || !mData) {
      return;
    }

    const std::size_t encodedRowBytes = static_cast<std::size_t>(16u * DXT_BlockCount(mData->mWidth));
    const std::size_t encodedRows = static_cast<std::size_t>(DXT_BlockCount(mData->mHeight));

    const std::uint8_t* sourceRow = mData->mDxt5Blocks.begin();
    std::uint8_t* destinationRow = static_cast<std::uint8_t*>(destination);

    // Raw GPU upload: DXT row blobs into the locked, pitched texture.
    for (std::size_t row = 0; row < encodedRows; ++row) {
      std::copy_n(sourceRow, encodedRowBytes, destinationRow);
      destinationRow += destinationPitchBytes;
      sourceRow += encodedRowBytes;
    }
  }

  std::uint8_t CD3DRawBatchTexture::GetAlphaAt(
    const std::uint32_t x,
    const std::uint32_t y
  ) const
  {
    if (!mData) {
      return 0;
    }

    return DXT_GetTexelAlpha(
      mBorder + y,
      mData->mDxt5Blocks.begin(),
      mBorder + x,
      static_cast<std::uint32_t>(16u * DXT_BlockCount(mData->mWidth))
    );
  }
} // namespace moho
