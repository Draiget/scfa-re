// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <d3d9.h>

#include "scfa/gal/D3D9Utils.h"
#include "scfa/gal/IndexBuffer.hpp"
#include "scfa/gal/IndexBufferContext.hpp"

namespace scfa::gal
{
  class IndexBufferD3D9 : public IndexBuffer
  {
  public:
    /**
     * Initializes one empty D3D9 index-buffer wrapper with default context
     * and cleared native/lock tracking lanes.
     */
    IndexBufferD3D9();

    /**
     * Initializes one D3D9 index-buffer wrapper and binds the provided
     * context/native buffer payload.
     */
    IndexBufferD3D9(const IndexBufferContext* context, IDirect3DIndexBuffer9* d3dIndexBuffer);

    /**
     * Releases the native index buffer and resets the context.
     */
    ~IndexBufferD3D9() override;

    /**
     * Returns the context the buffer was created from.
     */
    IndexBufferContext* GetContext() override;

    /**
     * Locks the underlying D3D9 index buffer and returns mapped index data.
     */
    std::int16_t* Lock(unsigned int offset, unsigned int size, MohoD3DLockFlags lockFlags) override;

    /**
     * Unlocks the underlying D3D9 index buffer and clears lock-tracking state.
     */
    void Unlock() override;

    /**
     * Returns the retained D3D9 index-buffer handle and throws when unset.
     */
    IDirect3DIndexBuffer9* GetBuffer();

    /**
     * Releases any previous native index-buffer handle, resets context lanes,
     * then assigns one new context + native buffer payload.
     */
    std::uint32_t SetBuffer(const IndexBufferContext* context, IDirect3DIndexBuffer9* d3dIndexBuffer);

    /**
     * Releases the native index buffer and restores the default context.
     */
    void ResetBufferState();

  public:
    IndexBufferContext context_{};                    // +0x04
    IDirect3DIndexBuffer9* d3dIndexBuffer_ = nullptr; // +0x14
    bool locked_ = false;                             // +0x18
    std::uint8_t lockPadding_[3]{};                   // +0x19
    std::int16_t* indexData_ = nullptr;               // +0x1C
  };

  SCFA_LAYOUT_ASSERT(offsetof(IndexBufferD3D9, context_) == 0x04, "IndexBufferD3D9::context_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(IndexBufferD3D9, d3dIndexBuffer_) == 0x14,
    "IndexBufferD3D9::d3dIndexBuffer_ offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(offsetof(IndexBufferD3D9, locked_) == 0x18, "IndexBufferD3D9::locked_ offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(IndexBufferD3D9, indexData_) == 0x1C, "IndexBufferD3D9::indexData_ offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(sizeof(IndexBufferD3D9) == 0x20, "IndexBufferD3D9 size must be 0x20");
} // namespace scfa::gal
