// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/SSavedGameArmyInfo.h"

#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  moho::SSavedGameArmyInfoTypeInfo gSavedGameArmyInfoTypeInfo;

  /**
   * Constructs/preregisters RTTI metadata for `moho::SSavedGameArmyInfo`.
   */
  [[nodiscard]] gpg::RType* preregister_SSavedGameArmyInfoTypeInfo()
  {
    gpg::PreRegisterRType(typeid(moho::SSavedGameArmyInfo), &gSavedGameArmyInfoTypeInfo);
    return &gSavedGameArmyInfoTypeInfo;
  }
} // namespace

namespace moho
{
  gpg::RType* SSavedGameArmyInfo::sType = nullptr;

  gpg::RType* SSavedGameArmyInfo::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(SSavedGameArmyInfo));
    }
    return sType;
  }

  const char* SSavedGameArmyInfoTypeInfo::GetName() const
  {
    return "SSavedGameArmyInfo";
  }

  void SSavedGameArmyInfoTypeInfo::Init()
  {
    size_ = sizeof(SSavedGameArmyInfo);
    gpg::RType::Init();
    Finish();
  }

} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SSavedGameArmyInfoTypeInfo_ed43fe,
  preregister_SSavedGameArmyInfoTypeInfo
)

namespace moho
{
  /**
   * Inlined into `gpg::SerSaveLoadHelper<SSavedGameArmyInfo>::Deserialize`.
   */
  void SSavedGameArmyInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->ReadString(&mPlayerName);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<SSavedGameArmyInfo>::Serialize`.
   */
  void SSavedGameArmyInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  )
  {
    archive->WriteString(&mPlayerName);
  }
} // namespace moho

namespace moho
{
  struct SSavedGameArmyInfoSerializer : gpg::SerSaveLoadHelper<SSavedGameArmyInfo>
  {};
} // namespace moho

namespace
{
  moho::SSavedGameArmyInfoSerializer gSSavedGameArmyInfoSerializer;
} // namespace
