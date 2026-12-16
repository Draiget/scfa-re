// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/Map.h"
#include <memory>
#include "moho/particles/ParticleRenderBuckets.h"
#include "moho/particles/SParticleBuffer.h"
#include "moho/render/d3d/CD3DVertexSheet.h"
#include "moho/particles/BeamRenderHelpers.h"
#include "moho/particles/SWorldBeam.h"
#include "moho/particles/SWorldParticle.h"

namespace scfa::gal
{
  class Texture;
}

namespace moho
{
  class ID3DRenderTarget;
  struct GeomCamera3;
  class ID3DIndexSheet;

  /**
   * Stores beam render-bucket state on `CWorldParticles` at the `+0xCC` lane.
   */
  struct SBeamBucketContainer
  {
    CD3DVertexSheet* mVertexSheet = nullptr; // +0x00
    BeamBucketMap mBuckets;                  // +0x04

    /**
     * It used to live as `CWorldParticles::ShutdownBeamBuckets`, called explicitly from the destructor body -- and
     * since `mBeams` is an ordinary member, the compiler emitted this teardown again afterwards.
     */
    ~SBeamBucketContainer()
    {
      delete mVertexSheet;
    }
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SBeamBucketContainer, mVertexSheet) == 0x00,
    "SBeamBucketContainer::mVertexSheet offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SBeamBucketContainer) == 0x10, "SBeamBucketContainer size must be 0x10");

  /**
   * Ordering of the render buckets: ascending `sortScalar`, then the state
   * byte, blend and z modes, the two texture handles and the tag.
   */
  struct ParticleBucketKeyLess
  {
    [[nodiscard]] static bool operator()(
      const SParticleBucketKey& lhs,
      const SParticleBucketKey& rhs
    ) noexcept
    {
      return IsParticleBucketKeyRhsLessThanLhs(rhs, lhs);
    }
  };

  /** The render-bucket map: 0x0C of `{proxy, head, size}`, nodes at 0x50. */
  using ParticleBucketMap = fa::map<SParticleBucketKey, SParticleRenderBucket*, ParticleBucketKeyLess>;

  SCFA_LAYOUT_ASSERT(sizeof(ParticleBucketMap) == 0x0C, "ParticleBucketMap size must be 0x0C");

  /**
   * Legacy tree-map header lane (`proxy + head + size`) used by world-trail
   * bucket maps.
   */
  /** Same ordering for the trail buckets. */
  struct TrailBucketKeyLess
  {
    [[nodiscard]] static bool operator()(
      const STrailBucketKey& lhs,
      const STrailBucketKey& rhs
    ) noexcept
    {
      return IsTrailBucketKeyRhsLessThanLhs(rhs, lhs);
    }
  };

  using TrailBucketMap = fa::map<STrailBucketKey, STrailRenderBucket*, TrailBucketKeyLess>;

  SCFA_LAYOUT_ASSERT(sizeof(TrailBucketMap) == 0x0C, "TrailBucketMap size must be 0x0C");

  class CWorldParticles
  {
  public:
    /**
     * Initializes global world-particle pool/map sentinel lanes and key scratch
     * storage.
     */
    CWorldParticles();

    /**
     * Tears down the singleton world-particles state, including beam buckets and pooled render storage. Declaring it
     * virtual put a phantom slot in front of the eight real ones and shifted every one of them down a place.
     */
    ~CWorldParticles();

    /**
     * Lazily allocates particle and trail pooled buffers used by world-particle
     * render bucket upload paths.
     */
    void Init();

    /**
     * Pops the next free particle buffer from `mAvailableParticleBuffers`, or
     * returns `nullptr` when the pool is empty.
     */
    [[nodiscard]] ParticleBuffer* AcquireParticleBuffer();

    /**
     * Returns one particle buffer to the available pool
     * (`mAvailableParticleBuffers.push_back`).
     */
    void ReleaseParticleBuffer(ParticleBuffer* particleBuffer);

