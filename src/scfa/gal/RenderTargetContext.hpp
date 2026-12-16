// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace scfa::gal
{
  class RenderTargetContext
  {
  public:
    /**
     * Initializes render-target context dimensions/format lanes to zero.
     */
    RenderTargetContext();

    /**
     * Initializes render-target context with explicit width, height, and
     * format lanes.
     */
    RenderTargetContext(std::uint32_t width, std::uint32_t height, std::uint32_t format);

    /**
     * Copies render-target width/height/format lanes from another context.
     */
    RenderTargetContext(const RenderTargetContext& other);

    /**
     * Owns the scalar-deleting destructor thunk for render-target context handles.
     */
    virtual ~RenderTargetContext();

  public:
    std::uint32_t width_ = 0;  // +0x04
    std::uint32_t height_ = 0; // +0x08
    std::uint32_t format_ = 0; // +0x0C
  };

  SCFA_LAYOUT_ASSERT(offsetof(RenderTargetContext, width_) == 0x04, "RenderTargetContext::width_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(RenderTargetContext, height_) == 0x08,
    "RenderTargetContext::height_ offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RenderTargetContext, format_) == 0x0C,
    "RenderTargetContext::format_ offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RenderTargetContext) == 0x10, "RenderTargetContext size must be 0x10");
} // namespace scfa::gal
