// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitMeleeAttackTargetTaskTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/ai/EAiAttackerEvent.h"
#include "moho/misc/Listener.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"
#include "moho/unit/tasks/CUnitMeleeAttackTargetTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

} // namespace

namespace moho
{
  /**
   * Preregisters `CUnitMeleeAttackTargetTask` RTTI into the reflection
   * lookup table.
   */
  CUnitMeleeAttackTargetTaskTypeInfo::CUnitMeleeAttackTargetTaskTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitMeleeAttackTargetTask), this);
  }

  /**
   * Constructs the static descriptor in place on first call and returns it.
   */
  gpg::RType* preregister_CUnitMeleeAttackTargetTaskTypeInfo()
  {
    static moho::CUnitMeleeAttackTargetTaskTypeInfo sInstance;
    return &sInstance;
  }

  CUnitMeleeAttackTargetTaskTypeInfo::~CUnitMeleeAttackTargetTaskTypeInfo() = default;

  /**
   * Returns the reflected type name literal for
   * `CUnitMeleeAttackTargetTask`.
   */
  const char* CUnitMeleeAttackTargetTaskTypeInfo::GetName() const
  {
    return "CUnitMeleeAttackTargetTask";
  }

  /**
   * Sets reflected size (0x90), wires allocator callbacks, registers base
   * lanes, then finalizes reflection metadata.
   */
  void CUnitMeleeAttackTargetTaskTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(
      sizeof(moho::CUnitMeleeAttackTargetTask) == 0x90, "moho::CUnitMeleeAttackTargetTask is 0x90 bytes on x86"
    );
    size_ = sizeof(moho::CUnitMeleeAttackTargetTask);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitMeleeAttackTargetTaskTypeInfo::NewRef,
      &CUnitMeleeAttackTargetTaskTypeInfo::CtrRef,
      &CUnitMeleeAttackTargetTaskTypeInfo::Delete,
      &CUnitMeleeAttackTargetTaskTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    AddBase_Listener_EAiAttackerEvent(this);
    AddBase_Listener_ECommandEvent(this);
    Finish();
  }

  /**
   * Registers `CCommandTask` as the primary reflection base.
   */
  void CUnitMeleeAttackTargetTaskTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  /**
   * Registers `Listener<EAiAttackerEvent>` as a secondary base at offset
   * `0x34`.
   */
  void CUnitMeleeAttackTargetTaskTypeInfo::AddBase_Listener_EAiAttackerEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::Listener<moho::EAiAttackerEvent>>(
      typeInfo, gpg::BaseSubobjectOffset<CUnitMeleeAttackTargetTask, Listener<EAiAttackerEvent>>()
    );
  }

  /**
   * Registers `Listener<ECommandEvent>` as a secondary base at offset
   * `0x44`.
   */
  void CUnitMeleeAttackTargetTaskTypeInfo::AddBase_Listener_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::Listener<moho::ECommandEvent>>(
      typeInfo, gpg::BaseSubobjectOffset<CUnitMeleeAttackTargetTask, Listener<ECommandEvent>>()
    );
  }

  /**
   * Allocates one `CUnitMeleeAttackTargetTask` and returns a typed reflection
   * ref.
   */
  gpg::RRef CUnitMeleeAttackTargetTaskTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitMeleeAttackTargetTask();
    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitMeleeAttackTargetTask>()};
  }

  /**
   * Placement-constructs one `CUnitMeleeAttackTargetTask` in caller-provided
   * storage and returns typed reflection ref.
   */
  gpg::RRef CUnitMeleeAttackTargetTaskTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitMeleeAttackTargetTask>(objectStorage);
    return gpg::RRef{task, gpg::RTypeOf<moho::CUnitMeleeAttackTargetTask>()};
  }

  /**
   * Deletes one heap-owned `CUnitMeleeAttackTargetTask`.
   */
  void CUnitMeleeAttackTargetTaskTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitMeleeAttackTargetTask*>(objectStorage);
  }

  /**
   * Runs in-place destructor for one `CUnitMeleeAttackTargetTask` without
   * deallocating storage.
   */
  void CUnitMeleeAttackTargetTaskTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    auto* const task = static_cast<CUnitMeleeAttackTargetTask*>(objectStorage);
    task->~CUnitMeleeAttackTargetTask();
  }
} // namespace moho

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CUnitMeleeAttackTargetTaskTypeInfo_615270,
  moho::preregister_CUnitMeleeAttackTargetTaskTypeInfo
)
