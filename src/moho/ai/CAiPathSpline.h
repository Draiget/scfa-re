// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/reflection/Reflection.h"
#include "moho/math/Vector2f.h"
#include "moho/math/Vector3f.h"
#include "moho/misc/WeakPtr.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class Unit;
  class VTransform;

  /**
   * Collision reaction category stored in steering collision state.
   */
  enum ECollisionType : std::int32_t
  {
    COLLISIONTYPE_None = 0,
    COLLISIONTYPE_1 = 1,
    COLLISIONTYPE_2 = 2,
    COLLISIONTYPE_3 = 3,
    COLLISIONTYPE_4 = 4,
    COLLISIONTYPE_5 = 5,
  };

  /**
   * Path spline generation mode.
   */
  enum EPathType : std::int32_t
  {
    PT_0 = 0,
    PT_1 = 1,
    PT_2 = 2,
    PT_3 = 3,
    PT_4 = 4,
  };

  using EPathSplineType = EPathType;

  /**
   * Path point steering-state tag used by spline generation/update logic.
   */
  enum EPathPointState : std::int32_t
  {
    PPS_0 = 0,
    PPS_1 = 1,
    PPS_2 = 2,
    PPS_3 = 3,
    PPS_4 = 4,
    PPS_5 = 5,
    PPS_6 = 6,
    PPS_7 = 7,
    PPS_8 = 8,
  };

  struct CPathPoint
  {
    static scfa::RType* sType;

    /**
     * Loads path-point position/direction vectors and state enum lanes from a
     * read archive payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves path-point position/direction vectors and state enum lanes into
     * a write archive payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    moho::math::Vector3f mPosition;  // +0x00
    moho::math::Vector3f mDirection; // +0x0C
    EPathPointState mState;   // +0x18
  };

  SCFA_LAYOUT_ASSERT(sizeof(CPathPoint) == 0x1C, "CPathPoint size must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(CPathPoint, mPosition) == 0x00, "CPathPoint::mPosition offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CPathPoint, mDirection) == 0x0C, "CPathPoint::mDirection offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CPathPoint, mState) == 0x18, "CPathPoint::mState offset must be 0x18");

  struct SteeringParams
  {
    /**
     * Builds steering scalar/vector lanes from unit physics + attributes and a
     * source/destination/forward snapshot.
     */
    SteeringParams(
      Unit* unit,
      const moho::math::Vector3f& sourcePosition,
      const moho::math::Vector3f& destinationPosition,
      const moho::math::Vector3f& forwardVector,
      float speedLimit,
      bool skipDynamicLimits
    ) noexcept;

    float mMaxSpeed;                // +0x00
    float mMaxReverseSpeed;         // +0x04
    float mMaxAcceleration;         // +0x08
    float mMaxBrake;                // +0x0C
    float mMaxSteer;                // +0x10
    float mInvTurnRadius;           // +0x14
    float mTurnRate;                // +0x18
    float mTurnFacingRate;          // +0x1C
    float mDeltaX;                  // +0x20
    float mDeltaZ;                  // +0x24
    moho::math::Vector2f mForwardXZ; // +0x28
    float mDistance;                // +0x30
    float mDistanceSq;              // +0x34
    std::uint8_t mRotateOnSpot;     // +0x38
    std::uint8_t pad_39_3B[0x03]{}; // +0x39
    float mRotateOnSpotThreshold;   // +0x3C
  };

  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mMaxSpeed) == 0x00, "SteeringParams::mMaxSpeed offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(SteeringParams, mMaxReverseSpeed) == 0x04,
    "SteeringParams::mMaxReverseSpeed offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SteeringParams, mMaxAcceleration) == 0x08,
    "SteeringParams::mMaxAcceleration offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mMaxBrake) == 0x0C, "SteeringParams::mMaxBrake offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mMaxSteer) == 0x10, "SteeringParams::mMaxSteer offset must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(SteeringParams, mInvTurnRadius) == 0x14,
    "SteeringParams::mInvTurnRadius offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mTurnRate) == 0x18, "SteeringParams::mTurnRate offset must be 0x18");
  SCFA_LAYOUT_ASSERT(
    offsetof(SteeringParams, mTurnFacingRate) == 0x1C,
    "SteeringParams::mTurnFacingRate offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mDeltaX) == 0x20, "SteeringParams::mDeltaX offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mDeltaZ) == 0x24, "SteeringParams::mDeltaZ offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mForwardXZ) == 0x28, "SteeringParams::mForwardXZ offset must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mDistance) == 0x30, "SteeringParams::mDistance offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(SteeringParams, mDistanceSq) == 0x34, "SteeringParams::mDistanceSq offset must be 0x34");
  SCFA_LAYOUT_ASSERT(
    offsetof(SteeringParams, mRotateOnSpot) == 0x38,
    "SteeringParams::mRotateOnSpot offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SteeringParams, mRotateOnSpotThreshold) == 0x3C,
    "SteeringParams::mRotateOnSpotThreshold offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SteeringParams) == 0x40, "SteeringParams size must be 0x40");

  /**
   * Builds one temporary `SteeringParams` snapshot from a transform origin,
   * destination vector, and transform-derived XZ forward lane.
   */
  [[nodiscard]]
  SteeringParams BuildSteeringParamsFromTransform(
    Unit* unit,
    const VTransform& transform,
    const moho::math::Vector3f& destination
  ) noexcept;

  /**
   * Rotates one XZ direction toward a target direction by at most the supplied
   * max turn angle, preserving source length semantics.
   */
  moho::math::Vector2f* RotateDirectionTowardTargetLimited(
    moho::math::Vector2f* outDirection,
    float maxTurnRadians,
    float sourceX,
    float sourceZ,
    float targetX,
    float targetZ
  ) noexcept;

  /**
   * Converts one XZ direction lane into a yaw-only quaternion orientation.
   */
  moho::math::Quaternionf* BuildHeadingQuaternionFromDirection2D(
    const moho::math::Vector2f* direction,
    moho::math::Quaternionf* outOrientation
  ) noexcept;

  struct SCollisionInfo
  {
    // The unit on collision course. It was an `SCollisionLink` look-alike read
    // through a `WeakPtr<IUnit>` cast.
    WeakPtr<Unit> mUnit;           // +0x00
    moho::math::Vector3f mPos;     // +0x08
    ECollisionType mCollisionType; // +0x14
    std::int32_t mTickGate;        // +0x18 (used as sim-tick gate when mCollisionType == COLLISIONTYPE_1)

    /**
     * Loads weak-unit link, collision position/type, and tick-gate state.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves weak-unit link, collision position/type, and tick-gate state.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SCollisionInfo) == 0x1C, "SCollisionInfo size must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SCollisionInfo, mUnit) == 0x00, "SCollisionInfo::mUnit offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SCollisionInfo, mPos) == 0x08, "SCollisionInfo::mPos offset must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(SCollisionInfo, mCollisionType) == 0x14,
    "SCollisionInfo::mCollisionType offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SCollisionInfo, mTickGate) == 0x18, "SCollisionInfo::mTickGate offset must be 0x18");

  /**
   * Clears collision link/position/state values for steering collision info.
   */
  void ResetCollisionInfo(SCollisionInfo& info);

  /**
   * Continuation state for subsequent spline regeneration.
   */
  struct SContinueInfo
  {
    static scfa::RType* sType;

    moho::math::Vector3f mOldPosition;  // +0x00
    moho::math::Vector3f mOldDirection; // +0x0C
    moho::math::Vector3f mOldVelocity;  // +0x18
    EPathPointState mState;      // +0x24

    /**
     * Loads continuation vectors/state from archive lanes.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves continuation vectors/state into archive lanes.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  using SPathSplineContinuationInfo = SContinueInfo;

  SCFA_LAYOUT_ASSERT(sizeof(SContinueInfo) == 0x28, "SContinueInfo size must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(SContinueInfo, mOldPosition) == 0x00, "SContinueInfo::mOldPosition offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(SContinueInfo, mOldDirection) == 0x0C,
    "SContinueInfo::mOldDirection offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SContinueInfo, mOldVelocity) == 0x18, "SContinueInfo::mOldVelocity offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(SContinueInfo, mState) == 0x24, "SContinueInfo::mState offset must be 0x24");

  class CAiPathSpline
  {
  public:
    CAiPathSpline();

    ~CAiPathSpline();

    /**
     * Rebuilds/extends local steering path nodes from the current unit state.
     */
    int Update(Unit* unit, int updateMode);

    /**
     * Generates a path spline toward a target destination vector.
     */
    void Generate(Unit* unit, const moho::math::Vector3f& destination, int pathType, bool allowContinuation);

    /**
     * Loads path-spline node/state payload, tracks prebuilt node pointers, and
     * restores continuation lanes from archive data.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves path-spline node/state payload and pre-created node pointers into
     * the write archive.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Releases heap-backed node storage and restores inline buffer ownership.
     */
    void ResetNodesToInline();

    /**
     * Returns node pointer for an index if it is within `mNodeCount`; otherwise null.
     */
    [[nodiscard]]
    CPathPoint* TryGetNode(std::uint32_t index);

    [[nodiscard]]
    const CPathPoint* TryGetNode(std::uint32_t index) const;

  public:
    static scfa::RType* sType;

    // 0x00..0x23F
    scfa::core::FastVectorN<CPathPoint, 20> nodes;
    std::uint32_t mCurrentNodeIndex; // +0x240
    std::uint32_t mNodeCount;        // +0x244
    EPathType mPathType;             // +0x248
    SContinueInfo mContinuation;     // +0x24C
    std::uint32_t mTailWord;         // +0x274 (semantic unresolved)
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(scfa::core::FastVectorN<CPathPoint, 20>) == 0x240,
    "FastVectorN<CPathPoint,20> size must be 0x240"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CAiPathSpline) == 0x278, "CAiPathSpline size must be 0x278");
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathSpline, nodes) == 0x00, "CAiPathSpline::nodes offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathSpline, mCurrentNodeIndex) == 0x240,
    "CAiPathSpline::mCurrentNodeIndex offset must be 0x240"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathSpline, mNodeCount) == 0x244, "CAiPathSpline::mNodeCount offset must be 0x244");
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathSpline, mPathType) == 0x248, "CAiPathSpline::mPathType offset must be 0x248");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathSpline, mContinuation) == 0x24C,
    "CAiPathSpline::mContinuation offset must be 0x24C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathSpline, mTailWord) == 0x274, "CAiPathSpline::mTailWord offset must be 0x274");

  class SCollisionInfoTypeInfo : public scfa::RType
  {
  public:
    /**
     * Preregisters `SCollisionInfo` RTTI so lookup resolves to this type helper.
     */
    SCollisionInfoTypeInfo();

    ~SCollisionInfoTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class ECollisionTypeTypeInfo final : public scfa::REnumType
  {
  public:
    /**
     * Preregisters `ECollisionType` RTTI so lookup resolves to this enum helper.
     */
    ECollisionTypeTypeInfo();

    ~ECollisionTypeTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class CPathPointTypeInfo : public scfa::RType
  {
  public:
    ~CPathPointTypeInfo() override;
    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  /**
   * Owns the reflected enum descriptor for `EPathPointState`.
   */
  class EPathPointStateTypeInfo final : public scfa::REnumType
  {
  public:
    ~EPathPointStateTypeInfo() override;
    [[nodiscard]] const char* GetName() const override;
    void Init() override;
  };

  struct CPathPointSerializer : scfa::SerSaveLoadHelper<CPathPoint>
  {};

  /**
   * Constructs and preregisters `EPathPointState` type-info.
   */
  void register_EPathPointStateTypeInfo();

  /**
   * Constructs/preregisters `SCollisionInfo` type-info.
   */
  void register_SCollisionInfoTypeInfo();

  /**
   * Constructs/preregisters `ECollisionType` enum type-info.
   */
  void register_ECollisionTypeTypeInfo();

  /**
   * Constructs and preregisters `CPathPoint` type-info.
   */
  void register_CPathPointTypeInfo();

  /**
   * Constructs/preregisters startup RTTI metadata for
   * `scfa::fastvector<CPathPoint>`.
   */
  void register_FastVectorCPathPointType();

  SCFA_LAYOUT_ASSERT(sizeof(SCollisionInfoTypeInfo) == 0x64, "SCollisionInfoTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(ECollisionTypeTypeInfo) == 0x78, "ECollisionTypeTypeInfo size must be 0x78");
  SCFA_LAYOUT_ASSERT(sizeof(CPathPointTypeInfo) == 0x64, "CPathPointTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(EPathPointStateTypeInfo) == 0x78, "EPathPointStateTypeInfo size must be 0x78");
} // namespace moho
