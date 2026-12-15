// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include <memory>
#include "scfa/core/containers/FastVector.h"
#include "scfa/gal/Matrix.h"
#include "legacy/containers/String.h"
#include "moho/render/camera/VTransform.h"
#include "moho/terrain/TerrainCommon.h"
#include "moho/terrain/splat/CWldSplat.h"

namespace scfa::gal
{
  class Texture;
}

namespace moho
{
  class CD3DRenderTarget;
  class ID3DRenderTarget;
  class CWldTerrainDecal;
  class MeshRenderer;

  class CD3DDynamicTextureSheet;
  class CD3DIndexSheet;
  class CD3DPrimBatcher;
  class CD3DVertexSheet;
  class CTesselator;
  struct GeomCamera3;
  class IWldTerrainRes;

  /**
   * Draw parameters for one terrain technique pass - the argument block of
   * `IRenTerrain` vtable slot 7 (`CondDrawTerrainTechnique`), shared by every
   * fidelity class that overrides that slot.
   *
   * Those tile exactly: a 28-byte fa::string ends at 0x1C, and 0x1C + 0x40 ==
   * 0x5C. The low-fidelity override reads the same three offsets.
   *
   * Note the offsets coincide with `GeomCamera3` (projection +0x1C, view
   * +0x5C), because a `VTransform` is also 0x1C bytes. It is not a camera:
   * +0x18 there is `pos_.z`.
   */
  struct STerrainTechniqueDrawParams
  {
    fa::string mTechniqueName; // +0x00
    VMatrix4 mProjection;      // +0x1C
    VMatrix4 mView;            // +0x5C
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(STerrainTechniqueDrawParams, mTechniqueName) == 0x00,
    "STerrainTechniqueDrawParams::mTechniqueName offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(STerrainTechniqueDrawParams, mProjection) == 0x1C,
    "STerrainTechniqueDrawParams::mProjection offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(STerrainTechniqueDrawParams, mView) == 0x5C,
    "STerrainTechniqueDrawParams::mView offset must be 0x5C"
  );

  /**
   * Medium-fidelity terrain renderer runtime.
   */
  class MediumFidelityTerrain : public TerrainCommon
  {
  public:
    /**
     * Initializes medium-fidelity terrain ownership lanes and both inline
     * patch-index vector stores.
     */
    MediumFidelityTerrain();

    /**
     * Tears down medium-fidelity terrain resources, restores inline vector
     * storage ownership, and then dispatches base teardown.
     */
    ~MediumFidelityTerrain() override;

    /**
     * Runs the medium-fidelity terrain destructor lane and conditionally frees
     * the object storage when the delete flag requests heap release.
     */
    static MediumFidelityTerrain* DeleteWithFlag(MediumFidelityTerrain* object, std::uint8_t deleteFlags) noexcept;

    /**
     * Primary vtable slot 1.
     *
     * Reports medium fidelity, which `IRenTerrain::Create` encodes as level 1.
     */
    [[nodiscard]] bool IsFidelity(std::int32_t fidelity) const override;

    /**
     * Binds the terrain resource, clears shared medium-fidelity water/texture
     * helper lanes, then dispatches initialization.
     */
    bool Create(IWldTerrainRes* terrainResource) override;

    /**
     * Releases all owned tesselator/sheet lanes and clears the shared decal
     * mask ownership handle.
     */
    void Destroy() override;

    /**
     * Rebuilds medium-fidelity terrain tessellation/sheet lanes, fills dynamic
     * quad index buffers, and lazily initializes runtime texture helpers.
     */
    [[nodiscard]] bool Init() override;

    /**
     * Binds terrain shader texture lanes, writes terrain scale + viewport normalization constants, and forwards the
     * optional terrain-normal texture weak handle into the active terrain effect.
     */
    void LoadShaderVars(const std::shared_ptr<ID3DRenderTarget>& terrainNormalTexture);

    /**
     * Selects the `terrain` effect and binds all lighting shader vars from the active camera
     * (view/proj/half-angle/camera dir+pos) and terrain resource (lighting multiplier, sun dir/ambience/color,.
     */
    void LoadTerrainLighting(Shadow* shadowContext);

    /**
     * Primary vtable slot 5 (TerrainCommon slot 5). Per-frame render-context update. No-ops when `mTerrainResource` is
     * null.
     */
    void UpdateRenderContext(
      std::int32_t gameTick,
      float deltaSeconds,
      GeomCamera3* camera,
      const std::int32_t* viewportBlock,
      bool minimapPass,
      std::int32_t forceRegenerate
    ) override;

