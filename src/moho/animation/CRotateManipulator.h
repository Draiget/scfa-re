// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/animation/IAniManipulator.h"
#include "moho/lua/CScrLuaBinderFwd.h"
#include "moho/math/Vector3.h"
#include "moho/lua/CScrLuaObjectFactory.h"

struct lua_State;

namespace LuaPlus
{
  class LuaState;
} // namespace LuaPlus

namespace moho
{
  class CScrLuaInitForm;
  class CAniActor;
  class Sim;

  class CRotateManipulator : public IAniManipulator
  {
  public:
    /**
     * Builds detached/default rotate-manipulator state for reflection
     * construction paths.
     */
    CRotateManipulator();

    /**
     * Builds a rotate manipulator bound to one owner actor/bone with one
     * configured axis lane.
     */
    CRotateManipulator(const moho::math::Vector3f& axis, Sim* sim, CAniActor* ownerActor, int watchedBoneIndex);

    /**
     * `CRotateManipulator` adds no data members needing separate teardown, so the vtable-slot-2 scalar deleting
     * destructor just tail-calls `IAniManipulator::~IAniManipulator` then conditionally frees the object.
     */
    ~CRotateManipulator() override = default;

    /**
     * Advances rotate-manipulator angular lanes (goal/follow/spin-down logic),
     * writes one updated watched-bone quaternion, and updates task signal state.
     */
    bool ManipulatorUpdate() override;

    /// Added in our engine implementation (sim_PoseSteadySkip): `mPoseWriteKind`
    /// codes of this type.
    static constexpr std::uint8_t kPoseWriteNone = 0u;
    static constexpr std::uint8_t kPoseWriteTurn = 1u;

    /**
     * Added in our engine implementation (sim_PoseSteadySkip): what this tick's update would write into the pose (a
     * code above, or `kPoseWriteUnknown`), and in `outSteady` whether it would leave this manipulator as it is.
     */
    [[nodiscard]] std::uint8_t EvaluatePoseStep(bool& outSteady) const;

  private:
    /// The speed, angle and signal one update step leaves.
    struct SRotateStep
    {
      float mAngle;
      float mSpeed;
      bool mSignal;
    };

    /// Engine refactor: the step of `ManipulatorUpdate` without its stores.
    [[nodiscard]] SRotateStep NextRotateStep() const;

  public:
    /**
     * Applies one immediate angle to the watched bone and marks that pose lane
     * to skip interpolation on the next frame.
     */
    bool SetCurrentAngle(float angleRadians);

    /**
     * Sets spin-down mode flag lane.
     */
    void SetSpinDownEnabled(bool enabled) noexcept;

    /**
     * Updates follow-bone index and marks goal state dirty for next tick.
     */
    void SetFollowBoneTarget(int followBoneIndex) noexcept;

