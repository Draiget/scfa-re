// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/Rect2.h"
#include "legacy/containers/Vector.h"
#include "moho/entity/EntityCategoryReflection.h"
#include "moho/entity/REntityBlueprint.h"
#include "moho/resource/blueprints/RUnitBlueprintCapabilityEnums.h"
#include "moho/resource/RResId.h"
#include "moho/sim/SMinMax.h"

namespace scfa
{
  class RType;
}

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
  class RRuleGameRules;
  class RRuleGameRulesImpl;
  struct RUnitBlueprint;
  struct SCoordsVec2;

  /**
   * Reflection type init for `RUnitBlueprintGeneral` (`sizeof = 0x84`).
   */
  struct RUnitBlueprintGeneral
  {
    /**
     * Initializes capability bitmasks and upgrade-id defaults for new unit
     * blueprint records.
     */
    RUnitBlueprintGeneral();

    /**
     * Releases upgrade/seed string-id lanes owned by general blueprint
     * metadata.
     */
    ~RUnitBlueprintGeneral();

    SCFA_PACKED_PLACE(std::int32_t QuickSelectPriority);
    SCFA_PACKED_PLACE(float CapCost);
    ERuleBPUnitCommandCaps CommandCaps;
    ERuleBPUnitToggleCaps ToggleCaps;
    RResId UpgradesTo;
    RResId UpgradesFrom;
    RResId UpgradesFromBase;
    RResId SeedUnit;
    SCFA_RETAIL_PLACE(std::int32_t QuickSelectPriority);
    SCFA_RETAIL_PLACE(float CapCost);
    std::int32_t SelectionPriority;
  };

  /**
   * Reflection type init for `RUnitBlueprintDisplay` (`sizeof = 0x78`).
   */
  struct RUnitBlueprintDisplay
  {
    /**
     * Releases display-name, mesh, placeholder, and icon string-id lanes.
     */
    ~RUnitBlueprintDisplay();

    fa::string DisplayName;
    RResId MeshBlueprint;
    fa::string PlaceholderMeshName;
    RResId IconName;
    float UniformScale;
    std::uint8_t SpawnRandomRotation;
    std::uint8_t HideLifebars;
    std::uint8_t pad_0076_0078[0x02];
  };

  enum ERuleBPUnitMovementType : std::int32_t
  {
    RULEUMT_None = 0,
    RULEUMT_Land = 1,
    RULEUMT_Air = 2,
    RULEUMT_Water = 3,
    RULEUMT_Biped = 4,
    RULEUMT_SurfacingSub = 5,
    RULEUMT_Amphibious = 6,
    RULEUMT_Hover = 7,
    RULEUMT_AmphibiousFloating = 8,
    RULEUMT_Special = 9,
  };

  enum ERuleBPUnitBuildRestriction : std::int32_t
  {
    RULEUBR_None = 0,
    RULEUBR_Bridge = 1,
    RULEUBR_OnMassDeposit = 2,
    RULEUBR_OnHydrocarbonDeposit = 3,
  };

  enum UnitWeaponRangeCategory : std::int32_t
  {
    UWRC_Undefined = 0,
    UWRC_DirectFire = 1,
    UWRC_IndirectFire = 2,
    UWRC_AntiAir = 3,
    UWRC_AntiNavy = 4,
    UWRC_Countermeasure = 5,
  };

  enum ERuleBPUnitWeaponBallisticArc : std::int32_t
  {
    RULEUBA_None = 0,
    RULEUBA_LowArc = 1,
    RULEUBA_HighArc = 2,
  };

  enum ERuleBPUnitWeaponTargetType : std::int32_t
  {
    RULEWTT_Unit = 0,
    RULEWTT_Projectile = 1,
    RULEWTT_Prop = 2,
  };

  /**
   * Occupy-rectangle entry used by `Physics.OccupyRects`.
   */
  struct RUnitBlueprintOccupyRect
  {
    float CenterOffsetX;
    float CenterOffsetZ;
    float HalfSizeX;
    float HalfSizeZ;
  };

  /**
   * Raised platform quad entry used by `Physics.RaisedPlatforms`.
   */
  struct RUnitBlueprintRaisedPlatform
  {
    float Vertex0X;
    float Vertex0Z;
    float Vertex0Y;
    float Vertex1X;
    float Vertex1Z;
    float Vertex1Y;
    float Vertex2X;
    float Vertex2Z;
    float Vertex2Y;
    float Vertex3X;
    float Vertex3Z;
    float Vertex3Y;
  };

  /**
   * Reflection type init for `RUnitBlueprintPhysics` (`sizeof = 0xB8`).
   */
  struct RUnitBlueprintPhysics
  {
    /**
     * Initializes movement/skirt/footprint defaults and clears occupancy/
     * raised-platform vector lanes.
     */
    RUnitBlueprintPhysics();

    /**
     * Releases occupancy and raised-platform vector storage lanes.
     */
    ~RUnitBlueprintPhysics();

    SCFA_PACKED_PLACE(std::uint8_t FlattenSkirt);
    SCFA_PACKED_PLACE(float SkirtOffsetX);
    SCFA_PACKED_PLACE(float SkirtOffsetZ);
    SCFA_PACKED_PLACE(float SkirtSizeX);
    SCFA_PACKED_PLACE(float SkirtSizeZ);
    SCFA_PACKED_PLACE(float MaxGroundVariation);
    SCFA_PACKED_PLACE(ERuleBPUnitMovementType MotionType);
    SCFA_PACKED_PLACE(ERuleBPUnitMovementType AltMotionType);
    SCFA_PACKED_PLACE(std::uint8_t StandUpright);
    SCFA_PACKED_PLACE(std::uint8_t SinkLower);
    SCFA_PACKED_PLACE(std::uint8_t RotateBodyWhileMoving);
    SCFA_PACKED_PLACE(float DiveSurfaceSpeed);
    SCFA_PACKED_PLACE(float MaxSpeed);
    SCFA_PACKED_PLACE(float MaxSpeedReverse);
    SCFA_PACKED_PLACE(float MaxAcceleration);
    SCFA_PACKED_PLACE(float MaxBrake);
    SCFA_PACKED_PLACE(float MaxSteerForce);
    SCFA_PACKED_PLACE(float BankingSlope);
    SCFA_PACKED_PLACE(float WobbleFactor);
    SCFA_PACKED_PLACE(float WobbleSpeed);
    SCFA_PACKED_PLACE(float TurnRadius);
    SCFA_PACKED_PLACE(float TurnRate);
    SCFA_PACKED_PLACE(float TurnFacingRate);
    SCFA_PACKED_PLACE(std::uint8_t RotateOnSpot);
    SCFA_PACKED_PLACE(float RotateOnSpotThreshold);
    SCFA_PACKED_PLACE(float Elevation);
    SCFA_PACKED_PLACE(float AttackElevation);
    SCFA_PACKED_PLACE(float CatchUpAcc);
    SCFA_PACKED_PLACE(float BackUpDistance);
    SCFA_PACKED_PLACE(float LayerChangeOffsetHeight);
    SCFA_PACKED_PLACE(float LayerTransitionDuration);
    SCFA_PACKED_PLACE(std::int32_t BuildOnLayerCapsMask); // `ELayer` bitmask
    SCFA_PACKED_PLACE(ERuleBPUnitBuildRestriction BuildRestriction);
    SCFA_PACKED_PLACE(float FuelUseTime);
    SCFA_PACKED_PLACE(float FuelRechargeRate);
    SCFA_RETAIL_PLACE(std::uint8_t FlattenSkirt);
    std::uint8_t pad_0001_0004[0x03];
    SCFA_RETAIL_PLACE(float SkirtOffsetX);
    SCFA_RETAIL_PLACE(float SkirtOffsetZ);
    SCFA_RETAIL_PLACE(float SkirtSizeX);
    SCFA_RETAIL_PLACE(float SkirtSizeZ);
    SCFA_RETAIL_PLACE(float MaxGroundVariation);
    SCFA_RETAIL_PLACE(ERuleBPUnitMovementType MotionType);
    SCFA_RETAIL_PLACE(ERuleBPUnitMovementType AltMotionType);
    SCFA_RETAIL_PLACE(std::uint8_t StandUpright);
    SCFA_RETAIL_PLACE(std::uint8_t SinkLower);
    SCFA_RETAIL_PLACE(std::uint8_t RotateBodyWhileMoving);
    std::uint8_t pad_0023_0024[0x01];
    SCFA_RETAIL_PLACE(float DiveSurfaceSpeed);
    SCFA_RETAIL_PLACE(float MaxSpeed);
    SCFA_RETAIL_PLACE(float MaxSpeedReverse);
    SCFA_RETAIL_PLACE(float MaxAcceleration);
    SCFA_RETAIL_PLACE(float MaxBrake);
    SCFA_RETAIL_PLACE(float MaxSteerForce);
    SCFA_RETAIL_PLACE(float BankingSlope);
    float RollStability;
    float RollDamping;
    SCFA_RETAIL_PLACE(float WobbleFactor);
    SCFA_RETAIL_PLACE(float WobbleSpeed);
    SCFA_RETAIL_PLACE(float TurnRadius);
    SCFA_RETAIL_PLACE(float TurnRate);
    SCFA_RETAIL_PLACE(float TurnFacingRate);
    SCFA_RETAIL_PLACE(std::uint8_t RotateOnSpot);
    std::uint8_t pad_005D_0060[0x03];
    SCFA_RETAIL_PLACE(float RotateOnSpotThreshold);
    SCFA_RETAIL_PLACE(float Elevation);
    SCFA_RETAIL_PLACE(float AttackElevation);
    SCFA_RETAIL_PLACE(float CatchUpAcc);
    SCFA_RETAIL_PLACE(float BackUpDistance);
    SCFA_RETAIL_PLACE(float LayerChangeOffsetHeight);
    SCFA_RETAIL_PLACE(float LayerTransitionDuration);
    SCFA_RETAIL_PLACE(std::int32_t BuildOnLayerCapsMask); // `ELayer` bitmask
    SCFA_RETAIL_PLACE(ERuleBPUnitBuildRestriction BuildRestriction);
    const SFootprint* ResolvedFootprint;
    const SFootprint* ResolvedAltFootprint;
    SCFA_RETAIL_PLACE(float FuelUseTime);
    SCFA_RETAIL_PLACE(float FuelRechargeRate);
    float GroundCollisionOffset;
    fa::vector<RUnitBlueprintOccupyRect> OccupyRects;
    fa::vector<RUnitBlueprintRaisedPlatform> RaisedPlatforms;

    /**
     * Computes derived movement/footprint/skirt values and resolves runtime
     * footprint pointers using rule-game tables.
     */
    void ComputeDerivedQuantities(RRuleGameRules* gameRules, const char* blueprintName, REntityBlueprint& ownerEntity);
  };

  /**
   * Reflection type init for `RUnitBlueprintIntel` (`sizeof = 0x38`).
   */
  struct RUnitBlueprintIntel
  {
    std::uint32_t VisionRadius;
    std::uint32_t WaterVisionRadius;
    std::uint32_t RadarRadius;
    std::uint32_t SonarRadius;
    std::uint32_t OmniRadius;
    std::uint8_t RadarStealth;
    std::uint8_t SonarStealth;
    std::uint8_t Cloak;
    std::uint8_t ShowIntelOnSelect;
    std::uint32_t RadarStealthFieldRadius;
    std::uint32_t SonarStealthFieldRadius;
    std::uint32_t CloakFieldRadius;
    SMinMax<std::uint32_t> JamRadius;
    std::uint8_t JammerBlips;
    std::uint8_t pad_002D_0030[0x03];
    SMinMax<std::uint32_t> SpoofRadius;
  };

  /**
   * Reflection type init for `RUnitBlueprintAir` (`sizeof = 0x90`).
   */
  struct RUnitBlueprintAir
  {
    /**
     * Initializes air-movement tuning, circling heuristics, and engagement
     * defaults for unit blueprints.
     */
    RUnitBlueprintAir();

    SCFA_PACKED_PLACE(std::uint8_t CanFly);
    SCFA_PACKED_PLACE(std::uint8_t Winged);
    SCFA_PACKED_PLACE(std::uint8_t FlyInWater);
    SCFA_PACKED_PLACE(float AutoLandTime);
    SCFA_PACKED_PLACE(float MaxAirspeed);
    SCFA_PACKED_PLACE(float MinAirspeed);
    SCFA_PACKED_PLACE(float TurnSpeed);
    SCFA_PACKED_PLACE(float CombatTurnSpeed);
    SCFA_PACKED_PLACE(float StartTurnDistance);
    SCFA_PACKED_PLACE(float TightTurnMultiplier);
    SCFA_PACKED_PLACE(float SustainedTurnThreshold);
    SCFA_PACKED_PLACE(float LiftFactor);
    SCFA_PACKED_PLACE(float BankFactor);
    SCFA_PACKED_PLACE(std::uint8_t BankForward);
    SCFA_PACKED_PLACE(float KMove);
    SCFA_PACKED_PLACE(float KMoveDamping);
    SCFA_PACKED_PLACE(float KLift);
    SCFA_PACKED_PLACE(float KLiftDamping);
    SCFA_PACKED_PLACE(float KTurn);
    SCFA_PACKED_PLACE(float KTurnDamping);
    SCFA_PACKED_PLACE(float KRoll);
    SCFA_PACKED_PLACE(float KRollDamping);
    SCFA_PACKED_PLACE(float CirclingTurnMult);
    SCFA_PACKED_PLACE(float CirclingRadiusChangeMinRatio);
    SCFA_PACKED_PLACE(std::uint8_t CirclingDirChange);
    SCFA_PACKED_PLACE(std::uint8_t HoverOverAttack);
    SCFA_PACKED_PLACE(float RandomBreakOffDistanceMult);
    SCFA_RETAIL_PLACE(std::uint8_t CanFly);
    SCFA_RETAIL_PLACE(std::uint8_t Winged);
    SCFA_RETAIL_PLACE(std::uint8_t FlyInWater);
    std::uint8_t pad_0003_0004[0x01];
    SCFA_RETAIL_PLACE(float AutoLandTime);
    SCFA_RETAIL_PLACE(float MaxAirspeed);
    SCFA_RETAIL_PLACE(float MinAirspeed);
    SCFA_RETAIL_PLACE(float TurnSpeed);
    SCFA_RETAIL_PLACE(float CombatTurnSpeed);
    SCFA_RETAIL_PLACE(float StartTurnDistance);
    SCFA_RETAIL_PLACE(float TightTurnMultiplier);
    SCFA_RETAIL_PLACE(float SustainedTurnThreshold);
    SCFA_RETAIL_PLACE(float LiftFactor);
    SCFA_RETAIL_PLACE(float BankFactor);
    SCFA_RETAIL_PLACE(std::uint8_t BankForward);
    std::uint8_t pad_002D_0030[0x03];
    float EngageDistance;
    float BreakOffTrigger;
    float BreakOffDistance;
    std::uint8_t BreakOffIfNearNewTarget;
    std::uint8_t pad_003D_0040[0x03];
    SCFA_RETAIL_PLACE(float KMove);
    SCFA_RETAIL_PLACE(float KMoveDamping);
    SCFA_RETAIL_PLACE(float KLift);
    SCFA_RETAIL_PLACE(float KLiftDamping);
    SCFA_RETAIL_PLACE(float KTurn);
    SCFA_RETAIL_PLACE(float KTurnDamping);
    SCFA_RETAIL_PLACE(float KRoll);
    SCFA_RETAIL_PLACE(float KRollDamping);
    SCFA_RETAIL_PLACE(float CirclingTurnMult);
    SCFA_RETAIL_PLACE(float CirclingRadiusChangeMinRatio);
    float CirclingRadiusChangeMaxRatio;
    float CirclingRadiusVsAirMult;
    float CirclingElevationChangeRatio;
    float CirclingFlightChangeFrequency;
    SCFA_RETAIL_PLACE(std::uint8_t CirclingDirChange);
    SCFA_RETAIL_PLACE(std::uint8_t HoverOverAttack);
    std::uint8_t pad_007A_007C[0x02];
    SCFA_RETAIL_PLACE(float RandomBreakOffDistanceMult);
    float RandomMinChangeCombatStateTime;
    float RandomMaxChangeCombatStateTime;
    float TransportHoverHeight;
    float PredictAheadForBombDrop;
  };

  /**
   * Reflection type init for `RUnitBlueprintTransport` (`sizeof = 0x28`).
   */
  struct RUnitBlueprintTransport
  {
    std::int32_t TransportClass;
    std::int32_t ClassGenericUpTo;
    std::int32_t Class2AttachSize;
    std::int32_t Class3AttachSize;
    std::int32_t Class4AttachSize;
    std::int32_t ClassSAttachSize;
    std::uint8_t AirClass;
    std::uint8_t pad_0019_001C[0x03];
    std::int32_t StorageSlots;
    std::int32_t DockingSlots;
    float RepairRate;
  };

  /**
   * Reflection type init for `RUnitBlueprintDefenseShield` (`sizeof = 0x08`).
   */
  struct RUnitBlueprintDefenseShield
  {
    float ShieldSize;
    float RegenAssistMult;
  };

  /**
   * Reflection type init for `RUnitBlueprintDefense` (`sizeof = 0x40`).
   */
  struct RUnitBlueprintDefense
  {
    SCFA_PACKED_PLACE(float RegenRate);
    SCFA_PACKED_PLACE(float AirThreatLevel);
    SCFA_PACKED_PLACE(float SurfaceThreatLevel);
    SCFA_PACKED_PLACE(float SubThreatLevel);
    float MaxHealth;
    float Health;
    SCFA_RETAIL_PLACE(float RegenRate);
    SCFA_RETAIL_PLACE(float AirThreatLevel);
    SCFA_RETAIL_PLACE(float SurfaceThreatLevel);
    SCFA_RETAIL_PLACE(float SubThreatLevel);
    float EconomyThreatLevel;
    fa::string ArmorType;
    RUnitBlueprintDefenseShield Shield;
  };

  /**
   * Reflection type init for `RUnitBlueprintAI` (`sizeof = 0x74`).
   */
  struct RUnitBlueprintAI
  {
    /**
     * Initializes AI blueprint defaults for guard behavior, refueling, and
     * transport/beacon metadata.
     */
    RUnitBlueprintAI();

    /**
     * Destroys target-bone strings, releases heap-backed bone storage, and
     * resets beacon/guard formation names to their legacy empty-state layout.
     */
    ~RUnitBlueprintAI();

    SCFA_PACKED_PLACE(std::uint8_t NeedUnpack);
    SCFA_PACKED_PLACE(std::uint8_t InitialAutoMode);
    SCFA_PACKED_PLACE(fa::string BeaconName);
    float GuardScanRadius;
    float GuardReturnRadius;
    float StagingPlatformScanRadius;
    std::uint8_t ShowAssistRangeOnSelect;
    std::uint8_t pad_000D_0010[0x03];
    fa::string GuardFormationName;
    SCFA_RETAIL_PLACE(std::uint8_t NeedUnpack);
    SCFA_RETAIL_PLACE(std::uint8_t InitialAutoMode);
    std::uint8_t pad_002E_0030[0x02];
    SCFA_RETAIL_PLACE(fa::string BeaconName);
    fa::vector<fa::string> TargetBones;
    float RefuelingMultiplier;
    float RefuelingRepairAmount;
    float RepairConsumeEnergy;
    float RepairConsumeMass;
    std::uint8_t AutoSurfaceToAttack;
    std::uint8_t pad_006D_0070[0x03];
    float AttackAngle;
  };

  /**
   * Reflection type init for `RUnitBlueprintWeapon` (`sizeof = 0x184`).
   */
  struct RUnitBlueprintWeapon
  {
    /**
     * Reads the owning unit blueprint and the weapon index and hands back that weapon, owned by the blueprint. Inlined
     * into `SerConstructHelper<RUnitBlueprintWeapon>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the owning unit blueprint (unowned) and this weapon's index.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    RUnitBlueprint* OwnerBlueprint;
    std::uint32_t WeaponIndex;
    fa::string Label;
    fa::string DisplayName;
    UnitWeaponRangeCategory RangeCategory;
    std::uint8_t DummyWeapon;
    std::uint8_t PrefersPrimaryWeaponTarget;
    std::uint8_t StopOnPrimaryWeaponBusy;
    std::uint8_t SlavedToBody;
    float SlavedToBodyArcRange;
    std::uint8_t AutoInitiateAttackCommand;
    std::uint8_t pad_004D_0050[0x03];
    float TargetCheckInterval;
    std::uint8_t AlwaysRecheckTarget;
    std::uint8_t pad_0055_0058[0x03];
    float MinRadius;
    float MaxRadius;
    float MaximumBeamLength;
    float EffectiveRadius;
    float MaxHeightDiff;
    float TrackingRadius;
    float HeadingArcCenter;
    float HeadingArcRange;
    float FiringTolerance;
    float FiringRandomness;
    float RequiresEnergy;
    float RequiresMass;
    float MuzzleVelocity;
    float MuzzleVelocityRandom;
    float MuzzleVelocityReduceDistance;
    std::uint8_t LeadTarget;
    std::uint8_t pad_0095_0098[0x03];
    float ProjectileLifetime;
    float ProjectileLifetimeUsesMultiplier;
    float Damage;
    float DamageRadius;
    fa::string DamageType;
    float RateOfFire;
    RResId ProjectileId;
    ERuleBPUnitWeaponBallisticArc BallisticArc;
    fa::string TargetRestrictOnlyAllow;
    fa::string TargetRestrictDisallow;
    std::uint8_t ManualFire;
    std::uint8_t NukeWeapon;
    std::uint8_t OverChargeWeapon;
    std::uint8_t NeedPrep;
    std::uint8_t CountedProjectile;
    std::uint8_t pad_0125_0128[0x03];
    std::int32_t MaxProjectileStorage;
    std::uint8_t IgnoresAlly;
    std::uint8_t pad_012D_0130[0x03];
    ERuleBPUnitWeaponTargetType TargetType;
    std::int32_t AttackGroundTries;
    std::uint8_t AimsStraightOnDisable;
    std::uint8_t Turreted;
    std::uint8_t YawOnlyOnTarget;
    std::uint8_t AboveWaterFireOnly;
    std::uint8_t BelowWaterFireOnly;
    std::uint8_t AboveWaterTargetsOnly;
    std::uint8_t BelowWaterTargetsOnly;
    std::uint8_t ReTargetOnMiss;
    std::uint8_t NeedToComputeBombDrop;
    std::uint8_t pad_0141_0144[0x03];
    float BombDropThreshold;
    std::uint8_t UseFiringSolutionInsteadOfAimBone;
    std::uint8_t IgnoreIfDisabled;
    std::uint8_t CannotAttackGround;
    std::uint8_t pad_014B_014C[0x01];
    fa::string UIMinRangeVisualId;
    fa::string UIMaxRangeVisualId;

    /**
     * Restores default weapon-blueprint runtime state, including canonical
     * range, ballistic, and damage-profile defaults.
     */
    RUnitBlueprintWeapon();

    /**
     * Copy-constructs one weapon blueprint lane, including all resource-id,
     * string, and scalar gameplay fields.
     */
    RUnitBlueprintWeapon(const RUnitBlueprintWeapon& other);

    /**
     * Releases owned string lanes in reverse declaration order.
     */
    ~RUnitBlueprintWeapon();

    /**
     * Stores runtime owner/index metadata after a weapon record is materialized.
     */
    void PostInit(RUnitBlueprint* ownerBlueprint, std::uint32_t weaponIndex) noexcept;

    /**
     * Returns muzzle velocity with optional gaussian jitter and
     * short-range attenuation against `MuzzleVelocityReduceDistance`.
     */
    float GetMuzzleVelocity(float targetDistance, CRandomStream* randomStream) const noexcept;
  };

  /**
   * Registers the `Weapons` section at `RUnitBlueprint + 0x4D4`.
   */
  struct RUnitBlueprintWeapons
  {
    fa::vector<RUnitBlueprintWeapon> WeaponBlueprints;
    std::uint32_t UnresolvedFaTailWord; // FA-only; semantics unresolved
  };

  /**
   * Reflection type init for `RUnitBlueprintEconomy` (`sizeof = 0x80`).
   */
  struct RUnitBlueprintEconomy
  {
    /**
     * Seeds economy defaults, clears category-string vectors, and initializes
     * runtime category-cache inline storage using one rules-owner lane.
     */
    RUnitBlueprintEconomy(RRuleGameRules* rules = nullptr);

    /**
     * Releases dynamic category-cache words and restores inline storage lanes
     * before member vector destructors run.
     */
    ~RUnitBlueprintEconomy();

    SCFA_PACKED_PLACE(float BuildRate);
    SCFA_PACKED_PLACE(float BuildTime);
    SCFA_PACKED_PLACE(float StorageEnergy);
    SCFA_PACKED_PLACE(float StorageMass);
    SCFA_PACKED_PLACE(std::uint8_t NaturalProducer);
    SCFA_PACKED_PLACE(float SacrificeEnergyMult);
    SCFA_PACKED_PLACE(float MaxBuildDistance);
    float BuildCostEnergy;
    float BuildCostMass;
    SCFA_RETAIL_PLACE(float BuildRate);
    SCFA_RETAIL_PLACE(float BuildTime);
    SCFA_RETAIL_PLACE(float StorageEnergy);
    SCFA_RETAIL_PLACE(float StorageMass);
    SCFA_RETAIL_PLACE(std::uint8_t NaturalProducer);
    std::uint8_t pad_0019_001C[0x03];
    fa::vector<fa::string> BuildableCategories;
    fa::vector<fa::string> RebuildBonusIds;
    std::uint32_t UnresolvedWord3C;
    EntityCategorySet CategoryCache; // resolved BuildableCategories
    float InitialRallyX;
    float InitialRallyZ;
    std::uint8_t NeedToFaceTargetToBuild;
    std::uint8_t pad_0071_0074[0x03];
    float SacrificeMassMult;
    SCFA_RETAIL_PLACE(float SacrificeEnergyMult);
    SCFA_RETAIL_PLACE(float MaxBuildDistance);
  };

  /**
   * Reflection type init for `RUnitBlueprint` (`sizeof = 0x568`).
   */
  struct RUnitBlueprint : public REntityBlueprint
  {
    /**
     * Reads the owning rules and the blueprint id and hands back the rules' own `RUnitBlueprint` (owned by the rules,
     * so the archive may not delete it). Inlined into `SerConstructHelper<RUnitBlueprint>::Construct`.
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

    static scfa::RType* sPointerType;

    /**
     * The reflection descriptor cache for `RUnitBlueprint` itself. It has to be
     * declared here, and the sibling subclasses `RProjectileBlueprint` and
     * `RPropBlueprint` each declare their own too.
     *
     * Without it, every `RUnitBlueprint::sType` in the tree silently resolved
     * to `REntityBlueprint::sType` -- one slot shared by two different types.
     * Whichever lazy resolver ran first won, and the other then handed out the
     * wrong `RType`: `CachedRUnitBlueprintType` (ReadArchive.cpp) and
     * `RUnitBlueprint::StaticGetClass` both stamped the unit descriptor over
     * the entity-blueprint one that `CachedREntityBlueprintType` and
     * `REntityBlueprintTypeInfo`'s registration read back.
     */
    static scfa::RType* sType;

    SCFA_PACKED_PLACE(RUnitBlueprintGeneral General);
    SCFA_PACKED_PLACE(RUnitBlueprintPhysics Physics);
    SCFA_PACKED_PLACE(RUnitBlueprintAir Air);
    SCFA_PACKED_PLACE(RUnitBlueprintDefense Defense);
    SCFA_PACKED_PLACE(RUnitBlueprintAI AI);
    SCFA_RETAIL_PLACE(RUnitBlueprintGeneral General);
    RUnitBlueprintDisplay Display;
    SCFA_RETAIL_PLACE(RUnitBlueprintPhysics Physics);
    RUnitBlueprintIntel Intel;
    SCFA_RETAIL_PLACE(RUnitBlueprintAir Air);
    RUnitBlueprintTransport Transport;
    SCFA_RETAIL_PLACE(RUnitBlueprintDefense Defense);
    SCFA_RETAIL_PLACE(RUnitBlueprintAI AI);
    RUnitBlueprintWeapons Weapons;
    RUnitBlueprintEconomy Economy;

    /**
     * Constructs unit-blueprint subsection lanes on top of `REntityBlueprint`, seeds gameplay defaults, and enables
     * life-bar rendering.
     */
    RUnitBlueprint(RRuleGameRules* owner, const RResId& resId);

    /**
     * Destroys unit-blueprint subsection lanes in reverse order, then
     * tears down the `REntityBlueprint` base.
     */
    ~RUnitBlueprint();

    /**
     * Runs base entity-blueprint initialization, computes derived unit physics,
     * applies air/display defaults, and post-initializes weapon records.
     */
    void OnInitBlueprint() override;

    /**
     * Parses each `Economy.BuildableCategories` expression and unions the
     * resulting category bits into the runtime economy restriction cache.
     */
    void AddEconomyRestrictions(RRuleGameRulesImpl* rules);

    /**
     * Lazily resolves and caches the reflection descriptor for
     * `RUnitBlueprint*`.
     */
    [[nodiscard]] static scfa::RType* GetPointerType();

    /**
     * Lazily resolves and caches the reflection descriptor for
     * `RUnitBlueprint`.
     */
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Returns the reflected runtime type descriptor for this
     * `RUnitBlueprint` instance.
     */
    [[nodiscard]] scfa::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflected object reference handle.
     */
    [[nodiscard]] scfa::RRef GetDerivedObjectRef() override;

    /**
     * Returns true when unit physics motion type is not `RULEUMT_None`.
     */
    [[nodiscard]] bool IsMobile() const override;

    /**
     * Returns `this` to mark the entity blueprint as a unit blueprint.
     */
    [[nodiscard]] const RUnitBlueprint* IsUnitBlueprint() const override;

    /**
     * Builds the grid-aligned footprint occupancy rectangle centered around
     * `position` using `mFootprint.{mSizeX,mSizeZ}` extents.
     */
    [[nodiscard]] scfa::Rect2i GetFootprintRect(const SCoordsVec2& position) const;

    /**
     * Builds world-space XZ skirt occupancy bounds around `position`, using explicit skirt offsets/sizes when present
     * and falling back to footprint extents otherwise.
     */
    [[nodiscard]] scfa::Rect2f GetSkirtRect(const SCoordsVec2& position) const;
  };

  static_assert(static_cast<std::int32_t>(RULEUMT_None) == 0, "RULEUMT_None must be 0");
  static_assert(static_cast<std::int32_t>(RULEUMT_Special) == 9, "RULEUMT_Special must be 9");
  static_assert(static_cast<std::int32_t>(RULEUBR_None) == 0, "RULEUBR_None must be 0");
  static_assert(static_cast<std::int32_t>(RULEUBR_OnHydrocarbonDeposit) == 3, "RULEUBR_OnHydrocarbonDeposit must be 3");
  static_assert(static_cast<std::int32_t>(UWRC_Undefined) == 0, "UWRC_Undefined must be 0");
  static_assert(static_cast<std::int32_t>(UWRC_Countermeasure) == 5, "UWRC_Countermeasure must be 5");
  static_assert(static_cast<std::int32_t>(RULEUBA_None) == 0, "RULEUBA_None must be 0");
  static_assert(static_cast<std::int32_t>(RULEUBA_HighArc) == 2, "RULEUBA_HighArc must be 2");
  static_assert(static_cast<std::int32_t>(RULEWTT_Unit) == 0, "RULEWTT_Unit must be 0");
  static_assert(static_cast<std::int32_t>(RULEWTT_Prop) == 2, "RULEWTT_Prop must be 2");
} // namespace moho
