// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/CDecalBufferTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/render/CDecalBuffer.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  gpg::RRef NewRef_CDecalBuffer()
  {
    gpg::RRef out{};
    out.mObj = new (std::nothrow) moho::CDecalBuffer(nullptr);
    out.mType = moho::CDecalBuffer::StaticGetClass();
    return out;
  }

  gpg::RRef CtrRef_CDecalBuffer(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CDecalBuffer*>(objectStorage);
    if (object != nullptr) {
      new (object) moho::CDecalBuffer(nullptr);
    }

    gpg::RRef out{};
    out.mObj = object;
    out.mType = moho::CDecalBuffer::StaticGetClass();
    return out;
  }

  void Delete_CDecalBuffer(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CDecalBuffer*>(objectStorage);
    if (object != nullptr) {
      object->~CDecalBuffer();
      ::operator delete(object);
    }
  }

  void Dtr_CDecalBuffer(
    void* const objectStorage
  )
  {
    gpg::DestructInStorage<moho::CDecalBuffer>(objectStorage);
  }

  /**
   * Binds `CDecalBuffer` new/construct/delete/destruct callback lanes into
   * the reflected type callback slots.
   */
  moho::CDecalBufferTypeInfo* BindDecalBufferTypeCallbackSlotsPrimary(
    moho::CDecalBufferTypeInfo* const typeInfo
  )
  {
    typeInfo->newRefFunc_ = &NewRef_CDecalBuffer;
    typeInfo->ctorRefFunc_ = &CtrRef_CDecalBuffer;
    typeInfo->deleteFunc_ = &Delete_CDecalBuffer;
    typeInfo->dtrFunc_ = &Dtr_CDecalBuffer;
    return typeInfo;
  }

} // namespace

namespace moho
{
  CDecalBufferTypeInfo::~CDecalBufferTypeInfo() = default;

  const char* CDecalBufferTypeInfo::GetName() const
  {
    return "CDecalBuffer";
  }

  void CDecalBufferTypeInfo::Init()
  {
    size_ = sizeof(CDecalBuffer);
    gpg::RType::Init();
    (void)BindDecalBufferTypeCallbackSlotsPrimary(this);
    Finish();
  }

  /**
   * Constructs/preregisters RTTI metadata for `moho::CDecalBuffer`.
   */
  [[nodiscard]] gpg::RType* preregister_CDecalBufferTypeInfo()
  {
    static CDecalBufferTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(CDecalBuffer), &typeInfo);
    return &typeInfo;
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CDecalBufferTypeInfo_5f3209,
  moho::preregister_CDecalBufferTypeInfo
)
