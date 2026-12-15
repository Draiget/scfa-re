// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"
#include "moho/entity/Motor.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/script/CScriptObject.h"

namespace gpg
{
  struct SerHelperBase;
} // namespace gpg

namespace LuaPlus
{
  class LuaState;
} // namespace LuaPlus

namespace gpg
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
} // namespace gpg

namespace moho
{
  /**
   * Concrete entity motor that keeps one sink-speed lane and exposes script-object behavior.
   */
  class MotorSinkAway final : public Motor, public CScriptObject, public InstanceCounter<MotorSinkAway>
  {
  public:
    static gpg::RType* sType;

    MotorSinkAway();

    MotorSinkAway(LuaPlus::LuaState* state, float sinkDeltaY);

    ~MotorSinkAway() override;

    [[nodiscard]] gpg::RType* GetClass() const override;

    gpg::RRef GetDerivedObjectRef() override;

    void Update(Entity* entity) override;

    /**
     * Builds a new `MotorSinkAway` for an archive load and hands it back unowned; its
     * members are loaded over it afterwards.
     */
    static void
    MemberConstruct(gpg::ReadArchive& archive, int version, const gpg::RRef& ownerRef, gpg::SerConstructResult& result);

    /**
     * Loads `Motor` and `CScriptObject` base state, then the sink-speed
     * scalar.
     */
    void MemberDeserialize(gpg::ReadArchive* archive);

    /**
     * Saves `Motor` and `CScriptObject` base state, then the sink-speed
     * scalar.
     */
    void MemberSerialize(gpg::WriteArchive* archive) const;

  public:
    float mSinkDeltaY; // +0x38
  };

  SCFA_LAYOUT_ASSERT(offsetof(MotorSinkAway, mSinkDeltaY) == 0x38, "MotorSinkAway::mSinkDeltaY offset must be 0x38");
  SCFA_LAYOUT_ASSERT(sizeof(MotorSinkAway) == 0x3C, "MotorSinkAway size must be 0x3C");

  template <>
  class CScrLuaMetatableFactory<MotorSinkAway> final : public CScrLuaObjectFactory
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
    sizeof(CScrLuaMetatableFactory<MotorSinkAway>) == 0x08,
    "CScrLuaMetatableFactory<MotorSinkAway> size must be 0x8"
  );

  class MotorSinkAwayTypeInfo final : public gpg::RType
  {
  public:
    MotorSinkAwayTypeInfo();

    ~MotorSinkAwayTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    static void AddBase_CScriptObject(gpg::RType* typeInfo);

    static void AddBase_Motor(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(MotorSinkAwayTypeInfo) == 0x64, "MotorSinkAwayTypeInfo size must be 0x64");

  struct MotorSinkAwaySerializer : gpg::SerSaveLoadHelper<MotorSinkAway>
  {};

  void register_MotorSinkAwayTypeInfo();

  /**
   * Forces this translation unit's global `MotorSinkAwaySerializer` instance to
   * link into the reflection bootstrap sequence.
   */
  int register_MotorSinkAwaySerializer();

  int register_CScrLuaMetatableFactory_MotorSinkAway_Index();
} // namespace moho
