// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/resource/CParticleTextureTypeInfo.h"

#include <typeinfo>

#include "moho/resource/CParticleTexture.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CParticleTextureTypeInfo;

  [[nodiscard]] TypeInfo& AcquireCParticleTextureTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  struct CParticleTextureTypeInfoBootstrap
  {
    CParticleTextureTypeInfoBootstrap()
    {
      moho::register_CParticleTextureTypeInfo();
    }
  };

  CParticleTextureTypeInfoBootstrap gCParticleTextureTypeInfoBootstrap;
} // namespace

namespace moho
{
  CParticleTextureTypeInfo::CParticleTextureTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CParticleTexture), this);
  }

  CParticleTextureTypeInfo::~CParticleTextureTypeInfo() = default;

  const char* CParticleTextureTypeInfo::GetName() const
  {
    return "CParticleTexture";
  }

  void CParticleTextureTypeInfo::Init()
  {
    size_ = sizeof(CParticleTexture);
    gpg::RType::Init();
    Finish();
  }

  void register_CParticleTextureTypeInfo()
  {
    (void)AcquireCParticleTextureTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CParticleTextureTypeInfo_88240b,
  moho::register_CParticleTextureTypeInfo
)
