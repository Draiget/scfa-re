// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/effects/rendering/SEfxCurveTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/effects/rendering/SEfxCurve.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::SEfxCurveTypeInfo;

  [[nodiscard]] TypeInfo& AcquireSEfxCurveTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  struct SEfxCurveTypeInfoBootstrap
  {
    SEfxCurveTypeInfoBootstrap()
    {
      (void)moho::register_SEfxCurveTypeInfo();
    }
  };

  SEfxCurveTypeInfoBootstrap gSEfxCurveTypeInfoBootstrap;
} // namespace

namespace moho
{
  SEfxCurveTypeInfo::SEfxCurveTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SEfxCurve), this);
  }

  SEfxCurveTypeInfo::~SEfxCurveTypeInfo() = default;

  const char* SEfxCurveTypeInfo::GetName() const
  {
    return "SEfxCurve";
  }

  void SEfxCurveTypeInfo::Init()
  {
    size_ = sizeof(SEfxCurve);
    gpg::RType::Init();
    Finish();
  }

  void register_SEfxCurveTypeInfo()
  {
    (void)AcquireSEfxCurveTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SEfxCurveTypeInfo_49049d,
  moho::register_SEfxCurveTypeInfo
)
