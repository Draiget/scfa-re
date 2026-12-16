// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <d3d10.h>

#include "scfa/gal/PipelineState.hpp"

namespace scfa::gal
{
  class PipelineStateD3D10 : public PipelineState
  {
  public:
    /**
     * Initializes one pipeline-state bundle from a native D3D10 device and
     * builds both startup state packs.
     */
    explicit PipelineStateD3D10(ID3D10Device* device);

    /**
     * Creates the primary rasterizer/depth-stencil/blend/sampler state pack.
     */
    void CreateState1();

    /**
     * Creates the secondary rasterizer/depth-stencil/blend state pack.
     */
    void CreateState2();

    /**
     * Applies the primary pipeline-state pack onto the native D3D10 device.
     */
    void SetDeviceState();

    /**
     * Unbinds all 128 pixel-shader resource slots, one `PSSetShaderResources`
     * call per slot. `DeviceD3D10::ClearTextures` tail-calls it.
     */
    void ClearTextures();

    /**
     * Binds the secondary state pack: rasterizer, depth-stencil (stencil ref 0) and blend (no blend factor, full sample
     * mask). `DeviceD3D10::BeginTechnique` tail-calls it.
     */
    void BeginTechnique();

    /**
     * Nothing. `DeviceD3D10::EndTechnique` tail-calls it.
     */
    void EndTechnique();

    /**
     * Releases the device and both state packs.
     */
    ~PipelineStateD3D10() override;

  public:
    ID3D10Device* device_ = nullptr;                        // +0x04
    std::uint32_t samplerFilterToken_ = 15U;                // +0x08
    ID3D10RasterizerState* rasterizerState1_ = nullptr;     // +0x0C
    ID3D10DepthStencilState* depthStencilState1_ = nullptr; // +0x10
    ID3D10BlendState* blendState1_ = nullptr;               // +0x14
    ID3D10SamplerState* samplerState1_ = nullptr;           // +0x18
    ID3D10RasterizerState* rasterizerState2_ = nullptr;     // +0x1C
    ID3D10DepthStencilState* depthStencilState2_ = nullptr; // +0x20
    ID3D10BlendState* blendState2_ = nullptr;               // +0x24
  };

  SCFA_LAYOUT_ASSERT(offsetof(PipelineStateD3D10, device_) == 0x04, "PipelineStateD3D10::device_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, samplerFilterToken_) == 0x08,
    "PipelineStateD3D10::samplerFilterToken_ offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, rasterizerState1_) == 0x0C,
    "PipelineStateD3D10::rasterizerState1_ offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, depthStencilState1_) == 0x10,
    "PipelineStateD3D10::depthStencilState1_ offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, blendState1_) == 0x14,
    "PipelineStateD3D10::blendState1_ offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, samplerState1_) == 0x18,
    "PipelineStateD3D10::samplerState1_ offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, rasterizerState2_) == 0x1C,
    "PipelineStateD3D10::rasterizerState2_ offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, depthStencilState2_) == 0x20,
    "PipelineStateD3D10::depthStencilState2_ offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PipelineStateD3D10, blendState2_) == 0x24,
    "PipelineStateD3D10::blendState2_ offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(sizeof(PipelineStateD3D10) == 0x28, "PipelineStateD3D10 size must be 0x28");
} // namespace scfa::gal
