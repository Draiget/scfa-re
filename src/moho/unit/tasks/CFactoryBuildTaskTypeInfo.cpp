// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CFactoryBuildTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/unit/tasks/CFactoryBuildTask.h"

#include "gpg/core/reflection/Reflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  /**
   * Deletes one heap-owned `CFactoryBuildTask` instance.
   */
  void DeleteCFactoryBuildTaskOwned(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CFactoryBuildTask*>(objectStorage);
  }

  /**
   * Executes one in-place `CFactoryBuildTask` destructor lane.
   */
  void DestroyCFactoryBuildTaskInPlace(
    void* const objectStorage
  )
  {
    gpg::DestructInStorage<moho::CFactoryBuildTask>(objectStorage);
  }

  /**
   * Registers `CCommandTask` as the zero-offset reflected base, looking its type up once into
   * `CCommandTask::sType`. `Init` is its only caller.
   */
  void AddBaseCCommandTask(
    gpg::RType* const typeInfo
  )
  {
    if (moho::CCommandTask::sType == nullptr) {
      moho::CCommandTask::sType = gpg::LookupRType(typeid(moho::CCommandTask));
    }

    gpg::RType* const baseType = moho::CCommandTask::sType;
    typeInfo->AddBase(gpg::RField{baseType->GetName(), baseType, 0, 0, nullptr});
  }
} // namespace

namespace moho
{
  /**
   * Constructs/preregisters the startup `CFactoryBuildTaskTypeInfo`
   * reflection lane.
   */
  gpg::RType* preregister_CFactoryBuildTaskTypeInfo()
  {
    static CFactoryBuildTaskTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CFactoryBuildTask), &sInstance);
    return &sInstance;
  }

  const char* CFactoryBuildTaskTypeInfo::GetName() const
  {
    return "CFactoryBuildTask";
  }

  /**
   * Size and lifecycle callbacks, base init, the `CCommandTask` base, then `Finish`. Without the base, saving a
   * factory's build task failed `isDer` (it is written through `CTask*`).
   */
  void CFactoryBuildTaskTypeInfo::Init()
  {
    size_ = sizeof(CFactoryBuildTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CFactoryBuildTaskTypeInfo::NewRef,
      &CFactoryBuildTaskTypeInfo::CtrRef,
      &DeleteCFactoryBuildTaskOwned,
      &DestroyCFactoryBuildTaskInPlace
    );
    gpg::RType::Init();
    AddBaseCCommandTask(this);
    Finish();
  }

  /**
   * Allocates one `CFactoryBuildTask` and returns a typed reflection ref.
   */
  gpg::RRef CFactoryBuildTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CFactoryBuildTask();
    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CFactoryBuildTask>(task);
    return ref;
  }

  /**
   * Placement-constructs one `CFactoryBuildTask` in caller storage and
   * returns a typed reflection ref.
   */
  gpg::RRef CFactoryBuildTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CFactoryBuildTask>(objectStorage);

    gpg::RRef ref{};
    ref = gpg::MakeRRef<moho::CFactoryBuildTask>(task);
    return ref;
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CFactoryBuildTaskTypeInfo_c07ac7,
  moho::preregister_CFactoryBuildTaskTypeInfo
)
