// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/String.h"
#include "moho/ai/CAiTarget.h"
#include "moho/entity/Entity.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/misc/WeakPtr.h"
#include "moho/projectile/CProjectileAttributes.h"
#include "moho/projectile/ProjectileStartupRegistrations.h"
#include "moho/sim/EImpactTypeTypeInfo.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
  class SerConstructResult;
} // namespace scfa

namespace moho
{
  class CArmyImpl;
  struct RProjectileBlueprint;
  class Sim;
  class VTransform;

  /**
   * Primary projectile runtime entity. Current layout keeps RTTI and
   * serializer-visible lanes while preserving full binary size.
   */
  class Projectile final : public Entity, public InstanceCounter<Projectile>
  {
  private:
    /**
     * Constructs one archive-owned projectile shell from simulation owner
     * context and writes default runtime lanes.
     */
    explicit Projectile(Sim* sim);

    /**
     * Per-tick collision pass over the segment swept from the previous to the pending position: handles water-surface
     * crossing / layer change, tests the water plane, samples terrain surface intersection.
     */
    void CheckCollision();

    /**
     * Homing/tracking steering update: resolves the aim point (optionally lead- predicted), applies underwater clamps
     * and zig-zag jitter, and steers `trn` toward the aim direction by up to the projectile turn rate.
     */
    void UpdateTracking(VTransform& trn);

  public:
    inline static scfa::RType* sType = nullptr;

    /**
     * Constructs one live projectile from runtime launch parameters: reserves a projectile-family entity id, seeds
     * randomized physics lanes from blueprint spread ranges, splices launcher/target weak links.
     */
    Projectile(
      const RProjectileBlueprint* blueprint,
      Sim* sim,
      CArmyImpl* army,
      Entity* sourceEntity,
      const VTransform& launchTransform,
      float damage,
      float damageRadius,
      const fa::string& damageTypeName,
      const CAiTarget& target,
      bool isChildProjectile
    );

    /**
     * Unlinks intrusive weak/broadcaster lanes owned by this projectile before
     * member and base teardown (`InstanceCounter<Projectile>`'s -1 among it).
     */
    ~Projectile() override;

    // Projectiles share their blocks with formations, whose addresses are sim state (see SimBlockLane). x64 takes them
    // from SimBlockLane; x86 from the engine allocator's 896-byte class.
    [[nodiscard]] static void* operator new(std::size_t size);
    [[nodiscard]] static void* operator new(
      std::size_t,
      void* const place
    ) noexcept
    {
      return place;
    }
    static void operator delete(void* block, std::size_t size) noexcept;
    static void operator delete(
      void*,
      void*
    ) noexcept
    {}

    /**
     * Returns this projectile pointer through the RTTI/downcast lane.
     */
    Projectile* IsProjectile() override;

    /**
     * Returns this projectile's owning army pointer lane.
     */
    [[nodiscard]] CArmyImpl* GetArmyOwner() const;

    /**
     * Returns the resolved launcher entity from this projectile weak-launcher lane.
     */
    [[nodiscard]] Entity* GetLauncherEntity() const;

    /**
     * Sets the projectile expiration tick to `mCurTick + int(seconds * 10.0f)`.
     */
    void SetLifetime(float lifetimeSeconds);

    /**
     * Overrides Entity::MotionTick (primary vtable slot 20). Per-frame projectile update: advances mesh-scale
     * animation, relinks into the Sim coord tail, integrates velocity (ballistic or homing via UpdateTracking).
     */
    int MotionTick() override;

    /**
     * Impact/detonation handler: fires the `OnImpact` script, updates launcher army shots-hit/missed realtime stats,
     * dispatches the target/self collision detonation callback by impact category.
     */
    void Impact();

    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    void MemberDeserialize(scfa::ReadArchive* archive);

    void MemberSerialize(scfa::WriteArchive* archive) const;

