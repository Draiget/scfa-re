// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/gal/Effect.hpp"
#include "legacy/containers/String.h"

namespace scfa
{
  class BinaryReader;
  class BinaryWriter;
} // namespace scfa

namespace scfa::gal
{
  class DepthStencilTarget;
  class IndexBuffer;
  class RenderTarget;
  class Texture;
  class VertexBuffer;
  class VertexFormat;
} // namespace scfa::gal

namespace moho
{
  class BoundaryRenderer;
  class CD3DPrimBatcher;
  class CHeightField;
  class IRenderWorldView;
  class IWldTerrainRes;
  class RangeRenderer;
  class STIMap;
  class VisionRenderer;
  struct GeomCamera3;

  class CartographicDecal
  {
  public:
    /**
     * Initializes one cartographic decal payload object and installs the
     * decal runtime vtable lane.
     */
    CartographicDecal();

    virtual ~CartographicDecal() = default;

  public:
    float mVertexData[9]{}; // +0x04
  };

  SCFA_LAYOUT_ASSERT(sizeof(CartographicDecal) == 0x28, "CartographicDecal size must be 0x28");

  struct CartographicDecalNode
  {
    CartographicDecalNode* mNext; // +0x00
    CartographicDecalNode* mPrev; // +0x04
    CartographicDecal mDecal;     // +0x08
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalNode, mDecal) == 0x08,
    "CartographicDecalNode::mDecal offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CartographicDecalNode) == 0x30, "CartographicDecalNode size must be 0x30");

  struct CartographicDecalList
  {
    void* mAllocatorCookie;                // +0x00
    CartographicDecalNode* mDecalSentinel; // +0x04
    std::int32_t mDecalCount;              // +0x08
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalList, mDecalSentinel) == 0x04,
    "CartographicDecalList::mDecalSentinel offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalList, mDecalCount) == 0x08,
    "CartographicDecalList::mDecalCount offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CartographicDecalList) == 0x0C, "CartographicDecalList size must be 0x0C");

  class CartographicDecalBatch
  {
  public:
    /**
     * Copy-constructs one cartographic decal batch, retaining shared render
     * handles and deep-copying the intrusive decal payload list.
     */
    CartographicDecalBatch(const CartographicDecalBatch& other);

    CartographicDecalBatch(std::uint32_t version, scfa::BinaryReader& reader);

    /**
     * Tears down one cartographic decal-batch lane by clearing active decal nodes, releasing retained resource handles,
     * and restoring inline string lanes to empty state.
     */
    virtual ~CartographicDecalBatch();

    /**
     * Clears one cartographic decal-batch payload in place, releasing retained handles and intrusive decal nodes, then
     * marks the decal vertex stream dirty for the next resource rebuild.
     */
    void Shutdown();

    void Write(scfa::BinaryWriter& writer);

    /**
     * Reads the technique name (defaulting to `"Decal"` for legacy map versions < 0x3C), the texture resource path, the
     * decal count, and each decal's nine-float instance payload.
     */
    void Read(std::uint32_t version, scfa::BinaryReader& reader);

    /**
     * Ensures cartographic decal GPU resources and texture state exist, uploads dirty decal instance vertices, binds
     * the cartographic effect, and draws one instanced quad pass for each technique pass.
     */
    void Render(const GeomCamera3& camera);

    /**
     * Lazily creates the cartographic decal vertex declaration, quad vertex
     * buffer, dynamic decal-instance buffer, and quad index buffer.
     */
    void InitializeRenderResources();

    /**
     * Lazily resolves the decal texture resource named by the texture-path
     * string lane and retains its base GAL texture handle.
     */
    void ResolveDecalTexture();

    /**
     * Uploads each decal node's nine-float instance payload into the dynamic
     * decal vertex buffer when the dirty flag is set.
     */
    void UploadDecalVerticesIfDirty();

