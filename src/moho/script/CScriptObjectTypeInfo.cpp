// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/script/CScriptObjectTypeInfo.h"

#include <typeinfo>

#include "moho/script/CScriptObject.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CScriptObjectTypeInfo& ScriptObjectTypeInfoSingleton()
  {
    static moho::CScriptObjectTypeInfo sTypeInfo{};
    return sTypeInfo;
  }

  /**
   * Adds gpg::RObject as a reflected base with zero subobject offset.
   */
  void AddBase_RObject(
    gpg::RType* const typeInfo
  )
  {
    static gpg::RType* rObjectType = nullptr;
    if (rObjectType == nullptr) {
      rObjectType = gpg::LookupRType(typeid(gpg::RObject));
    }

    gpg::AddReflectedBaseType(typeInfo, rObjectType);
  }

  struct CScriptObjectTypeInfoBootstrap
  {
    CScriptObjectTypeInfoBootstrap()
    {
      moho::register_CScriptObjectTypeInfo();
    }
  };

  CScriptObjectTypeInfoBootstrap gCScriptObjectTypeInfoBootstrap{};
} // namespace

namespace moho
{
  CScriptObjectTypeInfo::CScriptObjectTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CScriptObject), this);
  }

  CScriptObjectTypeInfo::~CScriptObjectTypeInfo() = default;

  const char* CScriptObjectTypeInfo::GetName() const
  {
    return "CScriptObject";
  }

  void CScriptObjectTypeInfo::Init()
  {
    size_ = sizeof(CScriptObject);
    AddBase_RObject(this);
    gpg::RType::Init();
    Finish();
  }

  void register_CScriptObjectTypeInfo()
  {
    (void)ScriptObjectTypeInfoSingleton();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CScriptObjectTypeInfo_f1a664,
  moho::register_CScriptObjectTypeInfo
)
