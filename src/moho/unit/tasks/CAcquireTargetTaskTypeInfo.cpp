// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CAcquireTargetTaskTypeInfo.h"
#include "moho/core/PartSlab.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/unit/tasks/CAcquireTargetTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CAcquireTargetTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  /**
   * Runs the in-place default construction path for one
   * `CAcquireTargetTask` instance used by type-info `NewRef`/`CtrRef`.
   */
  [[nodiscard]] moho::CAcquireTargetTask* ConstructAcquireTargetTaskInPlace(
    void* const objectStorage
  )
  {
    if (objectStorage == nullptr) {
      return nullptr;
    }

    return ::new (objectStorage) moho::CAcquireTargetTask(nullptr, nullptr);
  }

  /**
   * Assigns all lifecycle callback slots (`NewRef`, `CtrRef`, `Delete`,
   * `Destruct`) on one `CAcquireTargetTaskTypeInfo` descriptor.
   */
  [[nodiscard]] moho::CAcquireTargetTaskTypeInfo* AssignAcquireTargetTaskLifecycleCallbacks(
    moho::CAcquireTargetTaskTypeInfo* const typeInfo
  ) noexcept
  {
    typeInfo->newRefFunc_ = &moho::CAcquireTargetTaskTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &moho::CAcquireTargetTaskTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &moho::CAcquireTargetTaskTypeInfo::Delete;
    typeInfo->dtrFunc_ = &moho::CAcquireTargetTaskTypeInfo::Destruct;
    return typeInfo;
  }
} // namespace

namespace moho
{
  CAcquireTargetTaskTypeInfo::CAcquireTargetTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CAcquireTargetTask), this);
  }

  CAcquireTargetTaskTypeInfo::~CAcquireTargetTaskTypeInfo() = default;

  const char* CAcquireTargetTaskTypeInfo::GetName() const
  {
    return "CAcquireTargetTask";
  }

  void CAcquireTargetTaskTypeInfo::Init()
  {
    size_ = sizeof(CAcquireTargetTask);
    (void)AssignAcquireTargetTaskLifecycleCallbacks(this);
    gpg::RType::Init();
    AddBase_CTask(this);
    AddBase_ManyToOneListener_EProjectileImpactEvent(this);
    AddBase_ManyToOneListener_ECollisionBeamEvent(this);
    Finish();
  }

  void CAcquireTargetTaskTypeInfo::AddBase_CTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = CTask::sType;
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(CTask));
      CTask::sType = baseType;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }

  void CAcquireTargetTaskTypeInfo::AddBase_ManyToOneListener_EProjectileImpactEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = ManyToOneListener_EProjectileImpactEvent::sType;
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(ManyToOneListener_EProjectileImpactEvent));
      ManyToOneListener_EProjectileImpactEvent::sType = baseType;
    }

    gpg::AddReflectedBaseType(
      typeInfo, baseType, gpg::BaseSubobjectOffset<CAcquireTargetTask, ManyToOneListener_EProjectileImpactEvent>()
    );
  }

  void CAcquireTargetTaskTypeInfo::AddBase_ManyToOneListener_ECollisionBeamEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = ManyToOneListener_ECollisionBeamEvent::sType;
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(ManyToOneListener_ECollisionBeamEvent));
      ManyToOneListener_ECollisionBeamEvent::sType = baseType;
    }

    gpg::AddReflectedBaseType(
      typeInfo, baseType, gpg::BaseSubobjectOffset<CAcquireTargetTask, ManyToOneListener_ECollisionBeamEvent>()
    );
  }

  gpg::RRef CAcquireTargetTaskTypeInfo::NewRef()
  {
    void* const storage = SCFA_PART_SLAB_RAW_NEW(CAcquireTargetTask, std::nothrow);
    auto* const task = ConstructAcquireTargetTaskInPlace(storage);
    return gpg::RRef{task, gpg::LookupRType(typeid(CAcquireTargetTask))};
  }

  gpg::RRef CAcquireTargetTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = ConstructAcquireTargetTaskInPlace(objectStorage);
    return gpg::RRef{task, gpg::LookupRType(typeid(CAcquireTargetTask))};
  }

  void CAcquireTargetTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CAcquireTargetTask*>(objectStorage);
  }

  void CAcquireTargetTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CAcquireTargetTask*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CAcquireTargetTask();
  }

  void register_CAcquireTargetTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAcquireTargetTaskTypeInfo_304df2,
  moho::register_CAcquireTargetTaskTypeInfo
)
