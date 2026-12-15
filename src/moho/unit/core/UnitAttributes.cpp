// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/UnitAttributes.h"

#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/resource/blueprints/RUnitBlueprintCapabilityEnums.h"
#include "moho/sim/RRuleGameRules.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  class UnitAttributesTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override
    {
      return "UnitAttributes";
    }

    void Init() override
    {
      size_ = sizeof(moho::UnitAttributes);
      gpg::RType::Init();
      Finish();
    }
  };

  [[nodiscard]] gpg::RType* CachedUnitAttributesType()
  {
    gpg::RType* type = moho::UnitAttributes::sType;
    if (!type) {
      type = gpg::LookupRType(typeid(moho::UnitAttributes));
      if (!type) {
        type = moho::preregister_UnitAttributesTypeInfo();
      }
      moho::UnitAttributes::sType = type;
    }

    return type;
  }

  /**
   * Restores unit spawn-elevation lane from blueprint physics elevation.
   */
  moho::UnitAttributes* RestoreSpawnElevationFromBlueprint(
    moho::UnitAttributes* const attributes
  ) noexcept
  {
    attributes->spawnElevationOffset = attributes->blueprint->Physics.Elevation;
    return attributes;
  }

  /**
   * Restores unit regen-rate lane from blueprint defense data.
   */
  moho::UnitAttributes* RestoreRegenRateFromBlueprint(
    moho::UnitAttributes* const attributes
  ) noexcept
  {
    attributes->regenRate = attributes->blueprint->Defense.RegenRate;
    return attributes;
  }

  /**
   * Restores unit build-rate lane from blueprint economy data.
   */
  moho::UnitAttributes* RestoreBuildRateFromBlueprint(
    moho::UnitAttributes* const attributes
  ) noexcept
  {
    attributes->buildRate = attributes->blueprint->Economy.BuildRate;
    return attributes;
  }

  /**
   * Restores unit command-capability mask from blueprint general data.
   */
  moho::UnitAttributes* RestoreCommandCapsFromBlueprint(
    moho::UnitAttributes* const attributes
  ) noexcept
  {
    attributes->commandCapsMask = static_cast<std::uint32_t>(attributes->blueprint->General.CommandCaps);
    return attributes;
  }

  /**
   * Restores unit toggle-capability mask from blueprint general data.
   */
  moho::UnitAttributes* RestoreToggleCapsFromBlueprint(
    moho::UnitAttributes* const attributes
  ) noexcept
  {
    attributes->toggleCapsMask = static_cast<std::uint32_t>(attributes->blueprint->General.ToggleCaps);
    return attributes;
  }
} // namespace

namespace moho
{
  gpg::RType* UnitAttributes::sType = nullptr;

  /**
   * Copies rule-empty category universe lanes, clears category bit words back
   * to inline-empty storage, then restores blueprint-driven elevation/rates/caps.
   */
  UnitAttributes::UnitAttributes(
    const RUnitBlueprint* const unitBlueprint,
    const RRuleGameRulesImpl* const rules
  )
  {
    blueprint = unitBlueprint;

    const EntityCategorySet* const emptyCategory = rules->GetEntityCategory("");
    restrictionCategory.mUniverse = emptyCategory->mUniverse;
    restrictionCategory.mBits.mFirstWordIndex = emptyCategory->mBits.mFirstWordIndex;

    // Assigning the three pointer lanes instead aliased the empty category's
    // buffer while `originalVec_` still pointed at our inline one, so the
    // `ResetStorageToInline` below saw `start_ != originalVec_` and
    // `delete[]`-ed memory this vector never owned. Every unit constructed
    // handed one live block back to the allocator; the ones that landed on
    // interned Lua strings unlinked them from the string table and eventually
    // crashed the sim in the next collection.
    restrictionCategory.mBits.mWords.ResetFrom(emptyCategory->mBits.mWords);

    (void)RestoreSpawnElevationFromBlueprint(this);

    restrictionCategory.mBits.mFirstWordIndex = 0u;
    restrictionCategory.mBits.mWords.ResetStorageToInline();

    (void)RestoreRegenRateFromBlueprint(this);
    (void)RestoreBuildRateFromBlueprint(this);
    (void)RestoreCommandCapsFromBlueprint(this);
    (void)RestoreToggleCapsFromBlueprint(this);
  }

