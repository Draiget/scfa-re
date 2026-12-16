// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/effects/rendering/CEffectImpl.h"
#include "moho/effects/rendering/SEfxCurve.h"
#include "moho/particles/SWorldParticle.h"
#include "moho/render/EmitterType.h"
#include "moho/math/Vector3.h"

namespace moho
{
  struct GeomCamera3;
  struct REmitterBlueprint;
  /// One emitter curve per `EEmitterCurve` lane; also the inline capacity.
  inline constexpr std::size_t kEmitterCurveCount = 21u;

  /**
   * Particle emitter effect implementation with visibility lanes.
   */
  class CEfxEmitter : public CEffectImpl
  {
  public:
    SCFA_TYPE_POOLED(
      CEfxEmitter
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    static scfa::RType* sType;

    /**
     * Resolves the concrete emitter descriptor for reflected pointer writes.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Runs emitter teardown and forwards into `CEffectImpl` destructor paths.
     */
    ~CEfxEmitter() override;

    /**
     * Rebuilds the packed bitmask for Z-flat curves by probing every emitter
     * curve lane and testing one-key Z magnitude against epsilon.
     */
    void UpdateCurveMask();

    /**
     * The emitter's curve `paramIndex` (an EEmitterCurve), in place.
     */
    SEfxCurve* GetCurveParam(std::int32_t paramIndex) override;

    /**
     * Replaces curve `paramIndex` with a copy of `curve` - bounds and keys -
     * and invalidates it.
     */
    void SetCurveParam(std::int32_t paramIndex, const SEfxCurve* curve) override;

    /**
     * Clears emitter validity flag for one two-argument invalidation lane.
     */
    void Invalidate(std::int32_t paramIndex, std::int32_t valueCount) override;

    /**
     * Clears emitter validity flag for one single-argument invalidation lane.
     */
    void Invalidate2(std::int32_t paramIndex) override;

    /**
     * Applies depth/frustum visibility checks and focused-army recon probes for
     * one camera.
     */
    [[nodiscard]] bool CanSeeCam(const GeomCamera3* camera);

    /**
     * Scans sync cameras and returns whether this emitter should be processed
     * for the current tick.
     */
    [[nodiscard]] bool IsVisible();

    /**
     * Resolves entity transform history for one effect attachment lane, blends orientation/position at `tick` +
     * `interp`, and writes the resulting world matrix (optionally composed with one parent-bone local transform).
     */
    [[nodiscard]] static bool
    InterpolatePosition(const CEffectImpl* effect, VMatrix4* outMatrix, int tick, float interp);

    /**
     * Interpolates emitter attachment transform at `(tick=0, interp=0.0)` and
     * projects the first start-vector lane through that matrix into `mPos`.
     */
    void Interpolate() override;

    /**
     * Applies lifetime/attachment visibility gates and destroys the effect
     * when one terminal condition is met.
     */
    [[nodiscard]] bool ProcessLifetime();

    /**
     * Per-frame emitter update: refreshes cached position, gates on lifetime/visibility, bumps the active-emitter stat,
     * rebuilds curves when invalid.
     */
    void OnTick() override;

    /**
     * Added in our engine implementation (`sim_ParallelEffects`): resolves the "Render_ActiveEmitters" handle that
     * OnTick looks up on first use, so ticks on sim workers never race to set it.
     */
    static void PrepareTickStats();

    /**
     * Emits the accumulated whole+fractional particle count for one sub-tick.
     */
    [[nodiscard]] bool Tick(std::int32_t tick);

    /**
     * Rebuilds the cached particle template from the current curve lanes and
     * scalar params, then marks the emitter valid.
     */
    void UpdateCurve();

    /**
     * Serializes base effect lanes, emitter metadata, blueprint pointer,
     * particle payload, and visibility/lifetime state.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Inverse of `MemberSerialize`: reads base effect lanes, emitter metadata, curves vector, blueprint pointer,
     * particle payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

  public:
    /**
     * Default-constructs one emitter: invokes the `CEffectImpl` base ctor, zeroes the emitter type, arms the embedded
     * `mCurves` fastvector on its own 21-entry inline window, default-constructs the particle slot.
     */
    CEfxEmitter();

    /**
     * Blueprint-driven emitter ctor. Chains the manager-bound `CEffectImpl` base ctor, fills `mCurves` with 21 default
     * curves, sizes the param/texture/string lanes.
     */
    CEfxEmitter(
      CEffectManagerImpl* manager,
      const moho::math::Vector3<float>& position,
      int scriptObjectToken,
      const REmitterBlueprint* blueprint
    );

  private:
    friend struct CEfxEmitterLayoutVerifier;
    friend class CEffectSteps; // Added in our engine implementation (sim_EffectSteps): reads and writes mLife

    SCFA_PACKED_PLACE(scfa::fastvector_n<SEfxCurve, kEmitterCurveCount> mCurves); // +0x198
    SCFA_PACKED_PLACE(float mTotalEmissions);                                    // +0x644
    SCFA_PACKED_PLACE(std::uint32_t mLife);                                      // +0x648
    EmitterType mEmitterType;                    // +0x190
    [[maybe_unused]] std::uint8_t mPad194[0x04]; // +0x194
    /**
     * A `0x10` `{start_, end_, capacity_, originalVec_}`
     * head at `+0x198` followed immediately by its own `21 * 0x38` inline window
     * at `+0x1A8`, which ends exactly where `mBlueprint` begins (`+0x640`).
     *
     * Capacity is exactly the fill count, so a well-formed emitter never leaves
     * the inline window -- the destructor's heap arm is dead in practice and stays
     * only because the container cannot know that.
     *
     * Formerly modelled as a hand-written `CEfxCurveVectorRuntime` four-pointer
     * head plus a separate `std::uint8_t mInlineCurveStorage[21 * 0x38]` byte
     * lane, with both constructors writing the four pointers by hand and
     * `mEnd` spelled `reinterpret_cast<SEfxCurve*>(&mBlueprint)` -- the
     * capacity-end of the window happens to be the address of the next member.
     */
    SCFA_RETAIL_PLACE(scfa::fastvector_n<SEfxCurve, kEmitterCurveCount> mCurves); // +0x198
    REmitterBlueprint* mBlueprint;                            // +0x640
    SCFA_RETAIL_PLACE(float mTotalEmissions);                 // +0x644
    SCFA_RETAIL_PLACE(std::uint32_t mLife);                   // +0x648
    SWorldParticle mParticle;                                 // +0x64C
    bool mValid;                                              // +0x6D8
    [[maybe_unused]] std::uint8_t mPad6D9[0x03];              // +0x6D9
    std::uint32_t mZCurveMask;                                // +0x6DC
    std::int32_t mMaxLifetime;                                // +0x6E0
    bool mVisible;                                            // +0x6E4
    [[maybe_unused]] std::uint8_t mPad6E5[0x03];              // +0x6E5
    std::uint32_t mLastUpdate;                                // +0x6E8
    moho::math::Vector3f mPos;                                // +0x6EC
  };

