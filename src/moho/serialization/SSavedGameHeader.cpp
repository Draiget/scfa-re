// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/serialization/SSavedGameHeader.h"

#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "moho/serialization/SSavedGameArmyInfoVectorReflection.h"
#include "gpg/core/utils/Global.h"
#include "moho/misc/LaunchInfoBase.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  [[nodiscard]] const gpg::RRef& NullOwnerRef()
  {
    static const gpg::RRef kNullOwner{nullptr, nullptr};
    return kNullOwner;
  }

  moho::SSavedGameHeaderTypeInfo gSavedGameHeaderTypeInfo;

  /**
   * Constructs/preregisters RTTI metadata for `moho::SSavedGameHeader`.
   */
  [[nodiscard]] gpg::RType* preregister_SSavedGameHeaderTypeInfo()
  {
    gpg::PreRegisterRType(typeid(moho::SSavedGameHeader), &gSavedGameHeaderTypeInfo);
    return &gSavedGameHeaderTypeInfo;
  }
} // namespace

namespace moho
{
  gpg::RType* SSavedGameHeader::sType = nullptr;

  gpg::RType* SSavedGameHeader::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(SSavedGameHeader));
    }
    return sType;
  }

  /**
   * Initializes header defaults (`mVersion = 0x14`) and clears payload fields.
   */
  SSavedGameHeader::SSavedGameHeader()
    : mVersion(0x14)
    , mMapName()
    , mFocusArmy(0)
    , mArmyInfo()
    , mScenarioInfoText()
    , mLaunchInfo()
  {}

  SSavedGameHeader::SSavedGameHeader(
    const SSavedGameHeader& other
  )
    : mVersion(other.mVersion)
    , mMapName(other.mMapName)
    , mFocusArmy(other.mFocusArmy)
    , mArmyInfo(other.mArmyInfo)
    , mScenarioInfoText(other.mScenarioInfoText)
    , mLaunchInfo()
  {
    mLaunchInfo = other.mLaunchInfo;
  }

  SSavedGameHeader& SSavedGameHeader::operator=(
    const SSavedGameHeader& other
  )
  {
    if (this == &other) {
      return *this;
    }

    mVersion = other.mVersion;
    mMapName = other.mMapName;
    mFocusArmy = other.mFocusArmy;
    mArmyInfo = other.mArmyInfo;
    mScenarioInfoText = other.mScenarioInfoText;
    mLaunchInfo = other.mLaunchInfo;
    return *this;
  }

  /**
   * Releases launch-info shared handle and clears owned fields.
   */
  SSavedGameHeader::~SSavedGameHeader()
  {
    mLaunchInfo.reset();
  }

  const char* SSavedGameHeaderTypeInfo::GetName() const
  {
    return "SSavedGameHeader";
  }

  void SSavedGameHeaderTypeInfo::Init()
  {
    size_ = sizeof(SSavedGameHeader);
    gpg::RType::Init();
    gpg::RType::Version(3);
    Finish();
  }

} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SSavedGameHeaderTypeInfo_84f4eb,
  preregister_SSavedGameHeaderTypeInfo
)

namespace moho
{
  /**
   * Loads SSavedGameHeader payload fields and shared LaunchInfoBase pointer. Single caller, which is why this body is a
   * free function rather than the field-bound callback itself.
   */
  void SSavedGameHeader::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int version,
    const gpg::RRef&
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    if (version < 3) {
      throw std::runtime_error("WrongVersion");
    }

    archive->ReadInt(&mVersion);
    archive->ReadString(&mMapName);
    archive->ReadInt(&mFocusArmy);
    archive->Read(gpg::ResolveSavedGameArmyInfoVectorType(), &mArmyInfo, NullOwnerRef());
    archive->ReadString(&mScenarioInfoText);
    archive->ReadPointerShared(&mLaunchInfo, &NullOwnerRef());
  }

  /**
   * Saves SSavedGameHeader payload fields and LaunchInfoBase shared pointer lane.
   */
  void SSavedGameHeader::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int version,
    const gpg::RRef&
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    if (version < 3) {
      throw std::runtime_error("WrongVersion");
    }

    archive->WriteInt(mVersion);
    archive->WriteString(const_cast<fa::string*>(&mMapName));
    archive->WriteInt(mFocusArmy);
    archive->Write(gpg::ResolveSavedGameArmyInfoVectorType(), &mArmyInfo, NullOwnerRef());
    archive->WriteString(const_cast<fa::string*>(&mScenarioInfoText));

    gpg::RRef launchInfoRef{};
    gpg::RRef_LaunchInfoBase(&launchInfoRef, mLaunchInfo.get());
    gpg::WriteRawPointer(archive, launchInfoRef, gpg::TrackedPointerState::Shared, NullOwnerRef());
  }
} // namespace moho

namespace moho
{
  struct SSavedGameHeaderSerializer : gpg::SerSaveLoadHelper<SSavedGameHeader>
  {};
} // namespace moho

namespace
{
  moho::SSavedGameHeaderSerializer gSSavedGameHeaderSerializer;
} // namespace