  public:
    // Single-listener impact-event notifier: one intrusive weak node aimed at
    // the `CAcquireTargetTask` that fired this projectile, bound by
    // `CAiAttackerImpl::TransmitProjectileImpactEvent` and read back by
    // `Impact()`, which virtual-dispatches the chained listener's slot-0 OnEvent
    // with the per-category event code.
    //
    // RTTI declares this a *base* rather than a member -
    // `.?AV?$ManyToOneBroadcaster@W4EProjectileImpactEvent@Moho@@@Moho@@` at
    // mdisp=624 (dumps/rtti_dump_all.hpp:63981), with
    // `InstanceCounter<Projectile>` at mdisp=632 right after it. Modelling it as
    // the first member is layout-identical, because `sizeof(Entity)` is 0x270,
    // so the base would land exactly here. `InstanceCounter<Projectile>` is a
    // base (declared after `Entity`); it is empty, so it takes no bytes.
    SCFA_PACKED_PLACE(WeakPtr<Entity> mLauncherWeak);                     // +0x278
    SCFA_PACKED_PLACE(moho::math::Vector3f mVelocity);                    // +0x280
    SCFA_PACKED_PLACE(moho::math::Vector3f mLocalAngularVelocity);        // +0x28C
    SCFA_PACKED_PLACE(moho::math::Vector3f mScaleVelocity);               // +0x298
    SCFA_PACKED_PLACE(float mImpactInterpolation);                        // +0x2A4
    SCFA_PACKED_PLACE(bool mCollideSurface);                              // +0x2A8
    SCFA_PACKED_PLACE(bool mDoCollision);                                 // +0x2A9
    SCFA_PACKED_PLACE(bool mTrackTarget);                                 // +0x2AA
    SCFA_PACKED_PLACE(bool mVelocityAlign);                               // +0x2AB
    SCFA_PACKED_PLACE(bool mStayUpright);                                 // +0x2AC
    SCFA_PACKED_PLACE(bool mLeadTarget);                                  // +0x2AD
    SCFA_PACKED_PLACE(bool mStayUnderwater);                              // +0x2AE
    SCFA_PACKED_PLACE(bool mDestroyOnWater);                              // +0x2AF
    SCFA_PACKED_PLACE(float mTurnRateDegrees);                            // +0x2B0
    SCFA_PACKED_PLACE(float mMaxSpeed);                                   // +0x2B4
    SCFA_PACKED_PLACE(float mAcceleration);                               // +0x2B8
    SCFA_PACKED_PLACE(moho::math::Vector3f mBallisticAcceleration);       // +0x2BC
    SCFA_PACKED_PLACE(CAiTarget mTargetPosData);                          // +0x2EC
    SCFA_PACKED_PLACE(WeakPtr<Entity> mCollidedEntityWeak);               // +0x328
    SCFA_PACKED_PLACE(std::uint32_t mLifetimeEnd);                        // +0x330
    SCFA_PACKED_PLACE(bool mBelowWater);                                  // +0x334
    SCFA_PACKED_PLACE(bool mDirectAwayFromGround);                        // +0x340
    SCFA_PACKED_PLACE(moho::math::Vector3f mGroundDirection);             // +0x344
    SCFA_PACKED_PLACE(CProjectileAttributes mAttributes);                 // +0x368
    ManyToOneBroadcaster<EProjectileImpactEvent> mImpactEventBroadcaster; // +0x270

    /** The entity that fired this projectile, or the parent projectile's launcher for a child. */
    SCFA_RETAIL_PLACE(WeakPtr<Entity> mLauncherWeak); // +0x278

    /** World-space velocity in units per tick; integrated every `MotionTick`. */
    SCFA_RETAIL_PLACE(moho::math::Vector3f mVelocity);             // +0x280
    SCFA_RETAIL_PLACE(moho::math::Vector3f mLocalAngularVelocity); // +0x28C
    SCFA_RETAIL_PLACE(moho::math::Vector3f mScaleVelocity);        // +0x298

    /**
     * Fraction of the current tick's swept segment at which the earliest hit
     * found by `CheckCollision` occurred; 1.0 means "no hit this tick".
     */
    SCFA_RETAIL_PLACE(float mImpactInterpolation); // +0x2A4

