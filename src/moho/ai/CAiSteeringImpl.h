// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/PartSlab.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/ai/CAiPathSpline.h"
#include "moho/ai/IAiSteering.h"
#include "moho/task/CTask.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class CUnitMotion;
  class Unit;
  enum ELayer : std::int32_t;

  class MOHO_EMPTY_BASES CAiSteeringImpl : public IAiSteering, public CTask, public InstanceCounter<CAiSteeringImpl>
  {
  public:
    // Added in our engine implementation (sim_UnitParts, 64-bit): a unit's own one sits in the
    // block behind the unit (moho/core/PartSlab.h).
    SCFA_PART_SLAB_ALLOCATED

    CAiSteeringImpl();

    CAiSteeringImpl(Unit* unit, CUnitMotion* motion, ELayer layer);

    ~CAiSteeringImpl() override;

    CUnitMotion* SetWaypoints(const moho::math::Vector3f* waypoints, int waypointCount) override;

    int GetWaypoints(moho::math::Vector3f* outWaypoints) const override;

    moho::math::Vector3f GetWaypoint() const override;

    bool IsDone() const override;

    SCollisionInfo* GetColInfo() override;

    void SetCol(ECollisionType type, const moho::math::Vector3f& position) override;

    CAiPathSpline* GetPath() override;

    void CalcAtTopSpeed1(bool enabled) override;

    void CalcAtTopSpeed2(bool enabled) override;

    void UseTopSpeed(bool enabled) override;

    void Stop() override;

    /**
     * Advances waypoint steering logic once per task tick.
     */
    int Execute() override;

    [[nodiscard]]
    int GetVal() const;

    bool ProcessSplineMovement();

    bool DriveToNextWaypoint();

    bool FlyToNextWaypoint();

    void UpdatePath(int pathMode, const moho::math::Vector3f& destination, bool allowContinuation);

    void CheckCollisions();

    /**
     * Loads steering runtime fields from one archive lane in serializer order.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves steering runtime fields to one archive lane in serializer order.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    [[nodiscard]]
    static moho::math::Vector3f TrySnapPosToWaypoint(
      const CAiSteeringImpl& steering,
      int index,
      const moho::math::Vector3f& currentPos,
      float tolerance
    );

  public:
    static scfa::RType* sType;

#if !defined(MOHO_ABI_MSVC8_COMPAT)
    // Preserve the legacy `InstanceCounter<CAiSteeringImpl>` base-subobject slot at +0x1C.
    MOHO_EBO_PADDING_FIELD(1);
#endif

    SCFA_PACKED_PLACE(Unit* mOwnerUnit);                       // +0x20
    SCFA_PACKED_PLACE(moho::math::Vector3f mWaypoints[4]);     // +0x24
    SCFA_PACKED_PLACE(std::int32_t mWaypointCount);            // +0x54
    SCFA_PACKED_PLACE(std::int32_t mCurrentWaypointIndex);     // +0x58
    SCFA_PACKED_PLACE(ELayer mMovementLayer);                  // +0x5C
    SCFA_PACKED_PLACE(CUnitMotion* mUnitMotion);               // +0x60
    SCFA_PACKED_PLACE(SCollisionInfo mCollisionInfo);          // +0x64
    SCFA_PACKED_PLACE(CAiPathSpline* mPath);                   // +0x80
    SCFA_PACKED_PLACE(moho::math::Vector3f mCollisionAvoidTarget); // +0x84
    SCFA_PACKED_PLACE(moho::math::Vector3f mDestination);          // +0x90
    SCFA_PACKED_PLACE(std::uint8_t mNeedsWaypointRefresh);     // +0x9C
    SCFA_PACKED_PLACE(std::uint8_t mTopSpeedFromCalc1);        // +0x9D
    SCFA_PACKED_PLACE(std::uint8_t mTopSpeedFromCalc2);        // +0x9E
    SCFA_PACKED_PLACE(std::uint8_t mForceTopSpeed);            // +0x9F
    SCFA_PACKED_PLACE(std::uint8_t mPausedForStateTransition); // +0xA0
    SCFA_PACKED_PLACE(std::uint8_t mPadA1[3]);                 // +0xA1
    SCFA_RETAIL_PLACE(Unit* mOwnerUnit);                       // +0x20
    SCFA_RETAIL_PLACE(moho::math::Vector3f mWaypoints[4]);     // +0x24
    SCFA_RETAIL_PLACE(std::int32_t mWaypointCount);            // +0x54
    SCFA_RETAIL_PLACE(std::int32_t mCurrentWaypointIndex);     // +0x58
    SCFA_RETAIL_PLACE(ELayer mMovementLayer);                  // +0x5C
    SCFA_RETAIL_PLACE(CUnitMotion* mUnitMotion);               // +0x60
    SCFA_RETAIL_PLACE(SCollisionInfo mCollisionInfo);          // +0x64
    SCFA_RETAIL_PLACE(CAiPathSpline* mPath);                   // +0x80
    SCFA_RETAIL_PLACE(moho::math::Vector3f mCollisionAvoidTarget); // +0x84
    SCFA_RETAIL_PLACE(moho::math::Vector3f mDestination);          // +0x90
    SCFA_RETAIL_PLACE(std::uint8_t mNeedsWaypointRefresh);     // +0x9C
    SCFA_RETAIL_PLACE(std::uint8_t mTopSpeedFromCalc1);        // +0x9D
    SCFA_RETAIL_PLACE(std::uint8_t mTopSpeedFromCalc2);        // +0x9E
    SCFA_RETAIL_PLACE(std::uint8_t mForceTopSpeed);            // +0x9F
    SCFA_RETAIL_PLACE(std::uint8_t mPausedForStateTransition); // +0xA0
    SCFA_RETAIL_PLACE(std::uint8_t mPadA1[3]);                 // +0xA1
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAiSteeringImpl) == 0xA4, "CAiSteeringImpl size must be 0xA4");
  SCFA_LAYOUT_ASSERT(offsetof(CAiSteeringImpl, mOwnerUnit) == 0x20, "CAiSteeringImpl::mOwnerUnit offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(CAiSteeringImpl, mWaypoints) == 0x24, "CAiSteeringImpl::mWaypoints offset must be 0x24");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mWaypointCount) == 0x54,
    "CAiSteeringImpl::mWaypointCount offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mCurrentWaypointIndex) == 0x58,
    "CAiSteeringImpl::mCurrentWaypointIndex offset must be 0x58"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mMovementLayer) == 0x5C,
    "CAiSteeringImpl::mMovementLayer offset must be 0x5C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mUnitMotion) == 0x60,
    "CAiSteeringImpl::mUnitMotion offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mCollisionInfo) == 0x64,
    "CAiSteeringImpl::mCollisionInfo offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiSteeringImpl, mPath) == 0x80, "CAiSteeringImpl::mPath offset must be 0x80");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mCollisionAvoidTarget) == 0x84,
    "CAiSteeringImpl::mCollisionAvoidTarget offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mDestination) == 0x90,
    "CAiSteeringImpl::mDestination offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mNeedsWaypointRefresh) == 0x9C,
    "CAiSteeringImpl::mNeedsWaypointRefresh offset must be 0x9C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mTopSpeedFromCalc1) == 0x9D,
    "CAiSteeringImpl::mTopSpeedFromCalc1 offset must be 0x9D"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mTopSpeedFromCalc2) == 0x9E,
    "CAiSteeringImpl::mTopSpeedFromCalc2 offset must be 0x9E"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mForceTopSpeed) == 0x9F,
    "CAiSteeringImpl::mForceTopSpeed offset must be 0x9F"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiSteeringImpl, mPausedForStateTransition) == 0xA0,
    "CAiSteeringImpl::mPausedForStateTransition offset must be 0xA0"
  );

  /**
   * Allocates and constructs CAiSteeringImpl.
   */
  IAiSteering* AI_CreateSteering(Unit* unit, CUnitMotion* motion, ELayer layer);
} // namespace moho
