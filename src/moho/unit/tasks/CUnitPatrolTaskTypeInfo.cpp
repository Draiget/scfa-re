// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitPatrolTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/unit/tasks/CUnitPatrolTask.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/Listener.h"
#include "moho/task/CCommandTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
} // namespace

namespace moho
{
  /**
   * Constructs/preregisters the startup `CUnitPatrolTaskTypeInfo`
   * reflection lane.
   */
  gpg::RType* preregister_CUnitPatrolTaskTypeInfo()
  {
    static CUnitPatrolTaskTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CUnitPatrolTask), &sInstance);
    return &sInstance;
  }

  const char* CUnitPatrolTaskTypeInfo::GetName() const
  {
    return "CUnitPatrolTask";
  }

  void CUnitPatrolTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    static gpg::RType* sType = nullptr;
    if (!sType) {
      sType = gpg::LookupRType(typeid(CCommandTask));
    }
    gpg::AddBaseIfPresent(typeInfo, sType, 0x00);
  }

  void CUnitPatrolTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    static gpg::RType* sType = nullptr;
    if (!sType) {
      sType = gpg::LookupRType(typeid(Listener<ECommandEvent>));
    }
    gpg::AddBaseIfPresent(typeInfo, sType, gpg::BaseSubobjectOffset<CUnitPatrolTask, Listener<ECommandEvent>>());
  }

  void CUnitPatrolTaskTypeInfo::AddBase_Listener_EFormationdStatus(
    gpg::RType* const typeInfo
  )
  {
    static gpg::RType* sType = nullptr;
    if (!sType) {
      sType = gpg::LookupRType(typeid(Listener<EFormationdStatus>));
    }
    gpg::AddBaseIfPresent(typeInfo, sType, gpg::BaseSubobjectOffset<CUnitPatrolTask, Listener<EFormationdStatus>>());
  }

  void CUnitPatrolTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitPatrolTask);
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    AddBase_Listener_ECommandEvent(this);
    AddBase_Listener_EFormationdStatus(this);
    Finish();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CUnitPatrolTaskTypeInfo_fdce9d,
  moho::preregister_CUnitPatrolTaskTypeInfo
)
