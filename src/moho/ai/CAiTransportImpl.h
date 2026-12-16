// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/PartSlab.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "legacy/containers/Vector.h"
#include "moho/ai/IFormationInstance.h"
#include "moho/ai/IAiTransport.h"
#include "moho/ai/SAiReservedTransportBone.h"
#include "moho/containers/SCoordsVec2.h"
#include "moho/misc/WeakPtr.h"
#include "moho/entity/Entity.h"
#include "moho/math/Quaternion.h"

namespace scfa
{
  class ReadArchive;
  class SerConstructResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  struct RUnitBlueprint;
  struct SCoordsVec2;
  struct SOCellPos;

  enum class ETransportClass : std::int32_t
  {
    TRANSPORTCLASS_1 = 1,
    TRANSPORTCLASS_2 = 2,
    TRANSPORTCLASS_3 = 3,
    TRANSPORTCLASS_4 = 4,
    TRANSPORTCLASS_SPECIAL = 5,
  };

  /**
   * Attach-point record used by transport slot assignment.
   */
  struct SAttachPoint
  {
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    std::uint32_t index; // +0x00
    moho::math::Vector3f localPos; // +0x04
    float distSq;        // +0x10
  };
  SCFA_LAYOUT_ASSERT(sizeof(SAttachPoint) == 0x14, "SAttachPoint size must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(SAttachPoint, index) == 0x00, "SAttachPoint::index offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SAttachPoint, localPos) == 0x04, "SAttachPoint::localPos offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(SAttachPoint, distSq) == 0x10, "SAttachPoint::distSq offset must be 0x10");

  struct STransportPickUpInfo
  {
    /**
     * Initializes fallback position/orientation lanes and resets pickup-unit
     * set storage to an empty inline-backed state.
     */
    STransportPickUpInfo();

    /**
     * Linear-scans pickup storage for `unit`, comparing owning-unit pointers
     * rather than binary-searching by entity id.
     */
    [[nodiscard]] bool HasUnit(const Unit* unit) const noexcept;

    /**
     * Removes one matching unit from pickup storage (if present) and clears the
     * `mHasSpace` flag when pickup storage becomes empty.
     */
    void RemoveUnit(Unit* unit) noexcept;

    /**
     * Reads `mFallbackPos` (SCoordsVec2), `mOri` (Quaternionf), `mPos` (Vector3f), `mUnits` (EntitySetTemplate<Unit>),
     * and `mHasSpace` (bool) from the archive via cached RType lookups.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes `mFallbackPos` (SCoordsVec2), `mOri` (Quaternionf), `mPos` (Vector3f), `mUnits` (EntitySetTemplate<Unit>),
     * and `mHasSpace` (bool) into the archive via cached RType lookups.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    SCFA_PACKED_PLACE(EntitySetTemplate<Unit> mUnits); // +0x28
    SCoordsVec2 mFallbackPos;       // +0x00
    moho::math::Quaternionf mOri;   // +0x08
    moho::math::Vector3f mPos;      // +0x18
    std::uint32_t mReserved24;      // +0x24
    SCFA_RETAIL_PLACE(EntitySetTemplate<Unit> mUnits); // +0x28
    std::uint8_t mHasSpace;         // +0x50
    std::uint8_t mUnknown51[0x07];  // +0x51
  };
  SCFA_LAYOUT_ASSERT(sizeof(STransportPickUpInfo) == 0x58, "STransportPickUpInfo size must be 0x58");
  SCFA_LAYOUT_ASSERT(
    offsetof(STransportPickUpInfo, mFallbackPos) == 0x00,
    "STransportPickUpInfo::mFallbackPos offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(offsetof(STransportPickUpInfo, mOri) == 0x08, "STransportPickUpInfo::mOri offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(STransportPickUpInfo, mPos) == 0x18, "STransportPickUpInfo::mPos offset must be 0x18");
  SCFA_LAYOUT_ASSERT(
    offsetof(STransportPickUpInfo, mUnits) == 0x28,
    "STransportPickUpInfo::mUnits offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(STransportPickUpInfo, mHasSpace) == 0x50,
    "STransportPickUpInfo::mHasSpace offset must be 0x50"
  );

  class CAiTransportImpl : public IAiTransport
  {
  public:
    // Added in our engine implementation (sim_UnitParts, 64-bit): one made for a unit while its part scope is
    // open sits in the block behind the unit (moho/core/PartSlab.h).
    SCFA_PART_SLAB_ALLOCATED
    /**
     * Initializes transport runtime lanes, and when `unit` is provided also
     * derives category flags, attach-point buckets, and entity-set registry links.
     */
    explicit CAiTransportImpl(Unit* unit = nullptr);

