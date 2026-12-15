// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitUpgradeTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitUpgradeTask.h"

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitUpgradeTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitUpgradeTaskRef(
    moho::CUnitUpgradeTask* const task
  )
  {
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CUnitUpgradeTask>(task);
    return ref;
  }
} // namespace

namespace moho
{
  CUnitUpgradeTaskTypeInfo::CUnitUpgradeTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitUpgradeTask), this);
  }

  CUnitUpgradeTaskTypeInfo::~CUnitUpgradeTaskTypeInfo() = default;

  const char* CUnitUpgradeTaskTypeInfo::GetName() const
  {
    return "CUnitUpgradeTask";
  }

  void CUnitUpgradeTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitUpgradeTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitUpgradeTaskTypeInfo::NewRef,
      &CUnitUpgradeTaskTypeInfo::CtrRef,
      &CUnitUpgradeTaskTypeInfo::Delete,
      &CUnitUpgradeTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitUpgradeTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitUpgradeTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitUpgradeTask();
    return MakeCUnitUpgradeTaskRef(task);
  }

  gpg::RRef CUnitUpgradeTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitUpgradeTask>(objectStorage);
    return MakeCUnitUpgradeTaskRef(task);
  }

  void CUnitUpgradeTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitUpgradeTask*>(objectStorage);
  }

  void CUnitUpgradeTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitUpgradeTask*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitUpgradeTask();
  }

  void register_CUnitUpgradeTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitUpgradeTaskTypeInfo_cbc000,
  moho::register_CUnitUpgradeTaskTypeInfo
)
