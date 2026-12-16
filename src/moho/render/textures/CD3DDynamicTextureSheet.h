// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/gal/TextureContext.h"
#include "moho/containers/TDatList.h"
#include "moho/render/ID3DTextureSheet.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class CD3DDevice;

  class CD3DDynamicTextureSheet : public ID3DTextureSheet
  {
  public:
    using TextureHandle = ID3DTextureSheet::TextureHandle;

    /**
     * CD3DDevice *,bool,std::uint32_t,std::uint32_t,std::uint32_t,bool Initializes intrusive-list linkage and texture
     * context metadata for one dynamic texture sheet instance.
     */
    explicit CD3DDynamicTextureSheet(
      CD3DDevice* device = nullptr,
      bool archiveTextureMode = false,
      std::uint32_t width = 0,
      std::uint32_t height = 0,
      std::uint32_t format = 0,
      bool dynamicUsage = false
    );

    /**
     * Releases retained texture/context ownership and unlinks this sheet from
     * its intrusive list.
     */
    ~CD3DDynamicTextureSheet() override;

    /**
     * Copies retained texture width/height into caller output.
     */
    moho::math::Vector3f* GetDimensions(moho::math::Vector3f* outDimensions) override;

    /**
     * Writes zeroed original-dimensions payload into caller output lane.
     */
    moho::math::Vector2i* GetOriginalDimensions(moho::math::Vector2i* outDimensions) override;

    /**
     * Returns retained texture byte-size metadata from wrapped texture context.
     */
    int GetTextureSizeInBytes() override;

    /**
     * boost::shared_ptr<scfa::gal::TextureD3D9> &
     *
     * Copies retained texture ownership into caller storage.
     */
    TextureHandle& GetTexture(TextureHandle& outTexture) override;

    /**
     * Locks the full texture level and returns mapped pitch + byte pointer.
     */
    bool Lock(std::uint32_t* outPitch, void** outBits) override;

    /**
     * Locks one caller-provided texture rectangle and returns pitch + byte pointer.
     */
    bool LockRect(const RECT* rect, std::uint32_t* outPitch, void** outBits) override;

    /**
     * Unlocks retained texture level 0.
     */
    bool Unlock() override;

    /**
     * Reads raw texture bytes from archive and recreates the wrapped texture.
     */
    bool ReadFromArchive(scfa::BinaryReader* reader) override;

    /**
     * Saves retained texture bytes to stream, with optional byte-count prefix.
     */
    bool SaveToArchive(scfa::Stream* stream, bool writeSizeHeader) override;

    /**
     * Recreates retained texture ownership from the current texture context;
     * a gal error is fatal (`scfa::Die`). Always returns true.
     */
    bool CreateTexture();

  public:
    TDatListItem<CD3DDynamicTextureSheet, void> mLink; // +0x04
    CD3DDevice* mDevice;                               // +0x0C
    TextureHandle mTexture;                            // +0x10
    scfa::gal::TextureContext mContext;                // +0x18
    bool mArchiveTextureMode;                          // +0x6C
    std::uint8_t mPad6D[0x03];                         // +0x6D
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CD3DDynamicTextureSheet::TextureHandle) == 0x08,
    "CD3DDynamicTextureSheet::TextureHandle size must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDynamicTextureSheet, mLink) == 0x04,
    "CD3DDynamicTextureSheet::mLink offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDynamicTextureSheet, mDevice) == 0x0C,
    "CD3DDynamicTextureSheet::mDevice offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDynamicTextureSheet, mTexture) == 0x10,
    "CD3DDynamicTextureSheet::mTexture offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDynamicTextureSheet, mContext) == 0x18,
    "CD3DDynamicTextureSheet::mContext offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDynamicTextureSheet, mArchiveTextureMode) == 0x6C,
    "CD3DDynamicTextureSheet::mArchiveTextureMode offset must be 0x6C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CD3DDynamicTextureSheet) == 0x70, "CD3DDynamicTextureSheet size must be 0x70");
} // namespace moho
