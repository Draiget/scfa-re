// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/RRuleGameRulesImplTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/sim/RRuleGameRules.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::RRuleGameRulesImplTypeInfo;

  [[nodiscard]] TypeInfo& AcquireRRuleGameRulesImplTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  struct RRuleGameRulesImplTypeInfoBootstrap
  {
    RRuleGameRulesImplTypeInfoBootstrap()
    {
      (void)moho::register_RRuleGameRulesImplTypeInfoStartup();
    }
  };

  RRuleGameRulesImplTypeInfoBootstrap gRRuleGameRulesImplTypeInfoBootstrap;
} // namespace

namespace moho
{
  gpg::RType* RRuleGameRulesImpl::sType = nullptr;

  gpg::RType* RRuleGameRulesImpl::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(RRuleGameRulesImpl));
    }
    return sType;
  }

  RRuleGameRulesImplTypeInfo::RRuleGameRulesImplTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(RRuleGameRulesImpl), this);
  }

  RRuleGameRulesImplTypeInfo::~RRuleGameRulesImplTypeInfo() = default;

  const char* RRuleGameRulesImplTypeInfo::GetName() const
  {
    return "RRuleGameRulesImpl";
  }

  void RRuleGameRulesImplTypeInfo::Init()
  {
    size_ = sizeof(RRuleGameRulesImpl);
    gpg::RType::Init();
    AddBase_RRuleGameRules(this);
    Finish();
  }

  /**
   * Registers `RRuleGameRules` as this type's reflected base at offset 0.
   */
  void RRuleGameRulesImplTypeInfo::AddBase_RRuleGameRules(
    gpg::RType* const typeInfo
  )
  {
    gpg::RField baseField{};
    baseField.mType = RRuleGameRules::StaticGetClass();
    baseField.mName = baseField.mType->GetName();
    baseField.mOffset = 0;
    baseField.mFlags = 0;
    baseField.mDesc = nullptr;
    typeInfo->AddBase(baseField);
  }

  void register_RRuleGameRulesImplTypeInfoStartup()
  {
    (void)AcquireRRuleGameRulesImplTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RRuleGameRulesImplTypeInfoStartup_b5a065,
  moho::register_RRuleGameRulesImplTypeInfoStartup
)
