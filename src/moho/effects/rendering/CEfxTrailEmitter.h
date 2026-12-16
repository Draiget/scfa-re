// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/effects/rendering/CEffectImpl.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class ReadArchive;
  class RType;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  struct GeomCamera3;
  struct RTrailBlueprint;

  /**
   * Runtime trail-emitter effect implementation.
   */
  class CEfxTrailEmitter : public CEffectImpl
  {
  public:
    SCFA_TYPE_POOLED(
      CEfxTrailEmitter
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    static scfa::RType* sType;

    /**
     * Resolves the concrete trail descriptor for reflected pointer writes.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Default-constructs one trail-emitter instance: chains to `CEffectImpl::CEffectImpl()`, binds the
     * `CEfxTrailEmitter` vtable.
     */
    CEfxTrailEmitter();

    /**
     * Blueprint-driven trail-emitter ctor bound to `manager`: chains the manager-bound CEffectImpl base ctor, stores
     * the trail blueprint, sizes the effect parameter/texture/string lanes, then seeds the initial emit `position`.
     */
    CEfxTrailEmitter(CEffectManagerImpl* manager, const float* position, RTrailBlueprint* blueprint, int armyIndex);

    /**
     * No-op invalidation lane used by the trail-emitter vtable.
     */
    void Invalidate(std::int32_t paramIndex, std::int32_t valueCount) override;

    /**
     * Destroys the trail effect when lifetime is exhausted or when a required
     * attachment target disappears/is destroy-queued.
     */
    [[nodiscard]] bool ProcessLifetime();

    /**
     * Inverse of `MemberSerialize`: reads base `CEffectImpl` state, trail blueprint pointer, trail timing lanes, one
     * Vector3 payload lane, and visibility/update flags
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes base effect state, trail blueprint pointer, trail timing
     * lanes, one Vector3 payload lane, and visibility/update flags.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Applies trail LOD/frustum checks and focused-army recon visibility probe
     * for one camera.
     */
    [[nodiscard]] bool CanSeeCam(const GeomCamera3* camera);

    /**
     * Per-frame trail tick: lifetime/visibility gate, active-emitter stat bump,
     * catch-up segment clamp to min(bp->TrailLength, 24).
     */
    void OnTick() override;

    /**
     * Added in our engine implementation (`sim_ParallelEffects`): resolves the "Render_ActiveEmitters" handle that
     * OnTick looks up on first use, so ticks on sim workers never race to set it.
     */
    static void PrepareTickStats();

    /**
     * Returns whether the trail should emit this frame: always true unless the blueprint is emit-if-visible, in which
     * case it scans the sync-filter cameras (advancing mTrailLength as catch-up when none can see it).
     */
    [[nodiscard]] bool CalculateVisible();

    /**
     * Builds and submits one STrail payload for the given tick index into the
     * sim particle buffer's trail lane.
     */
    void Tick(std::int32_t tick);

  public:
    SCFA_PACKED_PLACE(std::int32_t mTrailLength); // +0x194
    SCFA_PACKED_PLACE(float mTotalTicks);         // +0x198
    RTrailBlueprint* mTrailBlueprint;       // +0x190
    SCFA_RETAIL_PLACE(std::int32_t mTrailLength); // +0x194
    SCFA_RETAIL_PLACE(float mTotalTicks);         // +0x198
    float mLife;                            // +0x19C
    float mLength;                          // +0x1A0
    moho::math::Vector3f mSerializedTrailPosition; // +0x1A4
    bool mCreated;                          // +0x1B0
    bool mVisible;                          // +0x1B1
    std::uint8_t mPad1B2[0x02];             // +0x1B2
    std::uint32_t mLastUpdate;              // +0x1B4
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CEfxTrailEmitter, mTrailBlueprint) == 0x190,
    "CEfxTrailEmitter::mTrailBlueprint offset must be 0x190"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CEfxTrailEmitter, mTrailLength) == 0x194,
    "CEfxTrailEmitter::mTrailLength offset must be 0x194"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CEfxTrailEmitter, mTotalTicks) == 0x198,
    "CEfxTrailEmitter::mTotalTicks offset must be 0x198"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CEfxTrailEmitter, mLife) == 0x19C, "CEfxTrailEmitter::mLife offset must be 0x19C");
  SCFA_LAYOUT_ASSERT(offsetof(CEfxTrailEmitter, mLength) == 0x1A0, "CEfxTrailEmitter::mLength offset must be 0x1A0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CEfxTrailEmitter, mSerializedTrailPosition) == 0x1A4,
    "CEfxTrailEmitter::mSerializedTrailPosition offset must be 0x1A4"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CEfxTrailEmitter, mCreated) == 0x1B0, "CEfxTrailEmitter::mCreated offset must be 0x1B0");
  SCFA_LAYOUT_ASSERT(offsetof(CEfxTrailEmitter, mVisible) == 0x1B1, "CEfxTrailEmitter::mVisible offset must be 0x1B1");
  SCFA_LAYOUT_ASSERT(
    offsetof(CEfxTrailEmitter, mLastUpdate) == 0x1B4,
    "CEfxTrailEmitter::mLastUpdate offset must be 0x1B4"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CEfxTrailEmitter) == 0x1B8, "CEfxTrailEmitter size must be 0x1B8");
} // namespace moho