    /**
     * Draws one terrain triangle-list pass using `mTerrainIndexSheet` and `mTerrainVertexSheet` with
     * `(start=0, base=0)` and the index count clamped to active sheet capacity, aligned down to whole triangles.
     */
    void DrawTriangles();

    /**
     * Runs one full opaque terrain pass: rebinds lighting shader vars (no shadow source), selects the `terrain` effect
     * + caller technique, binds the overlay texture, loads the base terrain shader vars.
     */
    void DrawTerrain(std::shared_ptr<CD3DDynamicTextureSheet> overlayTexture, const fa::string* techniqueName) override;

    /**
     * Dispatches the shared medium-fidelity water alpha-mask lane for the
     * active terrain camera.
     */
    void DrawWaterLine(std::int32_t gameTick, float deltaSeconds) override;

    /**
     * Primary vtable slot 8 (RTTI dump slot 8). The terrain normal/decal render pass. Binds terrain lighting for the
     * shadow context.
     */
    bool DrawNormals(
      std::int32_t gameTick,
      float deltaSeconds,
      const std::shared_ptr<ID3DRenderTarget>& terrainNormalTexture,
      Shadow* shadowContext
    ) override;

    /**
     * Primary vtable slot 9 (RTTI dump slot 9). Debug normal-visualization pass invoked from DrawNormals under
     * `ren_ShowNormals`.
     */
    void DrawTerrainNormal(std::int32_t gameTick, float deltaSeconds) override;

    /**
     * Issues one terrain-skirt triangle-list draw for the medium-fidelity
     * terrain path when skirt rendering is enabled and index-lane constraints
     * are valid.
     */
    /**
     * Composites the water-albedo decals over the water surface.
     */
    void DrawWaterAlbedoDecals(std::int32_t gameTick, float deltaSeconds);

    /**
     * Primary vtable slot 11. Binds the water2 viewport scale/offset, issues the water surface pass, then composites
     * the water-albedo decals.
     */
    void DrawWaterTerrain(
      std::int32_t tick,
      float tickLerp,
      std::shared_ptr<ID3DRenderTarget> refractionTexture,
      std::shared_ptr<ID3DRenderTarget> reflectionTexture
    ) override;

    /**
     * Primary vtable slot 6.
     *
     * Depth-only terrain pass through the `TTerrainDepth` technique.
     */
    void DrawTerrainDepth(const GeomCamera3& camera) override;

    void DrawTerrainSkirt() override;

    /**
     * Primary vtable slot 7 (+0x1C). Draws one terrain pass under a caller-chosen technique, gated on `ren_Terrain`.
     * Only the params block is modeled; the dead leading argument has no observable effect.
     */
    void CondDrawTerrainTechnique(const STerrainTechniqueDrawParams& params) override;

    /** Primary vtable slot 14 (+0x38). Debug overlay pass (`ren_ShowDirtyTerrain`). */
    void DrawDirtyTerrain(CD3DPrimBatcher* primBatcher) override;

  private:
    /**
     * Draws every queued decal command whose decal type matches `decalType`. Selects the caller technique (or
     * `TDecalOverDraw` under `ren_DecalOverDraw`), then for each matching command binds the decal texture matrix.
     */
    void DrawDecalPass(std::int32_t gameTick, float lod, std::int32_t decalType, const char* techniqueName);

    /**
     * Uploads the composited splat-vertex lane into the overlay vertex sheet, selects the `TSplats` technique, binds
     * the shared texture-batcher composite texture into the decal albedo lane.
     */
    void DrawSplatComposite();

    /**
     * Draws every queued decal command of glowing type (`mType == 6`) with the `TDecalsGlow` technique (or
     * `TDecalOverDraw` under `ren_DecalOverDraw`): binds the decal matrix, slot-0 albedo texture, and decal alpha.
     */
    void DrawGlowingDecals(std::int32_t gameTick, float lod);

    /** Draws the normal-mapped decal commands (`mType == 2`, stopping at the first `mType == 7` sentinel). */
    void DrawNormalMappedDecals(std::int32_t gameTick, float lod);

