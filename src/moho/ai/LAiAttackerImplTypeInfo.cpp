// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/LAiAttackerImplTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/LAiAttackerImpl.h"
#include "moho/task/CTask.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] LAiAttackerImplTypeInfo* AcquireLAiAttackerImplTypeInfo()
  {
    static LAiAttackerImplTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Assigns all lifecycle callback slots (`NewRef`, `CtrRef`, `Delete`,
   * `Destruct`) on one `LAiAttackerImplTypeInfo` descriptor.
   */
  [[nodiscard]] moho::LAiAttackerImplTypeInfo* AssignLAiAttackerImplLifecycleCallbacks(
    moho::LAiAttackerImplTypeInfo* const typeInfo
  ) noexcept
  {
    typeInfo->newRefFunc_ = &moho::LAiAttackerImplTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &moho::LAiAttackerImplTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &moho::LAiAttackerImplTypeInfo::Delete;
    typeInfo->dtrFunc_ = &moho::LAiAttackerImplTypeInfo::Destruct;
    return typeInfo;
  }
} // namespace

/**
 * Preregisters `LAiAttackerImpl` RTTI so the reflection table resolves to the
 * helper.
 */
LAiAttackerImplTypeInfo::LAiAttackerImplTypeInfo()
{
  gpg::PreRegisterRType(typeid(LAiAttackerImpl), this);
}

LAiAttackerImplTypeInfo::~LAiAttackerImplTypeInfo() = default;

const char* LAiAttackerImplTypeInfo::GetName() const
{
  return "LAiAttackerImpl";
}

void LAiAttackerImplTypeInfo::Init()
{
  size_ = sizeof(LAiAttackerImpl);
  (void)AssignLAiAttackerImplLifecycleCallbacks(this);
  gpg::RType::Init();
  AddBase_CTask(this);
  Finish();
}

void __stdcall LAiAttackerImplTypeInfo::AddBase_CTask(
  gpg::RType* const typeInfo
)
{
  gpg::RType* const baseType = gpg::CachedLookup<CTask>(CTask::sType);

  gpg::AddReflectedBaseType(typeInfo, baseType);
}

/**
 * Allocates one `LAiAttackerImpl` with null owner lane and returns a typed
 * reflection reference.
 */
gpg::RRef LAiAttackerImplTypeInfo::NewRef()
{
  auto* const task = new (std::nothrow) LAiAttackerImpl(nullptr);
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::LAiAttackerImpl>(task);
  return out;
}

/**
 * Constructs one `LAiAttackerImpl` with null owner lane in caller-provided
 * storage and returns a typed reflection reference.
 */
gpg::RRef LAiAttackerImplTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const task = static_cast<LAiAttackerImpl*>(objectStorage);
  if (task) {
    new (task) LAiAttackerImpl(nullptr);
  }

  gpg::RRef out{};
  out = gpg::MakeRRef<moho::LAiAttackerImpl>(task);
  return out;
}

void LAiAttackerImplTypeInfo::Delete(
  void* const objectStorage
)
{
  delete static_cast<LAiAttackerImpl*>(objectStorage);
}

void LAiAttackerImplTypeInfo::Destruct(
  void* const objectStorage
)
{
  static_cast<LAiAttackerImpl*>(objectStorage)->~LAiAttackerImpl();
}

/**
 * Registers `LAiAttackerImpl` type-info object and installs process-exit
 * cleanup.
 */
void moho::register_LAiAttackerImplTypeInfo()
{
  (void)AcquireLAiAttackerImplTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_LAiAttackerImplTypeInfo_f0cee0,
  moho::register_LAiAttackerImplTypeInfo
)
