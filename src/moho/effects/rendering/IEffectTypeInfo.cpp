// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/effects/rendering/IEffectTypeInfo.h"

#include <typeinfo>

#include "moho/effects/rendering/IEffect.h"
#include "moho/script/CScriptObject.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace moho
{
  IEffectTypeInfo::~IEffectTypeInfo() = default;

  const char* IEffectTypeInfo::GetName() const
  {
    return "IEffect";
  }

  void IEffectTypeInfo::Init()
  {
    size_ = sizeof(IEffect);
    AddBase_CScriptObject(this);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Constructs/preregisters RTTI metadata for `moho::IEffect`.
   */
  [[nodiscard]] gpg::RType* preregister_IEffectTypeInfo()
  {
    static IEffectTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(IEffect), &typeInfo);
    return &typeInfo;
  }

  void IEffectTypeInfo::AddBase_CScriptObject(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseType(typeInfo, CScriptObject::StaticGetClass());
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_IEffectTypeInfo_a0fdce,
  moho::preregister_IEffectTypeInfo
)
