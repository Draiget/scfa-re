// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/PartSlab.h"
#include <cstddef>
#include <cstdint>

#include "legacy/containers/Vector.h"
#include "moho/ai/IAiSiloBuild.h"
#include "moho/misc/CEconomyEvent.h"

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
  class SerConstructResult;
} // namespace scfa

namespace moho
{
  class Unit;
  class UnitWeapon;

  enum ESiloBuildStage : std::int32_t
  {
    SBS_Idle = 0,
    SBS_Prepare = 1,
    SBS_Active = 2,
    SBS_Finish = 3,
  };

  struct SSiloBuildInfo
  {
    static scfa::RType* sType;

    /**
     * Loads one silo slot payload from archive lanes.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves one silo slot payload into archive lanes.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    UnitWeapon* mWeapon;           // +0x00
    std::int32_t mAmmo;            // +0x04
    std::int32_t mMaxStorageCount; // +0x08
  };

  /**
   * The queued silo types. The 0x0C `{proxy, head, size}` head sits over a
   * 0x0C `{next, prev, ESiloType}` node, which is `fa::list`'s node for a
   * 4-byte element -- the same instantiation the reflection side
   * (`CAiSiloBuildImplTypeInfo.cpp`) already names.
   */
  using SSiloTypeList = fa::list<ESiloType>;

  class CAiSiloBuildImpl : public IAiSiloBuild
  {
  public:
    // Added in our engine implementation (sim_UnitParts, 64-bit): one made for a unit while its part scope is
    // open sits in the block behind the unit (moho/core/PartSlab.h).
    SCFA_PART_SLAB_ALLOCATED
    /**
     * Constructs an empty silo-build implementation for archive load paths.
     */
    CAiSiloBuildImpl();

    /**
     * Initializes silo slots/queue state and refreshes linked weapon info.
     */
    explicit CAiSiloBuildImpl(Unit* unit);

    ~CAiSiloBuildImpl() override;

    void SiloUpdateProjectileBlueprint() override;

    [[nodiscard]]
    bool SiloIsBusy(ESiloType type) const override;

    [[nodiscard]]
    bool SiloIsFull(ESiloType type) const override;

    [[nodiscard]]
    std::int32_t SiloGetBuildCount(ESiloType type) const override;

    [[nodiscard]]
    std::int32_t SiloGetStorageCount(ESiloType type) const override;

    [[nodiscard]]
    std::int32_t SiloGetMaxStorageCount(ESiloType type) const override;

    void SiloAdjustStorageCount(ESiloType type, std::int32_t delta) override;

    [[nodiscard]]
    bool SiloAddBuild(ESiloType type) override;

    void SiloTick() override;

    void SiloAssistWithResource(const SEconValue& value) override;

    void SiloStopBuild() override;

    /**
     * Allocates one silo-build implementation object for serializer construct
     * callbacks and publishes it to the construct result.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads reflected silo-build implementation state from archive lanes.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves reflected silo-build implementation state into archive lanes.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

  public:
    static scfa::RType* sType;

    Unit* mUnit;                 // +0x04
    SSiloBuildInfo mSiloInfo[2]; // +0x08
    SSiloTypeList mSiloTypes;    // +0x20
    CEconRequest* mRequest;      // +0x2C
    ESiloBuildStage mState;      // +0x30
    SEconValue mSegmentCost;     // +0x34
    SEconValue mSegmentSpent;    // +0x3C
    float mSegments;             // +0x44
    // The FAF hot-patches that replace SiloAssistWithResource (0x01291617) and
    // SiloTick's SBS_Active arm (0x0129155F), plus GiveNukeSiloAmmo's segment
    // setter (0x0128E97B), all read and write it as a float of fractional
    // segments. The unpatched serializers still move it with ReadInt/WriteInt.
    float mCurSegments; // +0x48
  };

  SCFA_LAYOUT_ASSERT(sizeof(SSiloBuildInfo) == 0x0C, "SSiloBuildInfo size must be 0x0C");

  SCFA_LAYOUT_ASSERT(sizeof(SSiloTypeList) == 0x0C, "SSiloTypeList size must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CAiSiloBuildImpl, mUnit) == 0x04, "CAiSiloBuildImpl::mUnit offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(CAiSiloBuildImpl, mSiloInfo) == 0x08, "CAiSiloBuildImpl::mSiloInfo offset must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSiloBuildImpl, mSiloTypes) == 0x20,
    "CAiSiloBuildImpl::mSiloTypes offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiSiloBuildImpl, mRequest) == 0x2C, "CAiSiloBuildImpl::mRequest offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(CAiSiloBuildImpl, mState) == 0x30, "CAiSiloBuildImpl::mState offset must be 0x30");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSiloBuildImpl, mSegmentCost) == 0x34,
    "CAiSiloBuildImpl::mSegmentCost offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSiloBuildImpl, mSegmentSpent) == 0x3C,
    "CAiSiloBuildImpl::mSegmentSpent offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiSiloBuildImpl, mSegments) == 0x44, "CAiSiloBuildImpl::mSegments offset must be 0x44");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSiloBuildImpl, mCurSegments) == 0x48,
    "CAiSiloBuildImpl::mCurSegments offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CAiSiloBuildImpl) == 0x4C, "CAiSiloBuildImpl size must be 0x4C");
} // namespace moho
