// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/IArmySerializer.h"

#include <cstdint>
#include <limits>
#include <typeinfo>

#include "moho/sim/IArmy.h"
#include "moho/sim/IArmyTypeInfo.h"
#include "moho/sim/EAllianceTypeInfo.h"
#include "moho/sim/SSTIArmyConstantData.h"
#include "moho/sim/SSTIArmyVariableData.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  class SSTIArmyConstantDataTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override
    {
      return "SSTIArmyConstantData";
    }

    void Init() override
    {
      size_ = sizeof(moho::SSTIArmyConstantData);
      gpg::RType::Init();
      Finish();
    }
  };

  gpg::RType* gSSTIArmyConstantDataType = nullptr;

  [[nodiscard]] gpg::RType* ResolveSSTIArmyConstantDataType()
  {
    if (!gSSTIArmyConstantDataType) {
      gSSTIArmyConstantDataType = gpg::LookupRType(typeid(moho::SSTIArmyConstantData));
      if (!gSSTIArmyConstantDataType) {
        gSSTIArmyConstantDataType = moho::preregister_SSTIArmyConstantDataTypeInfo();
      }
    }
    return gSSTIArmyConstantDataType;
  }

} // namespace

namespace moho
{
  /**
   * Constructs/preregisters RTTI metadata for `SSTIArmyConstantData`.
   */
  gpg::RType* preregister_SSTIArmyConstantDataTypeInfo()
  {
    static SSTIArmyConstantDataTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(SSTIArmyConstantData), &typeInfo);
    return &typeInfo;
  }

  void IArmy::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    const gpg::RType* const constantType = ResolveSSTIArmyConstantDataType();
    const gpg::RType* const variableType = gpg::RTypeOf<moho::SSTIArmyVariableData>();
    GPG_ASSERT(constantType != nullptr);
    GPG_ASSERT(variableType != nullptr);

    gpg::RRef constantOwnerRef{};
    archive->Read(constantType, &mConstDat, constantOwnerRef);

    gpg::RRef variableOwnerRef{};
    archive->Read(variableType, &mVarDat, variableOwnerRef);
  }

  void IArmy::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    const gpg::RType* const constantType = ResolveSSTIArmyConstantDataType();
    const gpg::RType* const variableType = gpg::RTypeOf<moho::SSTIArmyVariableData>();
    GPG_ASSERT(constantType != nullptr);
    GPG_ASSERT(variableType != nullptr);

    gpg::RRef constantOwnerRef{};
    archive->Write(constantType, &mConstDat, constantOwnerRef);

    gpg::RRef variableOwnerRef{};
    archive->Write(variableType, &mVarDat, variableOwnerRef);
  }

  /**
   * Resolves alliance relation against `other` using the neutral/ally/enemy
   * relation bitsets, defaulting to neutral.
   */
  EAlliance IArmy::GetAllianceWith(
    const IArmy* const other
  ) const
  {
    if (!other) {
      return ALLIANCE_Neutral;
    }

    if (mConstDat.mArmyIndex == other->mConstDat.mArmyIndex) {
      return ALLIANCE_Ally;
    }

    const std::uint32_t otherArmyIndex = static_cast<std::uint32_t>(other->mConstDat.mArmyIndex);
    if (mVarDat.mNeutrals.Contains(otherArmyIndex)) {
      return ALLIANCE_Neutral;
    }
    if (mVarDat.mAllies.Contains(otherArmyIndex)) {
      return ALLIANCE_Ally;
    }
    if (mVarDat.mEnemies.Contains(otherArmyIndex)) {
      return ALLIANCE_Enemy;
    }

    return ALLIANCE_Neutral;
  }

  /**
   * Returns whether `armyIndex` is present in the enemy relation bitset.
   */
  bool IArmy::IsEnemy(
    const std::uint32_t armyIndex
  ) const
  {
    if (armyIndex == std::numeric_limits<std::uint32_t>::max()) {
      return false;
    }

    return mVarDat.mEnemies.Contains(armyIndex);
  }

  bool IArmy::IsCivilian() const
  {
    return mConstDat.mIsCivilian != 0u;
  }

} // namespace moho

namespace
{
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SSTIArmyConstantDataTypeInfo_ce637e,
  moho::preregister_SSTIArmyConstantDataTypeInfo
)

namespace moho
{
  struct IArmySerializer : gpg::SerSaveLoadHelper<IArmy>
  {};
} // namespace moho

namespace
{
  moho::IArmySerializer gIArmySerializer;
} // namespace
