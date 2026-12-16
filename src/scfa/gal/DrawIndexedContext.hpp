// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/gal/DrawContext.hpp"

namespace scfa::gal
{
  /**
   * One indexed draw: `Device::DrawIndexedPrimitive` (slot 46) takes it.
   * The fields are the arguments of `IDirect3DDevice9::DrawIndexedPrimitive`,
   * except that the index count stands where the primitive count goes.
   */
  class DrawIndexedContext
  {
  public:
    /**
     * Zeroes every field.
     */
    DrawIndexedContext();

    /**
     * A draw whose minimum vertex index is zero.
     */
    DrawIndexedContext(
      DrawContext::TOPOLOGY topology,
      std::uint32_t vertexCount,
      std::uint32_t indexCount,
      std::uint32_t startIndex,
      std::uint32_t baseVertexIndex
    );

    /**
     * A draw with an explicit minimum vertex index.
     */
    DrawIndexedContext(
      DrawContext::TOPOLOGY topology,
      std::uint32_t minVertexIndex,
      std::uint32_t vertexCount,
      std::uint32_t indexCount,
      std::uint32_t startIndex,
      std::int32_t baseVertexIndex
    );

    /**
     * Restores the DrawIndexedContext vtable.
     */
    virtual ~DrawIndexedContext();

    /**
     * The number of primitives `indexCount_` indices make in this
     * topology.
     */
    [[nodiscard]] std::uint32_t GetPrimitiveCount() const;

    DrawContext::TOPOLOGY topology_; // +0x04
    std::uint32_t minVertexIndex_;   // +0x08
    std::uint32_t vertexCount_;      // +0x0C
    std::uint32_t indexCount_;       // +0x10 D3D10 DrawIndexed takes it as is; D3D9 converts it
    std::uint32_t startIndex_;       // +0x14
    std::int32_t baseVertexIndex_;   // +0x18
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(DrawIndexedContext, topology_) == 0x04,
    "DrawIndexedContext::topology_ offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(DrawIndexedContext, indexCount_) == 0x10,
    "DrawIndexedContext::indexCount_ offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(DrawIndexedContext, baseVertexIndex_) == 0x18,
    "DrawIndexedContext::baseVertexIndex_ offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(sizeof(DrawIndexedContext) == 0x1C, "DrawIndexedContext size must be 0x1C");
} // namespace scfa::gal
