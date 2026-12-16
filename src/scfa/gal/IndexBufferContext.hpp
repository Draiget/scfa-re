// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace scfa::gal
{
  class IndexBufferContext
  {
  public:
    /**
     * Initializes index-buffer context metadata lanes to zero.
     */
    IndexBufferContext();

    /**
     * Initializes index-buffer context lanes from explicit
     * `size/format/type` payload values.
     */
    IndexBufferContext(std::uint32_t size, std::uint32_t format, std::uint32_t type);

    /**
     * Copies index-buffer metadata payload lanes from another context.
     */
    IndexBufferContext& AssignFrom(const IndexBufferContext& other);

    virtual ~IndexBufferContext();

  public:
    std::uint32_t format_ = 0; // +0x04
    std::uint32_t size_ = 0;   // +0x08
    std::uint32_t type_ = 0;   // +0x0C
  };

  SCFA_LAYOUT_ASSERT(offsetof(IndexBufferContext, format_) == 0x04, "IndexBufferContext::format_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(IndexBufferContext, size_) == 0x08, "IndexBufferContext::size_ offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(IndexBufferContext, type_) == 0x0C, "IndexBufferContext::type_ offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(sizeof(IndexBufferContext) == 0x10, "IndexBufferContext size must be 0x10");
} // namespace scfa::gal