    // The eight blueprint physics flags, one byte each, in blueprint order.
    SCFA_RETAIL_PLACE(bool mCollideSurface); // +0x2A8
    SCFA_RETAIL_PLACE(bool mDoCollision);    // +0x2A9
    SCFA_RETAIL_PLACE(bool mTrackTarget);    // +0x2AA
    SCFA_RETAIL_PLACE(bool mVelocityAlign);  // +0x2AB
    SCFA_RETAIL_PLACE(bool mStayUpright);    // +0x2AC
    SCFA_RETAIL_PLACE(bool mLeadTarget);     // +0x2AD
    SCFA_RETAIL_PLACE(bool mStayUnderwater); // +0x2AE
    SCFA_RETAIL_PLACE(bool mDestroyOnWater); // +0x2AF

    SCFA_RETAIL_PLACE(float mTurnRateDegrees);               // +0x2B0
    SCFA_RETAIL_PLACE(float mMaxSpeed);                      // +0x2B4
    SCFA_RETAIL_PLACE(float mAcceleration);                  // +0x2B8
    SCFA_RETAIL_PLACE(moho::math::Vector3f mBallisticAcceleration); // +0x2BC

    float mDamage;              // +0x2C8
    float mDamageRadius;        // +0x2CC
    fa::string mDamageTypeName; // +0x2D0
    SCFA_RETAIL_PLACE(CAiTarget mTargetPosData); // +0x2EC

    /**
     * Cached homing aim point, written by `GetTargetPosGun` while a live target
     * exists. `mKeepLastAimLatch` is set in the launch constructor for ground
     * targets (non-Air/Sub layer); while it is set, `UpdateTracking` keeps
     * steering toward this point after the live target is lost rather than
     * giving up.
     */
    moho::math::Vector3f mCachedAimPoint; // +0x30C
    bool mKeepLastAimLatch;           // +0x318
    std::uint8_t pad_0319_031B[0x03]; // +0x319

    /** Earliest hit found this tick, and what it hit; both reset by `Impact()`. */
    moho::math::Vector3f mImpactPosition;                   // +0x31C
    SCFA_RETAIL_PLACE(WeakPtr<Entity> mCollidedEntityWeak); // +0x328

    SCFA_RETAIL_PLACE(std::uint32_t mLifetimeEnd); // +0x330
    SCFA_RETAIL_PLACE(bool mBelowWater);           // +0x334
    std::uint8_t pad_0335_0337[0x03]; // +0x335
    std::int32_t mBounceLimit;        // +0x338

    /** Terrain-bounce state: the tick the projectile met the ground, and the bounce normal. */
    std::int32_t mGroundTick;         // +0x33C
    SCFA_RETAIL_PLACE(bool mDirectAwayFromGround); // +0x340
    std::uint8_t pad_0341_0343[0x03]; // +0x341
    SCFA_RETAIL_PLACE(moho::math::Vector3f mGroundDirection); // +0x344
    float mBounceVelocityDamping;     // +0x350

    /** Zig-zag jitter applied by `UpdateTracking`, re-rolled when the tick is reached. */
    std::int32_t mZigZagNextTick;      // +0x354
    moho::math::Vector3f mZigZagRandomOffset; // +0x358

    EImpactType mImpactType;           // +0x364
    SCFA_RETAIL_PLACE(CProjectileAttributes mAttributes); // +0x368
    bool mIsChildProjectile;           // +0x37C
    std::uint8_t pad_037D_037F[0x03];  // +0x37D
  };

