// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <d3d10.h>

#include "scfa/gal/DepthStencilTarget.hpp"
#include "scfa/gal/DepthStencilTargetContext.hpp"

namespace scfa::gal
{
  class DepthStencilTargetD3D10 : public DepthStencilTarget
  {
  public:
    /**
     * Initializes one D3D10 depth-stencil wrapper from context + texture/DSV/SRV lanes.
     */
    DepthStencilTargetD3D10(
      const DepthStencilTargetContext* context,
      ID3D10Texture2D* depthStencilTexture,
      ID3D10DepthStencilView* depthStencilView,
      ID3D10ShaderResourceView* shaderResourceView
    );

    ~DepthStencilTargetD3D10() override;

    /**
     * Returns the embedded depth-stencil context lane at `this+0x04`.
     */
    DepthStencilTargetContext* GetContext() override;

    /**
     * Releases retained depth-stencil texture/view pointers and resets context lanes.
     */
    void DestroyState();

    /**
     * Validates and returns the retained depth-stencil-view lane.
     */
    ID3D10DepthStencilView* GetDepthStencilViewOrThrow();

    /**
     * Validates and returns the retained shader-resource-view lane.
     */
    ID3D10ShaderResourceView* GetShaderResourceViewOrThrow();

  public:
    DepthStencilTargetContext context_{};                    // +0x04
    ID3D10Texture2D* depthStencilTexture_ = nullptr;         // +0x18
    ID3D10DepthStencilView* depthStencilView_ = nullptr;     // +0x1C
    ID3D10ShaderResourceView* shaderResourceView_ = nullptr; // +0x20
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(DepthStencilTargetD3D10, context_) == 0x04,
    "DepthStencilTargetD3D10::context_ offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(DepthStencilTargetD3D10, depthStencilTexture_) == 0x18,
    "DepthStencilTargetD3D10::depthStencilTexture_ offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(DepthStencilTargetD3D10, depthStencilView_) == 0x1C,
    "DepthStencilTargetD3D10::depthStencilView_ offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(DepthStencilTargetD3D10, shaderResourceView_) == 0x20,
    "DepthStencilTargetD3D10::shaderResourceView_ offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(sizeof(DepthStencilTargetD3D10) == 0x24, "DepthStencilTargetD3D10 size must be 0x24");
} // namespace scfa::gal
