// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "CAniDefaultSkelTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/animation/CAniDefaultSkel.h"
#include "moho/animation/CAniSkel.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CAniDefaultSkelTypeInfo* AcquireCAniDefaultSkelTypeInfo()
  {
    static moho::CAniDefaultSkelTypeInfo sInstance;
    return &sInstance;
  }

  struct CAniDefaultSkelTypeInfoBootstrap
  {
    CAniDefaultSkelTypeInfoBootstrap()
    {
      moho::register_CAniDefaultSkelTypeInfo();
    }
  };

  CAniDefaultSkelTypeInfoBootstrap gCAniDefaultSkelTypeInfoBootstrap;
} // namespace

namespace moho
{
  CAniDefaultSkelTypeInfo::~CAniDefaultSkelTypeInfo() = default;

  const char* CAniDefaultSkelTypeInfo::GetName() const
  {
    return "CAniDefaultSkel";
  }

  /**
   * Registers `CAniSkel` as this type's reflected base at offset 0.
   */
  void CAniDefaultSkelTypeInfo::AddBase_CAniSkel(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CAniSkel>(typeInfo);
  }

  /**
   * Initializes reflection metadata for `CAniDefaultSkel` and registers
   * `CAniSkel` as base metadata.
   */
  void CAniDefaultSkelTypeInfo::Init()
  {
    size_ = sizeof(CAniDefaultSkel);
    gpg::RType::Init();
    AddBase_CAniSkel(this);
    Finish();
  }

  gpg::RType* preregister_CAniDefaultSkelTypeInfo()
  {
    CAniDefaultSkelTypeInfo* const typeInfo = AcquireCAniDefaultSkelTypeInfo();
    gpg::PreRegisterRType(typeid(CAniDefaultSkel), typeInfo);
    return typeInfo;
  }

  void register_CAniDefaultSkelTypeInfo()
  {
    (void)preregister_CAniDefaultSkelTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CAniDefaultSkelTypeInfo_08e177,
  moho::preregister_CAniDefaultSkelTypeInfo
)
