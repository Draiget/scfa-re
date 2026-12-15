// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitMoveTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/ai/EFormationdStatusTypeInfo.h"
#include "moho/ai/IAiNavigator.h"
#include "moho/misc/Listener.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"
#include "moho/unit/tasks/CUnitMoveTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

  void AddBaseField(
    gpg::RType* const typeInfo,
    gpg::RType* const baseType,
    const int offset
  )
  {
    gpg::AddReflectedBaseType(typeInfo, baseType, offset);
  }

  void Delete_CUnitMoveTask(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CUnitMoveTask*>(objectStorage);
  }

  void Destruct_CUnitMoveTask(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<moho::CUnitMoveTask*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitMoveTask();
  }
} // namespace

namespace moho
{
  /**
   * Constructs/preregisters the startup `CUnitMoveTaskTypeInfo`
   * reflection lane.
   */
  gpg::RType* preregister_CUnitMoveTaskTypeInfo()
  {
    static CUnitMoveTaskTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CUnitMoveTask), &sInstance);
    return &sInstance;
  }

  const char* CUnitMoveTaskTypeInfo::GetName() const
  {
    return "CUnitMoveTask";
  }

  /**
   * Sets move-task reflected size/callback lanes, registers reflected base
   * slices, and finalizes type-info initialization.
   */
  void CUnitMoveTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitMoveTask);
    AssignAllLifecycleCallbacks(*this);
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    AddBase_Listener_EAiNavigatorEvent(this);
    AddBase_Listener_EFormationdStatus(this);
    AddBase_Listener_ECommandEvent(this);
    Finish();
  }

  /**
   * Assigns all lifecycle callbacks (`NewRef`, `CtrRef`, delete, destruct)
   * onto one move-task type descriptor.
   */
  void CUnitMoveTaskTypeInfo::AssignAllLifecycleCallbacks(
    CUnitMoveTaskTypeInfo& typeInfo
  )
  {
    AssignCtorCallbacks(typeInfo);
    AssignDtorCallbacks(typeInfo);
  }

  /**
   * Assigns constructor-lane callbacks (`NewRef`, `CtrRef`) to one move-task
   * type descriptor.
   */
  void CUnitMoveTaskTypeInfo::AssignCtorCallbacks(
    CUnitMoveTaskTypeInfo& typeInfo
  )
  {
    typeInfo.newRefFunc_ = &CUnitMoveTaskTypeInfo::NewRef;
    typeInfo.ctorRefFunc_ = &CUnitMoveTaskTypeInfo::CtrRef;
  }

  /**
   * Assigns destructor-lane callbacks (delete + in-place destruct) to one
   * move-task type descriptor.
   */
  void CUnitMoveTaskTypeInfo::AssignDtorCallbacks(
    CUnitMoveTaskTypeInfo& typeInfo
  )
  {
    typeInfo.deleteFunc_ = &Delete_CUnitMoveTask;
    typeInfo.dtrFunc_ = &Destruct_CUnitMoveTask;
  }

  /**
   * Registers `CCommandTask` as the primary base at offset 0.
   */
  void CUnitMoveTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(typeInfo, gpg::RTypeOf<moho::CCommandTask>(), 0);
  }

  /**
   * Registers the `Listener<EAiNavigatorEvent>` sub-object base at +0x34.
   */
  void CUnitMoveTaskTypeInfo::AddBase_Listener_EAiNavigatorEvent(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(
      typeInfo,
      gpg::RTypeOf<moho::Listener<moho::EAiNavigatorEvent>>(),
      gpg::BaseSubobjectOffset<CUnitMoveTask, Listener<EAiNavigatorEvent>>()
    );
  }

  /**
   * Registers the `Listener<EFormationdStatus>` sub-object base at +0x44.
   */
  void CUnitMoveTaskTypeInfo::AddBase_Listener_EFormationdStatus(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(
      typeInfo,
      gpg::RTypeOf<moho::Listener<moho::EFormationdStatus>>(),
      gpg::BaseSubobjectOffset<CUnitMoveTask, Listener<EFormationdStatus>>()
    );
  }

  /**
   * Registers the `Listener<ECommandEvent>` sub-object base at +0x54.
   */
  void CUnitMoveTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(
      typeInfo,
      gpg::RTypeOf<moho::Listener<moho::ECommandEvent>>(),
      gpg::BaseSubobjectOffset<CUnitMoveTask, Listener<ECommandEvent>>()
    );
  }

  /**
   * Allocates one `CUnitMoveTask` and returns a typed reflection ref.
   */
  gpg::RRef CUnitMoveTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitMoveTask();
    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitMoveTask>()};
  }

  /**
   * Placement-constructs one `CUnitMoveTask` in caller storage and returns
   * a typed reflection ref.
   */
  gpg::RRef CUnitMoveTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitMoveTask>(objectStorage);

    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitMoveTask>()};
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CUnitMoveTaskTypeInfo_86327d,
  moho::preregister_CUnitMoveTaskTypeInfo
)
