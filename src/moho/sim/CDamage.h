// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/misc/WeakPtr.h"
#include "moho/script/CScriptObject.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class Sim;
  class Entity;

  enum CDamageMethod : std::int32_t
  {
    CDamage_SINGLE_TARGET = 0,
    CDamage_AREA_EFFECT = 1,
    CDamage_RING_EFFECT = 2,
  };

  class CDamage : public CScriptObject, public InstanceCounter<CDamage>
  {
  public:
    static scfa::RType* sType;

    /**
     * Returns cached reflection descriptor for `CDamage`.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef() override;

    /**
     * Copy-constructs one detached damage payload and re-links its weak
     * instigator/target nodes into owner intrusive weak chains.
     */
    CDamage(const CDamage& other);

    /**
     * Constructs one script-backed damage payload for the owning Sim Lua state.
     */
    explicit CDamage(Sim* sim);

    /**
     * Unlinks weak links and releases string storage, then runs base
     * teardown (`InstanceCounter<CDamage>`, `CScriptObject`).
     */
    ~CDamage() override;

  public:
    CDamageMethod mMethod;        // +0x34
    WeakPtr<Entity> mInstigator;  // +0x38
    WeakPtr<Entity> mTarget;      // +0x40
    float mRadius;                // +0x48
    float mMaxRadius;             // +0x4C
    moho::math::Vector3f mOrigin; // +0x50
    float mAmount;                // +0x5C
    fa::string mType;             // +0x60
    std::uint8_t mDamageFriendly; // +0x7C
    std::uint8_t mDamageNeutral;  // +0x7D
    std::uint8_t mDamageSelf;     // +0x7E
    std::uint8_t pad_7F;          // +0x7F
    moho::math::Vector3f mVector; // +0x80
  };

  SCFA_LAYOUT_ASSERT(sizeof(CDamage) == 0x8C, "CDamage size must be 0x8C");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mMethod) == 0x34, "CDamage::mMethod offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mInstigator) == 0x38, "CDamage::mInstigator offset must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mTarget) == 0x40, "CDamage::mTarget offset must be 0x40");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mRadius) == 0x48, "CDamage::mRadius offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mMaxRadius) == 0x4C, "CDamage::mMaxRadius offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mOrigin) == 0x50, "CDamage::mOrigin offset must be 0x50");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mAmount) == 0x5C, "CDamage::mAmount offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mType) == 0x60, "CDamage::mType offset must be 0x60");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mDamageFriendly) == 0x7C, "CDamage::mDamageFriendly offset must be 0x7C");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mDamageNeutral) == 0x7D, "CDamage::mDamageNeutral offset must be 0x7D");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mDamageSelf) == 0x7E, "CDamage::mDamageSelf offset must be 0x7E");
  SCFA_LAYOUT_ASSERT(offsetof(CDamage, mVector) == 0x80, "CDamage::mVector offset must be 0x80");

  class CDamageTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Releases reflected base/field vectors for `CDamage` type metadata.
     */
    ~CDamageTypeInfo() override;

    /**
     * Returns reflected type label `"CDamage"`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reflected `CDamage` size, wires `CScriptObject` base metadata, and
     * publishes `CDamage` field descriptors.
     */
    void Init() override;

  private:
    /**
     * Adds reflected `CScriptObject` base lane at offset zero.
     */
    static void AddBaseScriptObject(scfa::RType* typeInfo);

    /**
     * Publishes `CDamage` reflected field lanes in binary order.
     */
    static void AddFields(scfa::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CDamageTypeInfo) == 0x64, "CDamageTypeInfo size must be 0x64");

  /**
   * Constructs/preregisters process-global `CDamageTypeInfo` descriptor.
   */
  [[nodiscard]] scfa::RType* preregister_CDamageTypeInfo();

  /**
   * Runs preregistration for `CDamageTypeInfo`.
   */
  void register_CDamageTypeInfo();

  /**
   * Applies one point-damage payload to a single target unit: optionally draws debug geometry, filters self-damage /
   * projectile-launcher loops, applies armor scaling and per-army handicap.
   */
  void SIM_DoDamagePoint(Sim* sim, const CDamage& damage);

  /**
   * Applies one area-radius damage payload around `damage.mOrigin` to all in-range entities filtered by alliance,
   * friendly-fire, and the `NOSPLASHDAMAGE` category.
   */
  void SIM_DoDamageArea(Sim* sim, const CDamage& damage);

  /**
   * Applies one ring-radius damage payload around `damage.mOrigin` to all in-range entities, scaled by per-entity
   * distance from the outer ring radius.
   */
  void func_DoDamageRing(Sim* sim, const CDamage& damage);

  /**
   * Applies one typed `CDamage` payload through the core Sim damage pipeline: dispatches by `damage.mMethod` to
   * `SIM_DoDamagePoint`, `SIM_DoDamageArea`, or `func_DoDamageRing`.
   */
  void SIM_Damage(Sim* sim, const CDamage& damage);

  /**
   * Applies one area-impact pulse against entities matching the category lane
   * encoded in `damage`.
   */
  void SIM_MetaImpactArea(Sim* sim, const CDamage& damage);

  template <>
  class CScrLuaMetatableFactory<CDamage> final : public CScrLuaObjectFactory
  {
  public:
    static CScrLuaMetatableFactory& Instance();

  protected:
    /**
     * Builds the metatable object used for `CDamage` Lua userdata.
     */
    LuaPlus::LuaObject Create(LuaPlus::LuaState* state) override;

  private:
    CScrLuaMetatableFactory();
    static CScrLuaMetatableFactory sInstance;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<CDamage>) == 0x8,
    "CScrLuaMetatableFactory<CDamage> size must be 0x8"
  );

} // namespace moho
