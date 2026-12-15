// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/CDecalHandleTypeInfo.h"

#include <new>

#include "gpg/core/reflection/StaticInitPhase.h"

#include "moho/render/CDecalHandle.h"
#include "moho/script/CScriptObject.h"

namespace
{
  [[nodiscard]] moho::CDecalHandleTypeInfo& AcquireCDecalHandleTypeInfo()
  {
    static moho::CDecalHandleTypeInfo sInstance;
    return sInstance;
  }

  gpg::RRef NewRef_CDecalHandle()
  {
    gpg::RRef out{};
    out.mObj = new (std::nothrow) moho::CDecalHandle();
    out.mType = moho::CDecalHandle::StaticGetClass();
    return out;
  }

  gpg::RRef CtrRef_CDecalHandle(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<moho::CDecalHandle>(objectStorage);

    gpg::RRef out{};
    out.mObj = object;
    out.mType = moho::CDecalHandle::StaticGetClass();
    return out;
  }

  void Delete_CDecalHandle(
    void* const objectStorage
  )
  {
    delete static_cast<moho::CDecalHandle*>(objectStorage);
  }

  void Dtr_CDecalHandle(
    void* const objectStorage
  )
  {
    gpg::DestructInStorage<moho::CDecalHandle>(objectStorage);
  }

  /**
   * Binds `CDecalHandle` new/construct/delete/destruct callback lanes into
   * the reflected type callback slots.
   */
  moho::CDecalHandleTypeInfo* BindDecalHandleTypeCallbackSlots(
    moho::CDecalHandleTypeInfo* const typeInfo
  )
  {
    typeInfo->newRefFunc_ = &NewRef_CDecalHandle;
    typeInfo->ctorRefFunc_ = &CtrRef_CDecalHandle;
    typeInfo->deleteFunc_ = &Delete_CDecalHandle;
    typeInfo->dtrFunc_ = &Dtr_CDecalHandle;
    return typeInfo;
  }
} // namespace

namespace moho
{
  CDecalHandleTypeInfo::CDecalHandleTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CDecalHandle), this);
  }

  CDecalHandleTypeInfo::~CDecalHandleTypeInfo() = default;

  /**
   * Constructs the process-wide `CDecalHandleTypeInfo` singleton, whose constructor pre-registers
   * `typeid(CDecalHandle)`.
   */
  void register_CDecalHandleTypeInfo()
  {
    (void)AcquireCDecalHandleTypeInfo();
  }

  const char* CDecalHandleTypeInfo::GetName() const
  {
    return "CDecalHandle";
  }

  void CDecalHandleTypeInfo::Init()
  {
    size_ = sizeof(CDecalHandle);
    (void)BindDecalHandleTypeCallbackSlots(this);
    AddBase_CScriptObject(this);
    gpg::RType::Init();
    Finish();
  }

  void CDecalHandleTypeInfo::AddBase_CScriptObject(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseType(typeInfo, CScriptObject::StaticGetClass());
  }
} // namespace moho

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CDecalHandleTypeInfo,
  moho::register_CDecalHandleTypeInfo
)