    /**
     * Loads `IAniManipulator` base payload, then rotate-state flags, axis,
     * angular lanes, and follow-bone index.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves `IAniManipulator` base payload, then rotate-state flags, axis,
     * angular lanes, and follow-bone index.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    static scfa::RType* sType;

    std::uint8_t mHasGoal = 0;     // +0x80
    std::uint8_t mSpinDown = 0;    // +0x81
    std::uint8_t mPad82[0x02]{};   // +0x82
    moho::math::Vector3f mAxis{};  // +0x84
    float mCurrentAngle = 0.0f;    // +0x90
    float mGoalAngle = 0.0f;       // +0x94
    float mSpeed = 0.0f;           // +0x98
    float mTargetSpeed = 0.0f;     // +0x9C
    float mAccel = 0.0f;           // +0xA0
    std::int32_t mFollowBone = -1; // +0xA4
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CRotateManipulator, mHasGoal) == 0x80,
    "CRotateManipulator::mHasGoal offset must be 0x80"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CRotateManipulator, mSpinDown) == 0x81,
    "CRotateManipulator::mSpinDown offset must be 0x81"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CRotateManipulator, mAxis) == 0x84, "CRotateManipulator::mAxis offset must be 0x84");
  SCFA_LAYOUT_ASSERT(
    offsetof(CRotateManipulator, mCurrentAngle) == 0x90,
    "CRotateManipulator::mCurrentAngle offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CRotateManipulator, mGoalAngle) == 0x94,
    "CRotateManipulator::mGoalAngle offset must be 0x94"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CRotateManipulator, mSpeed) == 0x98, "CRotateManipulator::mSpeed offset must be 0x98");
  SCFA_LAYOUT_ASSERT(
    offsetof(CRotateManipulator, mTargetSpeed) == 0x9C,
    "CRotateManipulator::mTargetSpeed offset must be 0x9C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CRotateManipulator, mAccel) == 0xA0, "CRotateManipulator::mAccel offset must be 0xA0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CRotateManipulator, mFollowBone) == 0xA4,
    "CRotateManipulator::mFollowBone offset must be 0xA4"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CRotateManipulator) == 0xA8, "CRotateManipulator size must be 0xA8");

  struct CRotateManipulatorSerializer : scfa::SerSaveLoadHelper<CRotateManipulator>
  {};

  class CRotateManipulatorTypeInfo : public scfa::RType
  {
  public:
    /**
     * Returns the literal type name "CRotateManipulator" for reflection.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reflected size/callback lanes for `CRotateManipulator`, registers
     * `IAniManipulator` base metadata, then finalizes type initialization.
     */
    void Init() override;

    /**
     * Allocates one `CRotateManipulator`, runs detached default construction,
     * and returns its typed reflection reference.
     */
    static scfa::RRef NewRef();

    /**
     * Constructs one detached `CRotateManipulator` in caller-owned storage and
     * returns its typed reflection reference.
     */
    static scfa::RRef CtrRef(void* objectStorage);

    /**
     * Deletes one heap-owned `CRotateManipulator`.
     */
    static void Delete(void* objectStorage);

    /**
     * Runs non-deleting in-place destructor logic for `CRotateManipulator`.
     */
    static void Destruct(void* objectStorage);

    /**
     * Registers `IAniManipulator` as reflected base at offset `0`.
     */
    static void AddBase_IAniManipulator(scfa::RType* typeInfo);

    /**
     * Installs all reflection lifecycle callbacks on one type-info instance.
     */
    static CRotateManipulatorTypeInfo* ConfigureLifecycleCallbacks(CRotateManipulatorTypeInfo* typeInfo);

    /**
     * Installs allocation and placement-construction callback lanes.
     */
    static CRotateManipulatorTypeInfo* ConfigureCtorCallbacks(CRotateManipulatorTypeInfo* typeInfo);

    /**
     * Installs deletion and in-place destruction callback lanes.
     */
    static CRotateManipulatorTypeInfo* ConfigureDtorCallbacks(CRotateManipulatorTypeInfo* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CRotateManipulatorTypeInfo) == 0x64, "CRotateManipulatorTypeInfo size must be 0x64");

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_CreateRotatorL`.
   */
  int cfunc_CreateRotator(lua_State* luaContext);

  /**
   * Builds one `CRotateManipulator` from
   * `(unit, bone, axis, [goal], [speed], [accel], [goalspeed])`.
   */
  int cfunc_CreateRotatorL(LuaPlus::LuaState* state);

  /**
   * Publishes the global `CreateRotator(...)` Lua binder.
   */
  CScrLuaInitForm* func_CreateRotator_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CRotateManipulatorSetGoalL`.
   */
  int cfunc_CRotateManipulatorSetGoal(lua_State* luaContext);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CRotateManipulatorSetAccelL`.
   */
  int cfunc_CRotateManipulatorSetAccel(lua_State* luaContext);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CRotateManipulatorSetSpinDownL`.
   */
  int cfunc_CRotateManipulatorSetSpinDown(lua_State* luaContext);
  /**
   * Reads `(rotator, goalDegrees)`, validates numeric input, converts to
   * radians, stores goal angle, and updates triggered state.
   */
  int cfunc_CRotateManipulatorSetGoalL(LuaPlus::LuaState* state);

