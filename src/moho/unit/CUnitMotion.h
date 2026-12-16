// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/PartSlab.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/containers/Rect2.h"
#include "scfa/core/reflection/Reflection.h"
#include "moho/ai/EAirCombatState.h"
#include "moho/math/Vector3f.h"
#include "moho/misc/CEconomyEvent.h"
#include "moho/misc/WeakPtr.h"
#include "moho/render/camera/VTransform.h"
#include "moho/task/ETaskStatus.h"
#include "moho/unit/core/Unit.h"
#include "moho/unit/EUnitMotionEnums.h"
#include "moho/math/Box3.h"
#include "moho/math/Quaternion.h"

namespace scfa
{
  class SerConstructResult;
} // namespace scfa

namespace moho
{
  enum EEntityType : std::uint32_t;
  struct CPathPoint;
  class CAiTarget;
  class Entity;
  struct SEntAttachInfo;
  struct SPhysBody;
  enum ELayer : std::int32_t;
  /**
   * Vertical-motion event, reported to Lua as `OnMotionVertEventChange`.
   *
   * The table is bounded by its neighbours -- the horz-event table at
   * 0x00F58350 and the turn-event table at 0x00F58374 -- so it is exactly five
   * wide.
   *
   * This used to read `UMVE_None = 0, UMVE_Top = 1, ...`, which named every
   * value one place too high and invented a "None" the engine does not have.
   * The numeric values in use were already right -- a LAYER_Sub unit is set to
   * 1, which is "Bottom" (submerged), which is "Top" (cruise altitude) -- so
   * this rename is behaviour-preserving and only corrects the spelling.
   */
  enum EUnitMotionVertEvent : std::int32_t
  {
    UMVE_Top = 0,
    UMVE_Bottom = 1,
    UMVE_Up = 2,
    UMVE_Down = 3,
    UMVE_Hover = 4,
  };
  class Unit;
  struct VAxes3;

