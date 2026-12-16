// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/entity/ECollisionBeamEvent.h"
#include "moho/entity/Entity.h"
#include "moho/misc/WeakPtr.h"

namespace LuaPlus
{
  class LuaObject;
}

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
  class SerConstructResult;
} // namespace scfa

namespace moho
{
  class IEffect;
  class Sim;
  class UnitWeapon;

  class CollisionBeamEntity : public Entity, public InstanceCounter<CollisionBeamEntity>
  {
  public:
    static scfa::RType* sType;

    /**
     * Returns cached reflected type metadata for `CollisionBeamEntity`,
     * resolving it through RTTI lookup on first use.
     */
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Constructs one collision-beam entity from Lua creation spec and launcher weapon.
     */
    CollisionBeamEntity(const LuaPlus::LuaObject& specObject, UnitWeapon* launcherWeapon);

    /**
     * Unlinks collision-beam weak/listener intrusive nodes, decrements instance
     * counter, and tears down base `Entity` state.
     */
    ~CollisionBeamEntity() override;

    /**
     * Returns a typed reflection reference pair for this collision-beam entity.
     */
    [[nodiscard]] scfa::RRef GetDerivedObjectRef() override;

    /**
     * Returns `this` to identify the runtime entity as a collision-beam owner.
     */
    [[nodiscard]] CollisionBeamEntity* IsCollisionBeam() override;

    /**
     * Returns the fixed collision-beam skeleton bone count.
     */
    [[nodiscard]] int GetBoneCount() const override;

    /**
     * Returns an identity local transform and extends local Z by current beam
     * length for bone index `1`.
     */
    [[nodiscard]] VTransform GetBoneLocalTransform(int boneIndex) const override;

    /**
     * Returns entity world transform lanes and extends translation by beam
     * length along oriented local +Z when `boneIndex != 0`.
     */
    [[nodiscard]] VTransform GetBoneWorldTransform(int boneIndex) const override;

    /**
     * Toggles collision-check processing for the beam entity.
     */
    void EnableCollisionCheck(bool enabled);

    /**
     * Executes one collision-check/update pass for the active beam link.
     */
    void CheckCollision();

    /**
     * Validates launcher/attach state, performs interval-gated collision checks,
     * and draws optional debug wireframe for active beam state.
     */
    int MotionTick() override;

    /**
     * Forwards base destroy flow, tears down active beam effect ownership, and
     * unlinks the effect weak-pointer lane from its owner chain.
     */
    void OnDestroy() override;

    /**
     * Reads construct payload (`Sim*`), allocates one `CollisionBeamEntity`,
     * and publishes it as an unowned construct result.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Loads base/entity listener state, weak links, and collision-check runtime
     * lanes from archive payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves base/entity listener state, weak links, and collision-check runtime
     * lanes to archive payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

  protected:
    /**
     * Constructs one collision-beam entity for serializer construct paths.
     */
    explicit CollisionBeamEntity(Sim* ownerSim);

  public:
    SCFA_PACKED_PLACE(WeakPtr<UnitWeapon> mLauncher);           // +0x28C
    SCFA_PACKED_PLACE(std::uint8_t mEnabled);                   // +0x294
    SCFA_PACKED_PLACE(std::uint8_t mCollisionListenerBound);    // +0x295
    SCFA_PACKED_PLACE(std::uint8_t mPad296_297[0x02]);          // +0x296
    SCFA_PACKED_PLACE(std::int32_t mCollisionCheckTickCounter); // +0x298
    ManyToOneBroadcaster_ECollisionBeamEvent mListener; // +0x270
    float mSerializedBeamState;                         // +0x278
    std::int32_t mCollisionCheckInterval;               // +0x27C
    float mLastBeamLength;                              // +0x280
    WeakPtr<IEffect> mEffect;                           // +0x284
    SCFA_RETAIL_PLACE(WeakPtr<UnitWeapon> mLauncher);   // +0x28C
    SCFA_RETAIL_PLACE(std::uint8_t mEnabled);           // +0x294
    SCFA_RETAIL_PLACE(std::uint8_t mCollisionListenerBound);    // +0x295
    SCFA_RETAIL_PLACE(std::uint8_t mPad296_297[0x02]);          // +0x296
    SCFA_RETAIL_PLACE(std::int32_t mCollisionCheckTickCounter); // +0x298
    std::uint8_t mPad29C_29F[0x04];                     // +0x29C
  };

  SCFA_LAYOUT_ASSERT(sizeof(CollisionBeamEntity) == 0x2A0, "CollisionBeamEntity size must be 0x2A0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mListener) == 0x270,
    "CollisionBeamEntity::mListener offset must be 0x270"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mSerializedBeamState) == 0x278,
    "CollisionBeamEntity::mSerializedBeamState offset must be 0x278"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mCollisionCheckInterval) == 0x27C,
    "CollisionBeamEntity::mCollisionCheckInterval offset must be 0x27C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mLastBeamLength) == 0x280,
    "CollisionBeamEntity::mLastBeamLength offset must be 0x280"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mEffect) == 0x284,
    "CollisionBeamEntity::mEffect offset must be 0x284"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mLauncher) == 0x28C,
    "CollisionBeamEntity::mLauncher offset must be 0x28C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mEnabled) == 0x294,
    "CollisionBeamEntity::mEnabled offset must be 0x294"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mCollisionListenerBound) == 0x295,
    "CollisionBeamEntity::mCollisionListenerBound offset must be 0x295"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CollisionBeamEntity, mCollisionCheckTickCounter) == 0x298,
    "CollisionBeamEntity::mCollisionCheckTickCounter offset must be 0x298"
  );

  class CollisionBeamEntityTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Constructs and preregisters reflected RTTI ownership for `CollisionBeamEntity`.
     */
    CollisionBeamEntityTypeInfo();

    ~CollisionBeamEntityTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    /**
     * Adds `Entity` as reflected base metadata at offset `0`.
     */
    static void AddBase_Entity(scfa::RType* typeInfo);
  };

  /**
   * Materializes startup `CollisionBeamEntityTypeInfo` storage and installs
   * process-exit cleanup.
   */
  void register_CollisionBeamEntityTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CollisionBeamEntityTypeInfo) == 0x64, "CollisionBeamEntityTypeInfo size must be 0x64");

  /**
   * Metatable factory for `CollisionBeamEntity`. Declared beside the type so
   * every translation unit naming `CScrLuaMetatableFactory<CollisionBeamEntity>`
   * uses this specialization rather than instantiating the primary template.
   */
  template <>
  class CScrLuaMetatableFactory<CollisionBeamEntity> final : public CScrLuaObjectFactory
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
    sizeof(CScrLuaMetatableFactory<CollisionBeamEntity>) == 0x08,
    "CScrLuaMetatableFactory<CollisionBeamEntity> size must be 0x8"
  );
} // namespace moho
