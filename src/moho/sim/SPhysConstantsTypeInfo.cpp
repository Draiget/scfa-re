// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SPhysConstantsTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/sim/SPhysConstants.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::SPhysConstantsTypeInfo;

  [[nodiscard]] TypeInfo& GetSPhysConstantsTypeInfo() noexcept
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RRef MakeSPhysConstantsRef(
    moho::SPhysConstants* const object
  )
  {
    gpg::RRef ref{};
    ref.mObj = object;
    ref.mType = gpg::RTypeOf<moho::SPhysConstants>();
    return ref;
  }

} // namespace

namespace moho
{
  /**
   * Initializes gravity constants to `(0.0f, -4.9f, 0.0f)`.
   */
  SPhysConstants::SPhysConstants() noexcept
    : mGravity(0.0f, -4.9f, 0.0f)
  {}

  SPhysConstantsTypeInfo::SPhysConstantsTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SPhysConstants), this);
  }

  /**
   * Clears reflected base/field vector lanes for one `SPhysConstantsTypeInfo`
   * instance while preserving outer storage ownership.
   */
  void DestroySPhysConstantsTypeInfoBody(
    SPhysConstantsTypeInfo* const typeInfo
  ) noexcept
  {
    gpg::ClearTypeLists(typeInfo);
  }

  SPhysConstantsTypeInfo::~SPhysConstantsTypeInfo()
  {
    DestroySPhysConstantsTypeInfoBody(this);
  }

  const char* SPhysConstantsTypeInfo::GetName() const
  {
    return "SPhysConstants";
  }

  void SPhysConstantsTypeInfo::Init()
  {
    size_ = sizeof(SPhysConstants);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &SPhysConstantsTypeInfo::NewRef,
      &SPhysConstantsTypeInfo::CtrRef,
      &SPhysConstantsTypeInfo::Delete,
      &SPhysConstantsTypeInfo::Destruct
    );
    gpg::RType::Init();
    Finish();
  }

  gpg::RRef SPhysConstantsTypeInfo::NewRef()
  {
    auto* const object = new (std::nothrow) SPhysConstants();
    return MakeSPhysConstantsRef(object);
  }

  gpg::RRef SPhysConstantsTypeInfo::CtrRef(
    void* const objectPtr
  )
  {
    auto* const object = static_cast<SPhysConstants*>(objectPtr);
    if (object) {
      ::new (object) SPhysConstants();
    }

    return MakeSPhysConstantsRef(object);
  }

  void SPhysConstantsTypeInfo::Delete(
    void* const objectPtr
  )
  {
    ::operator delete(objectPtr);
  }

  void SPhysConstantsTypeInfo::Destruct(
    void*
  )
  {}

  void register_SPhysConstantsTypeInfo()
  {
    (void)GetSPhysConstantsTypeInfo();
  }
} // namespace moho

namespace
{
  struct SPhysConstantsTypeInfoBootstrap
  {
    SPhysConstantsTypeInfoBootstrap()
    {
      moho::register_SPhysConstantsTypeInfo();
    }
  };

  [[maybe_unused]] SPhysConstantsTypeInfoBootstrap gSPhysConstantsTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SPhysConstantsTypeInfo_4a719c,
  moho::register_SPhysConstantsTypeInfo
)
