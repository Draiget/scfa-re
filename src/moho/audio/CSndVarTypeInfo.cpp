// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/audio/CSndVarTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/audio/CSndVar.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CSndVarTypeInfo;

  [[nodiscard]] TypeInfo& GetCSndVarTypeInfo() noexcept
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  CSndVarTypeInfo::CSndVarTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CSndVar), this);
  }

  CSndVarTypeInfo::~CSndVarTypeInfo() = default;

  const char* CSndVarTypeInfo::GetName() const
  {
    return "CSndVar";
  }

  void CSndVarTypeInfo::Init()
  {
    size_ = sizeof(CSndVar);
    gpg::RType::Init();
    Finish();
  }

  void register_CSndVarTypeInfo()
  {
    (void)GetCSndVarTypeInfo();
  }
} // namespace moho

namespace
{
  struct CSndVarTypeInfoBootstrap
  {
    CSndVarTypeInfoBootstrap()
    {
      (void)moho::register_CSndVarTypeInfo();
    }
  };

  [[maybe_unused]] CSndVarTypeInfoBootstrap gCSndVarTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CSndVarTypeInfo_c4ba99,
  moho::register_CSndVarTypeInfo
)
