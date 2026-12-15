// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/audio/CSndParamsTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/audio/CSndParams.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CSndParamsTypeInfo;

  [[nodiscard]] TypeInfo& GetCSndParamsTypeInfo() noexcept
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  CSndParamsTypeInfo::CSndParamsTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CSndParams), this);
  }

  CSndParamsTypeInfo::~CSndParamsTypeInfo() = default;

  const char* CSndParamsTypeInfo::GetName() const
  {
    return "CSndParams";
  }

  void CSndParamsTypeInfo::Init()
  {
    size_ = sizeof(CSndParams);
    gpg::RType::Init();
    Finish();
  }

  void register_CSndParamsTypeInfo()
  {
    (void)GetCSndParamsTypeInfo();
  }
} // namespace moho

namespace
{
  struct CSndParamsTypeInfoBootstrap
  {
    CSndParamsTypeInfoBootstrap()
    {
      moho::register_CSndParamsTypeInfo();
    }
  };

  [[maybe_unused]] CSndParamsTypeInfoBootstrap gCSndParamsTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CSndParamsTypeInfo_137580,
  moho::register_CSndParamsTypeInfo
)