  /**
   * One tick's air-steering control output - linear force and torque, both
   * in world space, ready for the physics-body integrator.
   */
  struct SControlOutput
  {
    moho::math::Vector3f force;  // +0x00
    moho::math::Vector3f torque; // +0x0C
  };
  SCFA_LAYOUT_ASSERT(sizeof(SControlOutput) == 0x18, "SControlOutput size must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(SControlOutput, force) == 0x00, "SControlOutput::force offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SControlOutput, torque) == 0x0C, "SControlOutput::torque offset must be 0x0C");

  /**
   * Steering-facing ABI surface used by CAiSteeringImpl.
   *
   * Exposes layout/entrypoints used by AI steering and motion paths.
   */
  class CUnitMotion
  {
  public:
    SCFA_PART_SLAB_ALLOCATED // Added in our engine implementation, sim_UnitParts
      static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Initializes default motion lanes, identity transforms, and raised-platform
     * weak-pointer runtime vector storage.
     */
    CUnitMotion();

    /**
     * Gameplay constructor used by `Unit`'s gameplay constructor for any blueprint with a real motion type: binds the
     * unit, seeds target position and facing from its spawn pose, sizes the physics body from the blueprint.
     */
    explicit CUnitMotion(Unit* unit);

    /**
     * Releases owned economy-request registration and raised-platform weak
     * pointer runtime storage.
     */
    ~CUnitMotion();

    /**
     * Allocates and construct-initializes one `CUnitMotion`, then publishes it
     * as an unowned construct result.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads serialized runtime motion state lanes for one `CUnitMotion`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves serialized runtime motion state lanes for one `CUnitMotion`.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Stops active motion; optional hold-position pointer may be null.
     */
    void Stop(const moho::math::Vector3f* holdPosition);

    /**
     * Sets motion target position for common steering paths.
     */
    void SetTarget(const moho::math::Vector3f& target);

    /**
     * Normalizes one requested facing vector and stores it as formation-facing.
     */
    void SetFacing(const moho::math::Vector3f& facing);

    /**
     * Sets motion target with explicit steering vector and destination layer.
     */
    void SetTarget(const moho::math::Vector3f& target, const moho::math::Vector3f& steeringVector, ELayer layer);

    /**
     * Applies layer-transition side effects for sub<->water transitions, then
     * commits one new target layer lane.
     */
    void SetNewTargetLayer(ELayer newLayer);

    /**
     * Applies immediate transform warp to owning unit, retargets motion lanes
     * to the new position, and re-arms surface-collision processing for land.
     */
    void Warp(const VTransform& transform);

    /**
     * Projects requested recoil vector against current unit-facing vector and
     * accumulates damped recoil impulse into runtime motion state.
     */
    void AddRecoilImpulse(const moho::math::Vector3f& impulse);

    /**
     * Applies impulse against owner motion runtime; air units forward directly into body velocity, while non-air units
     * blend motion lanes and can force ballistic transition + pending transform update when requested.
     */
    void AddImpulse(const moho::math::Vector3f& impulse, bool transitionToBallistic);

    /**
     * Writes one immediate velocity + orientation payload into the owner's
     * physics-body runtime state.
     */
    void SetImmediateVelocity(const moho::math::Vector3f& velocity, const moho::math::Quaternionf& orientation);

    /**
     * Forces attached-motion state and canonical attached events
     * (`Horz=Stopped`, `Vert=Top`) and emits the corresponding script callbacks.
     */
    void NotifyAttached(const SEntAttachInfo& attachInfo);

    /**
     * Rebuilds post-detach target/motion state from detach-parent orientation,
     * then optionally forces air-layer + ballistic transition callbacks.
     */
    void NotifyDetached(Entity* detachedFromEntity, bool skipBallistic);

    /**
     * Returns true when motion reached the currently requested target cell.
     */
    [[nodiscard]]
    bool AtTarget() const;

    /**
     * Returns true when the owner unit's current layer is compatible with the
     * blueprint movement type.
     */
    [[nodiscard]] bool IsOnValidLayer() const;

    /**
     * Returns movement activity from air-body speed magnitude or spline
     * waypoint presence for non-air paths.
     */
    [[nodiscard]] bool IsMoving() const;

    /**
     * Copies current velocity into caller-provided output storage.
     */
    moho::math::Vector3f* GetVelocity(moho::math::Vector3f* outVelocity) const;

    /**
     * Snaps one transform onto sampled terrain/raised-platform points under
     * the unit footprint and tilts orientation to the computed surface normal.
     */
    [[nodiscard]] VTransform SnapToGround(const VTransform& sourceTransform);

    /**
     * Ticks refueling/fuel-drain state and handles staging-platform repair
     * request bookkeeping while in top/hover motion states.
     */
    void ProcessFuelLevels();

    /**
     * Per-tick motion driver called from `Unit::MotionTick`. Handles the being-built/submerged vertical-event special
     * case, refreshes surface collision/fuel/command-queue bookkeeping.
     */
    [[nodiscard]] ETaskStatus MotionTick();

    /**
     * Added in our engine implementation (sim_MotionLoadEarly): asks for every cache line of this object, so the
     * lines the motion step reads arrive while the unit's tick does its earlier parts. Changes nothing.
     */
    void LoadForStep() const noexcept
    {
      const char* const self = reinterpret_cast<const char*>(this);
      for (std::size_t offset = 0; offset < sizeof(CUnitMotion); offset += 64u) {
        __builtin_prefetch(self + offset);
      }
    }

  private:
    /**
     * Added in our engine implementation (sim_MotionSleep, 64-bit): what `MotionTick` writes for a ground or naval
     * unit at rest -- the preparation tick, the transform it hands `MoveTo` (the current one), and whether the dive
     * speed is cleared.
     */
    struct SStationaryStep
    {
      VTransform transform;
      std::int32_t preparationTick;
      bool clearDivingSpeed;
    };

    /**
     * Added in our engine implementation (sim_MotionSleep, 64-bit): reads every input `MotionTick` reads for a unit at
     * rest and returns 0 when the full step would only write what `out` holds (no callback, no layer, terrain, fuel,.
     */
    [[nodiscard]] int CheckStationaryStep(SStationaryStep& out) const;

    /**
     * Added in our engine implementation (sim_MotionSleep): makes the writes `CheckStationaryStep` found, in the
     * full step's order.
     */
    void ApplyStationaryStep(SStationaryStep& step);

    /**
     * Added in our engine implementation (sim_MotionSleepCheck): runs the full step and logs MOTIONSLEEP-CHECK
     * when it wrote anything the short step would not have.
     */
    [[nodiscard]] ETaskStatus MotionTickChecked(const SStationaryStep& predicted);

    /**
     * Updates recoil/roll damping lanes and returns one normalized roll-hack
     * tilt normal used by water-motion snapping.
     */
    [[nodiscard]] moho::math::Vector3f CalcRollHack();

    /**
     * Snaps one transform to terrain/water elevation rules and applies
     * roll-hack tilt while updating submerged-elevation carry state.
     */
    [[nodiscard]] VTransform SnapToWater(const VTransform& sourceTransform);

    /**
     * Samples map elevation at one target XY lane and stores terrain/water-clamped
     * target elevation.
     */
    void ReCalcCurTargetElevation(const moho::math::Vector3f& targetPosition);

    /**
     * Updates horizontal event lane, emits script callback, and refreshes intel
     * when entering stopped motion.
     */
    void SetMotionHorzEvent(EUnitMotionHorzEvent event);

    /**
     * Updates vertical event lane and emits vertical-motion script callback.
     */
    void SetMotionVertEvent(EUnitMotionVertEvent event);

    /**
     * Current binary build keeps this lane as a no-op.
     */
    void SetMotionTurnEvent(EUnitMotionTurnEvent event);

    /**
     * Updates motion-state lane and emits state-change script callback.
     */
    void SetMotionState(EUnitMotionState state);

    /**
     * Normalizes one pending transform quaternion, validates target lanes, and
     * commits the move request into owning `Entity` pending-transform state.
     */
    void MoveTo(VTransform& transform, float timeStep);

    /**
     * Computes one air-control damping factor from desired movement magnitude,
     * formation top-speed cache, and air blueprint damping coefficients.
     */
    [[nodiscard]] float CalcAirMovementDampingFactor(const moho::math::Vector3f& movementVector);

    /**
     * Computes desired vertical target offset from target entity/layer state,
     * local offset vector, and unit air-combat elevation rules.
     */
    [[nodiscard]] float
    CalcDesiredTargetElevation(const CAiTarget& target, const moho::math::Vector3f& offsetFromUnit) const;

    /**
     * Computes winged-air vertical lift from target elevation delta and air
     * blueprint lift factor.
     */
    [[nodiscard]] float CalcWingedLift(float maxLift, float wingFactor) const;

    /**
     * Resolves current air-move elevation target from carrier state, absolute
     * height lane, and owner elevation attributes.
     */
    [[nodiscard]] float GetElevation() const;

    /**
     * Returns true when transport/hover constraints require this air unit to
     * stay hovering instead of committing to landing.
     */
    [[nodiscard]] bool ShouldHoverInsteadOfLand() const;

    /**
     * Interpolates transform position/orientation between stored layer-change
     * endpoints and advances transition progress tick state.
     */
    void TransitionBetweenLayers(VTransform& transform);

    /**
     * Re-evaluates which layer the unit belongs in now that it has moved, by comparing the terrain elevation under it
     * against the water surface, and moves it between Land, Seabed and Water accordingly.
     */
    void UpdateCurrentLayer();

    /**
     * Shared land/water move integrator lane; computes one movement step into
     * `transform` and reports integration output through `outMoveDistance`.
     */
    [[nodiscard]] bool CalcMoveCommon(VTransform& transform, float* outMoveDistance);

    /**
     * Runs one land move step through `CalcMoveCommon`, conditionally snaps to
     * terrain/raised-platform state, and updates common motion events.
     */
    void CalcMoveLand(VTransform& transform, float* outMoveDistance);

    /**
     * Runs one water move step through `CalcMoveCommon`, applies dive/surface
     * transitions and water snap, and updates common horizontal motion events.
     */
    void CalcMoveWater(VTransform& transform, float* outMoveDistance);

    /**
     * Runs one hover move step through `CalcMoveCommon`, then drives the two cosmetic lean lanes a hovering unit rides
     * on — an acceleration-driven body tilt and a wandering wobble whose target is re-rolled every fifth tick.
     */
    void CalcMoveHover(VTransform& transform, float* outMoveDistance);

    /**
     * Runs one ballistic (free-fall) motion step. Integrates gravity into the owner's velocity and predicts a new
     * position; if a stored angular impulse (`mTorque`) is non-zero.
     */
    void CalcMoveBallistic(VTransform& transform, float* outMoveDistance);

    /**
     * Updates horizontal motion-event state from move-success and speed/target
     * proximity heuristics.
     */
    void ProcessCommonMotionState(bool moveSucceeded);

    /**
     * Selects the nearest non-dead nearby unit that exposes raised platforms
     * in its blueprint physics and stores it as the active platform candidate.
     */
    void FindIntersectingRaisedPlatform();

    /**
     * Rebuilds the raised-platform candidate list and resolves surface collisions after the owner unit's last move:
     * clears the candidate lane, skips air/sub/dead/being-built/attached/flying/pushed units.
     */
    void ProcessSurfaceCollisionFromLastMove();

  public:
    /**
     * Added in our engine implementation (sim_MotionPrepass): the box and gather flags
     * `ProcessSurfaceCollisionFromLastMove` would query the grid with now, or false when it would not query.
     */
    [[nodiscard]] bool SurfaceCollisionQuery(moho::math::Box3f& box, EEntityType& gatherFlags) const;

  private:
    /**
     * Updates submerge/surface depth while moving up/down and commits layer +
     * vertical-event transitions when crossing the dive targets.
     */
    [[nodiscard]] bool HandleDivingAndSurfacing();

    /**
     * Rebuilds winged-air steering axes, force, and wing-orientation bias from
     * the current air-combat state and motion inputs.
     */
    void CalcWingedOrientation(
      const moho::math::Vector3f& referenceVector,
      const moho::math::Vector3f& controlVector,
      const moho::math::Vector3f& primaryVector,
      const moho::math::Vector3f& fallbackVector,
      VAxes3& outAxes,
      moho::math::Vector3f& outForce,
      float& wingOri
    );

    /**
     * Computes hover up/forward control axes from velocity delta, gravity,
     * elevation ratio, and hover-bank blueprint lanes.
     */
    void CalcHoverOrientation(const SPhysBody& body, const moho::math::Vector3f& referenceVector, VAxes3& outAxes);

    /**
     * Picks (and, on a randomized timer, re-rolls) a circling radius/ elevation/direction around the unit's focus
     * (while building/repairing) or attack target (otherwise, using the target weapon's max radius).
     */
    void CalcCirclingOrientation(
      const SPhysBody& body,
      VAxes3& outAxes,
      moho::math::Vector3f& outDesiredVelocity,
      CAiTarget& target
    );

    /**
     * Selects an air-steering axis set for the current tick - winged flight, circling-around-focus-target, or plain
     * hover - based on unit/combat/ carrier state.
     */
    void ComputeAirControl(
      const SPhysBody& body,
      const moho::math::Vector3f& fallbackVector,
      const moho::math::Vector3f& controlVector,
      const moho::math::Vector3f& primaryVector,
      const moho::math::Vector3f& referenceVector,
      SControlOutput* out,
      CAiTarget& target
    );

    /**
     * Air-unit combat-state machine ("dogfighting" AI). Advances `mCombatState` (Combat / NormalTurn / CombatTurn /
     * break-off / return- to-map-center) from target distance/heading/layer/mobility evidence.
     */
    void ComputeAirCombatTactics(
      const moho::math::Vector3f& currentHeading,
      const CAiTarget& target,
      moho::math::Vector3f& outDesiredVelocity
    );

    /**
     * Per-tick air-motion update. Computes the desired steering direction and top speed toward `mTargetPosition`, runs
     * the (rare) land/water/ hover transition search.
     */
    void CalcMoveAir(VTransform& outTransform, float* outMoveDistance);

  public:
    Unit* mUnit;                           // +0x00
    CPathPoint* mNextWaypoint;             // +0x04
    CPathPoint* mFollowingWaypoint;        // +0x08
    float mFuelUseTime;                    // +0x0C
    bool mStopRequested;                   // +0x10
    // Added in our engine implementation (sim_MotionSleep): whether the attacker has a weapon slaved to the
    // body: 0 not known yet, 1 none, 2 one or more.
    mutable std::uint8_t mSlavedWeaponHint; // +0x11
    std::uint8_t mPad12[0x02];              // +0x12
    moho::math::Vector3f mTargetPosition;   // +0x14
    moho::math::Vector3f mFormationVec;     // +0x20
    moho::math::Vector3f mPos;              // +0x2C
    moho::math::Vector3f mVelocity;         // +0x38
    moho::math::Vector3f mVector44;         // +0x44
    float mCurElevation;                   // +0x50
    float mTargetElevation;                // +0x54
    float mNewElevation;                   // +0x58
    float mSubElevation;                   // +0x5C
    float mDivingSpeed;                    // +0x60
    float mHeight;                         // +0x64
    moho::math::Vector3f mVector68;        // +0x68
    ELayer mLayer;                         // +0x74
    EUnitMotionState mMotionState;         // +0x78
    EUnitMotionHorzEvent mHorzEvent;       // +0x7C
    EUnitMotionVertEvent mVertEvent;       // +0x80
    EUnitMotionTurnEvent mTurnEvent;       // +0x84
    EUnitMotionCarrierEvent mCarrierEvent; // +0x88
    bool mAlwaysUseTopSpeed;               // +0x8C
    bool mIsBeingPushed;                   // +0x8D
    bool mInStateTransition;               // +0x8E
    bool mUnknownBool8F;                   // +0x8F
    bool mProcessSurfaceCollision;         // +0x90
    bool mUnknownBool91;                   // +0x91
    std::uint8_t mPad92[0x02];             // +0x92
    float mUnknownFloat94;                 // +0x94
    float mUnknownFloat98;                 // +0x98
    float mRandomElevation;                // +0x9C
    EAirCombatState mCombatState;          // +0xA0
    std::uint32_t mCombatStateTimeoutTick; // +0xA4
    std::int32_t mSustainedTurnTicks;      // +0xA8
    std::int32_t mPreparationTick;         // +0xAC
    std::int32_t mStateWordB0;             // +0xB0
    moho::math::Vector3f mPreviousVelocity; // +0xB4
    // Body tilt applied on top of the terrain normal: a low-passed lean from
    // acceleration plus weapon recoil roll.
    moho::math::Vector3f mBodyTiltOffset; // +0xC0
    moho::math::Vector3f mRecoilImpulse;  // +0xCC
    // Hover wobble, a critically-damped chase of a periodically re-rolled
    // random target; the offset is added to the terrain normal like the tilt.
    moho::math::Vector3f mWobbleOffset;   // +0xD8
    moho::math::Vector3f mWobbleVelocity; // +0xE4
    moho::math::Vector3f mWobbleTarget;   // +0xF0
    // The force/torque pair this beat produced, written together by
    // `ComputeAirControl` as `out->force`/`out->torque`'s unrotated siblings.
    moho::math::Vector3f mForce; // +0xFC
    // Careful: the frame depends on which path last wrote it.
    //   - `ComputeAirControl` stores the **body-local, pre-inertia-scaled**
    //     torque (`torqueXRaw/Y/Z`), i.e. the term before the
    //     `/ mInvInertiaTensor` and the `MultQuadVec` by `mOrientation` that
    //     produce the `out->torque` actually applied. `CThrustManipulator`
    //     reads lane `.y` off this -- the yaw torque -- to swing its nozzle
    //     bone into the turn.
    // - The two tumble seeds (and the dead/ballistic branch of `CalcMoveAir`)
    //   instead store a **world-space** angular impulse: a random per-axis
    //   value scaled by inertia and then rotated by `mOrientation`.
    // Nothing reconciles the two, but nothing has to: both seeds run exactly
    // on entry to the ballistic state, so the only reader that treats it as
    // world-space -- `CalcMoveBallistic`'s `IntegrateFreefallStep` -- always
    // sees a value one of them just wrote.
    moho::math::Vector3f mTorque;      // +0x108
    WeakPtr<Unit> mRaisedPlatformUnit; // +0x114
    // Elapsed ticks of the in-progress layer transition; TransitionBetweenLayers
    // divides it by Physics.LayerTransitionDuration for the blend factor,
    // steps it once per tick, and clears it when the transition completes.
    float mLayerTransitionTicks; // +0x11C
    VTransform mLastTrans;       // +0x120
    VTransform mCurTrans;        // +0x13C
    union
    {
      scfa::Rect2i mReservation; // +0x158
      struct
      {
        std::int32_t mReservationMinX;
        std::int32_t mReservationMinZ;
        std::int32_t mReservationMaxX;
        std::int32_t mReservationMaxZ;
      };
    };
    bool mHasDoneCallback;         // +0x168
    std::uint8_t mPad169[0x03];    // +0x169
    CEconRequest* mEconomyRequest; // +0x16C
    SEconValue mRepairConsumption; // +0x170
    scfa::core::FastVectorN<WeakPtr<Entity>, 10> mRaisedPlatformCandidates; // +0x178
#if SCFA_ARCH_64BIT
    std::uint32_t mPrepassSlot =
      0xFFFFFFFFu; // Added in our engine implementation, sim_MotionPrepass: this unit's slot in the prepass
#endif
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitMotion) == 0x1D8, "CUnitMotion size must be 0x1D8");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mUnit) == 0x00, "CUnitMotion::mUnit offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mNextWaypoint) == 0x04, "CUnitMotion::mNextWaypoint offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mFollowingWaypoint) == 0x08,
    "CUnitMotion::mFollowingWaypoint offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mFuelUseTime) == 0x0C, "CUnitMotion::mFuelUseTime offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mPos) == 0x2C, "CUnitMotion::mPos offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mAlwaysUseTopSpeed) == 0x8C,
    "CUnitMotion::mAlwaysUseTopSpeed offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mIsBeingPushed) == 0x8D, "CUnitMotion::mIsBeingPushed offset must be 0x8D");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mInStateTransition) == 0x8E,
    "CUnitMotion::mInStateTransition offset must be 0x8E"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mProcessSurfaceCollision) == 0x90,
    "CUnitMotion::mProcessSurfaceCollision offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mLayer) == 0x74, "CUnitMotion::mLayer offset must be 0x74");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mMotionState) == 0x78, "CUnitMotion::mMotionState offset must be 0x78");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mHeight) == 0x64, "CUnitMotion::mHeight offset must be 0x64");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mVertEvent) == 0x80, "CUnitMotion::mVertEvent offset must be 0x80");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mCombatState) == 0xA0, "CUnitMotion::mCombatState offset must be 0xA0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mPreparationTick) == 0xAC,
    "CUnitMotion::mPreparationTick offset must be 0xAC"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mStateWordB0) == 0xB0, "CUnitMotion::mStateWordB0 offset must be 0xB0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mPreviousVelocity) == 0xB4,
    "CUnitMotion::mPreviousVelocity offset must be 0xB4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mRaisedPlatformUnit) == 0x114,
    "CUnitMotion::mRaisedPlatformUnit offset must be 0x114"
  );
  // The raised-platform candidate lane.
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mRaisedPlatformCandidates) == 0x178,
    "CUnitMotion::mRaisedPlatformCandidates offset must be 0x178"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(scfa::core::FastVectorN<WeakPtr<Entity>, 10>) == 0x60,
    "CUnitMotion::mRaisedPlatformCandidates size must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mLastTrans) == 0x120, "CUnitMotion::mLastTrans offset must be 0x120");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mCurTrans) == 0x13C, "CUnitMotion::mCurTrans offset must be 0x13C");
  SCFA_LAYOUT_ASSERT(offsetof(CUnitMotion, mReservation) == 0x158, "CUnitMotion::mReservation offset must be 0x158");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mHasDoneCallback) == 0x168,
    "CUnitMotion::mHasDoneCallback offset must be 0x168"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mEconomyRequest) == 0x16C,
    "CUnitMotion::mEconomyRequest offset must be 0x16C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitMotion, mRepairConsumption) == 0x170,
    "CUnitMotion::mRepairConsumption offset must be 0x170"
  );
} // namespace moho
