// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiSteeringImplTypeInfo.h"
#include "gpg/core/reflection/Reflection.h"

#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiSteeringImpl.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiSteeringImplTypeInfo* AcquireCAiSteeringImplTypeInfo()
  {
    static CAiSteeringImplTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Allocates one `CAiSteeringImpl`, runs constructor initialization, and
   * returns a typed reflection reference.
   */
  [[nodiscard]] gpg::RRef CreateAiSteeringImplRefOwned()
  {
    return gpg::MakeTypedRef(new CAiSteeringImpl(), gpg::CachedLookup<CAiSteeringImpl>(CAiSteeringImpl::sType));
  }

  void DeleteAiSteeringImplOwned(
    void* object
  )
  {
    delete static_cast<CAiSteeringImpl*>(object);
  }

  void DestroyAiSteeringImplInPlace(
    void* object
  )
  {
    auto* const steering = static_cast<CAiSteeringImpl*>(object);
    if (steering) {
      steering->~CAiSteeringImpl();
    }
  }

  /**
   * Assigns all lifecycle callback slots (`NewRef`, `CtrRef`, `Delete`,
   * `Destruct`) on one `CAiSteeringImplTypeInfo` descriptor.
   */
  [[nodiscard]] CAiSteeringImplTypeInfo* AssignCAiSteeringImplLifecycleCallbacks(
    CAiSteeringImplTypeInfo* const typeInfo
  ) noexcept
  {
    typeInfo->newRefFunc_ = &CreateAiSteeringImplRefOwned;
    typeInfo->ctorRefFunc_ = &CAiSteeringImplTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &DeleteAiSteeringImplOwned;
    typeInfo->dtrFunc_ = &DestroyAiSteeringImplInPlace;
    return typeInfo;
  }

  struct CAiSteeringImplTypeInfoBootstrap
  {
    CAiSteeringImplTypeInfoBootstrap()
    {
      (void)moho::register_CAiSteeringImplTypeInfo();
    }
  };

  [[maybe_unused]] CAiSteeringImplTypeInfoBootstrap gCAiSteeringImplTypeInfoBootstrap;
} // namespace

CAiSteeringImplTypeInfo::~CAiSteeringImplTypeInfo() = default;

/**
 * Preregisters `CAiSteeringImpl` RTTI so lookup resolves to this type helper.
 */
CAiSteeringImplTypeInfo::CAiSteeringImplTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CAiSteeringImpl), this);
}

const char* CAiSteeringImplTypeInfo::GetName() const
{
  return "CAiSteeringImpl";
}

void CAiSteeringImplTypeInfo::AddBase_IAiSteering(
  gpg::RType* const typeInfo
)
{
  gpg::AddBaseIfPresent(typeInfo, gpg::RTypeOf<IAiSteering>(), 0);
}

/**
 * Offset 4: CTask is the second base, after IAiSteering at 0.
 */
void CAiSteeringImplTypeInfo::AddBase_CTask(
  gpg::RType* const typeInfo
)
{
  gpg::AddBaseIfPresent(typeInfo, gpg::RTypeOf<CTask>(), gpg::BaseSubobjectOffset<CAiSteeringImpl, CTask>());
}

void CAiSteeringImplTypeInfo::Init()
{
  size_ = sizeof(CAiSteeringImpl);
  (void)AssignCAiSteeringImplLifecycleCallbacks(this);
  gpg::RType::Init();
  AddBase_IAiSteering(this);
  AddBase_CTask(this);
  Finish();
}

/**
 * Placement-constructs one `CAiSteeringImpl` in caller storage and returns a
 * typed reflection reference.
 */
gpg::RRef CAiSteeringImplTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const steering = gpg::ConstructInStorage<CAiSteeringImpl>(objectStorage);
  return gpg::MakeTypedRef(steering, gpg::CachedLookup<CAiSteeringImpl>(CAiSteeringImpl::sType));
}

/**
 * Constructs startup-owned `CAiSteeringImplTypeInfo` storage and installs
 * process-exit cleanup.
 */
void moho::register_CAiSteeringImplTypeInfo()
{
  CAiSteeringImplTypeInfo* const typeInfo = AcquireCAiSteeringImplTypeInfo();
  CAiSteeringImpl::sType = typeInfo;
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiSteeringImplTypeInfo_8b6b3f,
  moho::register_CAiSteeringImplTypeInfo
)
