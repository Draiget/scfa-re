// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CArmyImplTypeInfo.h"

#include <new>
#include <type_traits>
#include <typeinfo>

#include "moho/sim/CArmyImpl.h"
#include "moho/sim/SimArmy.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] gpg::RRef MakeCArmyImplRef(
    moho::CArmyImpl* const object
  )
  {
    return gpg::MakeRRef(object);
  }

  moho::CArmyImplTypeInfo gCArmyImplTypeInfo;
} // namespace

namespace moho
{
  CArmyImplTypeInfo::CArmyImplTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CArmyImpl), this);
  }

  CArmyImplTypeInfo::~CArmyImplTypeInfo() = default;

  const char* CArmyImplTypeInfo::GetName() const
  {
    return "CArmyImpl";
  }

  void CArmyImplTypeInfo::Init()
  {
    size_ = sizeof(CArmyImpl);
    AssignFactoryCallbacks(this);
    gpg::RType::Init();
    AddBase_SimArmy(this);
    Finish();
  }

  CArmyImplTypeInfo* CArmyImplTypeInfo::AssignFactoryCallbacks(
    CArmyImplTypeInfo* const typeInfo
  )
  {
    typeInfo->newRefFunc_ = &CArmyImplTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &CArmyImplTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &CArmyImplTypeInfo::Delete;
    typeInfo->dtrFunc_ = &CArmyImplTypeInfo::Destruct;
    return typeInfo;
  }

  /**
   * Allocates and default-constructs a reflected army object.
   */
  gpg::RRef CArmyImplTypeInfo::NewRef()
  {
    return MakeCArmyImplRef(new CArmyImpl());
  }

  /**
   * Default-constructs an army in caller-owned storage when present.
   */
  gpg::RRef CArmyImplTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    return MakeCArmyImplRef(objectStorage ? new (objectStorage) CArmyImpl() : nullptr);
  }

  /**
   * Deletes a reflected army through its virtual destructor.
   */
  void CArmyImplTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CArmyImpl*>(objectStorage);
  }

  /**
   * Runs the virtual army destructor without freeing its storage.
   */
  void CArmyImplTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    static_cast<CArmyImpl*>(objectStorage)->~CArmyImpl();
  }

  void CArmyImplTypeInfo::AddBase_SimArmy(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<SimArmy>(typeInfo);
  }

  /**
   * Forces CArmyImpl RTTI preregistration bootstrap.
   */
  void register_CArmyImplTypeInfo()
  {
    (void)gCArmyImplTypeInfo;
  }
} // namespace moho

namespace
{
  struct CArmyImplTypeInfoBootstrap
  {
    CArmyImplTypeInfoBootstrap()
    {
      moho::register_CArmyImplTypeInfo();
    }
  };

  CArmyImplTypeInfoBootstrap gCArmyImplTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CArmyImplTypeInfo_02f242,
  moho::register_CArmyImplTypeInfo
)
