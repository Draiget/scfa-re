// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/entity/REntityBlueprint.h"
#include "moho/resource/RResId.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class CRandomStream;

  /**
   * Reflection type init for `RProjectileBlueprintDisplay` (`sizeof = 0x38`).
   */
  struct RProjectileBlueprintDisplay
  {
    RResId MeshBlueprint;                      // +0x00
    float UniformScale{0.0f};                  // +0x1C
    float MeshScaleRange{0.0f};                // +0x20
    float MeshScaleVelocity{0.0f};             // +0x24
    float MeshScaleVelocityRange{0.0f};        // +0x28
    std::uint8_t CameraFollowsProjectile{0};   // +0x2C
    std::uint8_t pad_002D_0030[0x03]{0, 0, 0}; // +0x2D
    float CameraFollowTimeout{1.0f};           // +0x30
    float StrategicIconSize{1.0f};             // +0x34
  };

  /**
   * Reflection type init for `RProjectileBlueprintEconomy` (`sizeof = 0x0C`).
   */
  struct RProjectileBlueprintEconomy
  {
    SCFA_PACKED_PLACE(float BuildTime{10.0f}); // +0x08
    float BuildCostEnergy{0.0f}; // +0x00
    float BuildCostMass{0.0f};   // +0x04
    SCFA_RETAIL_PLACE(float BuildTime{10.0f}); // +0x08
  };

  /**
   * Reflection type init for `RProjectileBlueprintPhysics` (`sizeof = 0x8C`).
   */
  struct RProjectileBlueprintPhysics
  {
    std::uint8_t CollideSurface;        // +0x00
    std::uint8_t CollideEntity;         // +0x01
    std::uint8_t TrackTarget;           // +0x02
    std::uint8_t VelocityAlign;         // +0x03
    std::uint8_t StayUpright;           // +0x04
    std::uint8_t LeadTarget;            // +0x05
    std::uint8_t StayUnderwater;        // +0x06
    std::uint8_t UseGravity;            // +0x07
    float DetonateAboveHeight;          // +0x08
    float DetonateBelowHeight;          // +0x0C
    float TurnRate;                     // +0x10
    float TurnRateRange;                // +0x14
    float Lifetime;                     // +0x18
    float LifetimeRange;                // +0x1C
    float InitialSpeed;                 // +0x20
    float InitialSpeedRange;            // +0x24
    float MaxSpeed;                     // +0x28
    float MaxSpeedRange;                // +0x2C
    float Acceleration;                 // +0x30
    float AccelerationRange;            // +0x34
    float PositionX;                    // +0x38
    float PositionY;                    // +0x3C
    float PositionZ;                    // +0x40
    float PositionXRange;               // +0x44
    float PositionYRange;               // +0x48
    float PositionZRange;               // +0x4C
    float DirectionX;                   // +0x50
    float DirectionY;                   // +0x54
    float DirectionZ;                   // +0x58
    float DirectionXRange;              // +0x5C
    float DirectionYRange;              // +0x60
    float DirectionZRange;              // +0x64
    float RotationalVelocity;           // +0x68
    float RotationalVelocityRange;      // +0x6C
    float MaxZigZag;                    // +0x70
    float ZigZagFrequency;              // +0x74
    std::uint8_t DestroyOnWater;        // +0x78
    std::uint8_t pad_0079_007C[0x03];   // +0x79
    std::int32_t MinBounceCount;        // +0x7C
    std::int32_t MaxBounceCount;        // +0x80
    float BounceVelDamp;                // +0x84
    std::uint8_t RealisticOrdinance;    // +0x88
    std::uint8_t StraightDownOrdinance; // +0x89
    std::uint8_t pad_008A_008C[0x02];   // +0x8A

    /**
     * Initializes projectile physics defaults used by blueprint construction.
     */
    RProjectileBlueprintPhysics();
  };

  /**
   * Reflection type init for `RProjectileBlueprint` (`sizeof = 0x268`) and
   * nested fields: `DevStatus` (+0x17C), `Display` (+0x198),
   * `Economy` (+0x1D0), `Physics` (+0x1DC).
   */
  struct RProjectileBlueprint : public REntityBlueprint
  {
    /**
     * Reads the owning rules and the blueprint id and hands back the rules' own `RProjectileBlueprint` (owned by the
     * rules, so the archive may not delete it). Inlined into `SerConstructHelper<RProjectileBlueprint>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the owning rules (unowned) and the blueprint id for
     * `MemberConstruct` to look the blueprint up by.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    SCFA_PACKED_PLACE(RProjectileBlueprintPhysics Physics); // +0x01DC
    fa::string DevStatus;                // +0x017C
    RProjectileBlueprintDisplay Display; // +0x0198
    RProjectileBlueprintEconomy Economy; // +0x01D0
    SCFA_RETAIL_PLACE(RProjectileBlueprintPhysics Physics); // +0x01DC
    static scfa::RType* sType;

    /**
     * Runs base entity-blueprint construction and seeds projectile-specific
     * display/economy/physics defaults.
     */
    RProjectileBlueprint(RRuleGameRules* owner, const RResId& resId);

    /**
     * Runs non-deleting teardown for projectile-specific string lanes, then
     * delegates to `REntityBlueprint` destruction.
     */
    ~RProjectileBlueprint();

    /**
     * Returns cached reflection descriptor for `RProjectileBlueprint`.
     */
    [[nodiscard]] scfa::RType* GetClass() const;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef();

    /**
     * Runs base entity-blueprint init and canonicalizes `Display.MeshBlueprint`
     * to a completed, lowercase, slash-normalized resource path.
     */
    void OnInitBlueprint();

    /**
     * Samples one random normalized axis and returns launch angular velocity in radians-per-second, using
     * `Physics.RotationalVelocity` and symmetric random spread from `Physics.RotationalVelocityRange`.
     */
    [[nodiscard]] moho::math::Vector3f GetAngularVelocity(CRandomStream* randomStream) const;

    /**
     * Samples a symmetric launch-speed offset around `Physics.InitialSpeed`
     * using `Physics.InitialSpeedRange`.
     */
    [[nodiscard]] float GetRandomInitialSpeed(CRandomStream* randomStream) const;
  };

  /**
   * Samples all three blueprint direction axes, consuming one RNG draw per
   * axis even when its range is zero. Leaves the sampled vector unnormalized.
   */
  [[nodiscard]] moho::math::Vector3f* BuildRandomDirectionVector(
    CRandomStream* randomStream,
    moho::math::Vector3f* destination,
    const RProjectileBlueprint* blueprint
  );

  SCFA_LAYOUT_ASSERT(sizeof(RProjectileBlueprintDisplay) == 0x38, "RProjectileBlueprintDisplay size must be 0x38");
  SCFA_LAYOUT_ASSERT(sizeof(RProjectileBlueprintEconomy) == 0x0C, "RProjectileBlueprintEconomy size must be 0x0C");
  SCFA_LAYOUT_ASSERT(sizeof(RProjectileBlueprintPhysics) == 0x8C, "RProjectileBlueprintPhysics size must be 0x8C");

  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, MeshBlueprint) == 0x00,
    "RProjectileBlueprintDisplay::MeshBlueprint offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, UniformScale) == 0x1C,
    "RProjectileBlueprintDisplay::UniformScale offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, MeshScaleRange) == 0x20,
    "RProjectileBlueprintDisplay::MeshScaleRange offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, MeshScaleVelocity) == 0x24,
    "RProjectileBlueprintDisplay::MeshScaleVelocity offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, MeshScaleVelocityRange) == 0x28,
    "RProjectileBlueprintDisplay::MeshScaleVelocityRange offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, CameraFollowsProjectile) == 0x2C,
    "RProjectileBlueprintDisplay::CameraFollowsProjectile offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, CameraFollowTimeout) == 0x30,
    "RProjectileBlueprintDisplay::CameraFollowTimeout offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintDisplay, StrategicIconSize) == 0x34,
    "RProjectileBlueprintDisplay::StrategicIconSize offset must be 0x34"
  );

  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintEconomy, BuildCostEnergy) == 0x00,
    "RProjectileBlueprintEconomy::BuildCostEnergy offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintEconomy, BuildCostMass) == 0x04,
    "RProjectileBlueprintEconomy::BuildCostMass offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintEconomy, BuildTime) == 0x08,
    "RProjectileBlueprintEconomy::BuildTime offset must be 0x08"
  );

  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, CollideSurface) == 0x00,
    "RProjectileBlueprintPhysics::CollideSurface offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, CollideEntity) == 0x01,
    "RProjectileBlueprintPhysics::CollideEntity offset must be 0x01"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, TrackTarget) == 0x02,
    "RProjectileBlueprintPhysics::TrackTarget offset must be 0x02"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, VelocityAlign) == 0x03,
    "RProjectileBlueprintPhysics::VelocityAlign offset must be 0x03"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, StayUpright) == 0x04,
    "RProjectileBlueprintPhysics::StayUpright offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, LeadTarget) == 0x05,
    "RProjectileBlueprintPhysics::LeadTarget offset must be 0x05"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, StayUnderwater) == 0x06,
    "RProjectileBlueprintPhysics::StayUnderwater offset must be 0x06"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, UseGravity) == 0x07,
    "RProjectileBlueprintPhysics::UseGravity offset must be 0x07"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DetonateAboveHeight) == 0x08,
    "RProjectileBlueprintPhysics::DetonateAboveHeight offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DetonateBelowHeight) == 0x0C,
    "RProjectileBlueprintPhysics::DetonateBelowHeight offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, TurnRate) == 0x10,
    "RProjectileBlueprintPhysics::TurnRate offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, TurnRateRange) == 0x14,
    "RProjectileBlueprintPhysics::TurnRateRange offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, Lifetime) == 0x18,
    "RProjectileBlueprintPhysics::Lifetime offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, LifetimeRange) == 0x1C,
    "RProjectileBlueprintPhysics::LifetimeRange offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, InitialSpeed) == 0x20,
    "RProjectileBlueprintPhysics::InitialSpeed offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, InitialSpeedRange) == 0x24,
    "RProjectileBlueprintPhysics::InitialSpeedRange offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, MaxSpeed) == 0x28,
    "RProjectileBlueprintPhysics::MaxSpeed offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, MaxSpeedRange) == 0x2C,
    "RProjectileBlueprintPhysics::MaxSpeedRange offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, Acceleration) == 0x30,
    "RProjectileBlueprintPhysics::Acceleration offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, AccelerationRange) == 0x34,
    "RProjectileBlueprintPhysics::AccelerationRange offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, PositionX) == 0x38,
    "RProjectileBlueprintPhysics::PositionX offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, PositionY) == 0x3C,
    "RProjectileBlueprintPhysics::PositionY offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, PositionZ) == 0x40,
    "RProjectileBlueprintPhysics::PositionZ offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, PositionXRange) == 0x44,
    "RProjectileBlueprintPhysics::PositionXRange offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, PositionYRange) == 0x48,
    "RProjectileBlueprintPhysics::PositionYRange offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, PositionZRange) == 0x4C,
    "RProjectileBlueprintPhysics::PositionZRange offset must be 0x4C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DirectionX) == 0x50,
    "RProjectileBlueprintPhysics::DirectionX offset must be 0x50"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DirectionY) == 0x54,
    "RProjectileBlueprintPhysics::DirectionY offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DirectionZ) == 0x58,
    "RProjectileBlueprintPhysics::DirectionZ offset must be 0x58"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DirectionXRange) == 0x5C,
    "RProjectileBlueprintPhysics::DirectionXRange offset must be 0x5C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DirectionYRange) == 0x60,
    "RProjectileBlueprintPhysics::DirectionYRange offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DirectionZRange) == 0x64,
    "RProjectileBlueprintPhysics::DirectionZRange offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, RotationalVelocity) == 0x68,
    "RProjectileBlueprintPhysics::RotationalVelocity offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, RotationalVelocityRange) == 0x6C,
    "RProjectileBlueprintPhysics::RotationalVelocityRange offset must be 0x6C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, MaxZigZag) == 0x70,
    "RProjectileBlueprintPhysics::MaxZigZag offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, ZigZagFrequency) == 0x74,
    "RProjectileBlueprintPhysics::ZigZagFrequency offset must be 0x74"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, DestroyOnWater) == 0x78,
    "RProjectileBlueprintPhysics::DestroyOnWater offset must be 0x78"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, MinBounceCount) == 0x7C,
    "RProjectileBlueprintPhysics::MinBounceCount offset must be 0x7C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, MaxBounceCount) == 0x80,
    "RProjectileBlueprintPhysics::MaxBounceCount offset must be 0x80"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, BounceVelDamp) == 0x84,
    "RProjectileBlueprintPhysics::BounceVelDamp offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, RealisticOrdinance) == 0x88,
    "RProjectileBlueprintPhysics::RealisticOrdinance offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprintPhysics, StraightDownOrdinance) == 0x89,
    "RProjectileBlueprintPhysics::StraightDownOrdinance offset must be 0x89"
  );

  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprint, DevStatus) == 0x17C,
    "RProjectileBlueprint::DevStatus offset must be 0x17C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprint, Display) == 0x198,
    "RProjectileBlueprint::Display offset must be 0x198"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprint, Economy) == 0x1D0,
    "RProjectileBlueprint::Economy offset must be 0x1D0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RProjectileBlueprint, Physics) == 0x1DC,
    "RProjectileBlueprint::Physics offset must be 0x1DC"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RProjectileBlueprint) == 0x268, "RProjectileBlueprint size must be 0x268");
} // namespace moho
