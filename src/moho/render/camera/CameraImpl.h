// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/containers/String.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/math/Vector2f.h"
#include "moho/render/camera/GeomCamera3.h"
#include "moho/script/CScriptEvent.h"
#include "moho/misc/WeakSet.h"
#include "moho/unit/Broadcaster.h"
#include "moho/math/AxisAlignedBox3.h"
#include "moho/math/Vector3.h"

struct lua_State;

namespace LuaPlus
{
  class LuaState;
}

namespace scfa
{
  class RRef;
  class RType;
} // namespace scfa

namespace moho
{
  struct SCameraTracking;
  class CScrLuaInitForm;
  class STIMap;
  class UserEntity;
  enum ECamTimeSource : std::int32_t;

  struct SCamShakeParams
  {
    moho::math::Vector3f mCenter{}; // +0x00
    float mMaxRange = 0.0f; // +0x0C
    /// Shake magnitude at the epicentre. Named `mMinMagnitude` until the
    /// falloff was read:
    /// `(field@0x14 - field@0x10) * (dist / range) + field@0x10`, so this field
    /// is what a listener standing on the epicentre gets and is the LARGER of
    /// the two in normal use. The `ShakeCamera` Lua binding passes its
    /// `maxIntensity` argument here.
    float mMagnitudeAtCenter = 0.0f; // +0x10
    /// Shake magnitude out at `mMaxRange`; the binding's `minIntensity`.
    float mMagnitudeAtMaxRange = 0.0f; // +0x14
    float mDuration = 0.0f;            // +0x18
  };

  SCFA_LAYOUT_ASSERT(sizeof(SCamShakeParams) == 0x1C, "SCamShakeParams size must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SCamShakeParams, mCenter) == 0x00, "SCamShakeParams::mCenter offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SCamShakeParams, mMaxRange) == 0x0C, "SCamShakeParams::mMaxRange offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SCamShakeParams, mMagnitudeAtCenter) == 0x10,
    "SCamShakeParams::mMagnitudeAtCenter offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SCamShakeParams, mMagnitudeAtMaxRange) == 0x14,
    "SCamShakeParams::mMagnitudeAtMaxRange offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SCamShakeParams, mDuration) == 0x18, "SCamShakeParams::mDuration offset must be 0x18");

  struct SCamFollowParams
  {
    std::int32_t mCurrentEntityId = 0; // +0x00
    std::int32_t mTargetEntityId = 0;  // +0x04
    float mTargetTimeLeft = 0.0f;      // +0x08
  };

  SCFA_LAYOUT_ASSERT(sizeof(SCamFollowParams) == 0x0C, "SCamFollowParams size must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SCamFollowParams, mCurrentEntityId) == 0x00,
    "SCamFollowParams::mCurrentEntityId offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SCamFollowParams, mTargetEntityId) == 0x04,
    "SCamFollowParams::mTargetEntityId offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SCamFollowParams, mTargetTimeLeft) == 0x08,
    "SCamFollowParams::mTargetTimeLeft offset must be 0x08"
  );

  /**
   * The live shake a camera is playing: the `SCamShakeParams` payload the
   * producer in `Entity.cpp` hands over, plus the two lanes only the camera
   * keeps. Deriving means there is one declaration of the payload and the
   * offsets cannot drift apart again -- which is how the old duplicate's
   * `mMinMagnitude`/`mMaxMagnitude` spelling came to disagree with the
   * producer in the first place.
   */
  struct SCamShakeState : SCamShakeParams
  {
    float mElapsed = 0.0f; // +0x1C
    float mScale = 0.0f;   // +0x20
  };