  struct CEfxEmitterLayoutVerifier
  {
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mEmitterType) == 0x190, "CEfxEmitter::mEmitterType offset must be 0x190");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mCurves) == 0x198, "CEfxEmitter::mCurves offset must be 0x198");
    SCFA_LAYOUT_ASSERT(sizeof(CEfxEmitter::mCurves) == 0x4A8, "CEfxEmitter::mCurves size must be 0x4A8");
    SCFA_LAYOUT_ASSERT(
      offsetof(CEfxEmitter, mCurves.inlineVec_) == 0x1A8,
      "CEfxEmitter::mCurves inline window offset must be 0x1A8"
    );
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mBlueprint) == 0x640, "CEfxEmitter::mBlueprint offset must be 0x640");
    SCFA_LAYOUT_ASSERT(
      offsetof(CEfxEmitter, mTotalEmissions) == 0x644,
      "CEfxEmitter::mTotalEmissions offset must be 0x644"
    );
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mLife) == 0x648, "CEfxEmitter::mLife offset must be 0x648");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mParticle) == 0x64C, "CEfxEmitter::mParticle offset must be 0x64C");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mValid) == 0x6D8, "CEfxEmitter::mValid offset must be 0x6D8");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mZCurveMask) == 0x6DC, "CEfxEmitter::mZCurveMask offset must be 0x6DC");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mMaxLifetime) == 0x6E0, "CEfxEmitter::mMaxLifetime offset must be 0x6E0");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mVisible) == 0x6E4, "CEfxEmitter::mVisible offset must be 0x6E4");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mLastUpdate) == 0x6E8, "CEfxEmitter::mLastUpdate offset must be 0x6E8");
    SCFA_LAYOUT_ASSERT(offsetof(CEfxEmitter, mPos) == 0x6EC, "CEfxEmitter::mPos offset must be 0x6EC");
    SCFA_LAYOUT_ASSERT(sizeof(CEfxEmitter) == 0x6F8, "CEfxEmitter size must be 0x6F8");
  };
} // namespace moho
