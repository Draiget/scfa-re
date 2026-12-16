// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace scfa::gal
{
  class VertexBufferContext
  {
  public:
    /**
     * Initializes vertex-buffer context metadata lanes to zero.
     */
    VertexBufferContext();

    /**
     * Initializes vertex-buffer context lanes from explicit
     * `vertexCount/stride/type/usage` payload values.
     */
    VertexBufferContext(std::uint32_t vertexCount, std::uint32_t stride, std::uint32_t type, std::uint32_t usage);

    virtual ~VertexBufferContext();

    /**
     * Copies vertex-buffer metadata payload lanes from another context.
     */
    VertexBufferContext& AssignFrom(const VertexBufferContext& other);

  public:
    std::uint32_t type_ = 0;  // +0x04
    std::uint32_t usage_ = 0; // +0x08
    // The buffer is `vertexCount_ * stride_` bytes (`CreateVertexBuffer`), and
    // the stream setter binds `stride_` to `IASetVertexBuffers` and scales the
    // start vertex by it.
    std::uint32_t vertexCount_ = 0; // +0x0C
    std::uint32_t stride_ = 0;      // +0x10
  };

  SCFA_LAYOUT_ASSERT(offsetof(VertexBufferContext, type_) == 0x04, "VertexBufferContext::type_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(VertexBufferContext, usage_) == 0x08, "VertexBufferContext::usage_ offset must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(VertexBufferContext, vertexCount_) == 0x0C,
    "VertexBufferContext::vertexCount_ offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(VertexBufferContext, stride_) == 0x10,
    "VertexBufferContext::stride_ offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(VertexBufferContext) == 0x14, "VertexBufferContext size must be 0x14");
} // namespace scfa::gal
