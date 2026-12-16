// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <d3d9.h>

#include "scfa/gal/DepthStencilTarget.hpp"
#include "scfa/gal/DepthStencilTargetContext.hpp"

namespace scfa::gal
{
  class DepthStencilTargetD3D9 : public DepthStencilTarget
  {
  public:
    /**
     * An empty depth-stencil target.
     */
    DepthStencilTargetD3D9();

    /**
     * Initializes one depth-stencil target object, default-constructs the
     * embedded context lane, and binds the provided context/surface payload.
     */
    DepthStencilTargetD3D9(const DepthStencilTargetContext* context, IDirect3DSurface9* depthStencilSurface);

    /**
     * Releases the surface.
     */
    ~DepthStencilTargetD3D9() override;

    /**
     * Releases the surface and empties the context. The destructor and
     * `SetSurface` inline it.
     */
    void Reset();

    /**
     * Returns the embedded depth-stencil context lane at `this+0x04`.
     */
    DepthStencilTargetContext* GetContext() override;

    /**
     * Returns the retained native depth-stencil surface lane at `this+0x18`.
     */
    IDirect3DSurface9* GetSurface() const;

    /**
     * Replaces the surface and the context.
     */
    void SetSurface(const DepthStencilTargetContext* context, IDirect3DSurface9* depthStencilSurface);

  public:
    DepthStencilTargetContext context_{};              // +0x04
    IDirect3DSurface9* depthStencilSurface_ = nullptr; // +0x18
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(DepthStencilTargetD3D9, context_) == 0x04,
    "DepthStencilTargetD3D9::context_ offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(DepthStencilTargetD3D9, depthStencilSurface_) == 0x18,
    "DepthStencilTargetD3D9::depthStencilSurface_ offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(sizeof(DepthStencilTargetD3D9) == 0x1C, "DepthStencilTargetD3D9 size must be 0x1C");
} // namespace scfa::gal
