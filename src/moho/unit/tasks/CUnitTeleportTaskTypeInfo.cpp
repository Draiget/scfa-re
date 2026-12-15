// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitTeleportTaskTypeInfo.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitCallTeleport.h"
#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitTeleportTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitTeleportTaskRef(
    moho::CUnitTeleportTask* const object
  )
  {
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitTeleportTask>(object);
    return ref;
  }
} // namespace

namespace moho
{
  CUnitTeleportTaskTypeInfo::CUnitTeleportTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(moho::CUnitTeleportTask), this);
  }

  CUnitTeleportTaskTypeInfo::~CUnitTeleportTaskTypeInfo() = default;

  const char* CUnitTeleportTaskTypeInfo::GetName() const
  {
    return "CUnitTeleportTask";
  }

  void CUnitTeleportTaskTypeInfo::Init()
  {
    size_ = sizeof(moho::CUnitTeleportTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitTeleportTaskTypeInfo::NewRef,
      &CUnitTeleportTaskTypeInfo::CtrRef,
      &CUnitTeleportTaskTypeInfo::Delete,
      &CUnitTeleportTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitTeleportTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitTeleportTaskTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) moho::CUnitTeleportTask();
    return MakeCUnitTeleportTaskRef(object);
  }

  /**
   * Placement-constructs one teleport-task runtime lane in caller storage and
   * returns typed reflection reference.
   */
  gpg::RRef CUnitTeleportTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CUnitTeleportTask>(objectStorage);
    return MakeCUnitTeleportTaskRef(object);
  }

  void CUnitTeleportTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitTeleportTask*>(objectStorage);
  }

  void CUnitTeleportTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CUnitTeleportTask*>(objectStorage);
    if (!object) {
      return;
    }

    std::destroy_at(object);
  }

  void register_CUnitTeleportTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitTeleportTaskTypeInfo_1b405b,
  moho::register_CUnitTeleportTaskTypeInfo
)