    /**
     * Allocates one `CAiTransportImpl` instance and publishes it via
     * `SerConstructResult::SetUnowned`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads runtime transport state lanes from the read archive.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves runtime transport state lanes into the write archive.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Clears transport waiting-formation state and destroys live stored units
     * before regular member/base teardown.
     */
    ~CAiTransportImpl() override;

    bool TransportIsAirStagingPlatform() const override;

    bool TransportIsTeleporter() const override;

    EntitySetTemplate<Unit> TransportGetLoadedUnits(bool) const override;

    void TransportAddPickupUnits(const EntitySetTemplate<Unit>&, SCoordsVec2) override;

    void TransportRemovePickupUnit(Unit*, bool) override;

    void TransportRemoveUnitReservation(Unit*) override;

    unsigned int TransportGetPickupUnitCount() const override;

    EntitySetTemplate<Unit> TransportGetPickupUnits() override;

    bool TransportCanCarryUnit(Unit*) const override;

    bool TransportHasSpaceFor(const RUnitBlueprint*) override;

    bool TransportAssignSlot(Unit*, int) override;

    bool TransportAttachUnit(Unit*) override;

    bool TransportDetachUnit(Unit*) override;

    EntitySetTemplate<Unit> TransportDetachAllUnits(bool) override;

    bool TransportIsUnitAssignedForPickup(Unit*) const override;

    SOCellPos TransportGetPickupUnitPos(Unit*) const override;

    void TransportAtPickupPosition() override;

    bool TransportIsReadyForUnit(Unit*) const override;

    int TransportGetAttachBone(Unit*) const override;

    SOCellPos TransportGetAttachPosition(Unit*) const override;

    moho::math::Vector3f TransportGetAttachBonePosition(Unit*) const override;

    VTransform TransportGetAttachBoneTransform(Unit*) const override;

    moho::math::Vector3f TransportGetAttachFacing(Unit*) const override;

    moho::math::Vector3f TransportGetPickupFacing() const override;

    void TransportAddToStorage(Unit*) override;

    void TransportRemoveFromStorage(Unit*, VTransform&) override;

    EntitySetTemplate<Unit> TransportGetStoredUnits() const override;

    bool TransportIsStoredUnit(Unit*) const override;

    bool TransportHasAvailableStorage() const override;

    int TransportReserveStorage(Unit*, moho::math::Vector3f&, moho::math::Vector3f&, float&) override;

    void TransportClearReservation(Unit*) override;

    void TransportResetReservation() override;

    void TransportUnreserveUnattachedSpots() override;

    void TransportRemoveFromWaitingList(Unit*) override;

    EntitySetTemplate<Unit> TransportGetUnitsWaitingForPickup() const override;

    IFormationInstance* TransportGetWaitingFormation() const override;

    void TransportGenerateWaitingFormationForUnits(const EntitySetTemplate<Unit>&) override;

    void TransportClearWaitingFormation() override;

    void TranspotSetTeleportDest(Unit*) override;

    moho::math::Vector3f TransportGetTeleportDest() const override;

    Unit* TransportGetTeleportBeacon() const override;

    bool TransportIsTeleportBeaconReady() const override;

  private:
    /**
     * Scans transport skeleton bones and buckets attach indices by bone-name
     * tag into launch/class/generic attach vectors.
     */
    void SetUpAttachPoints();

    const SAiReservedTransportBone* GetReservedBone(Unit*) const;

    /**
     * Returns the bone on the *carried unit* that it should hang by: the index of its own "AttachPoint" bone, else `0`
     * when the unit can fly, else `-1` for the blueprint centre-height anchor.
     */
    int GetBestAttachPoint(Unit*) const;

    void AttachUnitToBone(Unit* unit, unsigned int transportBoneIndex, unsigned int attachBoneIndex);

    bool TransportValidateType(const RUnitBlueprint*) const;

    void TransportFindAttachList(
      int unitClass,
      fa::vector<SAttachPoint>& attachPoints,
      fa::vector<SAttachPoint>& outAttachPoints,
      int& outAttachSize
    );

    /**
     * Rebuilds one destination attach-point vector from source lanes using the
     * same zero-init + resize + copy sequence as the VC8 helper constructor.
     */
    static fa::vector<SAttachPoint>*
    CopyAttachPointVector(const fa::vector<SAttachPoint>& source, fa::vector<SAttachPoint>& destination);

    fa::vector<int> GetClosestAttachPointsTo(fa::vector<SAttachPoint> attachPoints, int hookIndex, int attachSize);