  public:
    IWldTerrainRes* mTerrainResource;                                        // +0x0C
    std::int32_t mViewportOriginX;                                           // +0x10
    std::int32_t mViewportOriginY;                                           // +0x14
    std::int32_t mViewportWidth;                                             // +0x18
    std::int32_t mViewportHeight;                                            // +0x1C
    std::int32_t mViewportRenderWidth;                                       // +0x20
    std::int32_t mViewportRenderHeight;                                      // +0x24
    GeomCamera3* mCamera;                                                    // +0x28
    std::uint32_t mSkirtStartIndex = 0u;                                     // +0x2C
    std::uint32_t mUnknown30 = 0u;                                           // +0x30
    std::uint32_t mSkirtEndIndex = 0u;                                       // +0x34
    std::int32_t mSkirtEndVertex = 0;                                        // +0x38
    std::int32_t mSkirtBaseVertex = 0;                                       // +0x3C
    scfa::core::FastVectorN<TerrainDecalDrawCommand, 500> mDecalDrawCommands; // +0x40
    CTesselator* mTesselator;                                                // +0x2F30
    CD3DVertexSheet* mTerrainVertexSheet;                                    // +0x2F34
    CD3DIndexSheet* mTerrainIndexSheet;                                      // +0x2F38
    std::uint32_t mPad2F3C = 0u;                                             // +0x2F3C
    scfa::core::FastVectorN<CWldSplat::SplatVertex, 10000> mSplatVertices;   // +0x2F40
    CD3DVertexSheet* mOverlayVertexSheet;                                    // +0x47510
    CD3DIndexSheet* mOverlayIndexSheet;                                      // +0x47514
    VTransform mOverlayTransform;                                            // +0x47518
    std::uint32_t mUnknown47534;                                             // +0x47534
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(decltype(MediumFidelityTerrain::mDecalDrawCommands), inlineVec_) == 0x10,
    "MediumFidelityTerrain::mDecalDrawCommands inline window must start at +0x10"
  );

  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mTerrainResource) == 0x0C,
    "MediumFidelityTerrain::mTerrainResource offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mViewportOriginX) == 0x10,
    "MediumFidelityTerrain::mViewportOriginX offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mViewportOriginY) == 0x14,
    "MediumFidelityTerrain::mViewportOriginY offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mViewportWidth) == 0x18,
    "MediumFidelityTerrain::mViewportWidth offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mViewportHeight) == 0x1C,
    "MediumFidelityTerrain::mViewportHeight offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mViewportRenderWidth) == 0x20,
    "MediumFidelityTerrain::mViewportRenderWidth offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mViewportRenderHeight) == 0x24,
    "MediumFidelityTerrain::mViewportRenderHeight offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mDecalDrawCommands) == 0x40,
    "MediumFidelityTerrain::mDecalDrawCommands offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mSkirtStartIndex) == 0x2C,
    "MediumFidelityTerrain::mSkirtStartIndex offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mSkirtEndIndex) == 0x34,
    "MediumFidelityTerrain::mSkirtEndIndex offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mSkirtEndVertex) == 0x38,
    "MediumFidelityTerrain::mSkirtEndVertex offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mSkirtBaseVertex) == 0x3C,
    "MediumFidelityTerrain::mSkirtBaseVertex offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mDecalDrawCommands) +
        offsetof(decltype(MediumFidelityTerrain::mDecalDrawCommands), inlineVec_) ==
      0x50,
    "MediumFidelityTerrain decal-command inline storage must start at 0x50"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mTesselator) == 0x2F30,
    "MediumFidelityTerrain::mTesselator offset must be 0x2F30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mSplatVertices) == 0x2F40,
    "MediumFidelityTerrain::mSplatVertices offset must be 0x2F40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mOverlayVertexSheet) == 0x47510,
    "MediumFidelityTerrain::mOverlayVertexSheet offset must be 0x47510"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mOverlayTransform) == 0x47518,
    "MediumFidelityTerrain::mOverlayTransform offset must be 0x47518"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MediumFidelityTerrain, mUnknown47534) == 0x47534,
    "MediumFidelityTerrain::mUnknown47534 offset must be 0x47534"
  );
  SCFA_LAYOUT_ASSERT(sizeof(MediumFidelityTerrain) == 0x47538, "MediumFidelityTerrain size must be 0x47538");

  /**
   * Releases the medium-fidelity terrain's process-wide shared resources: the texture batcher, the water surface, and
   * the noise-fill / cubic-blend / grid textures. See REN_ReleaseTerrainSharedResources.
   */
  void ReleaseMediumFidelityTerrainSharedResources() noexcept;
} // namespace moho