  /**
   * Constructs/preregisters RTTI metadata for `UnitAttributes`.
   */
  gpg::RType* preregister_UnitAttributesTypeInfo()
  {
    static UnitAttributesTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(UnitAttributes), &typeInfo);
    UnitAttributes::sType = &typeInfo;
    return &typeInfo;
  }

  /**
   * Returns the cached reflection descriptor for `UnitAttributes`.
   */
  gpg::RType* UnitAttributes::StaticGetClass()
  {
    return CachedUnitAttributesType();
  }

  /**
   * Deserializes pointer/category/float/caps/bool lanes into one
   * `UnitAttributes` object.
   */
  void UnitAttributes::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    const gpg::RRef ownerRef{};

    auto* loadedBlueprint = const_cast<RUnitBlueprint*>(blueprint);
    archive->ReadPointer(&loadedBlueprint, &ownerRef);
    blueprint = loadedBlueprint;

    archive->Read(gpg::RTypeOf<moho::EntityCategorySet>(), &restrictionCategory, ownerRef);
    archive->ReadFloat(&spawnElevationOffset);
    archive->ReadFloat(&moveSpeedMult);
    archive->ReadFloat(&accelerationMult);
    archive->ReadFloat(&turnMult);
    archive->ReadFloat(&breakOffTriggerMult);
    archive->ReadFloat(&breakOffDistanceMult);
    archive->ReadFloat(&consumptionPerSecondEnergy);
    archive->ReadFloat(&consumptionPerSecondMass);
    archive->ReadFloat(&productionPerSecondEnergy);
    archive->ReadFloat(&productionPerSecondMass);
    archive->ReadFloat(&buildRate);
    archive->ReadFloat(&regenRate);

    auto commandCaps = static_cast<ERuleBPUnitCommandCaps>(commandCapsMask);
    archive->Read(gpg::RTypeOf<moho::ERuleBPUnitCommandCaps>(), &commandCaps, ownerRef);
    commandCapsMask = static_cast<std::uint32_t>(commandCaps);

    auto toggleCaps = static_cast<ERuleBPUnitToggleCaps>(toggleCapsMask);
    archive->Read(gpg::RTypeOf<moho::ERuleBPUnitToggleCaps>(), &toggleCaps, ownerRef);
    toggleCapsMask = static_cast<std::uint32_t>(toggleCaps);

    archive->ReadBool(&mReclaimable);
    archive->ReadBool(&mCapturable);
  }

  /**
   * Serializes pointer/category/float/caps/bool lanes from one
   * `UnitAttributes` object.
   */
  void UnitAttributes::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const gpg::RRef ownerRef{};

    archive->WritePointer<moho::RUnitBlueprint>(
      const_cast<RUnitBlueprint*>(blueprint), gpg::TrackedPointerState::Unowned, ownerRef
    );

    archive->Write(gpg::RTypeOf<moho::EntityCategorySet>(), &restrictionCategory, ownerRef);
    archive->WriteFloat(spawnElevationOffset);
    archive->WriteFloat(moveSpeedMult);
    archive->WriteFloat(accelerationMult);
    archive->WriteFloat(turnMult);
    archive->WriteFloat(breakOffTriggerMult);
    archive->WriteFloat(breakOffDistanceMult);
    archive->WriteFloat(consumptionPerSecondEnergy);
    archive->WriteFloat(consumptionPerSecondMass);
    archive->WriteFloat(productionPerSecondEnergy);
    archive->WriteFloat(productionPerSecondMass);
    archive->WriteFloat(buildRate);
    archive->WriteFloat(regenRate);

    const auto commandCaps = static_cast<ERuleBPUnitCommandCaps>(commandCapsMask);
    archive->Write(gpg::RTypeOf<moho::ERuleBPUnitCommandCaps>(), &commandCaps, ownerRef);

    const auto toggleCaps = static_cast<ERuleBPUnitToggleCaps>(toggleCapsMask);
    archive->Write(gpg::RTypeOf<moho::ERuleBPUnitToggleCaps>(), &toggleCaps, ownerRef);

    archive->WriteBool(mReclaimable);
    archive->WriteBool(mCapturable);
  }
} // namespace moho

namespace
{
  struct UnitAttributesTypeInfoBootstrap
  {
    UnitAttributesTypeInfoBootstrap()
    {
      (void)moho::preregister_UnitAttributesTypeInfo();
    }
  };

  [[maybe_unused]] UnitAttributesTypeInfoBootstrap gUnitAttributesTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_UnitAttributesTypeInfo_ff51a9,
  moho::preregister_UnitAttributesTypeInfo
)

namespace moho
{
  struct UnitAttributesSerializer : gpg::SerSaveLoadHelper<UnitAttributes>
  {};
} // namespace moho

namespace
{
  moho::UnitAttributesSerializer gUnitAttributesSerializer;
} // namespace
