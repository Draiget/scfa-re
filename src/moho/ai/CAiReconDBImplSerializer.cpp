// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiReconDBImplSerializer.h"

#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/reflection/SerializationError.h"
#include "moho/ai/CAiReconDBImpl.h"
#include "moho/ai/CAiReconDBImplTypeInfo.h"
#include "moho/command/SSTITarget.h"
#include "moho/entity/Entity.h"
#include "moho/entity/EntityFastVectorReflection.h"
#include "moho/sim/CArmyImpl.h"
#include "moho/sim/CInfluenceMap.h"
#include "moho/sim/CIntelGrid.h"
#include "moho/sim/Sim.h"
#include "moho/sim/STIMap.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{

  /**
   * Constructs the startup `SReconKeyTypeInfo` object and preregisters RTTI.
   */
  [[nodiscard]] gpg::RType* PreregisterSReconKeyTypeInfo()
  {
    static SReconKeyTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(SReconKey), &sInstance);
    return &sInstance;
  }

  // `CAiReconDBImplSerializer::Serialize` below already calls
  // `SerializeCAiReconDBImplMembers` above directly.

  // The real teardown paths are `SReconKeySerializer:: ~SReconKeySerializer` /
  // `CAiReconDBImplSerializer:: ~CAiReconDBImplSerializer` below, both
  // C++-guaranteed to run at static-duration teardown of their respective
  // globals and both already calling `ResetLinks()` directly.

  struct CAiReconDBSerializerBootstrap
  {
    CAiReconDBSerializerBootstrap()
    {
      moho::register_SReconKeyTypeInfo();
    }
  };

  [[maybe_unused]] CAiReconDBSerializerBootstrap gCAiReconDBSerializerBootstrap;
} // namespace

SReconKeyTypeInfo::~SReconKeyTypeInfo() = default;

const char* SReconKeyTypeInfo::GetName() const
{
  return "SReconKey";
}

void SReconKeyTypeInfo::Init()
{
  size_ = sizeof(SReconKey);
  gpg::RType::Init();
  Finish();
}

void SReconKey::MemberDeserialize(
  gpg::ReadArchive* const archive
)
{
  const gpg::RRef ownerRef{};
  archive->Read(gpg::RTypeOf<WeakPtr<Entity>>(), &sourceEntity, ownerRef);
  archive->Read(gpg::RTypeOf<EntIdValue>(), &sourceEntityId, ownerRef);
}

void SReconKey::MemberSerialize(
  gpg::WriteArchive* const archive
) const
{
  const gpg::RRef ownerRef{};
  archive->Write(gpg::RTypeOf<WeakPtr<Entity>>(), &sourceEntity, ownerRef);
  archive->Write(gpg::RTypeOf<EntIdValue>(), &sourceEntityId, ownerRef);
}

void moho::register_SReconKeyTypeInfo()
{
  (void)PreregisterSReconKeyTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SReconKeyTypeInfo_e639f8,
  moho::register_SReconKeyTypeInfo
)

GPG_PREREGISTER_INIT(
  PreregisterSReconKeyTypeInfo_e639f8,
  PreregisterSReconKeyTypeInfo
)

namespace moho
{
  struct SReconKeySerializer : gpg::SerSaveLoadHelper<SReconKey>
  {};
} // namespace moho

namespace
{
  moho::SReconKeySerializer gSReconKeySerializer;
} // namespace

namespace moho
{
  /**
   * Deserializes CAiReconDBImpl reflected member lanes in binary order.
   */
  void CAiReconDBImpl::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    const gpg::RRef ownerRef{};
    archive->Read(gpg::RTypeOf<ReconBlipMap>(), &mBlipMap, ownerRef);
    RECON_DropBlipIndex(this); // Added in our engine implementation, sim_ReconBlipIndex
    archive->Read(gpg::RTypeOf<fa::vector<ReconBlip*>>(), &mBblips, ownerRef);
    archive->Read(gpg::RTypeOf<fa::vector<ReconBlip*>>(), &mTempBlips, ownerRef);
    archive->ReadPointer(&mArmy, &ownerRef);
    archive->ReadPointer(&mMapData, &ownerRef);
    archive->ReadPointer(&mSim, &ownerRef);
    archive->ReadPointer(&mIMap, &ownerRef);
    archive->ReadPointerShared(&mVisionGrid, &ownerRef);
    archive->ReadPointerShared(&mWaterGrid, &ownerRef);
    archive->ReadPointerShared(&mRadarGrid, &ownerRef);
    archive->ReadPointerShared(&mSonarGrid, &ownerRef);
    archive->ReadPointerShared(&mOmniGrid, &ownerRef);
    archive->ReadPointerShared(&mRCIGrid, &ownerRef);
    archive->ReadPointerShared(&mSCIGrid, &ownerRef);
    archive->ReadPointerShared(&mVCIGrid, &ownerRef);
    {
      bool value{};
      archive->ReadBool(&value);
      mFogOfWar = static_cast<decltype(mFogOfWar)>(value);
    }
    archive->Read(gpg::RTypeOf<EntityCategorySet>(), &mVisibleToReconCategory, ownerRef);
  }

  /**
   * Serializes CAiReconDBImpl reflected member lanes in binary order.
   */
  void CAiReconDBImpl::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const gpg::RRef ownerRef{};
    archive->Write(gpg::RTypeOf<ReconBlipMap>(), &mBlipMap, ownerRef);
    archive->Write(gpg::RTypeOf<fa::vector<ReconBlip*>>(), &mBblips, ownerRef);
    archive->Write(gpg::RTypeOf<fa::vector<ReconBlip*>>(), &mTempBlips, ownerRef);
    archive->WritePointer(mArmy, gpg::TrackedPointerState::Unowned, ownerRef);
    archive->WritePointer(mMapData, gpg::TrackedPointerState::Unowned, ownerRef);
    archive->WritePointer(mSim, gpg::TrackedPointerState::Unowned, ownerRef);
    archive->WritePointer(mIMap, gpg::TrackedPointerState::Unowned, ownerRef);
    archive->WritePointer(mVisionGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WritePointer(mWaterGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WritePointer(mRadarGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WritePointer(mSonarGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WritePointer(mOmniGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WritePointer(mRCIGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WritePointer(mSCIGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WritePointer(mVCIGrid.get(), gpg::TrackedPointerState::Shared, ownerRef);
    archive->WriteBool(mFogOfWar != 0u);
    archive->Write(gpg::RTypeOf<EntityCategorySet>(), &mVisibleToReconCategory, ownerRef);
  }
} // namespace moho

namespace moho
{
  struct CAiReconDBImplSerializer : gpg::SerSaveLoadHelper<CAiReconDBImpl>
  {};
} // namespace moho

namespace
{
  moho::CAiReconDBImplSerializer gCAiReconDBImplSerializer;
} // namespace
