// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/effects/rendering/CEffectImpl.h"
#include "moho/entity/SEntAttachInfo.h"
#include "moho/particles/SWorldBeam.h"

namespace moho
{
  struct GeomCamera3;
  struct RBeamBlueprint;
  struct SCreateBeamParams;

  class CEfxBeam : public CEffectImpl
  {
  public:
    SCFA_TYPE_POOLED(
      CEfxBeam
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    static scfa::RType* sType;

    /**
     * Initializes default effect, attachment, and beam payload state.
     */
    CEfxBeam();

    /**
     * Constructs a blueprint-driven beam effect bound to `manager`: chains the manager-bound CEffectImpl base ctor,
     * seeds the endpoint attach-info to the detached beam-end default, sizes the effect parameter/texture/string lanes.
     */
    CEfxBeam(CEffectManagerImpl* manager, const RBeamBlueprint* blueprint, int armyIndex);

    /**
     * Create-params beam ctor. Chains the manager-bound CEffectImpl base ctor using the request's army/script token,
     * seeds the endpoint attach-info to the detached beam-end default, sizes the effect parameter/texture/string lanes.
     */
    CEfxBeam(CEffectManagerImpl* manager, const SCreateBeamParams& params);

    /**
     * Releases beam texture lanes and detaches endpoint weak-link ownership.
     */
    ~CEfxBeam() override;

    void MemberDeserialize(scfa::ReadArchive* archive);

    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Per-frame beam tick: ages lifetime (destroying expired beams), refreshes endpoint transforms, queues the beam
     * payload when a camera can see it, and draws debug cap segments when dbg_EfxBeams is set.
     */
    void OnTick() override;

    /**
     * Applies camera-frustum and focused-army recon visibility tests for this
     * beam and updates cached `mVisible` state when re-evaluation is due.
     */
    [[nodiscard]] bool CanSeeCam(const GeomCamera3* camera);

    /**
     * Rebuilds beam render parameters from effect params, rebinding beam
     * textures and width/scroll/repeat lanes.
     */
    void Reset();

    /**
     * Updates beam endpoint transforms from current attachment state and
     * handles detach/destroy paths for invalid source attachments.
     */
    [[nodiscard]] bool Update();

    /**
     * Binds source attachment lanes through `SetBone`, stores end weak-target
     * ownership, and clamps negative end-bone indices to zero.
     */
    void AttachEntityToEntity(
      Entity* sourceEntity,
      std::int32_t sourceBoneIndex,
      Entity* targetEntity,
      std::int32_t targetBoneIndex
    );

    /**
     * Returns the cached reflection descriptor for `CEfxBeam`.
     */
    [[nodiscard]]
    static scfa::RType* StaticGetClass();

  public:
    SCFA_PACKED_PLACE(SEntAttachInfo mEnd);        // +0x19C
    SCFA_PACKED_PLACE(SWorldBeam mBeam);           // +0x1C8
    SCFA_PACKED_PLACE(bool mIsNew);                // +0x294
    SCFA_PACKED_PLACE(std::uint8_t mPad295[0x03]); // +0x295
    std::int32_t mBlendMode;    // +0x190
    bool mVisible;              // +0x194
    std::uint8_t mPad195[0x03]; // +0x195
    std::uint32_t mLastUpdate;  // +0x198
    SCFA_RETAIL_PLACE(SEntAttachInfo mEnd);        // +0x19C
    SCFA_RETAIL_PLACE(SWorldBeam mBeam);           // +0x1C8
    SCFA_RETAIL_PLACE(bool mIsNew);                // +0x294
    SCFA_RETAIL_PLACE(std::uint8_t mPad295[0x03]); // +0x295
  };

  SCFA_LAYOUT_ASSERT(offsetof(CEfxBeam, mBlendMode) == 0x190, "CEfxBeam::mBlendMode offset must be 0x190");
  SCFA_LAYOUT_ASSERT(offsetof(CEfxBeam, mVisible) == 0x194, "CEfxBeam::mVisible offset must be 0x194");
  SCFA_LAYOUT_ASSERT(offsetof(CEfxBeam, mLastUpdate) == 0x198, "CEfxBeam::mLastUpdate offset must be 0x198");
  SCFA_LAYOUT_ASSERT(offsetof(CEfxBeam, mEnd) == 0x19C, "CEfxBeam::mEnd offset must be 0x19C");
  SCFA_LAYOUT_ASSERT(offsetof(CEfxBeam, mBeam) == 0x1C8, "CEfxBeam::mBeam offset must be 0x1C8");
  SCFA_LAYOUT_ASSERT(offsetof(CEfxBeam, mIsNew) == 0x294, "CEfxBeam::mIsNew offset must be 0x294");
  SCFA_LAYOUT_ASSERT(sizeof(CEfxBeam) == 0x298, "CEfxBeam size must be 0x298");
} // namespace moho
