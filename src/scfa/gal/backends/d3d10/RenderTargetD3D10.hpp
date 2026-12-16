// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <d3d10.h>

#include "scfa/gal/RenderTarget.hpp"
#include "scfa/gal/RenderTargetContext.hpp"

namespace scfa::gal
{
  class RenderTargetD3D10 : public RenderTarget
  {
  public:
    /**
     * Initializes default context lanes and clears retained D3D10 pointers.
     */
    RenderTargetD3D10();

    /**
     * Initializes one render-target wrapper from retained texture/view pointers and
     * derives context width/height/format from the source texture descriptor.
     */
    RenderTargetD3D10(
      ID3D10Texture2D* renderTexture,
      ID3D10RenderTargetView* renderTargetView,
      ID3D10ShaderResourceView* shaderResourceView
    );

    /**
     * Initializes one render-target wrapper from caller-provided context metadata and
     * retained texture/view pointers.
     */
    RenderTargetD3D10(
      const RenderTargetContext* context,
      ID3D10Texture2D* renderTexture,
      ID3D10RenderTargetView* renderTargetView,
      ID3D10ShaderResourceView* shaderResourceView
    );

    ~RenderTargetD3D10() override;

    /**
     * Returns the embedded render-target context lane at `this+0x04`.
     */
    RenderTargetContext* GetContext() override;

    /**
     * D3D10 has no GDI-compatible surface to hand out: always null.
     */
    HDC GetDC() override;

    /**
     * Releases retained D3D10 resource/view pointers and resets context lanes.
     */
    void DestroyState();

    /**
     * Reinitializes state from retained texture/view pointers and rebuilds context
     * width/height/format from texture descriptor lanes.
     */
    void InitializeFromResource(
      ID3D10Texture2D* renderTexture,
      ID3D10RenderTargetView* renderTargetView,
      ID3D10ShaderResourceView* shaderResourceView
    );

    /**
     * Validates and returns the retained render-texture lane.
     */
    ID3D10Texture2D* GetRenderTextureOrThrow();

    /**
     * Validates and returns the retained render-target-view lane.
     */
    ID3D10RenderTargetView* GetRenderTargetViewOrThrow();

    /**
     * Validates and returns the retained shader-resource-view lane.
     */
    ID3D10ShaderResourceView* GetShaderResourceViewOrThrow();

  public:
    RenderTargetContext context_{};                          // +0x04
    ID3D10Texture2D* renderTexture_ = nullptr;               // +0x14
    ID3D10RenderTargetView* renderTargetView_ = nullptr;     // +0x18
    ID3D10ShaderResourceView* shaderResourceView_ = nullptr; // +0x1C
  };

  SCFA_LAYOUT_ASSERT(offsetof(RenderTargetD3D10, context_) == 0x04, "RenderTargetD3D10::context_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(RenderTargetD3D10, renderTexture_) == 0x14,
    "RenderTargetD3D10::renderTexture_ offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RenderTargetD3D10, renderTargetView_) == 0x18,
    "RenderTargetD3D10::renderTargetView_ offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RenderTargetD3D10, shaderResourceView_) == 0x1C,
    "RenderTargetD3D10::shaderResourceView_ offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RenderTargetD3D10) == 0x20, "RenderTargetD3D10 size must be 0x20");
} // namespace scfa::gal
