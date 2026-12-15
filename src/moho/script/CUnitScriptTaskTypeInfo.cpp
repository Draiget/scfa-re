// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/script/CUnitScriptTaskTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/script/CUnitScriptTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  using TypeInfo = CUnitScriptTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RType* CachedCScriptObjectType()
  {
    return CScriptObject::StaticGetClass();
  }

  [[nodiscard]] gpg::RRef MakeCUnitScriptTaskRef(
    CUnitScriptTask* object
  )
  {
    gpg::RRef ref{};
    ref.mObj = object;
    ref.mType = gpg::RTypeOf<CUnitScriptTask>();
    return ref;
  }

  [[nodiscard]] gpg::RRef CreateCUnitScriptTaskRefOwned()
  {
    return MakeCUnitScriptTaskRef(new CUnitScriptTask());
  }

  void DeleteCUnitScriptTaskOwned(
    void* object
  )
  {
    delete static_cast<CUnitScriptTask*>(object);
  }

  [[nodiscard]] gpg::RRef ConstructCUnitScriptTaskRefInPlace(
    void* storage
  )
  {
    auto* const task = static_cast<CUnitScriptTask*>(storage);
    if (task) {
      new (task) CUnitScriptTask();
    }
    return MakeCUnitScriptTaskRef(task);
  }

  void DestroyCUnitScriptTaskInPlace(
    void* object
  )
  {
    auto* const task = static_cast<CUnitScriptTask*>(object);
    if (task) {
      task->~CUnitScriptTask();
    }
  }
} // namespace

namespace moho
{
  gpg::RType* register_CUnitScriptTaskTypeInfo()
  {
    TypeInfo& typeInfo = AcquireTypeInfo();
    gpg::PreRegisterRType(typeid(CUnitScriptTask), &typeInfo);
    return &typeInfo;
  }

  CUnitScriptTaskTypeInfo::~CUnitScriptTaskTypeInfo() = default;

  const char* CUnitScriptTaskTypeInfo::GetName() const
  {
    return "CUnitScriptTask";
  }

  void CUnitScriptTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitScriptTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CreateCUnitScriptTaskRefOwned,
      &ConstructCUnitScriptTaskRefInPlace,
      &DeleteCUnitScriptTaskOwned,
      &DestroyCUnitScriptTaskInPlace
    );

    gpg::RType::Init();
    version_ = 1;

    AddBase_CCommandTask(this);
    AddBase_CScriptObject(this);
    AddBase_Listener_ECommandEvent(this);

    Finish();
  }

  /**
   * Registers `CCommandTask` as the primary base at offset 0.
   */
  void CUnitScriptTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    AddBaseIfPresent(typeInfo, gpg::RTypeOf<CCommandTask>(), 0x00);
  }

  /**
   * Registers the `CScriptObject` sub-object base at +0x30.
   */
  void CUnitScriptTaskTypeInfo::AddBase_CScriptObject(
    gpg::RType* const typeInfo
  )
  {
    AddBaseIfPresent(typeInfo, CachedCScriptObjectType(), gpg::BaseSubobjectOffset<CUnitScriptTask, CScriptObject>());
  }

  /**
   * Registers the `Listener<ECommandEvent>` sub-object base at +0x64.
   */
  void CUnitScriptTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    AddBaseIfPresent(
      typeInfo,
      gpg::RTypeOf<Listener<ECommandEvent>>(),
      gpg::BaseSubobjectOffset<CUnitScriptTask, Listener<ECommandEvent>>()
    );
  }

  void register_CUnitScriptTaskTypeInfoStartup()
  {
    (void)register_CUnitScriptTaskTypeInfo();
  }
} // namespace moho

namespace
{
  struct CUnitScriptTaskTypeInfoBootstrap
  {
    CUnitScriptTaskTypeInfoBootstrap()
    {
      moho::register_CUnitScriptTaskTypeInfoStartup();
    }
  };

  CUnitScriptTaskTypeInfoBootstrap gCUnitScriptTaskTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitScriptTaskTypeInfo_31c747,
  moho::register_CUnitScriptTaskTypeInfo
)
