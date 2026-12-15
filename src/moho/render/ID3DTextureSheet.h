// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>

#include <memory>
#include "platform/Platform.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

// On Linux, the POSIX stand-ins (platform/posix/win32): <d3d9types.h> declares D3DLOCKED_RECT
// and <Windows.h> RECT.
#include <d3d9types.h>

namespace gpg
{
  class BinaryReader;
  class RType;
  class Stream;
} // namespace gpg

namespace gpg::gal
{
  class Texture;
}

namespace moho
{
  class ID3DTextureSheet
  {
  public:
    using TextureHandle = std::shared_ptr<gpg::gal::Texture>;
    static gpg::RType* sType;

    virtual ~ID3DTextureSheet();

    /**
     * Writes retained texture dimensions to caller output.
     */
    virtual moho::math::Vector3f* GetDimensions(moho::math::Vector3f* outDimensions) = 0;

    /**
     * Writes retained original texture dimensions into caller output.
     */
    virtual moho::math::Vector2i* GetOriginalDimensions(moho::math::Vector2i* outDimensions) = 0;

    /**
     * Returns retained texture byte size from context metadata.
     */
    virtual int GetTextureSizeInBytes() = 0;

    /**
     * boost::shared_ptr<gpg::gal::Texture> &
     *
     * Copies retained texture ownership into caller storage.
     */
    virtual TextureHandle& GetTexture(TextureHandle& outTexture) = 0;

    /**
     * Locks full texture level and returns mapped pitch + byte pointer.
     */
    virtual bool Lock(std::uint32_t* outPitch, void** outBits) = 0;

    /**
     * Locks one caller-provided rectangle and returns mapped pitch + byte pointer.
     */
    virtual bool LockRect(const RECT* rect, std::uint32_t* outPitch, void** outBits) = 0;

    /**
     * Unlocks the current texture lock lane.
     */
    virtual bool Unlock() = 0;

    /**
     * Loads texture bytes from archive stream and recreates retained texture.
     */
    virtual bool ReadFromArchive(gpg::BinaryReader* reader) = 0;

    /**
     * Serializes retained texture bytes to stream, with optional byte-count prefix.
     */
    virtual bool SaveToArchive(gpg::Stream* stream, bool writeSizeHeader) = 0;
  };

  SCFA_LAYOUT_ASSERT(sizeof(ID3DTextureSheet) == 0x04, "ID3DTextureSheet size must be 0x04");
} // namespace moho
