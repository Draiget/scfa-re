// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <d3d9.h>

#include "scfa/core/streams/MemBufferStream.h"
#include "scfa/gal/D3D9Utils.h"
#include "scfa/gal/Texture.hpp"
#include "scfa/gal/TextureContext.h"

namespace scfa::gal
{
  class TextureD3D9 : public Texture
  {
  public:
    /**
     * Initializes vtable/context/resource state for a new D3D9 texture wrapper.
     */
    TextureD3D9();

    /**
     * Initializes one texture wrapper and binds caller context plus
     * one native texture payload.
     */
    TextureD3D9(const TextureContext* context, IDirect3DBaseTexture9* texture);

    ~TextureD3D9() override;

    /**
     * Returns the embedded texture-context state block at `this+0x04`.
     */
    TextureContext* GetContext() override;

    /**
     * Locks one level of the 2D texture (the whole level when `rect` is
     * empty) and returns the mapping.
     */
    TextureLockRect Lock(int level, const RECT& rect, int flags) override;

    /**
     * Releases one mapping: `Unlock(lock.level)` through the vtable.
     */
    int Unlock(TextureLockRect lock) override;

    /**
     * Unlocks the active texture level and clears lock-tracking state.
     */
    int Unlock(int level) override;

    /**
     * Serializes level-0 texture surface bytes into the caller-provided memory buffer.
     */
    void SaveToBuffer(scfa::MemBuffer<char>* outBuffer) override;

    /**
     * Returns the texture as a 2D texture when the context type is 2D
     * (`1`), else null.
     */
    IDirect3DTexture9* GetTexture1() const;

    /**
     * Returns the texture as a cube texture when the context type is cube (`2` - `DeviceD3D9::CreateTexture` sets it
     * after D3DXCreateCubeTextureFromFileInMemoryEx), else null.
     */
    IDirect3DCubeTexture9* GetTexture2() const;

    /**
     * Returns the texture as a volume texture when the context type is volume
     * (`3`, set after D3DXCreateVolumeTextureFromFileInMemoryEx), else null.
     */
    IDirect3DVolumeTexture9* GetTexture3() const;

    /**
     * Resets texture resources and reinitializes context state.
     */
    void Reset();

    /**
     * Resets prior texture state, copies caller context metadata, assigns a
     * new native texture handle, and clears copied source-data lanes.
     */
    void SetTexture(const TextureContext* context, IDirect3DBaseTexture9* texture);

  public:
    TextureContext context_{};                 // +0x04
    IDirect3DBaseTexture9* texture_ = nullptr; // +0x58 2D, volume or cube by `context_.type_`
    bool locking_ = false;                     // +0x5C
    std::uint8_t lockPadding_[3]{};            // +0x5D
    int level_ = 0;                            // +0x60
  };

  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D9, context_) == 0x04, "TextureD3D9::context_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D9, texture_) == 0x58, "TextureD3D9::texture_ offset must be 0x58");
  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D9, locking_) == 0x5C, "TextureD3D9::locking_ offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(offsetof(TextureD3D9, level_) == 0x60, "TextureD3D9::level_ offset must be 0x60");
  SCFA_LAYOUT_ASSERT(sizeof(TextureD3D9) == 0x64, "TextureD3D9 size must be 0x64");
} // namespace scfa::gal