  /**
   * Reads `(rotator, enabled)`, validates the rotator object, sets spin-down
   * mode, and returns the rotator Lua object.
   */
  int cfunc_CRotateManipulatorSetSpinDownL(LuaPlus::LuaState* state);
  int cfunc_CRotateManipulatorSetSpeed(lua_State* luaContext);

  /**
   * Reads `(rotator, speedDegPerSec)`, validates numeric input, converts to
   * radians/sec, and stores runtime speed lane.
   */
  int cfunc_CRotateManipulatorSetSpeedL(LuaPlus::LuaState* state);
  int cfunc_CRotateManipulatorSetTargetSpeed(lua_State* luaContext);
  /**
   * Reads `(rotator, targetSpeedDegPerSec)`, validates numeric input, converts
   * to radians/sec, stores target speed, and updates triggered state.
   */
  int cfunc_CRotateManipulatorSetTargetSpeedL(LuaPlus::LuaState* state);

  /**
   * Reads `(rotator, accelDegPerSecSq)`, validates numeric input, converts to
   * radians/sec^2, and stores runtime acceleration lane.
   */
  int cfunc_CRotateManipulatorSetAccelL(LuaPlus::LuaState* state);
  int cfunc_CRotateManipulatorClearFollowBone(lua_State* luaContext);

  /**
   * Reads `(rotator)`, clears follow-bone target (`-1`) and marks goal state
   * dirty, then returns the rotator Lua object.
   */
  int cfunc_CRotateManipulatorClearFollowBoneL(LuaPlus::LuaState* state);
  int cfunc_CRotateManipulatorSetFollowBone(lua_State* luaContext);

  /**
   * Reads `(rotator, bone)`, resolves bone index through owner actor, assigns
   * follow-bone target, and returns the rotator Lua object.
   */
  int cfunc_CRotateManipulatorSetFollowBoneL(LuaPlus::LuaState* state);
  int cfunc_CRotateManipulatorGetCurrentAngle(lua_State* luaContext);

  /**
   * Reads `(rotator)`, pushes current angle in degrees, and returns one Lua
   * number.
   */
  int cfunc_CRotateManipulatorGetCurrentAngleL(LuaPlus::LuaState* state);
  int cfunc_CRotateManipulatorSetCurrentAngle(lua_State* luaContext);
  /**
   * Reads `(rotator, angleDegrees)`, validates numeric input, converts to
   * radians, applies current-angle lane, and raises Lua error on failure.
   */
  int cfunc_CRotateManipulatorSetCurrentAngleL(LuaPlus::LuaState* state);
  /**
   * Metatable factory for `CRotateManipulator`. Declared beside the type so every
   * translation unit naming `CScrLuaMetatableFactory<CRotateManipulator>` uses this
   * specialization rather than instantiating the primary template.
   */
  template <>
  class CScrLuaMetatableFactory<CRotateManipulator> final : public CScrLuaObjectFactory
  {
  public:
    static CScrLuaMetatableFactory& Instance();

  protected:
    LuaPlus::LuaObject Create(LuaPlus::LuaState* state) override;

  private:
    CScrLuaMetatableFactory();
    static CScrLuaMetatableFactory sInstance;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<CRotateManipulator>) == 0x08,
    "CScrLuaMetatableFactory<CRotateManipulator> size must be 0x8"
  );

} // namespace moho

namespace scfa
{
  /**
   * Builds one typed reflection reference for `moho::CRotateManipulator*`,
   * preserving dynamic-derived ownership and base-offset adjustment.
   */
  scfa::RRef* RRef_CRotateManipulator(scfa::RRef* outRef, moho::CRotateManipulator* value);
} // namespace scfa
