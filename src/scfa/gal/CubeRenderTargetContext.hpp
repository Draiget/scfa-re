// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace scfa::gal
{
  class CubeRenderTargetContext
  {
  public:
    /**
     * Initializes cube render-target context dimensions/format lanes to zero.
     */
    CubeRenderTargetContext();

    /**
     * Initializes cube render-target context with explicit dimension and format.
     */
    CubeRenderTargetContext(std::uint32_t dimension, std::uint32_t format);

    /**
     * Copies cube render-target dimension and format lanes from another
     * context instance.
     */
    CubeRenderTargetContext& AssignFrom(const CubeRenderTargetContext& other);

    /**
     * The scalar-deleting thunk reuses this destructor body.
     */
    virtual ~CubeRenderTargetContext();

  public:
    std::uint32_t dimension_ = 0; // +0x04
    std::uint32_t format_ = 0;    // +0x08
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CubeRenderTargetContext, dimension_) == 0x04,
    "CubeRenderTargetContext::dimension_ offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CubeRenderTargetContext, format_) == 0x08,
    "CubeRenderTargetContext::format_ offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CubeRenderTargetContext) == 0x0C, "CubeRenderTargetContext size must be 0x0C");
} // namespace scfa::gal
