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

    // Preserve the legacy `InstanceCounter<CAiSteeringImpl>` base-subobject slot.
    MOHO_EBO_PADDING_FIELD(1);

    SCFA_PACKED_PLACE(Unit* mOwnerUnit);
    SCFA_PACKED_PLACE(moho::math::Vector3f mWaypoints[4]);
    SCFA_PACKED_PLACE(std::int32_t mWaypointCount);
    SCFA_PACKED_PLACE(std::int32_t mCurrentWaypointIndex);
    SCFA_PACKED_PLACE(ELayer mMovementLayer);
    SCFA_PACKED_PLACE(CUnitMotion* mUnitMotion);
    SCFA_PACKED_PLACE(SCollisionInfo mCollisionInfo);
    SCFA_PACKED_PLACE(CAiPathSpline* mPath);
    SCFA_PACKED_PLACE(moho::math::Vector3f mCollisionAvoidTarget);
    SCFA_PACKED_PLACE(moho::math::Vector3f mDestination);
    SCFA_PACKED_PLACE(std::uint8_t mNeedsWaypointRefresh);
    SCFA_PACKED_PLACE(std::uint8_t mTopSpeedFromCalc1);
    SCFA_PACKED_PLACE(std::uint8_t mTopSpeedFromCalc2);
    SCFA_PACKED_PLACE(std::uint8_t mForceTopSpeed);
    SCFA_PACKED_PLACE(std::uint8_t mPausedForStateTransition);
    SCFA_PACKED_PLACE(std::uint8_t mPadA1[3]);
    SCFA_RETAIL_PLACE(Unit* mOwnerUnit);
    SCFA_RETAIL_PLACE(moho::math::Vector3f mWaypoints[4]);
    SCFA_RETAIL_PLACE(std::int32_t mWaypointCount);
    SCFA_RETAIL_PLACE(std::int32_t mCurrentWaypointIndex);
    SCFA_RETAIL_PLACE(ELayer mMovementLayer);
    SCFA_RETAIL_PLACE(CUnitMotion* mUnitMotion);
    SCFA_RETAIL_PLACE(SCollisionInfo mCollisionInfo);
    SCFA_RETAIL_PLACE(CAiPathSpline* mPath);
    SCFA_RETAIL_PLACE(moho::math::Vector3f mCollisionAvoidTarget);
    SCFA_RETAIL_PLACE(moho::math::Vector3f mDestination);
    SCFA_RETAIL_PLACE(std::uint8_t mNeedsWaypointRefresh);
    SCFA_RETAIL_PLACE(std::uint8_t mTopSpeedFromCalc1);
    SCFA_RETAIL_PLACE(std::uint8_t mTopSpeedFromCalc2);
    SCFA_RETAIL_PLACE(std::uint8_t mForceTopSpeed);
    SCFA_RETAIL_PLACE(std::uint8_t mPausedForStateTransition);
    SCFA_RETAIL_PLACE(std::uint8_t mPadA1[3]);
  };

  /**
   * Allocates and constructs CAiSteeringImpl.
   */
  IAiSteering* AI_CreateSteering(Unit* unit, CUnitMotion* motion, ELayer layer);
} // namespace moho