  public:
    fa::string mTechniqueName;                                       // +0x04
    fa::string mTexturePath;                                         // +0x20
    std::shared_ptr<scfa::gal::Texture> mDecalTexture;               // +0x3C
    std::shared_ptr<scfa::gal::VertexFormat> mVertexFormat;          // +0x44
    std::shared_ptr<scfa::gal::VertexBuffer> mQuadVertexBuffer;      // +0x4C
    std::shared_ptr<scfa::gal::VertexBuffer> mInstanceVertexBuffer;  // +0x54
    std::shared_ptr<scfa::gal::IndexBuffer> mIndexBuffer;            // +0x5C
    bool mNeedsVertexUpload;                                         // +0x64
    std::uint8_t mPadding65_67[0x03];                                // +0x65
    CartographicDecalList mDecals;                                   // +0x68
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mTechniqueName) == 0x04,
    "CartographicDecalBatch::mTechniqueName offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mTexturePath) == 0x20,
    "CartographicDecalBatch::mTexturePath offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mDecalTexture) == 0x3C,
    "CartographicDecalBatch::mDecalTexture offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mVertexFormat) == 0x44,
    "CartographicDecalBatch::mVertexFormat offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mQuadVertexBuffer) == 0x4C,
    "CartographicDecalBatch::mQuadVertexBuffer offset must be 0x4C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mInstanceVertexBuffer) == 0x54,
    "CartographicDecalBatch::mInstanceVertexBuffer offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mIndexBuffer) == 0x5C,
    "CartographicDecalBatch::mIndexBuffer offset must be 0x5C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mNeedsVertexUpload) == 0x64,
    "CartographicDecalBatch::mNeedsVertexUpload offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicDecalBatch, mDecals) == 0x68,
    "CartographicDecalBatch::mDecals offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CartographicDecalBatch) == 0x74, "CartographicDecalBatch size must be 0x74");

  struct CartographicListNode
  {
    CartographicListNode* mNext;   // +0x00
    CartographicListNode* mPrev;   // +0x04
    CartographicDecalBatch mBatch; // +0x08
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CartographicListNode, mBatch) == 0x08,
    "CartographicListNode::mBatch offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CartographicListNode) == 0x7C, "CartographicListNode size must be 0x7C");

  class Cartographic
  {
  public:
    /**
     * Initializes cartographic render-state defaults, color lanes, and one
     * self-linked list sentinel used by cartographic runtime storage.
     */
    Cartographic();

    /**
     * Shuts down all cartographic render resources, releases retained handles,
     * clears decal-batch storage, and deletes the list sentinel.
     */
    virtual ~Cartographic();

    /**
     * Clears cartographic decal batches, releases render/runtime handles, resets
     * projection state, and marks the runtime uninitialized.
     */
    void Shutdown();

    /**
     * Returns whether the cartographic runtime lane has been initialized.
     */
    [[nodiscard]] bool IsInitialized() const;

    /**
     * Writes the cartographic decal-batch count lane and then serializes each
     * intrusive decal batch node in list order.
     */
    void WriteDecals(scfa::BinaryWriter& writer);

    /**
     * Clears the cartographic decal-batch list, reads the batch count lane from the stream, and then deserializes each
     * batch through the `CartographicDecalBatch(version, reader)` constructor.
     */
    void ReadDecals(std::uint32_t version, scfa::BinaryReader& reader);

    /**
     * Resolves the cartographic shader from the active D3D device resources
     * and returns the backing GAL effect handle.
     */
    [[nodiscard]] std::shared_ptr<scfa::gal::Effect> GetEffect();

    /**
     * Creates the screen-frame quad GPU resources, then hands the terrain resource plus its topographic sample count
     * and its five hypsometric palette entries to `InitializeTerrain`.
     */
    void Initialize(
      IWldTerrainRes* terrain,
      std::uint32_t hypsometricColor0,
      std::uint32_t hypsometricColor1,
      std::uint32_t hypsometricColor2,
      std::uint32_t hypsometricColor3,
      std::uint32_t hypsometricColor4
    );

    /**
     * Draws one complete cartographic ("strategic") view for one device head: forces strategic icons on for the
     * duration, clears the caller's colour and depth pair, sets the world view's viewport rect.
     */
    void Render(
      unsigned int headIndex,
      std::int32_t gameTick,
      float deltaFrame,
      IRenderWorldView* worldView,
      RangeRenderer* rangeRenderer,
      VisionRenderer* visionRenderer,
      BoundaryRenderer* boundaryRenderer,
      std::shared_ptr<scfa::gal::RenderTarget> colorTarget,
      std::shared_ptr<scfa::gal::DepthStencilTarget> depthStencilTarget,
      std::shared_ptr<CD3DPrimBatcher> primBatcher
    );

