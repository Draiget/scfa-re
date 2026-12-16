// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <d3d9.h>

#include "scfa/gal/D3D9Utils.h"
#include "scfa/gal/VertexBuffer.hpp"
#include "scfa/gal/VertexBufferContext.hpp"

namespace scfa::gal
{
  class VertexBufferD3D9 : public VertexBuffer
  {
  public:
    /**
     * Initializes one empty D3D9 vertex-buffer wrapper with default
     * context/resource lanes.
     */
    VertexBufferD3D9();

    /**
     * Initializes one D3D9 vertex-buffer wrapper and binds the provided
     * context/native buffer payload.
     */
    VertexBufferD3D9(const VertexBufferContext* context, IDirect3DVertexBuffer9* d3dVertexBuffer);

    /**
     * Releases the native vertex buffer and resets the context.
     */
    ~VertexBufferD3D9() override;

    /**
     * Returns the context the buffer was created from.
     */
    VertexBufferContext* GetContext() override;

    /**
     * Locks the underlying D3D9 vertex buffer and returns mapped vertex data.
     */
    void* Lock(unsigned int offset, unsigned int size, MohoD3DLockFlags lockFlags) override;

    /**
     * Unlocks the underlying D3D9 vertex buffer and clears lock-tracking state.
     */
    void Unlock() override;

    /**
     * Returns the retained D3D9 vertex-buffer handle and throws when unset.
     */
    IDirect3DVertexBuffer9* GetD3D();

    /**
     * Releases any previous native vertex-buffer handle, resets context
     * lanes, then assigns one new context + native buffer payload.
     */
    void SetBuffer(const VertexBufferContext* context, IDirect3DVertexBuffer9* d3dVertexBuffer);

    /**
     * Releases any retained native vertex-buffer handle and restores
     * the embedded context lanes to default values.
     */
    void ResetBufferState();

  public:
    VertexBufferContext context_{};                     // +0x04
    IDirect3DVertexBuffer9* d3dVertexBuffer_ = nullptr; // +0x18
    bool locked_ = false;                               // +0x1C
    std::uint8_t lockPadding_[3]{};                     // +0x1D
    void* mappedData_ = nullptr;                        // +0x20
  };

  SCFA_LAYOUT_ASSERT(offsetof(VertexBufferD3D9, context_) == 0x04, "VertexBufferD3D9::context_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(VertexBufferD3D9, d3dVertexBuffer_) == 0x18,
    "VertexBufferD3D9::d3dVertexBuffer_ offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(offsetof(VertexBufferD3D9, locked_) == 0x1C, "VertexBufferD3D9::locked_ offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(
    offsetof(VertexBufferD3D9, mappedData_) == 0x20,
    "VertexBufferD3D9::mappedData_ offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(sizeof(VertexBufferD3D9) == 0x24, "VertexBufferD3D9 size must be 0x24");
} // namespace scfa::gal
