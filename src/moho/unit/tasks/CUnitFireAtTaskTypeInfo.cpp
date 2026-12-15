// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitFireAtTaskTypeInfo.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <typeinfo>

#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitFireAtTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitFireAtTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeCUnitFireAtTaskRef(
    moho::CUnitFireAtTask* const object
  )
  {
    return gpg::RRef{object, gpg::RTypeOf<moho::CUnitFireAtTask>()};
  }
} // namespace

namespace moho
{
  CUnitFireAtTaskTypeInfo::CUnitFireAtTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(moho::CUnitFireAtTask), this);
  }

  CUnitFireAtTaskTypeInfo::~CUnitFireAtTaskTypeInfo() = default;

  const char* CUnitFireAtTaskTypeInfo::GetName() const
  {
    return "CUnitFireAtTask";
  }

  void CUnitFireAtTaskTypeInfo::Init()
  {
    size_ = sizeof(moho::CUnitFireAtTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitFireAtTaskTypeInfo::NewRef,
      &CUnitFireAtTaskTypeInfo::CtrRef,
      &CUnitFireAtTaskTypeInfo::Delete,
      &CUnitFireAtTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitFireAtTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitFireAtTaskTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) moho::CUnitFireAtTask();
    return MakeCUnitFireAtTaskRef(object);
  }

  /**
   * Placement-constructs one fire-at-task runtime lane in caller storage and
   * returns typed reflection reference.
   */
  gpg::RRef CUnitFireAtTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CUnitFireAtTask>(objectStorage);
    return MakeCUnitFireAtTaskRef(object);
  }

  void CUnitFireAtTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitFireAtTask*>(objectStorage);
  }

  void CUnitFireAtTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CUnitFireAtTask*>(objectStorage);
    if (!object) {
      return;
    }

    std::destroy_at(object);
  }

  void register_CUnitFireAtTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitFireAtTaskTypeInfo_3917a7,
  moho::register_CUnitFireAtTaskTypeInfo
)
