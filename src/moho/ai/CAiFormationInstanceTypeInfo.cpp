// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiFormationInstanceTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiFormationInstance.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiFormationInstanceTypeInfo* AcquireCAiFormationInstanceTypeInfo()
  {
    static CAiFormationInstanceTypeInfo sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RRef MakeFormationInstanceRef(
    CAiFormationInstance* const object
  )
  {
    gpg::RRef out{};
    out = gpg::MakeRRef<moho::CAiFormationInstance>(object);
    return out;
  }

  /**
   * Registers `CFormationInstance` as one reflected base lane for
   * `CAiFormationInstance` at offset `+0x00`.
   */
  void AddCFormationInstanceBaseToCAiFormationInstanceType(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<CFormationInstance>(typeInfo);
  }

} // namespace

/**
 * Initializes RTTI base lanes and preregisters `CAiFormationInstance`
 * reflection ownership.
 */
CAiFormationInstanceTypeInfo::CAiFormationInstanceTypeInfo()
{
  gpg::PreRegisterRType(typeid(CAiFormationInstance), this);
}

CAiFormationInstanceTypeInfo::~CAiFormationInstanceTypeInfo() = default;

const char* CAiFormationInstanceTypeInfo::GetName() const
{
  return "CAiFormationInstance";
}

void CAiFormationInstanceTypeInfo::Init()
{
  size_ = sizeof(CAiFormationInstance);
  (void)InitializeAllocationCallbacks(this);

  gpg::RType::Init();
  AddCFormationInstanceBaseToCAiFormationInstanceType(this);
  Finish();
}

/**
 * Wires `newRef/ctorRef/delete/dtr` callback lanes for
 * `CAiFormationInstance` reflection ownership.
 */
gpg::RType* CAiFormationInstanceTypeInfo::InitializeAllocationCallbacks(
  gpg::RType* const typeInfo
)
{
  typeInfo->newRefFunc_ = &CAiFormationInstanceTypeInfo::NewRef;
  typeInfo->ctorRefFunc_ = &CAiFormationInstanceTypeInfo::CtrRef;
  typeInfo->deleteFunc_ = &CAiFormationInstanceTypeInfo::Delete;
  typeInfo->dtrFunc_ = &CAiFormationInstanceTypeInfo::Destruct;
  return typeInfo;
}

/**
 * `::operator new(0x330)` followed by the inlined `CAiFormationInstance` default constructor (the base
 * `CFormationInstance` state, the derived vtable and a null `mSim`), wrapped into a reflected reference.
 */
gpg::RRef CAiFormationInstanceTypeInfo::NewRef()
{
  auto* const object = new (std::nothrow) CAiFormationInstance();
  return MakeFormationInstanceRef(object);
}

/**
 * The placement form of `NewRef`: runs the same default constructor on
 * caller-provided storage.
 */
gpg::RRef CAiFormationInstanceTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const object = gpg::ConstructInStorage<CAiFormationInstance>(objectStorage);
  return MakeFormationInstanceRef(object);
}

void CAiFormationInstanceTypeInfo::Delete(
  void* const objectStorage
)
{
  delete static_cast<CAiFormationInstance*>(objectStorage);
}

void CAiFormationInstanceTypeInfo::Destruct(
  void* const objectStorage
)
{
  // `p->~T()` on a virtual destructor is a slot-0 dispatch with the free bit
  // clear, which is this whole function.
  static_cast<CAiFormationInstance*>(objectStorage)->~CAiFormationInstance();
}

/**
 * Constructs startup-owned `CAiFormationInstanceTypeInfo` storage and installs
 * process-exit cleanup.
 */
void moho::register_CAiFormationInstanceTypeInfo()
{
  (void)AcquireCAiFormationInstanceTypeInfo();
}

namespace
{
  struct CAiFormationInstanceTypeInfoBootstrap
  {
    CAiFormationInstanceTypeInfoBootstrap()
    {
      moho::register_CAiFormationInstanceTypeInfo();
    }
  };

  [[maybe_unused]] CAiFormationInstanceTypeInfoBootstrap gCAiFormationInstanceTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiFormationInstanceTypeInfo_0197ce,
  moho::register_CAiFormationInstanceTypeInfo
)
