// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>

#include "moho/render/camera/GeomCamera3.h"

namespace moho
{
  class TerrainCommon;

  class CD3DDepthStencil;
  class CD3DRenderTarget;
  class ID3DVertexSheet;

  /**
   * One viewport's shadow-map renderer: the render targets the shadow depth is
   * drawn into, the light-space camera it is drawn with, and the fullscreen
   * quad used by the blur passes.
   *
   * 8-byte aligned. The constructor puts the first field at +0x08 and never
   * writes +0x04 - the hole MSVC leaves after the vfptr of an 8-aligned class -
   * and WRenViewport, which embeds one at +0x4F0, is allocated with
   * operator new(0x21A8) although its last field ends at +0x21A4. The
   * alignment comes from mCamera: GeomCamera3's CGeomSolid3 planes are an
   * 8-aligned fastvector_n.
   */
  /**
   * Added in our engine implementation (the map editor's mesh terrain): a height range the shadow map must also hold,
   * besides the height field's. Ground drawn as models (a mesh map's patches) can lie below or above the height
   * field, and the light camera fitted to the height field alone leaves it past its far plane, all in shadow. Empty
   * (min > max) when nothing asks for it.
   */
  extern float ren_ShadowExtraMinY;
  extern float ren_ShadowExtraMaxY;

  class Shadow
  {
  public:
    Shadow();

    /**
     * Releases every held render resource through the shared reset path.
     */
    virtual ~Shadow();

    /**
     * Rebuilds the shadow render resources for one fidelity level. Latches the current
     * `ren_ShadowSize`/`ren_ShadowBlur` tuning, releases whatever was held before, and - when fidelity is non-zero.
     */
    int Init(int fidelity);

    /**
     * Builds the light-space camera the shadow map is rendered with, and reports whether there is anything to render.
     * Clips the view frustum against the terrain, fits an orthographic light volume to whatever survives.
     */
    bool PrepareLightCamera(const GeomCamera3& viewCamera, const moho::math::Vector3f& sunDirection, float zoom);

    /**
     * Draws the shadow map: terrain depth then meshes, from the light
     * camera, followed by the separable variance blur when it is enabled.
     */
    void RenderShadowMap(TerrainCommon* terrain, const GeomCamera3& viewCamera);

    /**
     * The frame's shadow pass: rebuild on a tuning change, derive the light
     * camera, draw the map.
     */
    void RenderFrameShadows(TerrainCommon* terrain, const GeomCamera3& viewCamera, float zoom);

    /**
     * Clears the cached fidelity/blur/size settings and releases every render resource the shadow renderer holds.
     * Reached from the destructor, from `Init`, and from `WRenViewport::D3DWindowOnDeviceExit`.
     */
    int ReleaseRenderResources() noexcept;

    /**
     * Returns a retained copy of the shadow-map render target so a shader
     * variable can sample it.
     */
    std::shared_ptr<CD3DRenderTarget>& GetShadowMap(std::shared_ptr<CD3DRenderTarget>& outShadowMap) const;

    /**
     * The texture the terrain lighting passes sample: the second blur target
     * when blur is on, otherwise the raw shadow map, as a retained copy.
     */
    [[nodiscard]] std::shared_ptr<CD3DRenderTarget> GetShadowTexture() const;

  public:
    // +0x04 is the hole MSVC leaves after the vfptr of an 8-aligned class
    // (see the class comment): the constructor never writes it.
    std::int32_t mShadowFidelity;     // +0x08
    bool mShadowBlurEnabled;          // +0x0C
    std::uint8_t mPadding0D_0F[0x03]; // +0x0D
    std::int32_t mShadowSize;         // +0x10

    // Set to 1 by the light/camera setup immediately after GeomCamera3::Init
    // succeeds, and cleared at its entry. The render pass branches on it: set
    // means draw the shadow map, clear means only clear the targets for this
    // frame.
    bool mShadowCameraValid;          // +0x14
    std::uint8_t mPadding15_17[0x03]; // +0x15

    GeomCamera3 mCamera; // +0x18

    // Drawn into by the render pass and sampled by the mesh/terrain shaders
    // through GetShadowMap.
    std::shared_ptr<CD3DRenderTarget> mShadowMap; // +0x2E0

    // Blur ping-pong targets; only allocated when mShadowBlurEnabled.
    std::shared_ptr<CD3DRenderTarget> mBlurTargetA; // +0x2E8
    std::shared_ptr<CD3DRenderTarget> mBlurTargetB; // +0x2F0

    std::shared_ptr<CD3DDepthStencil> mDepthStencil; // +0x2F8

    // Unit quad the blur passes draw; built once by Init.
    std::shared_ptr<ID3DVertexSheet> mQuadVertexSheet; // +0x300

    // Two further reference-counted slots. The constructor null-clears them and
    // the reset helper releases them exactly like the five above, so they are
    // handles of the same shape - but no function in this binary reads or
    // writes either one, so their pointee type cannot be named yet.
    std::shared_ptr<void> mUnreferencedResources[2]; // +0x308, +0x310
  };

  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mShadowFidelity) == 0x08, "Shadow::mShadowFidelity offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mShadowBlurEnabled) == 0x0C, "Shadow::mShadowBlurEnabled offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mShadowSize) == 0x10, "Shadow::mShadowSize offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mShadowCameraValid) == 0x14, "Shadow::mShadowCameraValid offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mCamera) == 0x18, "Shadow::mCamera offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mShadowMap) == 0x2E0, "Shadow::mShadowMap offset must be 0x2E0");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mBlurTargetA) == 0x2E8, "Shadow::mBlurTargetA offset must be 0x2E8");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mBlurTargetB) == 0x2F0, "Shadow::mBlurTargetB offset must be 0x2F0");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mDepthStencil) == 0x2F8, "Shadow::mDepthStencil offset must be 0x2F8");
  SCFA_LAYOUT_ASSERT(offsetof(Shadow, mQuadVertexSheet) == 0x300, "Shadow::mQuadVertexSheet offset must be 0x300");
  SCFA_LAYOUT_ASSERT(
    offsetof(Shadow, mUnreferencedResources) == 0x308,
    "Shadow::mUnreferencedResources offset must be 0x308"
  );
  SCFA_LAYOUT_ASSERT(sizeof(Shadow) == 0x318, "Shadow size must be 0x318");
  static_assert(alignof(Shadow) == 8, "Shadow must be 8-aligned");

  /**
   * Added in our engine implementation (`ren_ShadowCascades`): the shadow textures' width in texels. With cascades on
   * it is the 2x2 atlas of `mShadowSize` tiles (scfa/gal/effects/ShadowCascades.h), otherwise `mShadowSize`.
   */
  [[nodiscard]] int ShadowTextureSize(const Shadow& shadow);

  /**
   * Added in our engine implementation (`ren_ShadowCascades`): texels across the whole-view shadow map, the space the
   * effects' shadow coordinates are in: its atlas tile's viewport with cascades on.
   */
  [[nodiscard]] int ShadowMapTexels(const Shadow& shadow);
} // namespace moho