    bool IsBoneReserved(fa::vector<int> boneIndices);

    void ReserveBone(
      unsigned int bestAttachBoneIndex,
      Unit* unit,
      unsigned int transportBoneIndex,
      fa::vector<int> boneIndices
    );

  public:
    static scfa::RType* sType;

    SCFA_PACKED_PLACE(Unit* mUnit);                          // +0x0C
    SCFA_PACKED_PLACE(EntitySetTemplate<Unit> mUnitSet30);   // +0x30
    SCFA_PACKED_PLACE(EntitySetTemplate<Unit> mStoredUnits); // +0x58
    SCFA_PACKED_PLACE(EntitySetTemplate<Unit> mUnitSet80);   // +0x80
    SCFA_PACKED_PLACE(STransportPickUpInfo mPickupInfo);     // +0xB8
    SCFA_RETAIL_PLACE(Unit* mUnit);                          // +0x0C
    WeakPtr<Unit> mTeleportBeacon;                       // +0x10
    std::uint8_t mStagingPlatform;                       // +0x18
    std::uint8_t mTeleportation;                         // +0x19
    std::uint8_t mUnknown1A[0x02];                       // +0x1A
    std::int32_t mAttachpoints;                          // +0x1C
    std::int32_t mNextGeneric;                           // +0x20
    std::int32_t mLaunchAttachIndex;                     // +0x24
    std::int32_t mGenericOverflow;                       // +0x28
    std::uint8_t mUnknown2C[0x04];                       // +0x2C
    SCFA_RETAIL_PLACE(EntitySetTemplate<Unit> mUnitSet30);   // +0x30
    SCFA_RETAIL_PLACE(EntitySetTemplate<Unit> mStoredUnits); // +0x58
    SCFA_RETAIL_PLACE(EntitySetTemplate<Unit> mUnitSet80);   // +0x80
    fa::vector<SAiReservedTransportBone> mReservedBones; // +0xA8
    SCFA_RETAIL_PLACE(STransportPickUpInfo mPickupInfo); // +0xB8
    IFormationInstance* mWaitingFormation;               // +0x110
    moho::math::Vector3f mPickupFacing;                  // +0x114
    fa::vector<SAttachPoint> mGenericAttachPoints;       // +0x120
    fa::vector<SAttachPoint> mClass1AttachPoints;        // +0x130
    fa::vector<SAttachPoint> mClass2AttachPoints;        // +0x140
    fa::vector<SAttachPoint> mClass3AttachPoints;        // +0x150
    fa::vector<SAttachPoint> mClass4AttachPoints;        // +0x160
    fa::vector<SAttachPoint> mClassSAttachPoints;        // +0x170
    fa::vector<SAttachPoint> mLaunchAttachPoints;        // +0x180
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAiTransportImpl) == 0x190, "CAiTransportImpl size must be 0x190");
  SCFA_LAYOUT_ASSERT(offsetof(CAiTransportImpl, mUnit) == 0x0C, "CAiTransportImpl::mUnit offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mTeleportBeacon) == 0x10,
    "CAiTransportImpl::mTeleportBeacon offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mStagingPlatform) == 0x18,
    "CAiTransportImpl::mStagingPlatform offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mTeleportation) == 0x19,
    "CAiTransportImpl::mTeleportation offset must be 0x19"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mAttachpoints) == 0x1C,
    "CAiTransportImpl::mAttachpoints offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mNextGeneric) == 0x20,
    "CAiTransportImpl::mNextGeneric offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mLaunchAttachIndex) == 0x24,
    "CAiTransportImpl::mLaunchAttachIndex offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mGenericOverflow) == 0x28,
    "CAiTransportImpl::mGenericOverflow offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mStoredUnits) == 0x58,
    "CAiTransportImpl::mStoredUnits offset must be 0x58"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mReservedBones) == 0xA8,
    "CAiTransportImpl::mReservedBones offset must be 0xA8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mPickupInfo) == 0xB8,
    "CAiTransportImpl::mPickupInfo offset must be 0xB8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mWaitingFormation) == 0x110,
    "CAiTransportImpl::mWaitingFormation offset must be 0x110"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mPickupFacing) == 0x114,
    "CAiTransportImpl::mPickupFacing offset must be 0x114"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mGenericAttachPoints) == 0x120,
    "CAiTransportImpl::mGenericAttachPoints offset must be 0x120"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiTransportImpl, mLaunchAttachPoints) == 0x180,
    "CAiTransportImpl::mLaunchAttachPoints offset must be 0x180"
  );
} // namespace moho
