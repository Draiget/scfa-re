// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/effects/rendering/CEffectManagerImplTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/effects/rendering/CEffectManagerImpl.h"
#include "moho/effects/rendering/IEffectManager.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CEffectManagerImplTypeInfo* AcquireCEffectManagerImplTypeInfo()
  {
    static moho::CEffectManagerImplTypeInfo sInstance;
    return &sInstance;
  }
} // namespace

namespace moho
{
  CEffectManagerImplTypeInfo::~CEffectManagerImplTypeInfo() = default;

  const char* CEffectManagerImplTypeInfo::GetName() const
  {
    return "CEffectManagerImpl";
  }

  void CEffectManagerImplTypeInfo::Init()
  {
    size_ = sizeof(CEffectManagerImpl);
    gpg::RType::Init();
    AddBase_IEffectManager(this);
    Finish();
  }

  void CEffectManagerImplTypeInfo::AddBase_IEffectManager(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseType(typeInfo, IEffectManager::StaticGetClass());
  }

  /**
   * Constructs/preregisters startup RTTI metadata for `moho::CEffectManagerImpl`.
   */
  gpg::RType* register_CEffectManagerImplTypeInfo_00()
  {
    CEffectManagerImplTypeInfo* const typeInfo = AcquireCEffectManagerImplTypeInfo();
    gpg::PreRegisterRType(typeid(CEffectManagerImpl), typeInfo);
    return typeInfo;
  }

  /**
   * Registers `CEffectManagerImpl` RTTI bootstrap and installs process-exit cleanup.
   */
  void register_CEffectManagerImplTypeInfo()
  {
    (void)register_CEffectManagerImplTypeInfo_00();
  }
} // namespace moho

namespace
{
  struct CEffectManagerImplTypeInfoBootstrap
  {
    CEffectManagerImplTypeInfoBootstrap()
    {
      (void)moho::register_CEffectManagerImplTypeInfo();
    }
  };

  [[maybe_unused]] CEffectManagerImplTypeInfoBootstrap gCEffectManagerImplTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CEffectManagerImplTypeInfo_00_3343ce,
  moho::register_CEffectManagerImplTypeInfo_00
)