  private:
    /**
     * Forwards one cartographic particle-render pass into the global world
     * particle renderer with fixed water/suppress flags.
     */
    void RenderParticles(std::int32_t tick, float frameAlpha, const GeomCamera3& camera);

    /**
     * Creates the cartographic frame vertex declaration, the four-vertex frame vertex buffer and the shared six-index
     * quad index buffer, then uploads the two-triangle index list into the latter.
     */
    void InitializeFrame();

    /**
     * Derives the cartographic shader coefficient lanes and the elevation band from the active terrain heightfield's
     * tier-0 bounds and the map's water configuration, stores the hypsometric palette.
     */
    void InitializeTerrain(
      IWldTerrainRes* terrain,
      std::int32_t topographicSamples,
      std::uint32_t hypsometricColor0,
      std::uint32_t hypsometricColor1,
      std::uint32_t hypsometricColor2,
      std::uint32_t hypsometricColor3,
      std::uint32_t hypsometricColor4
    );

    /**
     * Builds the three cartographic lookup textures: the half-float elevation map sampled off the heightfield at grid
     * resolution, the 256x1 hypsometric colour ramp.
     */
    void InitializeTerrainTextures(
      const CHeightField& heightField,
      std::int32_t gridWidth,
      std::int32_t gridHeight,
      std::int32_t topographicSamples
    );

    /** Paints the cartographic terrain into the currently bound offscreen frame: clears it to opaque black. */
    void RenderTerrainStage0(const GeomCamera3& camera, bool mirrored);

    /**
     * Composites the offscreen cartographic frame back onto the head. Clears the head to opaque black, uploads a
     * screen-space quad covering the head's render target (half-texel corrected, `z = rhw = 1`).
     */
    void RenderTerrainStage1(std::int32_t headIndex, std::shared_ptr<scfa::gal::RenderTarget> colorTarget);

    /**
     * Binds this view's hypsometric ramp into the shared `"mesh"` effect and makes that effect current, then rebuilds
     * the global mesh batch map for the frame and draws it through the mesh renderer's cartographic pass.
     */
    void RenderMeshes(std::int32_t gameTick, float deltaFrame, const GeomCamera3& camera);

  public:
    // Runtime-initialized flag. Cleared by the ctor and Shutdown, set by
    // Initialize once terrain textures/buffers exist.
    bool mInitialized;                // +0x04
    std::uint8_t mPadding05_07[0x03]; // +0x05

    // Reciprocal grid dimensions used by the cartographic shader, bound to the
    // "gridSizeCoeff" effect variable. InitializeTerrain writes
    // {1/(w>>1), 1/(h>>1), 0, 1}.
    float mGridSizeCoeff[4]; // +0x08

    // Reciprocal terrain dimensions bound to the "terrainSizeCoeff" effect
    // variable. InitializeTerrain writes {(w>>1)/(width-1), (h>>1)/(height-1), 0, 1}.
    float mTerrainSizeCoeff[4]; // +0x18

    // Height-word-to-world scale for elevation sampling ("terrainHeightScale").
    float mTerrainHeightScale; // +0x28

    // Elevation bounds of the tier box ("elevMaximum"/"elevMinimum"). Passed to
    // MeshRenderer::RenderCartographic (max = 3rd arg, min = 2nd arg).
    float mElevMaximum; // +0x2C
    float mElevMinimum; // +0x30

    // Whether the heightfield supplies explicit surface/water elevation bounds
    // (heightfield+0x1534). Gates the elevation-ramp texture build.
    bool mHasElevationBounds;         // +0x34
    std::uint8_t mPadding35_37[0x03]; // +0x35

    // Surface/water/default elevations. Surface is the RenderCartographic 1st
    // arg; Shutdown zeros all three.
    float mSurfaceElevation; // +0x38
    float mWaterElevation;   // +0x3C
    float mDefaultElevation; // +0x40

    // Hypsometric tint palette (ARGB), initialized to opaque black (0xFF000000)
    // by the ctor and filled from GetHypsometricColor(0..4) in InitializeTerrain.
    std::int32_t mHypsometricColors[5]; // +0x44