    /**
     * Takes the lowest-addressed pooled trail-segment buffer out of
     * `mTrailSegmentPool`; `nullptr` when the pool is empty.
     */
    [[nodiscard]] STrailSegmentBuffer* AcquireTrailSegmentBuffer();

    /**
     * Returns one trail-segment buffer to `mTrailSegmentPool`.
     */
    void ReleaseTrailSegmentBuffer(STrailSegmentBuffer* segmentBuffer);

  public:
    // ---- the eight virtuals, in vtable order -------------------------------
    //
    // The pure-virtual base they implement is `IWorldParticles`, whose own
    // table is eight consecutive `_purecall` slots.

    /**
     * Clears the runtime particle, refracting-particle and trail bucket lanes this instance owns, deleting each bucket
     * payload before its node and dropping the two cached bucket pointers and lookup keys.
     */
    virtual void ClearRenderBuckets();

    /**
     * Inserts one beam into the persistent beam render-bucket map.
     */
    virtual void AddBeam(const SWorldBeam& beam);

    /**
     * Resolves/creates the world-particle bucket for one particle payload and appends that payload into the bucket
     * pending vector.
     */
    virtual void AddWorldParticle(const SWorldParticle& particle, SParticleRenderBucket** bucketCacheSlot);

    /**
     * Resolves/creates the trail bucket for one trail payload and appends that
     * payload into the bucket pending vector.
     */
    virtual void AddTrail(const SWorldTrail& trail, STrailRenderBucket** bucketCacheSlot);

    /**
     * Dispatches one submit-buffer payload into world-particle, trail, and beam
     * append paths in original order.
     */
    virtual void AddParticles(const SParticleBuffer& batch);

    /**
     * Added in our engine implementation (ren_ParticlesPerFrame): AddParticles for a beat's batch, with the particles
     * over that number left for the next frames. The batch stays alive until they are added.
     */
    void AddParticlesOverFrames(std::shared_ptr<const SParticleBuffer> batch);

    /**
     * Added in our engine implementation: adds the next share of what AddParticlesOverFrames left; `all` adds the
     * rest. Once per frame.
     */
    void AddWaitingParticles(bool all);

    /**
     * Sets particle camera shader variables, optionally renders beams, then
     * renders particle buckets on the correct side of the water-surface gate.
     */
    virtual char
    RenderEffects(GeomCamera3* camera, char renderWaterSurface, char suppressTLight, int tick, float frameAlpha);

    /**
     * Renders the refracting particle-bucket lane with the particle background
     * texture bound and camera shader state initialized.
     */
    virtual void RenderRefractingEffects(
      GeomCamera3* camera,
      int tick,
      float frameDelta,
      const std::shared_ptr<ID3DRenderTarget>& backgroundTexture
    );

    /**
     * Advances beat counter and clears transient beam bucket contents.
     */
    virtual void AdvancementBeat();

    /**
     * Every pooled particle buffer, including the ones currently bound to a render work item. The D3D device's reset
     * path walks this to drop every buffer's GPU handles (inlined there).
     */
    [[nodiscard]] const fa::list<ParticleBuffer*>& PooledBuffers() const noexcept
    {
      return mParticleBuffers;
    }

  private:
    friend void DestroyWorldParticlesSingleton();
    friend struct CWorldParticlesLayoutVerifier;

    /**
     * Every pooled particle buffer and the subset not bound to a render work
     * item. Both list heads are bought by the member constructors (`_Buy_head`)
     * before the constructor body runs; `~CWorldParticles` tears them down
     * through `_Tidy`.
     */
    fa::list<ParticleBuffer*> mParticleBuffers;          // +0x04
    fa::list<ParticleBuffer*> mAvailableParticleBuffers; // +0x10
    /** Pooled trail-segment vertex buffers. */
    fa::set<STrailSegmentBuffer*> mTrailSegmentPool; // +0x1C