  SCFA_LAYOUT_ASSERT(sizeof(SCamShakeState) == 0x24, "SCamShakeState size must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(SCamShakeState, mElapsed) == 0x1C, "SCamShakeState::mElapsed offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SCamShakeState, mScale) == 0x20, "SCamShakeState::mScale offset must be 0x20");

  /**
   * Abstract time source behind `CameraImpl::mTimeSources`. Two concrete
   * implementations live in `CameraImpl.cpp` and are heap-allocated into the
   * two slots: system time at index 0, game time at index 1.
   */
  class CameraTimeSource
  {
  public:
    /// VTable slot 0, queried as `mTimeSources[mTimeSource]->Time()`.
    virtual float Time() = 0;

    /// VTable slot 1: the scalar-deleting destructor the `eh vector destructor iterator` lane in
    /// `CameraImpl::~CameraImpl` dispatches through.
    virtual ~CameraTimeSource() = default;
  };

  /**
   * Byte size of a live `CameraImpl`.
   *
   * `CameraImpl` derives from `RCamCamera` (vtable + self-linked broadcaster
   * node, +0x00..+0x0C) and `CScriptEvent` (+0x0C..+0x460), but almost all of
   * its own state -- everything past the two real base subobjects -- is reached
   * through the runtime views in `CameraImpl.cpp` (frustum lanes at
   * +0x460..+0x850) rather than declared as ordinary members. Anything
   * allocating a camera must use this size, not `sizeof(CameraImpl)`:
   * `RCamManager::CreateCamera` calls `operator new(0x858u)`, and the
   * constructor writes the whole block.
   */
  inline constexpr std::size_t kCameraImplRuntimeSize = 0x858u;

  /**
   * The polymorphic camera-manager base `CameraImpl` derives from. Adds nothing but
   * a vtable (destructor slot 0) over its `Broadcaster<SCameraTracking>` base at
   * +0x04 (RTTI); the reflected base-lane registration in `CameraImplTypeInfo.cpp`
   * (`AddCScriptEventBaseToCameraImplType`, offset `+0x0C`) is what places
   * `CScriptEvent` immediately after this 0x0C-byte base in every `CameraImpl`
   * instance.
   *
   * The destructor's own body (removing this camera from `RCamManager`
   * ownership; the base's destructor then unlinks the ring) lives in
   * `CameraImpl.cpp` and runs automatically, chained
   * after `CameraImpl::~CameraImpl`'s body, via ordinary C++ base-destructor
   * chaining -- it is never called explicitly.
   */
  class RCamCamera : public Broadcaster<SCameraTracking>
  {
  public:
    virtual ~RCamCamera();

    /// Slot 1.
    [[nodiscard]] virtual const char* CameraGetName() const = 0;

    /// Slot 2.
    [[nodiscard]] virtual const GeomCamera3& CameraGetView() const = 0;

    /// Slot 3.
    virtual void
    CameraSetViewport(const moho::math::Vector2f& viewportOrigin, const moho::math::Vector2f& viewportSize) = 0;

    /// Slot 4.
    virtual void CameraGetViewport(moho::math::Vector2f& viewportOrigin, moho::math::Vector2f& viewportSize) const = 0;

    /// Slot 5.
    [[nodiscard]] virtual moho::math::Vector2f Project(const moho::math::Vector3f& worldPoint) const = 0;

    /// Slot 6.
    [[nodiscard]] virtual GeomLine3 Unproject(const moho::math::Vector2f& screenPoint) const = 0;

    /// Slot 7.
    [[nodiscard]] virtual moho::math::Vector3f CameraScreenToSurface(const moho::math::Vector2f& screenPoint) const = 0;

    /// Slot 8.
    virtual void CameraReset() = 0;

    /// Slot 9.
    virtual void TargetNothing() = 0;

    /// Slot 10.
    virtual void TargetLocation(const moho::math::Vector3f& position, float seconds) = 0;

    /// Slot 11.
    virtual void TargetEntityBox(UserEntity* entity, float seconds) = 0;

    /// Slot 12.
    virtual void TargetEntities(const WeakSet<UserEntity>& entities, bool trackEntities, float zoom, float seconds) = 0;

    /// Slot 13.
    virtual void TargetBox(const moho::math::AxisAlignedBox3f& targetBox, float seconds) = 0;

    /// Slot 14.
    virtual void
    TargetManual(const moho::math::Vector3f& position, float heading, float pitch, float zoom, float seconds) = 0;

    /// Slot 15.
    [[nodiscard]] virtual UserEntity* GetTargetEntity() const = 0;

    /// Slot 16.
    virtual void CameraFollow(const SCamFollowParams& followParams) = 0;

    /// Slot 17.
    virtual void TargetNextEntity() = 0;

    /// Slot 18.
    [[nodiscard]] virtual const moho::math::Vector3f& CameraGetOffset() const = 0;

    /// Slot 19.
    [[nodiscard]] virtual float CameraGetTargetZoom() const = 0;

    /// Slot 20.
    [[nodiscard]] virtual float GetMaxZoom() const = 0;

    /// Slot 21.
    virtual void SetMaxZoomMult(float maxZoomMult) = 0;

    /// Slot 22.
    [[nodiscard]] virtual float CameraGetZoom() const = 0;

    /// Slot 23.
    [[nodiscard]] virtual float CameraGetPitch() const = 0;

    /// Slot 24.
    [[nodiscard]] virtual float CameraGetHeading() const = 0;

    /// Slot 25.
    virtual void CameraSetPitch(float pitchRadians) = 0;

    /// Slot 26.
    virtual void CameraSetHeading(float headingRadians) = 0;

    /// Slot 27.
    virtual void CameraSpin(const moho::math::Vector2f& spinDelta) = 0;

    /// Slot 28.
    [[nodiscard]] virtual bool CameraIsRotated() const = 0;

    /// Slot 29.
    virtual void CameraRevertRotation() = 0;

    /// Slot 30.
    virtual void CameraSetPivot(const moho::math::Vector2f& pivot) = 0;

    /// Slot 31.
    virtual void CameraZoom(float zoomDelta) = 0;

    /// Slot 32.
    virtual void CameraPan(const moho::math::Vector2f& panDelta) = 0;

    /// Slot 33.
    virtual void CameraSetOrtho(bool enabled) = 0;

    /// Slot 34.
    [[nodiscard]] virtual bool CameraIsOrtho() = 0;

    /// Slot 35.
    [[nodiscard]] virtual float LODMetric(const moho::math::Vector3f& offset) const = 0;

    /// Slot 36.
    virtual void SetLODScale(float scale) = 0;

    /// Slot 37.
    virtual void CanShake(bool canShake) = 0;

    /// Slot 38.
    virtual void CameraShake(const SCamShakeParams& shakeParams) = 0;

    /// Slot 39.
    [[nodiscard]] virtual scfa::core::FastVectorInline<WeakPtr<UserEntity>>& GetAllSoundEntitiesInFrustum() = 0;

    /// Slot 40.
    [[nodiscard]] virtual scfa::core::FastVectorInline<WeakPtr<UserEntity>>* GetAllUnitsInFrustum() = 0;

    /// Slot 41.
    [[nodiscard]] virtual scfa::core::FastVectorInline<WeakPtr<UserEntity>>* GetArmyUnitsInFrustum() = 0;

    /// Slot 42.
    [[nodiscard]] virtual moho::math::AxisAlignedBox3f GetViewBox() const = 0;

    /// Slot 43.
    [[nodiscard]] virtual moho::math::Vector3f GetTargetPosition() const = 0;

  protected:
    /**
     * `CameraImpl`'s constructor used to call this a second time as
     * `InitializeCameraBroadcasterLane`.
     */
    RCamCamera() = default;
  };

  class CameraImpl : public RCamCamera, public CScriptEvent
  {
  public:
    /// Cached reflection descriptor for `CameraImpl`, lazily resolved by
    /// `StaticGetClass()`/`GetClass()`.
    static scfa::RType* sType;

    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Overrides `CScriptEvent::GetClass` (which would otherwise report the
     * `CScriptEvent` base's own reflected type) to report `CameraImpl`'s.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Builds one runtime camera instance bound to terrain-map context and
     * optional Lua state ownership.
     */
    CameraImpl(scfa::StrArg name, const STIMap& map, LuaPlus::LuaState* luaState);

    /**
     * Tears down one runtime camera in reverse construction order. Unlinks each of the three frustum/spotter inline
     * weak-vector lanes from their tracked `UserEntity` owners and releases any heap-grown storage.
     */
    ~CameraImpl() override;

    /**
     * Overrides `CScriptEvent::GetDerivedObjectRef` to pack `{this, GetClass()}` (the complete `CameraImpl` object, not
     * just the `CScriptEvent` sub-object `CScriptEvent::GetDerivedObjectRef` would report) as a reflected object.
     */
    [[nodiscard]] scfa::RRef GetDerivedObjectRef() override;

    /**
     * Advances one camera runtime for the current sim/frame delta pair. When the camera follows the game clock,
     * recomputes the frame delta from the game-time source against the last frame's recorded time.
     */
    void Frame(float interpolationAlpha, float frameSeconds);

    /**
     * Advances camera target-zoom along its log-space slew curve, optionally pivot-shifts the target focus toward the
     * screen pivot when zooming out of Location/Hermite targeting, refreshes the camera FOV.
     */
    void UpdateBasis(float interpolationAlpha, float frameSeconds);

    /**
     * Advances entity-target tracking lanes for one Frame tick. Decrements the tracked-target countdown timer
     * (`mTargetTimeLeft`) when armed and dispatches `TargetNextEntity` when it elapses.
     */
    void UpdateTargets(float interpolationAlpha, float frameSeconds);

    /**
     * Drives one active timed-move / Hermite camera transition for the current frame. Computes linear transition
     * progress from the active time source, refreshes the entity target when following.
     */
    void InterpolateBasis(float interpolationAlpha, float frameSeconds);

    /**
     * Rebuilds the embedded `GeomCamera3` view transform and projection from the current camera state: converts
     * target-zoom into an eye distance, derives near/far clip planes.
     */
    void UpdateCoords(float interpolationAlpha, float frameSeconds);

    /**
     * Periodically rebuilds the three cached "units in camera frustum" weak lists (all-entities, all-units, focus-army
     * units), gated by a frame-time accumulator.
     */
    void CacheCameraFrustumUnits(float deltaFrame);

    /**
     * Applies one acceleration mode token (`Linear`, `FastInSlowOut`,
     * `SlowInOut`) into the camera runtime acceleration lane.
     */
    void CameraSetAccType(const fa::string& accType);

    [[nodiscard]] const char* CameraGetName() const override;
    [[nodiscard]] const GeomCamera3& CameraGetView() const override;
    /**
     * Updates camera viewport origin/size lanes, rebuilds viewport row-2
     * normalization from row-1, and refreshes zoom-metric aspect scaling.
     */
    void
    CameraSetViewport(const moho::math::Vector2f& viewportOrigin, const moho::math::Vector2f& viewportSize) override;
    /**
     * Returns current camera viewport origin and viewport size lanes.
     */
    void CameraGetViewport(moho::math::Vector2f& viewportOrigin, moho::math::Vector2f& viewportSize) const override;
    /**
     * Projects one world-space point through the embedded camera view and
     * returns screen-space coordinates.
     */
    [[nodiscard]] moho::math::Vector2f Project(const moho::math::Vector3f& worldPoint) const override;
    /**
     * Builds one world-space ray from a screen-space point using the embedded
     * camera view/projection/viewport lanes.
     */
    [[nodiscard]] GeomLine3 Unproject(const moho::math::Vector2f& screenPoint) const override;
    /**
     * Unprojects one screen-space point and resolves the terrain/water surface
     * intersection point on the active map.
     */
    [[nodiscard]] moho::math::Vector3f CameraScreenToSurface(const moho::math::Vector2f& screenPoint) const override;
    /**
     * Resets runtime camera orientation/target lanes to map-centered defaults.
     */
    void CameraReset() override;
    /**
     * Stops entity tracking broadcasts when needed, resets target mode to
     * location, and clears target-time lanes.
     */
    void TargetNothing() override;
    /**
     * Targets one world-space location with optional timed transition and
     * immediate focus/FOV update when `seconds == 0`.
     */
    void TargetLocation(const moho::math::Vector3f& position, float seconds) override;
    /**
     * Targets one entity by expanding its mesh-instance interpolated AABB on the X/Z axes by `cam_EntityBoxExpand` and
     * dispatches through `TargetBox`.
     */
    void TargetEntityBox(UserEntity* entity, float seconds) override;
    /**
     * Replaces camera target weak-list from one entity weak-set, then starts
     * tracked or untracked multi-entity target behavior.
     */
    void TargetEntities(const WeakSet<UserEntity>& entities, bool trackEntities, float zoom, float seconds) override;
    /**
     * Targets one world-space AABB, derives focus/near-zoom lanes from box
     * bounds, and optionally applies immediate focus+FOV clamping.
     */
    void TargetBox(const moho::math::AxisAlignedBox3f& targetBox, float seconds) override;
    /**
     * Targets one world-space location plus heading/pitch/zoom lanes and
     * either applies the result immediately or seeds Hermite transition state.
     */
    void
    TargetManual(const moho::math::Vector3f& position, float heading, float pitch, float zoom, float seconds) override;
    /**
     * Returns current live entity target when target mode is entity/nose-cam.
     */
    [[nodiscard]] UserEntity* GetTargetEntity() const override;
    /**
     * Promotes one follow target into the active camera target list when the
     * current entity-id gate still matches.
     */
    void CameraFollow(const SCamFollowParams& followParams) override;
    /**
     * Advances active entity-target cursor to the next live weak target,
     * prunes stale weak nodes, and emits tracking stop/start notifications.
     */
    void TargetNextEntity() override;
    /**
     * Returns the world-camera offset vector used by listener metric updates.
     */
    [[nodiscard]] const moho::math::Vector3f& CameraGetOffset() const override;
    [[nodiscard]] float CameraGetTargetZoom() const override;
    [[nodiscard]] float GetMaxZoom() const override;
    /**
     * Updates one runtime multiplier that scales the max zoom limit.
     */
    void SetMaxZoomMult(float maxZoomMult) override;
    /**
     * Returns current camera zoom lane.
     */
    [[nodiscard]] float CameraGetZoom() const override;
    /**
     * Returns current camera pitch lane in radians.
     */
    [[nodiscard]] float CameraGetPitch() const override;
    /**
     * Returns current camera heading lane in radians.
     */
    [[nodiscard]] float CameraGetHeading() const override;
    /**
     * Arms rotated mode, clears revert state, and stores current pitch lane.
     */
    void CameraSetPitch(float pitchRadians) override;
    /**
     * Arms rotated mode, clears revert state, and stores current heading lane.
     */
    void CameraSetHeading(float headingRadians) override;
    /**
     * Applies heading/pitch spin deltas from one 2D input vector using
     * zoom-scaled spin speed and clamps pitch to valid camera limits.
     */
    void CameraSpin(const moho::math::Vector2f& spinDelta) override;
    /**
     * Returns whether rotated-camera mode is currently enabled.
     */
    [[nodiscard]] bool CameraIsRotated() const override;
    /**
     * Schedules a rotation revert when the camera is currently in rotated mode.
     */
    void CameraRevertRotation() override;
    /**
     * Parks the screen-space point the next zoom/spin should pivot around.
     */
    void CameraSetPivot(const moho::math::Vector2f& pivot) override;
    /**
     * Scales near-zoom exponentially from wheel/input delta and clamps it to
     * `[cam_NearZoom, GetMaxZoom()]`.
     */
    void CameraZoom(float zoomDelta) override;
    /**
     * Pans the camera target location across the ground plane by a 2D input delta, unless the UI is in non-interactive
     * (NIS) mode.
     */
    void CameraPan(const moho::math::Vector2f& panDelta) override;
    /**
     * Stores orthographic-camera mode flag lane.
     */
    void CameraSetOrtho(bool enabled) override;
    /**
     * Returns orthographic-camera mode flag lane.
     */
    [[nodiscard]] bool CameraIsOrtho() override;
    [[nodiscard]] float LODMetric(const moho::math::Vector3f& offset) const override;
    /**
     * Updates embedded camera LOD scale used by projection/unprojection lanes.
     */
    void SetLODScale(float scale) override;
    /**
     * Enables or disables camera-shake application for this camera runtime.
     */
    void CanShake(bool canShake) override;
    /**
     * Arms camera shake params when shaking is enabled and either the previous
     * shake finished or incoming shake has stronger minimum magnitude.
     */
    void CameraShake(const SCamShakeParams& shakeParams) override;
    /**
     * Returns the first of the three frustum caches `CacheCameraFrustumUnits` rebuilds -- every live entity currently
     * inside the camera view, held as weak references.
     */
    [[nodiscard]] scfa::core::FastVectorInline<WeakPtr<UserEntity>>& GetAllSoundEntitiesInFrustum() override;
    /**
     * One-line accessor returning the camera's *unfiltered* "every unit currently in frustum" weak-vector lane
     * (`mFrustumLaneB`, +0x5B0) - as opposed to `GetArmyUnitsInFrustum()` below (slot 41, +0x700).
     */
    [[nodiscard]] scfa::core::FastVectorInline<WeakPtr<UserEntity>>* GetAllUnitsInFrustum() override;
    /**
     * Returns one cached weak-vector view of focus-army units currently in
     * camera frustum.
     */
    [[nodiscard]] scfa::core::FastVectorInline<WeakPtr<UserEntity>>* GetArmyUnitsInFrustum() override;
    /**
     * Returns an axis-aligned box centered on the target location with half
     * extents derived from half of the current near-zoom lane.
     */
    [[nodiscard]] moho::math::AxisAlignedBox3f GetViewBox() const override;
    /**
     * Returns current target-position lane by value.
     */
    [[nodiscard]] moho::math::Vector3f GetTargetPosition() const override;

    /**
     * Arms camera rotation hold mode and clears any pending revert flag.
     */
    void CameraHoldRotation();

    /**
     * Re-applies manual targeting at the current target position while keeping the active heading and far-pitch lanes
     * and substituting a new zoom/seconds pair.
     */
    void SetZoom(float zoom, float seconds);

    /**
     * Targets one entity list in nose-camera mode with pitch-adjust, zoom,
     * transition seconds, and transition parameter lanes.
     */
    void
    TargetNoseCam(const WeakSet<UserEntity>& entities, float pitchAdjust, float zoom, float seconds, float transition);

    /**
     * Seeds timed-move state lanes for position/zoom/pitch/heading transition.
     */
    void TimedMoveInit(float seconds, float transitionParam);

    /**
     * Derives Hermite delta lanes for target offset/heading/pitch/zoom when
     * ease-in/out mode is disabled.
     */
    void SetupHermite();

    /**
     * Clamps target X/Z to map or playable-rect bounds using zoom-proportional
     * extents.
     */
    void ClampTargetPos();

    /**
     * Projects one heading/pitch ray from current offset and snaps focus to the
     * terrain/water surface hit when valid.
     */
    void ClampFocusPos();

    /**
     * Recomputes far-FOV from logarithmic zoom interpolation between near/far
     * camera zoom envelopes.
     */
    void CalculateFOV();

    /**
     * Stores the active runtime time-source selector in the camera runtime
     * view.
     */
    void SetTimeSource(ECamTimeSource timeSource);

    // -------------------------------------------------------------------------
    // Layout. These lanes were reached through a `CameraImpl`
    // reinterpret_cast until 2026-09-21; they are the class's own state and
    // are declared here, with the offsets that cast asserted.
    //
    // The two bases fill +0x00..+0x4F exactly: `RCamCamera` is 0x0C and
    // `CScriptEvent` is 0x44. That also accounts for the `LuaObject` the old
    // view carried at +0x3C -- it is `CScriptObject::mLuaObj`, inherited, at
    // 0x0C (CScriptEvent base) + 0x10 (CScriptObject base) + 0x20.
    // -------------------------------------------------------------------------

    fa::string mName{};                    // +0x050
    STIMap* mTerrainMap = nullptr;         // +0x06C
    GeomCamera3 mCam{};                    // +0x070
    float mVerticalZoomMetricScale = 0.0f; // +0x338
    std::uint8_t mIsOrtho = 0;             // +0x33C
    std::uint8_t mIsRotated = 0;           // +0x33D
    std::uint8_t mRevertRotation = 0;      // +0x33E
    std::uint8_t mPadding0x33F_ = 0;       // +0x33F
    float mFarFov = 0.0f;                  // +0x340
    float mFarPitch = 0.0f;                // +0x344
    float mCurrentPitch = 0.0f;            // +0x348
    float mHeading = 0.0f;                 // +0x34C
    float mHeadingZoom = 0.0f;             // +0x350
    float mTargetZoom = 0.0f;              // +0x354
    float mNearZoom = 0.0f;                // +0x358
    float mZoom = 0.0f;                    // +0x35C
    moho::math::Vector3f mOffset{};        // +0x360
    moho::math::Vector2f mPivot{};         // +0x36C
    float mHeadingRate = 0.0f;             // +0x374
    float mZoomRate = 0.0f;                // +0x378
    std::int32_t mTargetType = 0;          // +0x37C
    moho::math::Vector3f mTargetLocation{};    // +0x380
    moho::math::AxisAlignedBox3f mTargetBox{}; // +0x38C
    /// The entities the camera is framing or following. Each node's value is a
    /// `WeakPtr` pushed onto its entity's chain: `push_back`, `clear`.
    fa::list<WeakPtr<UserEntity>> mTargetEntities; // +0x3A4
    /// The entity being followed; a default iterator until the first target.
    fa::list<WeakPtr<UserEntity>>::iterator mActiveTarget; // +0x3B0
    float mTargetTimeLeft = 0.0f;                          // +0x3B4
    std::uint8_t mTargetTime = 0;                          // +0x3B8
    std::uint8_t mPadding0x3B9_[3]{};                      // +0x3B9
    std::int32_t mTimeSource = 0;                          // +0x3BC
    CameraTimeSource* mTimeSources[2]{};                   // +0x3C0 (System=0, Game=1)
    float mLastFrameTime = 0.0f;                           // +0x3C8
    std::uint8_t mEnableEaseInOut = 0;                     // +0x3CC
    std::uint8_t mPadding0x3CD_[3]{};                      // +0x3CD
    float mNoseCamPitchAdjust = 0.0f;                      // +0x3D0
    moho::math::Vector3f mTimedMoveOffset{};               // +0x3D4
    float mTimedMoveZoom = 0.0f;                           // +0x3E0
    float mTimedMoveDuration = 0.0f;                       // +0x3E4
    float mTimedMoveTransitionParam = 0.0f;                // +0x3E8
    float mTimedMoveStartTime = 0.0f;                      // +0x3EC
    float mTimedMovePitch = 0.0f;                          // +0x3F0
    float mTimedMoveHeading = 0.0f;                        // +0x3F4
    moho::math::Vector3f mHermiteOffsetStartDelta{};       // +0x3F8
    moho::math::Vector3f mHermiteOffsetEndDelta{};         // +0x404
    float mHermiteHeadingStartDelta = 0.0f;                // +0x410
    float mHermiteHeadingEndDelta = 0.0f;                  // +0x414
    float mHermitePitchStartDelta = 0.0f;                  // +0x418
    float mHermitePitchEndDelta = 0.0f;                    // +0x41C
    float mHermiteZoomStartDelta = 0.0f;                   // +0x420
    float mHermiteZoomEndDelta = 0.0f;                     // +0x424
    SCamShakeState mCamShakeParams{};                      // +0x428
    std::uint8_t mCanShake = 0;                            // +0x44C
    std::uint8_t mPadding0x44D_[3]{};                      // +0x44D
    std::int32_t mAccType = 0;                             // +0x450
    float mFrustumCacheTimer = 0.0f;                       // +0x454
    float mFrustumCacheZoomMark = 0.0f;                    // +0x458
    std::uint8_t mPadding0x45C_[4]{};                      // +0x45C

    // The three frustum weak-entity lanes. The constructor points each lane's
    // `mView` at its own `mInlineStorage[0]` sentinel; the destructor walks
    // each lane in reverse and detaches every still-tracked weak entity owner
    // before releasing heap-grown storage. They are plain aggregates, so the
    // compiler emits neither construction nor destruction for them and that
    // explicit wiring is real source.
    scfa::core::FastVectorN<WeakPtr<UserEntity>, 40> mFrustumLaneA;       // +0x460
    scfa::core::FastVectorN<WeakPtr<UserEntity>, 40> mFrustumLaneB;       // +0x5B0
    scfa::core::FastVectorN<WeakPtr<UserEntity>, 40> mArmyUnitsInFrustum; // +0x700
    float mMaxZoomMult = 0.0f;                                           // +0x850
    std::uint8_t mPadding0x854_[4]{};                                    // +0x854
  };

  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mName) == 0x050, "CameraImpl::mName offset must be 0x050");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTerrainMap) == 0x06C, "CameraImpl::mTerrainMap offset must be 0x06C");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mCam) == 0x070, "CameraImpl::mCam offset must be 0x070");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mVerticalZoomMetricScale) == 0x338,
    "CameraImpl::mVerticalZoomMetricScale offset must be 0x338"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mIsOrtho) == 0x33C, "CameraImpl::mIsOrtho offset must be 0x33C");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mIsRotated) == 0x33D, "CameraImpl::mIsRotated offset must be 0x33D");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mRevertRotation) == 0x33E,
    "CameraImpl::mRevertRotation offset must be 0x33E"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mFarFov) == 0x340, "CameraImpl::mFarFov offset must be 0x340");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mFarPitch) == 0x344, "CameraImpl::mFarPitch offset must be 0x344");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mCurrentPitch) == 0x348, "CameraImpl::mCurrentPitch offset must be 0x348");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mHeading) == 0x34C, "CameraImpl::mHeading offset must be 0x34C");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mHeadingZoom) == 0x350, "CameraImpl::mHeadingZoom offset must be 0x350");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTargetZoom) == 0x354, "CameraImpl::mTargetZoom offset must be 0x354");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mNearZoom) == 0x358, "CameraImpl::mNearZoom offset must be 0x358");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mZoom) == 0x35C, "CameraImpl::mZoom offset must be 0x35C");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mOffset) == 0x360, "CameraImpl::mOffset offset must be 0x360");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mPivot) == 0x36C, "CameraImpl::mPivot offset must be 0x36C");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mHeadingRate) == 0x374, "CameraImpl::mHeadingRate offset must be 0x374");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mZoomRate) == 0x378, "CameraImpl::mZoomRate offset must be 0x378");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTargetType) == 0x37C, "CameraImpl::mTargetType offset must be 0x37C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mTargetLocation) == 0x380,
    "CameraImpl::mTargetLocation offset must be 0x380"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTargetBox) == 0x38C, "CameraImpl::mTargetBox offset must be 0x38C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mTargetEntities) == 0x3A4,
    "CameraImpl::mTargetEntities offset must be 0x3A4"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mActiveTarget) == 0x3B0, "CameraImpl::mActiveTarget offset must be 0x3B0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mTargetTimeLeft) == 0x3B4,
    "CameraImpl::mTargetTimeLeft offset must be 0x3B4"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTargetTime) == 0x3B8, "CameraImpl::mTargetTime offset must be 0x3B8");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTimeSource) == 0x3BC, "CameraImpl::mTimeSource offset must be 0x3BC");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTimeSources) == 0x3C0, "CameraImpl::mTimeSources offset must be 0x3C0");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mLastFrameTime) == 0x3C8, "CameraImpl::mLastFrameTime offset must be 0x3C8");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mEnableEaseInOut) == 0x3CC,
    "CameraImpl::mEnableEaseInOut offset must be 0x3CC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mNoseCamPitchAdjust) == 0x3D0,
    "CameraImpl::mNoseCamPitchAdjust offset must be 0x3D0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mTimedMoveOffset) == 0x3D4,
    "CameraImpl::mTimedMoveOffset offset must be 0x3D4"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mTimedMoveZoom) == 0x3E0, "CameraImpl::mTimedMoveZoom offset must be 0x3E0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mTimedMoveStartTime) == 0x3EC,
    "CameraImpl::mTimedMoveStartTime offset must be 0x3EC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mTimedMoveHeading) == 0x3F4,
    "CameraImpl::mTimedMoveHeading offset must be 0x3F4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mHermiteOffsetStartDelta) == 0x3F8,
    "CameraImpl::mHermiteOffsetStartDelta offset must be 0x3F8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mHermiteOffsetEndDelta) == 0x404,
    "CameraImpl::mHermiteOffsetEndDelta offset must be 0x404"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mHermiteZoomEndDelta) == 0x424,
    "CameraImpl::mHermiteZoomEndDelta offset must be 0x424"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mCamShakeParams) == 0x428,
    "CameraImpl::mCamShakeParams offset must be 0x428"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mCanShake) == 0x44C, "CameraImpl::mCanShake offset must be 0x44C");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mAccType) == 0x450, "CameraImpl::mAccType offset must be 0x450");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mFrustumCacheTimer) == 0x454,
    "CameraImpl::mFrustumCacheTimer offset must be 0x454"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mFrustumCacheZoomMark) == 0x458,
    "CameraImpl::mFrustumCacheZoomMark offset must be 0x458"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mFrustumLaneA) == 0x460, "CameraImpl::mFrustumLaneA offset must be 0x460");
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mFrustumLaneB) == 0x5B0, "CameraImpl::mFrustumLaneB offset must be 0x5B0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mArmyUnitsInFrustum) == 0x700,
    "CameraImpl::mArmyUnitsInFrustum offset must be 0x700"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CameraImpl, mMaxZoomMult) == 0x850, "CameraImpl::mMaxZoomMult offset must be 0x850");
  SCFA_LAYOUT_ASSERT(sizeof(CameraImpl) == 0x858, "CameraImpl size must be 0x858");

  template <>
  class CScrLuaMetatableFactory<CameraImpl> final : public CScrLuaObjectFactory
  {
  public:
    [[nodiscard]]
    static CScrLuaMetatableFactory& Instance();

  protected:
    LuaPlus::LuaObject Create(LuaPlus::LuaState* state) override;

  private:
    static CScrLuaMetatableFactory sInstance;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<CameraImpl>) == 0x08,
    "CScrLuaMetatableFactory<CameraImpl> size must be 0x08"
  );

  /**
   * Returns cached `CameraImpl` metatable object from Lua object-factory
   * storage.
   */
  LuaPlus::LuaObject* func_CreateLuaCameraImpl(LuaPlus::LuaObject* object, LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_GetCameraL`.
   */
  int cfunc_GetCamera(lua_State* luaContext);

  /**
   * Publishes global Lua binder metadata for `GetCamera(name)`.
   */
  CScrLuaInitForm* func_GetCamera_LuaFuncDef();

  /**
   * Resolves one camera name from Lua and pushes the camera script object or
   * nil when no camera matches.
   */
  int cfunc_GetCameraL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_CameraImplSnapToL`.
   */
  int cfunc_CameraImplSnapTo(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:SnapTo`.
   */
  CScrLuaInitForm* func_CameraImplSnapTo_LuaFuncDef();

  /**
   * Validates `Camera:SnapTo(position, orientationHPR, zoom)`, resolves Lua
   * payloads, and dispatches immediate manual camera targeting.
   */
  int cfunc_CameraImplSnapToL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplMoveToL`.
   */
  int cfunc_CameraImplMoveTo(lua_State* luaContext);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplMoveToRegionL`.
   */
  int cfunc_CameraImplMoveToRegion(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:MoveToRegion`.
   */
  CScrLuaInitForm* func_CameraImplMoveToRegion_LuaFuncDef();

  /**
   * Validates `Camera:MoveTo(region[,seconds])`, quantizes region corners to terrain grid cell centers, samples corner
   * elevations, and targets one world box transition.
   */
  int cfunc_CameraImplMoveToRegionL(LuaPlus::LuaState* state);

  /**
   * Validates `Camera:MoveTo(position, orientationHPR, zoom, seconds)`, resolves typed camera/vector payloads from Lua,
   * and dispatches the manual camera-target lane.
   */
  int cfunc_CameraImplMoveToL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplSetZoomL`.
   */
  int cfunc_CameraImplSetZoom(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:SetZoom`.
   */
  CScrLuaInitForm* func_CameraImplSetZoom_LuaFuncDef();

  /**
   * Validates `Camera:SetZoom(zoom,seconds)`, keeps current target position and heading/pitch lanes, and dispatches
   * manual camera targeting with new zoom and transition seconds.
   */
  int cfunc_CameraImplSetZoomL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplSetTargetZoomL`.
   */
  int cfunc_CameraImplSetTargetZoom(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:SetTargetZoom`.
   */
  CScrLuaInitForm* func_CameraImplSetTargetZoom_LuaFuncDef();

  /**
   * Validates `Camera:SetTargetZoom(zoom)` and updates one runtime near-zoom
   * lane directly from Lua.
   */
  int cfunc_CameraImplSetTargetZoomL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplSetMaxZoomMultL`.
   */
  int cfunc_CameraImplSetMaxZoomMult(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:SetMaxZoomMult`.
   */
  CScrLuaInitForm* func_CameraImplSetMaxZoomMult_LuaFuncDef();

  /**
   * Validates `Camera:SetMaxZoomMult(mult)` and applies one max-zoom
   * multiplier through the camera virtual lane.
   */
  int cfunc_CameraImplSetMaxZoomMultL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:MoveTo`.
   */
  CScrLuaInitForm* func_CameraImplMoveTo_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_CameraImplResetL`.
   */
  int cfunc_CameraImplReset(lua_State* luaContext);

  /**
   * Validates `Camera:Reset()`, resolves one camera payload, and invokes
   * `CameraImpl::CameraReset`.
   */
  int cfunc_CameraImplResetL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:Reset`.
   */
  CScrLuaInitForm* func_CameraImplReset_LuaFuncDef();

  /**
   * Publishes Lua binder metadata for `CameraImpl:TrackEntities`.
   */
  CScrLuaInitForm* func_CameraImplTrackEntities_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplTrackEntitiesL`.
   */
  int cfunc_CameraImplTrackEntities(lua_State* luaContext);

  /**
   * Validates `Camera:TrackEntities(ents,zoom,seconds)` and dispatches tracked
   * multi-entity targeting.
   */
  int cfunc_CameraImplTrackEntitiesL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:TargetEntities`.
   */
  CScrLuaInitForm* func_CameraImplTargetEntities_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplTargetEntitiesL`.
   */
  int cfunc_CameraImplTargetEntities(lua_State* luaContext);

  /**
   * Validates `Camera:TargetEntities(ents,zoom,seconds)` and dispatches
   * untracked multi-entity targeting.
   */
  int cfunc_CameraImplTargetEntitiesL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:NoseCam`.
   */
  CScrLuaInitForm* func_CameraImplNoseCam_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_CameraImplNoseCamL`.
   */
  int cfunc_CameraImplNoseCam(lua_State* luaContext);

  /**
   * Validates `Camera:NoseCam(ent,pitchAdjust,zoom,seconds,transition)` and
   * dispatches nose-camera targeting.
   */
  int cfunc_CameraImplNoseCamL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:HoldRotation`.
   */
  CScrLuaInitForm* func_CameraImplHoldRotation_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplHoldRotationL`.
   */
  int cfunc_CameraImplHoldRotation(lua_State* luaContext);

  /**
   * Validates `Camera:HoldRotation()`, resolves one camera payload, and
   * applies hold-rotation runtime flags.
   */
  int cfunc_CameraImplHoldRotationL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:RevertRotation`.
   */
  CScrLuaInitForm* func_CameraImplRevertRotation_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplRevertRotationL`.
   */
  int cfunc_CameraImplRevertRotation(lua_State* luaContext);

  /**
   * Validates `Camera:RevertRotation()`, resolves one camera payload, and
   * invokes `CameraImpl::CameraRevertRotation`.
   */
  int cfunc_CameraImplRevertRotationL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplGetMinZoomL`.
   */
  int cfunc_CameraImplGetMinZoom(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:GetMinZoom`.
   */
  CScrLuaInitForm* func_CameraImplGetMinZoom_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplGetZoomL`.
   */
  int cfunc_CameraImplGetZoom(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:GetZoom`.
   */
  CScrLuaInitForm* func_CameraImplGetZoom_LuaFuncDef();

  /**
   * Validates `Camera:GetZoom()`, resolves one camera payload, and pushes the
   * current target-zoom scalar.
   */
  int cfunc_CameraImplGetZoomL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:GetFocusPosition`.
   */
  CScrLuaInitForm* func_CameraImplGetFocusPosition_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplSaveSettingsL`.
   */
  int cfunc_CameraImplSaveSettings(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:SaveSettings`.
   */
  CScrLuaInitForm* func_CameraImplSaveSettings_LuaFuncDef();

  /**
   * Captures one camera snapshot table (`Focus`, `Zoom`, `Pitch`, `Heading`)
   * from the current camera runtime and returns it to Lua.
   */
  int cfunc_CameraImplSaveSettingsL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplRestoreSettingsL`.
   */
  int cfunc_CameraImplRestoreSettings(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:RestoreSettings`.
   */
  CScrLuaInitForm* func_CameraImplRestoreSettings_LuaFuncDef();

  /**
   * Reads one saved camera snapshot table (`Focus`, `Zoom`, `Pitch`, `Heading`), restores manual target state
   * immediately, then clears timed targeting and reapplies rotation-revert semantics.
   */
  int cfunc_CameraImplRestoreSettingsL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplGetTargetZoomL`.
   */
  int cfunc_CameraImplGetTargetZoom(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:GetTargetZoom`.
   */
  CScrLuaInitForm* func_CameraImplGetTargetZoom_LuaFuncDef();

  /**
   * Validates `Camera:GetTargetZoom()`, resolves typed camera payload, pushes
   * current near-zoom lane, and returns one Lua result.
   */
  int cfunc_CameraImplGetTargetZoomL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplGetMaxZoomL`.
   */
  int cfunc_CameraImplGetMaxZoom(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CameraImpl:GetMaxZoom`.
   */
  CScrLuaInitForm* func_CameraImplGetMaxZoom_LuaFuncDef();

  /**
   * Validates `Camera:GetMaxZoom()`, resolves typed camera payload, queries
   * runtime max zoom through virtual lane, and returns one Lua result.
   */
  int cfunc_CameraImplGetMaxZoomL(LuaPlus::LuaState* state);

  /**
   * Validates `Camera:GetMinZoom()`, pushes the global near-zoom value, and
   * returns one Lua result.
   */
  int cfunc_CameraImplGetMinZoomL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplSetAccModeL`.
   */
  int cfunc_CameraImplSetAccMode(lua_State* luaContext);

  /**
   * Validates `Camera:SetAccMode(accTypeName)`, resolves typed camera payload and one string mode token from Lua, then
   * dispatches `CameraImpl::CameraSetAccType`.
   */
  int cfunc_CameraImplSetAccModeL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:SetAccMode`.
   */
  CScrLuaInitForm* func_CameraImplSetAccMode_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_CameraImplSpinL`.
   */
  int cfunc_CameraImplSpin(lua_State* luaContext);

  /**
   * Reads heading/optional zoom spin rates from Lua and arms camera spin target
   * lanes for Hermite targeting.
   */
  int cfunc_CameraImplSpinL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:Spin`.
   */
  CScrLuaInitForm* func_CameraImplSpin_LuaFuncDef();

  /**
   * Publishes Lua binder metadata for `CameraImpl:UseGameClock`.
   */
  CScrLuaInitForm* func_CameraImplUseGameClock_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplUseGameClockL`.
   */
  int cfunc_CameraImplUseGameClock(lua_State* luaContext);

  /**
   * Validates `Camera:UseGameClock()`, resolves one camera payload, and
   * switches camera timing to game-clock mode.
   */
  int cfunc_CameraImplUseGameClockL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:UseSystemClock`.
   */
  CScrLuaInitForm* func_CameraImplUseSystemClock_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplUseSystemClockL`.
   */
  int cfunc_CameraImplUseSystemClock(lua_State* luaContext);

  /**
   * Validates `Camera:UseSystemClock()`, resolves one camera payload, and
   * switches camera timing to system-clock mode.
   */
  int cfunc_CameraImplUseSystemClockL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:EnableEaseInOut`.
   */
  CScrLuaInitForm* func_CameraImplEnableEaseInOut_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplEnableEaseInOutL`.
   */
  int cfunc_CameraImplEnableEaseInOut(lua_State* luaContext);

  /**
   * Validates `Camera:EnableEaseInOut()`, resolves one camera payload, and
   * enables ease-in/out targeting behavior.
   */
  int cfunc_CameraImplEnableEaseInOutL(LuaPlus::LuaState* state);

  /**
   * Publishes Lua binder metadata for `CameraImpl:DisableEaseInOut`.
   */
  CScrLuaInitForm* func_CameraImplDisableEaseInOut_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CameraImplDisableEaseInOutL`.
   */
  int cfunc_CameraImplDisableEaseInOut(lua_State* luaContext);

  /**
   * Validates `Camera:DisableEaseInOut()`, resolves one camera payload, and
   * disables ease-in/out targeting behavior.
   */
  int cfunc_CameraImplDisableEaseInOutL(LuaPlus::LuaState* state);

  SCFA_LAYOUT_ASSERT(sizeof(RCamCamera) == 0x0Cu, "RCamCamera size must be 0x0C (vtable + Broadcaster ring)");
  SCFA_LAYOUT_ASSERT(
    offsetof(CameraImpl, mName) == 0x0Cu + sizeof(CScriptEvent),
    "CameraImpl's two real bases, RCamCamera then CScriptEvent, must sit back to back with no padding"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(CameraImpl) == kCameraImplRuntimeSize,
    "CameraImpl must be exactly the 0x858-byte block RCamManager::CreateCamera allocates"
  );

  /**
   * Registers `camera` as the world camera by splicing its Broadcaster subobject
   * (camera+0x04) into the process-global camera-tracking-listener registry.
   */
  void func_SetWorldCamera(CameraImpl* camera);

  /**
   * Added in our engine implementation (`ui_IconRecords`): how many times any camera has rebuilt its cached in-frustum
   * lists (`CameraImpl::CacheCameraFrustumUnits`).
   */
  [[nodiscard]] std::uint64_t CAM_FrustumUnitsRebuildCount() noexcept;
} // namespace moho