    // Not written by the ctor (constructor skips this lane); kept as a named
    // placeholder to preserve layout.
    std::int32_t mUnknownLane58; // +0x58

    // Intrusive decal-batch list sentinel + node count.
    CartographicListNode* mListSentinel; // +0x5C
    std::int32_t mBatchCount;            // +0x60

    // GPU resource handles, all lazily created by InitializeTerrain /
    // InitializeTerrainTextures and released by Shutdown / the dtor.
    std::shared_ptr<scfa::gal::Texture> mTopographicTexture;       // +0x64
    std::shared_ptr<scfa::gal::Texture> mHypsometricTexture;       // +0x6C
    std::shared_ptr<scfa::gal::Texture> mElevTexture;              // +0x74
    std::shared_ptr<scfa::gal::VertexFormat> mTerrainVertexFormat; // +0x7C
    std::shared_ptr<scfa::gal::VertexBuffer> mTerrainVertexBuffer; // +0x84
    std::shared_ptr<scfa::gal::VertexFormat> mFrameVertexFormat;   // +0x8C
    std::shared_ptr<scfa::gal::VertexBuffer> mFrameVertexBuffer;   // +0x94
    std::shared_ptr<scfa::gal::IndexBuffer> mQuadIndexBuffer;      // +0x9C
  };

  SCFA_LAYOUT_ASSERT(offsetof(Cartographic, mInitialized) == 0x04, "Cartographic::mInitialized offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mGridSizeCoeff) == 0x08,
    "Cartographic::mGridSizeCoeff offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mTerrainSizeCoeff) == 0x18,
    "Cartographic::mTerrainSizeCoeff offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mTerrainHeightScale) == 0x28,
    "Cartographic::mTerrainHeightScale offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Cartographic, mElevMaximum) == 0x2C, "Cartographic::mElevMaximum offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(Cartographic, mElevMinimum) == 0x30, "Cartographic::mElevMinimum offset must be 0x30");
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mHasElevationBounds) == 0x34,
    "Cartographic::mHasElevationBounds offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mSurfaceElevation) == 0x38,
    "Cartographic::mSurfaceElevation offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mWaterElevation) == 0x3C,
    "Cartographic::mWaterElevation offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mDefaultElevation) == 0x40,
    "Cartographic::mDefaultElevation offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mHypsometricColors) == 0x44,
    "Cartographic::mHypsometricColors offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mUnknownLane58) == 0x58,
    "Cartographic::mUnknownLane58 offset must be 0x58"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Cartographic, mListSentinel) == 0x5C, "Cartographic::mListSentinel offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(offsetof(Cartographic, mBatchCount) == 0x60, "Cartographic::mBatchCount offset must be 0x60");
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mTopographicTexture) == 0x64,
    "Cartographic::mTopographicTexture offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mHypsometricTexture) == 0x6C,
    "Cartographic::mHypsometricTexture offset must be 0x6C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Cartographic, mElevTexture) == 0x74, "Cartographic::mElevTexture offset must be 0x74");
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mTerrainVertexFormat) == 0x7C,
    "Cartographic::mTerrainVertexFormat offset must be 0x7C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mTerrainVertexBuffer) == 0x84,
    "Cartographic::mTerrainVertexBuffer offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mFrameVertexFormat) == 0x8C,
    "Cartographic::mFrameVertexFormat offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mFrameVertexBuffer) == 0x94,
    "Cartographic::mFrameVertexBuffer offset must be 0x94"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Cartographic, mQuadIndexBuffer) == 0x9C,
    "Cartographic::mQuadIndexBuffer offset must be 0x9C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(Cartographic) == 0xA4, "Cartographic size must be 0xA4");

  /**
   * Copy-inserts one decal-batch node after the cartographic list sentinel and
   * increments the owning batch count with VC8 list-overflow protection.
   */
  std::int32_t InsertCartographicDecalBatchCopy(const CartographicDecalBatch& sourceBatch, Cartographic& owner);

  /// Added in our engine implementation (water bodies): whether the cartographic textures were
  /// built for other water bodies than `map` has now, so the view initializes them again.
  [[nodiscard]] bool CartographicWaterBodiesStale(const STIMap& map) noexcept;
} // namespace moho