  // Offsets read directly by `Projectile::Impact`: [edi+270h], [edi+278h],
  // [edi+2A4h], [edi+2ECh], [edi+2F0h], [edi+31Ch], [edi+320h], [edi+324h],
  // [edi+328h] and [edi+364h].
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mImpactEventBroadcaster) == 0x270,
    "Projectile::mImpactEventBroadcaster offset must be 0x270"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mLauncherWeak) == 0x278, "Projectile::mLauncherWeak offset must be 0x278");
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mVelocity) == 0x280, "Projectile::mVelocity offset must be 0x280");
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mLocalAngularVelocity) == 0x28C,
    "Projectile::mLocalAngularVelocity offset must be 0x28C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mScaleVelocity) == 0x298, "Projectile::mScaleVelocity offset must be 0x298");
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mImpactInterpolation) == 0x2A4,
    "Projectile::mImpactInterpolation offset must be 0x2A4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mDestroyOnWater) == 0x2AF,
    "Projectile::mDestroyOnWater offset must be 0x2AF"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mTurnRateDegrees) == 0x2B0,
    "Projectile::mTurnRateDegrees offset must be 0x2B0"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mAcceleration) == 0x2B8, "Projectile::mAcceleration offset must be 0x2B8");
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mBallisticAcceleration) == 0x2BC,
    "Projectile::mBallisticAcceleration offset must be 0x2BC"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mDamage) == 0x2C8, "Projectile::mDamage offset must be 0x2C8");
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mDamageRadius) == 0x2CC, "Projectile::mDamageRadius offset must be 0x2CC");
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mDamageTypeName) == 0x2D0,
    "Projectile::mDamageTypeName offset must be 0x2D0"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mTargetPosData) == 0x2EC, "Projectile::mTargetPosData offset must be 0x2EC");
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mCachedAimPoint) == 0x30C,
    "Projectile::mCachedAimPoint offset must be 0x30C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mKeepLastAimLatch) == 0x318,
    "Projectile::mKeepLastAimLatch offset must be 0x318"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mImpactPosition) == 0x31C,
    "Projectile::mImpactPosition offset must be 0x31C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mCollidedEntityWeak) == 0x328,
    "Projectile::mCollidedEntityWeak offset must be 0x328"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mLifetimeEnd) == 0x330, "Projectile::mLifetimeEnd offset must be 0x330");
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mBelowWater) == 0x334, "Projectile::mBelowWater offset must be 0x334");
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mBounceLimit) == 0x338, "Projectile::mBounceLimit offset must be 0x338");
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mGroundTick) == 0x33C, "Projectile::mGroundTick offset must be 0x33C");
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mDirectAwayFromGround) == 0x340,
    "Projectile::mDirectAwayFromGround offset must be 0x340"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mGroundDirection) == 0x344,
    "Projectile::mGroundDirection offset must be 0x344"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mBounceVelocityDamping) == 0x350,
    "Projectile::mBounceVelocityDamping offset must be 0x350"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mZigZagNextTick) == 0x354,
    "Projectile::mZigZagNextTick offset must be 0x354"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mZigZagRandomOffset) == 0x358,
    "Projectile::mZigZagRandomOffset offset must be 0x358"
  );
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mImpactType) == 0x364, "Projectile::mImpactType offset must be 0x364");
  SCFA_LAYOUT_ASSERT(offsetof(Projectile, mAttributes) == 0x368, "Projectile::mAttributes offset must be 0x368");
  SCFA_LAYOUT_ASSERT(
    offsetof(Projectile, mIsChildProjectile) == 0x37C,
    "Projectile::mIsChildProjectile offset must be 0x37C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(Projectile) == 0x380, "Projectile size must be 0x380");

  /**
   * Allocates one projectile and forwards launch parameters into the
   * projectile constructor path.
   */
  Projectile* PROJ_Create(
    Sim* sim,
    const RProjectileBlueprint* blueprint,
    CArmyImpl* army,
    Entity* sourceEntity,
    const VTransform& launchTransform,
    float damage,
    float damageRadius,
    const fa::string& damageTypeName,
    const CAiTarget& target,
    bool isChildProjectile
  );

  template <>
  class CScrLuaMetatableFactory<Projectile> final : public CScrLuaObjectFactory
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
    sizeof(CScrLuaMetatableFactory<Projectile>) == 0x08,
    "CScrLuaMetatableFactory<Projectile> size must be 0x08"
  );

  /**
   * Returns cached `Projectile` metatable object from Lua object-factory
   * storage.
   */
  LuaPlus::LuaObject* func_GetProjectileFactory(LuaPlus::LuaObject* object, LuaPlus::LuaState* state);

  /**
   * Assigns startup factory-object index for `CScrLuaMetatableFactory<Projectile>::sInstance`.
   */
  int register_CScrLuaMetatableFactory_Projectile_Index();
} // namespace moho
