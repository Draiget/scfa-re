// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"
#include "moho/entity/Motor.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/misc/InstanceCounter.h"
#include "moho/script/CScriptObject.h"

namespace LuaPlus
{
  class LuaState;
} // namespace LuaPlus

namespace gpg
{
  struct SerHelperBase;
} // namespace gpg

namespace gpg
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
} // namespace gpg

namespace moho
{
  class StatItem;

  /**
   * Motor implementation that integrates tree sway/fall state and applies
   * a pending entity transform each update.
   */
  class MotorFallDown final : public Motor, public CScriptObject, public InstanceCounter<MotorFallDown>
  {
  public:
    static gpg::RType* sType;

    MotorFallDown();

    explicit MotorFallDown(LuaPlus::LuaState* state);

    ~MotorFallDown() override;

    [[nodiscard]] gpg::RType* GetClass() const override;

    gpg::RRef GetDerivedObjectRef() override;

    void Update(Entity* entity) override;

  public:
    float mFallDirectionRadians; // +0x38
    float mFallAngleRadians;     // +0x3C
    float mFallDepth;            // +0x40 (angular velocity lane)
    bool mBreakOnWhack;          // +0x44

    /**
     * Builds a new `MotorFallDown` for an archive load and hands it back unowned; its
     * members are loaded over it afterwards.
     */
    static void
    MemberConstruct(gpg::ReadArchive& archive, int version, const gpg::RRef& ownerRef, gpg::SerConstructResult& result);

    /**
     * Loads the `Motor` and `CScriptObject` bases, then the fall direction,
     * angle and depth and the break-on-whack flag.
     */
    void MemberDeserialize(gpg::ReadArchive* archive);

    /**
     * Saves what `MemberDeserialize` loads.
     */
    void MemberSerialize(gpg::WriteArchive* archive) const;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(MotorFallDown, mFallDirectionRadians) == 0x38,
    "MotorFallDown::mFallDirectionRadians offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MotorFallDown, mFallAngleRadians) == 0x3C,
    "MotorFallDown::mFallAngleRadians offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MotorFallDown, mFallDepth) == 0x40, "MotorFallDown::mFallDepth offset must be 0x40");
  SCFA_LAYOUT_ASSERT(
    offsetof(MotorFallDown, mBreakOnWhack) == 0x44,
    "MotorFallDown::mBreakOnWhack offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(sizeof(MotorFallDown) == 0x48, "MotorFallDown size must be 0x48");

  template <>
  class CScrLuaMetatableFactory<MotorFallDown> final : public CScrLuaObjectFactory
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
    sizeof(CScrLuaMetatableFactory<MotorFallDown>) == 0x08,
    "CScrLuaMetatableFactory<MotorFallDown> size must be 0x08"
  );

  class MotorFallDownTypeInfo final : public gpg::RType
  {
  public:
    MotorFallDownTypeInfo();

    ~MotorFallDownTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    static void AddBase_CScriptObject(gpg::RType* typeInfo);

    static void AddBase_Motor(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(MotorFallDownTypeInfo) == 0x64, "MotorFallDownTypeInfo size must be 0x64");

  void register_MotorFallDownTypeInfo();

  int register_CScrLuaMetatableFactory_MotorFallDown_Index();

  class CScrLuaInitForm;

  /**
   * Unwraps the raw `lua_State` callback context and forwards to
   * `cfunc_MotorFallDownWhackL`.
   */
  int cfunc_MotorFallDownWhack(struct lua_State* luaContext);

  /**
   * Parses `MotorFallDown:Whack(nx, ny, nz, force, dobreak)`; on the first whack captures the XZ-plane fall direction
   * `atan2(nx, nz)` and latches the `dobreak` flag into the motor's active-fall state.
   */
  int cfunc_MotorFallDownWhackL(LuaPlus::LuaState* state);

  /**
   * Publishes the `MotorFallDown:Whack(nx, ny, nz, force, dobreak)` binder
   * into the sim Lua init set.
   */
  CScrLuaInitForm* func_MotorFallDownWhack_LuaFuncDef();
} // namespace moho
