// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitFormAndMoveTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/ai/EFormationdStatusTypeInfo.h"
#include "moho/ai/IAiNavigator.h"
#include "moho/misc/Listener.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"
#include "moho/unit/tasks/CUnitFormAndMoveTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitFormAndMoveTaskTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  void AddBaseField(
    gpg::RType* const typeInfo,
    gpg::RType* const baseType,
    const std::int32_t offset
  )
  {
    gpg::AddReflectedBaseType(typeInfo, baseType, offset);
  }

  [[nodiscard]] gpg::RRef MakeFormAndMoveTaskRef(
    moho::CUnitFormAndMoveTask* const task
  )
  {
    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitFormAndMoveTask>()};
  }

  /**
   * Assigns allocator and placement-constructor callback lanes to this type
   * descriptor.
   */
  void AssignCtorCallbacks(
    TypeInfo& typeInfo
  )
  {
    typeInfo.newRefFunc_ = &moho::CUnitFormAndMoveTaskTypeInfo::NewRef;
    typeInfo.ctorRefFunc_ = &moho::CUnitFormAndMoveTaskTypeInfo::CtrRef;
  }

  /**
   * Assigns delete and in-place-destruct callback lanes to this type
   * descriptor.
   */
  void AssignDtorCallbacks(
    TypeInfo& typeInfo
  )
  {
    typeInfo.deleteFunc_ = &moho::CUnitFormAndMoveTaskTypeInfo::Delete;
    typeInfo.dtrFunc_ = &moho::CUnitFormAndMoveTaskTypeInfo::Destruct;
  }

  /**
   * Assigns all lifecycle callback lanes (`NewRef`, `CtrRef`, `Delete`,
   * `Destruct`) on this type descriptor.
   */
  void AssignAllLifecycleCallbacks(
    TypeInfo& typeInfo
  )
  {
    AssignCtorCallbacks(typeInfo);
    AssignDtorCallbacks(typeInfo);
  }
} // namespace

namespace moho
{
  /**
   * Constructs one type-info owner and preregisters
   * `CUnitFormAndMoveTask` RTTI binding.
   */
  CUnitFormAndMoveTaskTypeInfo::CUnitFormAndMoveTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitFormAndMoveTask), this);
  }

  CUnitFormAndMoveTaskTypeInfo::~CUnitFormAndMoveTaskTypeInfo() = default;

  /**
   * Returns the reflected type-name literal for `CUnitFormAndMoveTask`.
   */
  const char* CUnitFormAndMoveTaskTypeInfo::GetName() const
  {
    return "CUnitFormAndMoveTask";
  }

  /**
   * Sets reflected size/callback lanes, registers reflected base slices, and
   * finalizes type-info initialization.
   */
  void CUnitFormAndMoveTaskTypeInfo::Init()
  {
    size_ = sizeof(CUnitFormAndMoveTask);
    AssignAllLifecycleCallbacks(*this);
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    AddBase_Listener_EAiNavigatorEvent(this);
    AddBase_Listener_EFormationdStatus(this);
    AddBase_Listener_ECommandEvent(this);
    Finish();
  }

  /**
   * Registers `CCommandTask` as the reflected primary base.
   */
  void CUnitFormAndMoveTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(typeInfo, gpg::RTypeOf<moho::CCommandTask>(), 0x00);
  }

  /**
   * Registers `Listener<EAiNavigatorEvent>` as reflected secondary base at
   * offset `0x34`.
   */
  void CUnitFormAndMoveTaskTypeInfo::AddBase_Listener_EAiNavigatorEvent(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(
      typeInfo,
      gpg::RTypeOf<moho::Listener<moho::EAiNavigatorEvent>>(),
      gpg::BaseSubobjectOffset<CUnitFormAndMoveTask, Listener<EAiNavigatorEvent>>()
    );
  }

  /**
   * Registers `Listener<EFormationdStatus>` as reflected secondary base at
   * offset `0x44`.
   */
  void CUnitFormAndMoveTaskTypeInfo::AddBase_Listener_EFormationdStatus(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(
      typeInfo,
      gpg::RTypeOf<moho::Listener<moho::EFormationdStatus>>(),
      gpg::BaseSubobjectOffset<CUnitFormAndMoveTask, Listener<EFormationdStatus>>()
    );
  }

  /**
   * Registers `Listener<ECommandEvent>` as reflected secondary base at
   * offset `0x54`.
   */
  void CUnitFormAndMoveTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    AddBaseField(
      typeInfo,
      gpg::RTypeOf<moho::Listener<moho::ECommandEvent>>(),
      gpg::BaseSubobjectOffset<CUnitFormAndMoveTask, Listener<ECommandEvent>>()
    );
  }

  /**
   * Allocates one `CUnitFormAndMoveTask` and returns a typed reflection ref.
   */
  gpg::RRef CUnitFormAndMoveTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitFormAndMoveTask();
    return MakeFormAndMoveTaskRef(task);
  }

  /**
   * Placement-constructs one `CUnitFormAndMoveTask` in caller storage and
   * returns a typed reflection ref.
   */
  gpg::RRef CUnitFormAndMoveTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitFormAndMoveTask>(objectStorage);
    return MakeFormAndMoveTaskRef(task);
  }

  /**
   * Deletes one heap-owned `CUnitFormAndMoveTask`.
   */
  void CUnitFormAndMoveTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitFormAndMoveTask*>(objectStorage);
  }

  /**
   * Runs in-place destructor for one `CUnitFormAndMoveTask` without
   * deallocating storage.
   */
  void CUnitFormAndMoveTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitFormAndMoveTask*>(objectStorage);
    if (!task) {
      return;
    }

    task->~CUnitFormAndMoveTask();
  }

  /**
   * Constructs the global type-info owner.
   */
  void register_CUnitFormAndMoveTaskTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitFormAndMoveTaskTypeInfo_13bafd,
  moho::register_CUnitFormAndMoveTaskTypeInfo
)
