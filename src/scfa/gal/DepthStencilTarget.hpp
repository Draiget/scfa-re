// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/utils/NonCopyable.h"
#include <memory>

namespace scfa::gal
{
  class DepthStencilTargetContext;

  /**
   * The backend-neutral depth/stencil target. `DepthStencilTargetD3D9` and
   * `DepthStencilTargetD3D10` implement it; `OutputContext::depthStencil` holds
   * one.
   */
  class DepthStencilTarget : private scfa::NonCopyable
  {
  public:
    /**
     * Installs the abstract depth-stencil-target vtable.
     */
    DepthStencilTarget();

    /**
     * Reinstalls the abstract vtable. The out-of-line body is what the derived
     * constructors' unwind funclets call; the derived destructors inline it.
     */
    virtual ~DepthStencilTarget() = 0;

    /**
     * Creates one depth/stencil target on the active device - slot 13
     * (`[vtbl+0x34]`) of `Device::GetInstance()`.
     */
    static std::shared_ptr<DepthStencilTarget> Create(const DepthStencilTargetContext& context);

    /**
     * Returns the creation descriptor the target was built from.
     */
    virtual DepthStencilTargetContext* GetContext() = 0;
  };

  SCFA_LAYOUT_ASSERT(sizeof(DepthStencilTarget) == 0x04, "DepthStencilTarget size must be 0x04");
} // namespace scfa::gal
