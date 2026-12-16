// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <d3d10.h>

#include "scfa/gal/D3D9Utils.h"
#include "scfa/gal/VertexBuffer.hpp"
#include "scfa/gal/VertexBufferContext.hpp"

namespace scfa
{
  namespace gal
  {
    class VertexBufferD3D10 : public VertexBuffer
    {
    public:
      /**
       * Initializes one empty D3D10 vertex-buffer wrapper with default context
       * and cleared native/staging/lock tracking lanes.
       */
      VertexBufferD3D10();

      /**
       * Initializes one D3D10 vertex-buffer wrapper from context + native/staging handles.
       */
      VertexBufferD3D10(
        const VertexBufferContext* context,
        ID3D10Device* nativeDevice,
        ID3D10Buffer* nativeBuffer,
        ID3D10Buffer* stagingBuffer
      );
      /**
       * Releases the device buffers and resets the context.
       */
      ~VertexBufferD3D10() override;
      /**
       * Returns the context the buffer was created from.
       */
      VertexBufferContext* GetContext() override;
      /**
       * std::uint32_t,std::uint32_t,unsigned int Maps the staging buffer with map-flag conversion and returns mapped
       * pointer plus caller byte offset.
       */
      void* Lock(unsigned int offset, unsigned int size, MohoD3DLockFlags lockFlags) override;

      /**
       * Unmaps the staging lane and dispatches one native copy from staging to GPU buffer.
       */
      void Unlock() override;

      /**
       * Releases retained D3D10 buffer/device lanes and resets context metadata.
       */
      void DestroyState();

      /**
       * Validates and returns the retained native vertex-buffer handle lane.
       */
      ID3D10Buffer* GetNativeBufferOrThrow();

    public:
      VertexBufferContext context_{};         // +0x04
      ID3D10Buffer* nativeBuffer_ = nullptr;  // +0x18
      ID3D10Buffer* stagingBuffer_ = nullptr; // +0x1C what Lock maps; Unlock copies it into nativeBuffer_
      ID3D10Device* nativeDevice_ = nullptr;  // +0x20 held (AddRef) for that copy
      bool locked_ = false;                   // +0x24
      std::uint8_t lockPadding_[3]{};         // +0x25
      void* mappedData_ = nullptr;            // +0x28
    };

    SCFA_LAYOUT_ASSERT(
      offsetof(VertexBufferD3D10, context_) == 0x04,
      "VertexBufferD3D10::context_ offset must be 0x04"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(VertexBufferD3D10, nativeBuffer_) == 0x18,
      "VertexBufferD3D10::nativeBuffer_ offset must be 0x18"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(VertexBufferD3D10, stagingBuffer_) == 0x1C,
      "VertexBufferD3D10::stagingBuffer_ offset must be 0x1C"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(VertexBufferD3D10, nativeDevice_) == 0x20,
      "VertexBufferD3D10::nativeDevice_ offset must be 0x20"
    );
    SCFA_LAYOUT_ASSERT(offsetof(VertexBufferD3D10, locked_) == 0x24, "VertexBufferD3D10::locked_ offset must be 0x24");
    SCFA_LAYOUT_ASSERT(
      offsetof(VertexBufferD3D10, mappedData_) == 0x28,
      "VertexBufferD3D10::mappedData_ offset must be 0x28"
    );
    SCFA_LAYOUT_ASSERT(sizeof(VertexBufferD3D10) == 0x2C, "VertexBufferD3D10 size must be 0x2C");
  } // namespace gal
} // namespace scfa
