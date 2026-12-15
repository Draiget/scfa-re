// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SConditionTriggerTypes.h"

#include <cstdint>
#include <cstring>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "moho/resource/blueprints/RBlueprint.h"
#include "moho/sim/CArmyStats.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

  gpg::RType* gETriggerOperatorType = nullptr;
  gpg::RType* gSConditionCategorySetType = nullptr;
  gpg::RType* gFastVectorSConditionType = nullptr;

  void DestroySTriggerState(
    moho::STrigger* const trigger
  )
  {
    if (!trigger) {
      return;
    }

    // Destroys every live condition (`_Destroy_range`), releases a heap block
    // the way the vector allocated it and rebinds the inline window, then the
    // name.
    trigger->mConditions.ResetStorageToInline();
    trigger->mName.tidy(true, 0U);
  }

} // namespace

namespace moho
{
  gpg::RType* SCondition::sType = nullptr;
  gpg::RType* STrigger::sType = nullptr;

  gpg::RType* SCondition::StaticGetClass()
  {
    return gpg::CachedLookup<SCondition>(sType);
  }

  gpg::RType* STrigger::StaticGetClass()
  {
    return gpg::CachedLookup<STrigger>(sType);
  }

  void SCondition::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, gpg::RRef{});
    if (!tracked.object) {
      mItem = nullptr;
    } else {
      gpg::RRef sourceRef{};
      sourceRef.mObj = tracked.object;
      sourceRef.mType = tracked.type ? tracked.type : CArmyStatItem::StaticGetClass();
      const gpg::RRef upcastRef = gpg::REF_UpcastPtr(sourceRef, CArmyStatItem::StaticGetClass());
      mItem = static_cast<CArmyStatItem*>(upcastRef.mObj ? upcastRef.mObj : tracked.object);
    }

    archive->Read(gpg::CachedLookup<ETriggerOperator>(gETriggerOperatorType), &mOp, gpg::RRef{});
    archive->Read(
      gpg::CachedLookup<BVSet<const RBlueprint*, EntityCategoryHelper>>(gSConditionCategorySetType), &mCat, gpg::RRef{}
    );
    archive->ReadFloat(&mVal);
  }

  void SCondition::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    gpg::RRef itemRef{};
    itemRef.mObj = mItem;
    itemRef.mType = CArmyStatItem::StaticGetClass();
    gpg::WriteRawPointer(archive, itemRef, gpg::TrackedPointerState::Unowned, gpg::RRef{});

    archive->Write(gpg::CachedLookup<ETriggerOperator>(gETriggerOperatorType), &mOp, gpg::RRef{});
    archive->Write(
      gpg::CachedLookup<BVSet<const RBlueprint*, EntityCategoryHelper>>(gSConditionCategorySetType), &mCat, gpg::RRef{}
    );
    archive->WriteFloat(mVal);
  }

  STrigger::STrigger()
    : mName()
    , mConditions()
  {
    // the empty name and the condition vector armed on its two inline slots,
    // which is `fastvector_n<SCondition, 2>`'s own constructor.
  }

  STrigger::~STrigger()
  {
    DestroySTriggerState(this);
  }

  void STrigger::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    archive->ReadString(&mName);
    archive->Read(gpg::CachedLookup<gpg::fastvector<SCondition>>(gFastVectorSConditionType), &mConditions, gpg::RRef{});
  }

  void STrigger::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    archive->WriteString(const_cast<fa::string*>(&mName));
    archive->Write(
      gpg::CachedLookup<gpg::fastvector<SCondition>>(gFastVectorSConditionType), &mConditions, gpg::RRef{}
    );
  }
} // namespace moho

namespace moho
{
  struct SConditionSerializer : gpg::SerSaveLoadHelper<SCondition>
  {};
} // namespace moho

namespace
{
  moho::SConditionSerializer gSConditionSerializer;
} // namespace

namespace moho
{
  struct STriggerSerializer : gpg::SerSaveLoadHelper<STrigger>
  {};
} // namespace moho

namespace
{
  moho::STriggerSerializer gSTriggerSerializer;
} // namespace