    /**
     * The three render-bucket maps, and beside each the scratch key the lookup
     * builds and the bucket that key last resolved to -- so a run of particles
     * sharing one key skips the tree walk entirely.
     *
     * These seven sat behind a `std::uint8_t mUnknown28_C3[0x9C]` blob, with a
     * duplicate `CWorldParticlesLayout` declaring them for real and eight
     * `reinterpret_cast<CWorldParticlesLayout&>(*this)` sites reaching in. The
     * blob is why `CWorldParticles`'s constructor had to placement-new five of
     * them and its destructor had to destroy five by hand; both are ordinary
     * member construction now.
     */
    ParticleBucketMap mParticleBuckets;                     // +0x28
    ParticleBucketMap mRefractingParticleBuckets;           // +0x34
    TrailBucketMap mTrailBuckets;                           // +0x40
    SParticleBucketKey mParticleBucketLookupKey;            // +0x4C
    SParticleRenderBucket* mCachedParticleBucket = nullptr; // +0x88
    STrailBucketKey mTrailBucketLookupKey;                  // +0x8C
    STrailRenderBucket* mCachedTrailBucket = nullptr;       // +0xC0

    std::int32_t mBeatsSincePause = 0;                   // +0xC4
    bool mInstantiated = false;                          // +0xC8
    [[maybe_unused]] std::uint8_t mPaddingC9_CB[0x03]{}; // +0xC9
    SBeamBucketContainer mBeams;                         // +0xCC
  };

  struct CWorldParticlesLayoutVerifier
  {
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mParticleBuffers) == 0x04,
      "CWorldParticles::mParticleBuffers offset must be 0x04"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mAvailableParticleBuffers) == 0x10,
      "CWorldParticles::mAvailableParticleBuffers offset must be 0x10"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mTrailSegmentPool) == 0x1C,
      "CWorldParticles::mTrailSegmentPool offset must be 0x1C"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mParticleBuckets) == 0x28,
      "CWorldParticles::mParticleBuckets offset must be 0x28"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mRefractingParticleBuckets) == 0x34,
      "CWorldParticles::mRefractingParticleBuckets offset must be 0x34"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mTrailBuckets) == 0x40,
      "CWorldParticles::mTrailBuckets offset must be 0x40"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mParticleBucketLookupKey) == 0x4C,
      "CWorldParticles::mParticleBucketLookupKey offset must be 0x4C"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mCachedParticleBucket) == 0x88,
      "CWorldParticles::mCachedParticleBucket offset must be 0x88"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mTrailBucketLookupKey) == 0x8C,
      "CWorldParticles::mTrailBucketLookupKey offset must be 0x8C"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mCachedTrailBucket) == 0xC0,
      "CWorldParticles::mCachedTrailBucket offset must be 0xC0"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mBeatsSincePause) == 0xC4,
      "CWorldParticles::mBeatsSincePause offset must be 0xC4"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CWorldParticles, mInstantiated) == 0xC8,
      "CWorldParticles::mInstantiated offset must be 0xC8"
    );
    SCFA_LAYOUT_ASSERT(offsetof(CWorldParticles, mBeams) == 0xCC, "CWorldParticles::mBeams offset must be 0xCC");
  };

  extern CWorldParticles sWorldParticles;

  /**
   * Destroys the world-particles singleton runtime storage and resets the
   * pooled bucket/list state.
   */
  void DestroyWorldParticlesSingleton();

  /**
   * Returns the shared trail-quad index sheet used by trail bucket draw
   * helpers.
   */
  [[nodiscard]] ID3DIndexSheet* GetSharedTrailQuadIndexSheet() noexcept;

  /**
   * Releases the shared trail-quad index-sheet singleton and clears its global
   * ownership lane.
   */
  void DestroySharedTrailQuadIndexSheet() noexcept;

  /**
   * Rebuilds the shared trail-quad index sheet and populates one 4-vertex /
   * 6-index quad pattern for `0x4000` quads.
   */
  int RebuildSharedTrailQuadIndexSheet();

  SCFA_LAYOUT_ASSERT(sizeof(CWorldParticles) == 0xDC, "CWorldParticles size must be 0xDC");

} // namespace moho
