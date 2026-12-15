// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitCarrierLandTypeInfo.h"

#include <cstddef>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "moho/ai/IAiTransport.h"
#include "moho/entity/Entity.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/CUnitMotion.h"
#include "moho/unit/core/Unit.h"
#include "moho/unit/tasks/CUnitCarrierLand.h"
#include "moho/math/Vector3.h"

#include <limits>

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "moho/sim/SimSharedField.h"

namespace
{
  using TypeInfo = moho::CUnitCarrierLandTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitCarrierLandRef(
    moho::CUnitCarrierLand* const object
  )
  {
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitCarrierLand>(object);
    return ref;
  }
} // namespace

namespace moho
{
  CUnitCarrierLandTypeInfo::CUnitCarrierLandTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitCarrierLand), this);
  }

  CUnitCarrierLandTypeInfo::~CUnitCarrierLandTypeInfo() = default;

  const char* CUnitCarrierLandTypeInfo::GetName() const
  {
    return "CUnitCarrierLand";
  }

  void CUnitCarrierLandTypeInfo::Init()
  {
    size_ = sizeof(CUnitCarrierLand);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitCarrierLandTypeInfo::NewRef,
      &CUnitCarrierLandTypeInfo::CtrRef,
      &CUnitCarrierLandTypeInfo::Delete,
      &CUnitCarrierLandTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitCarrierLandTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitCarrierLandTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) moho::CUnitCarrierLand();
    return MakeCUnitCarrierLandRef(object);
  }

  /**
   * Placement-constructs one carrier-land task runtime lane in caller storage
   * and returns typed reflection reference.
   */
  gpg::RRef CUnitCarrierLandTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CUnitCarrierLand>(objectStorage);
    return MakeCUnitCarrierLandRef(object);
  }

  void CUnitCarrierLandTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitCarrierLand*>(objectStorage);
  }

  void CUnitCarrierLandTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CUnitCarrierLand*>(objectStorage);
    if (!object) {
      return;
    }

    object->~CUnitCarrierLand();
  }

  /**
   * Deserializes base command-task state, target transport weak pointer, and
   * carrier-landing reservation payload lanes.
   */
  void CUnitCarrierLand::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    const gpg::RRef ownerRef{};
    archive->Read(gpg::RTypeOf<moho::CCommandTask>(), static_cast<CCommandTask*>(this), ownerRef);
    archive->Read(gpg::RTypeOf<moho::WeakPtr<moho::Unit>>(), &mTargetCarrier, ownerRef);
    archive->ReadBool(&mHasLoadedIntoCarrier);
    archive->ReadInt(&mReservationResult);
    archive->ReadFloat(&mCarrierHeight);
    archive->Read(gpg::RTypeOf<moho::math::Vector3f>(), &mCarrierAttachPos, ownerRef);
    archive->Read(gpg::RTypeOf<moho::math::Vector3f>(), &mCarrierAttachDir, ownerRef);
    archive->Read(gpg::RTypeOf<moho::math::Vector3f>(), &mCarrierApproachPos, ownerRef);
  }

  /**
   * Serializes base command-task state, target transport weak pointer, and
   * carrier-landing reservation payload lanes.
   */
  void CUnitCarrierLand::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    const gpg::RRef ownerRef{};
    archive->Write(gpg::RTypeOf<moho::CCommandTask>(), static_cast<const CCommandTask*>(this), ownerRef);
    archive->Write(gpg::RTypeOf<moho::WeakPtr<moho::Unit>>(), &mTargetCarrier, ownerRef);
    archive->WriteBool(mHasLoadedIntoCarrier);
    archive->WriteInt(mReservationResult);
    archive->WriteFloat(mCarrierHeight);
    archive->Write(gpg::RTypeOf<moho::math::Vector3f>(), &mCarrierAttachPos, ownerRef);
    archive->Write(gpg::RTypeOf<moho::math::Vector3f>(), &mCarrierAttachDir, ownerRef);
    archive->Write(gpg::RTypeOf<moho::math::Vector3f>(), &mCarrierApproachPos, ownerRef);
  }

  /**
   * Aborts an in-progress carrier landing: clears the unit's carrier motion event and the carrier-landing state bit,
   * releases the focus-entity weak link, and — unless the unit already loaded.
   */
  CUnitCarrierLand::~CUnitCarrierLand()
  {
    Unit* const unit = mUnit;

    if (CUnitMotion* const motion = unit->UnitMotion) {
      motion->mCarrierEvent = static_cast<EUnitMotionCarrierEvent>(0);
    }
    SIM_SharedWrite(unit->mUnitVarDat.mUnitStates, unit->mUnitVarDat.mUnitStates & ~static_cast<std::uint64_t>(0x100u));

    // Release the focus-entity weak link this carrier-land task established.
    unit->FocusEntityRef.UnlinkFromOwnerChain();
    unit->NeedSyncGameData = true;

    if (!mHasLoadedIntoCarrier) {
      if (CUnitMotion* const motion = unit->UnitMotion) {
        motion->mHeight = gpg::pInf;
        motion->mLayer = LAYER_Air;
      }
      if (Unit* const targetCarrier = mTargetCarrier.GetObjectPtr()) {
        if (!targetCarrier->IsDead() && targetCarrier->AiTransport != nullptr) {
          targetCarrier->AiTransport->TransportClearReservation(unit);
        }
      }
    }

    *mDispatchResult = static_cast<EAiResult>(2 - static_cast<int>(mHasLoadedIntoCarrier));

    mTargetCarrier.UnlinkFromOwnerChain();
  }

  void register_CUnitCarrierLandTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

namespace
{

} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCarrierLandTypeInfo_f5d39f,
  moho::register_CUnitCarrierLandTypeInfo
)

namespace moho
{
  struct CUnitCarrierLandSerializer : gpg::SerSaveLoadHelper<CUnitCarrierLand>
  {};
} // namespace moho

namespace
{
  moho::CUnitCarrierLandSerializer gCUnitCarrierLandSerializer;
} // namespace
