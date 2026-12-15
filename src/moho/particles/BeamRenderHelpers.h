// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "legacy/containers/Map.h"
#include "legacy/containers/Vector.h"
#include "legacy/containers/String.h"
#include "moho/math/Vector4f.h"
#include "moho/particles/SWorldBeam.h"
#include "moho/particles/CParticleTextureCountedPtr.h"
#include "moho/particles/SWorldTrail.h"
#include "moho/particles/SWorldParticle.h"
#include "moho/resource/CParticleTexture.h"
#include "moho/math/Vector3.h"

namespace moho
{
  struct SBeamBucketContainer;
  class ID3DTextureSheet;
  class CD3DVertexFormat;
  class CD3DVertexSheet;

  /**
   * One batching quad writer over a `CD3DVertexSheet`: reserve a sheet sized
   * for `maxQuadCount` quads, map its first vertex stream, append quads through
   * the write cursor, then flush one indexed triangle-list draw for everything
   * appended since the map.
   *
   * That is a research task on the owner, not on this object: its own shape is
   * fully determined by the nine bodies.
   */
  struct BeamDrawContext
  {
    CD3DVertexSheet* sheet = nullptr; // +0x00
    std::int32_t maxQuadCount = 0;    // +0x04
    std::int32_t maxVertexCount = 0;  // +0x08  always 4 * maxQuadCount
    std::int32_t quadCount = 0;       // +0x0C  appended since the last BeginMap
    float* writeCursor = nullptr;     // +0x10  null outside a map session

    /**
     * Lazy first-use setup, a no-op once a sheet exists: records the quad capacity, derives the vertex capacity as
     * `4 * quadCount` (which is what identifies `+0x04` as the quad count and `+0x08` as the vertex count).
     */
    void Initialize(int quadCount);

    /**
     * Unlocks the vertex stream and clears the cursor, if a map session is live.
     */
    void EndMap();

    /**
     * Ends any map session, then releases the vertex sheet through its
     * deleting-destructor thunk and nulls it, leaving the context reusable.
     */
    void Teardown();

    /**
     * Builds a fresh vertex sheet for the current vertex capacity from vertex format 3 and the shared vertex stream,
     * installs it and releases the one it replaced. Returns the old sheet.
     */
    CD3DVertexSheet* CreateVertexSheet();
  };

  SCFA_LAYOUT_ASSERT(offsetof(BeamDrawContext, sheet) == 0x00, "BeamDrawContext::sheet offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(BeamDrawContext, maxQuadCount) == 0x04,
    "BeamDrawContext::maxQuadCount offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(BeamDrawContext, maxVertexCount) == 0x08,
    "BeamDrawContext::maxVertexCount offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(BeamDrawContext, quadCount) == 0x0C, "BeamDrawContext::quadCount offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(BeamDrawContext, writeCursor) == 0x10,
    "BeamDrawContext::writeCursor offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(BeamDrawContext) == 0x14, "BeamDrawContext size must be 0x14");

  using TextureSheetHandle = std::shared_ptr<ID3DTextureSheet>;

  /**
   * Map key for the beam render buckets: the two texture sheets a beam draws
   * with, plus its blend mode.
   */
  struct SBeamBucketKey
  {
    TextureSheetHandle texture0; // +0x00
    TextureSheetHandle texture1; // +0x08
    std::int32_t blendMode = 0;  // +0x10
  };

  SCFA_LAYOUT_ASSERT(offsetof(SBeamBucketKey, texture0) == 0x00, "SBeamBucketKey::texture0 offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamBucketKey, texture1) == 0x08, "SBeamBucketKey::texture1 offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamBucketKey, blendMode) == 0x10, "SBeamBucketKey::blendMode offset must be 0x10");
  SCFA_LAYOUT_ASSERT(sizeof(SBeamBucketKey) == 0x14, "SBeamBucketKey size must be 0x14");

  /**
   * Comparator lane for `SBeamBucketKey`, matching binary ordering:
   * blend mode first, then texture ownership lanes.
   */
  struct BeamBucketKeyLess
  {
    [[nodiscard]] static bool operator()(const SBeamBucketKey& lhs, const SBeamBucketKey& rhs) noexcept;
  };

