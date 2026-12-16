// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <d3d10.h>

#include "scfa/core/streams/MemBufferStream.h"
#include "scfa/gal/Texture.hpp"
#include "scfa/gal/TextureContext.h"
#include "platform/Platform.h"

namespace scfa::gal
{
  class TextureD3D10 : public Texture
  {
  public:
    /**
     * Initializes vtable/context lanes and clears retained texture lock/state members.
     */
    TextureD3D10();

    /**
     * Initializes one D3D10 texture wrapper from caller context + retained texture/SRV
     * handles, then rebuilds mip/format-dependent lock state.
     */
    TextureD3D10(const TextureContext* context, ID3D10Texture2D* texture, ID3D10ShaderResourceView* shaderResourceView);

    ~TextureD3D10() override;

    /**
     * Returns the embedded texture-context lane at `this+0x04`.
     */
    TextureContext* GetContext() override;

    /**
     * Maps one texture level (the rect is ignored - D3D10 maps whole
     * levels), records the mapping in `lockHistory_[level]` and returns it.
     */
    TextureLockRect Lock(int level, const RECT& rect, int flags) override;

    /**
     * Releases one mapping: `Unlock(lock.level)` through the vtable.
     */
    int Unlock(TextureLockRect lock) override;

    /**
     * Unmaps one texture level and clears lock-tracking state lanes.
     */
    int Unlock(int level) override;

    /**
     * Serializes texture bytes into the caller-provided memory buffer.
     */
    void SaveToBuffer(scfa::MemBuffer<char>* outBuffer) override;

    /**
     * Validates and returns the retained shader-resource-view lane.
     */
    ID3D10ShaderResourceView* GetShaderResourceViewOrThrow();

    /**
     * Validates and returns the retained texture lane.
     */
    ID3D10Texture2D* GetTextureOrThrow();

    /**
     * Releases retained texture/state resources and resets texture context lanes.
     */
    void DestroyState();

    /**
     * Rebuilds texture wrapper state from caller context + texture/SRV handles and
     * allocates per-level lock-history storage.
     */
    void InitializeState(
      const TextureContext* context,
      ID3D10Texture2D* texture,
      ID3D10ShaderResourceView* shaderResourceView
    );

  public:
    TextureContext context_{};                               // +0x04
    ID3D10Texture2D* texture_ = nullptr;                     // +0x58
    ID3D10Texture2D* stagingTexture_ = nullptr;              // +0x5C
    ID3D10ShaderResourceView* shaderResourceView_ = nullptr; // +0x60
    bool lockActive_ = false;                                // +0x64
    std::uint8_t lockPadding_[3]{};                          // +0x65
    int lockLevel_ = 0;                                      // +0x68
    TextureLockRect* lockHistory_ = nullptr;                 // +0x6C
    int contextFormatBackup_ = 0;                            // +0x70
  };

  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D10, context_) == 0x04, "TextureD3D10::context_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D10, texture_) == 0x58, "TextureD3D10::texture_ offset must be 0x58");
  SCFA_LAYOUT_ASSERT(
    offsetof(TextureD3D10, stagingTexture_) == 0x5C,
    "TextureD3D10::stagingTexture_ offset must be 0x5C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(TextureD3D10, shaderResourceView_) == 0x60,
    "TextureD3D10::shaderResourceView_ offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D10, lockActive_) == 0x64, "TextureD3D10::lockActive_ offset must be 0x64");
  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D10, lockLevel_) == 0x68, "TextureD3D10::lockLevel_ offset must be 0x68");
  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D10, lockHistory_) == 0x6C, "TextureD3D10::lockHistory_ offset must be 0x6C");
  SCFA_LAYOUT_ASSERT(
    offsetof(TextureD3D10, contextFormatBackup_) == 0x70,
    "TextureD3D10::contextFormatBackup_ offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(sizeof(TextureD3D10) == 0x74, "TextureD3D10 size must be 0x74");
} // namespace scfa::gal