  // Binary-facing layout: the MSVC8 tree header is 0x0C bytes, which `std::map`
  // only measures under `_ITERATOR_DEBUG_LEVEL=2`. Using the legacy tree keeps
  // `CWorldParticles` at 0xDC in every build configuration.
  using BeamBucketMap = fa::map<SBeamBucketKey, fa::vector<SWorldBeam>, BeamBucketKeyLess>;

  /**
   * One packed beam-vertex lane emitted by beam interpolation helper paths.
   */
  struct SBeamVertex
  {
    moho::math::Vector3<float> worldPosition; // +0x00
    moho::math::Vector3<float> axis;          // +0x0C
    float width;                       // +0x18
    Vector4f color;                    // +0x1C
    float sideSign;                    // +0x2C
    float repeatCoord;                 // +0x30
    float uShift;                      // +0x34
    float vShift;                      // +0x38
  };

  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, worldPosition) == 0x00, "SBeamVertex::worldPosition offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, axis) == 0x0C, "SBeamVertex::axis offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, width) == 0x18, "SBeamVertex::width offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, color) == 0x1C, "SBeamVertex::color offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, sideSign) == 0x2C, "SBeamVertex::sideSign offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, repeatCoord) == 0x30, "SBeamVertex::repeatCoord offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, uShift) == 0x34, "SBeamVertex::uShift offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(SBeamVertex, vShift) == 0x38, "SBeamVertex::vShift offset must be 0x38");
  SCFA_LAYOUT_ASSERT(sizeof(SBeamVertex) == 0x3C, "SBeamVertex size must be 0x3C");

  using BeamVertexArray = fa::vector<SBeamVertex>;

  /**
   * Map key for world-particle render buckets: the bucket's whole identity --
   * everything `SParticleRenderBucket` carries before its pending-work
   * lanes, in the same order -- with the sort scalar prepended so the map
   * orders by draw order first.
   */
  struct SParticleBucketKey
  {
    float sortScalar = 0.0f;           // +0x00
    bool dragEnabled = false;          // +0x04  SWorldParticle::mDragEnabled
    std::uint8_t statePadding[0x03]{}; // +0x05
    TextureSheetHandle texture0;       // +0x08
    TextureSheetHandle texture1;       // +0x10
    fa::string tag;                    // +0x18
    std::int32_t blendMode = 0;        // +0x34
    std::int32_t zMode = 0;            // +0x38
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleBucketKey, sortScalar) == 0x00,
    "SParticleBucketKey::sortScalar offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleBucketKey, dragEnabled) == 0x04,
    "SParticleBucketKey::dragEnabled offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleBucketKey, texture0) == 0x08,
    "SParticleBucketKey::texture0 offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleBucketKey, texture1) == 0x10,
    "SParticleBucketKey::texture1 offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SParticleBucketKey, tag) == 0x18, "SParticleBucketKey::tag offset must be 0x18");
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleBucketKey, blendMode) == 0x34,
    "SParticleBucketKey::blendMode offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SParticleBucketKey, zMode) == 0x38, "SParticleBucketKey::zMode offset must be 0x38");
  SCFA_LAYOUT_ASSERT(sizeof(SParticleBucketKey) == 0x3C, "SParticleBucketKey size must be 0x3C");

  /**
   * Map key for world-trail render buckets: the same shape as
   * `SParticleBucketKey` minus the two lanes a trail has no use for (the
   * drag flag and the z mode), and again the bucket's own identity with the
   * sort scalar prepended.
   */
  struct STrailBucketKey
  {
    float sortScalar = 0.0f;     // +0x00
    TextureSheetHandle texture0; // +0x04
    TextureSheetHandle texture1; // +0x0C
    fa::string tag;              // +0x14
    /**
     * Blueprint `BlendMode`, copied straight out of `SWorldTrail::mBlendMode`.
     * A `std::int32_t`, not a float: `IsTrailBucketKeyRhsLessThanLhs` loads
     * this lane with `mov`/`cmp`/`setl`, a signed integer compare, where it
     * loads `sortScalar` at +0x00 with `movss`/`ucomiss`.
     */
    std::int32_t blendMode = 0; // +0x30
  };

  SCFA_LAYOUT_ASSERT(offsetof(STrailBucketKey, sortScalar) == 0x00, "STrailBucketKey::sortScalar offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(STrailBucketKey, texture0) == 0x04, "STrailBucketKey::texture0 offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(STrailBucketKey, texture1) == 0x0C, "STrailBucketKey::texture1 offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(STrailBucketKey, tag) == 0x14, "STrailBucketKey::tag offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(STrailBucketKey, blendMode) == 0x30, "STrailBucketKey::blendMode offset must be 0x30");
  SCFA_LAYOUT_ASSERT(sizeof(STrailBucketKey) == 0x34, "STrailBucketKey size must be 0x34");

  // The two `ParticleTechniqueSelection*Runtime` structs that used to sit here
  // were not types. They duplicated, field for field, the leading 0x30 / 0x34
  // bytes of `STrailRenderBucket` and `SParticleRenderBucket`, so that the two
  // technique selectors could be spelled as free functions taking a copy. Both
  // selectors are now `SelectTechnique()` members on the buckets
  // (ParticleRenderBuckets.h), which also retires a per-bucket, per-frame copy
  // of an `fa::string` and two texture handle retains.

  /**
   * Allocates one beam-particle vertex sheet from device resources and swaps it
   * into the caller slot, deleting the old sheet when replaced.
   */
  void RecreateBeamParticleVertexSheet(CD3DVertexSheet*& vertexSheet, CD3DVertexFormat* vertexFormat);

  /**
   * Resolves beam textures into one bucket key and appends the beam payload
   * into the matching texture/blend bucket.
   */
  void AddBeamToTextureBuckets(BeamBucketMap& buckets, const SWorldBeam& beam);

  /**
   * Interpolates one beam segment and emits four packed render vertices that
   * form one billboarded beam quad.
   */
  void EmitInterpolatedBeamQuadVertices(const SWorldBeam& beam, float frameAlpha, BeamVertexArray& outVertices);

  /**
   * Renders the active beam buckets into the shared vertex/index sheets using
   * beam-technique selection and 1000-vertex batching.
   */
  [[nodiscard]] bool DrawBeamParticle(SBeamBucketContainer& beams, float frameAlpha, bool disable);

  /**
   * Strict-weak ordering comparator for world-particle bucket keys.
   */
  [[nodiscard]] bool
  IsParticleBucketKeyRhsLessThanLhs(const SParticleBucketKey& lhs, const SParticleBucketKey& rhs) noexcept;

  /**
   * Equality comparator for world-particle bucket keys.
   */
  [[nodiscard]] bool
  AreParticleBucketKeysEquivalent(const SParticleBucketKey& lhs, const SParticleBucketKey& rhs) noexcept;

  /**
   * Copies one world-particle bucket key into destination storage while
   * preserving weak-handle control semantics for both texture lanes.
   */
  SParticleBucketKey* CopyParticleBucketKey(SParticleBucketKey* destination, const SParticleBucketKey* source) noexcept;

  /**
   * Builds one trail bucket key from one `STrail` runtime payload.
   */
  STrailBucketKey* InitializeTrailBucketKeyFromTrail(STrailBucketKey* key, const SWorldTrail& trail);

  /**
   * Strict-weak ordering comparator for trail bucket keys.
   */
  [[nodiscard]] bool IsTrailBucketKeyRhsLessThanLhs(const STrailBucketKey& lhs, const STrailBucketKey& rhs) noexcept;

  /**
   * Equality comparator for trail bucket keys.
   */
  [[nodiscard]] bool AreTrailBucketKeysEquivalent(const STrailBucketKey& lhs, const STrailBucketKey& rhs) noexcept;

  /**
   * Copies one world-trail bucket key into destination storage while
   * preserving weak-handle control semantics for both texture lanes.
   */
  STrailBucketKey* CopyTrailBucketKey(STrailBucketKey* destination, const STrailBucketKey* source) noexcept;

  /**
   * Releases one world-particle bucket key resource lane.
   */
  void ResetParticleBucketKeyResources(SParticleBucketKey& key);

  /**
   * Releases one world-trail bucket key resource lane.
   */
  void ResetTrailBucketKeyResources(STrailBucketKey& key);
} // namespace moho
