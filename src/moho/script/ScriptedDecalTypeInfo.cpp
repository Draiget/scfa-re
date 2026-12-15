// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/script/ScriptedDecalTypeInfo.h"

#include <typeinfo>

#include "moho/script/ScriptedDecal.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  /**
   * Registers CScriptObject as reflected base at zero offset.
   */
  void AddBase_CScriptObject(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = CScriptObject::StaticGetClass();
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(CScriptObject));
    }

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }
} // namespace

ScriptedDecalTypeInfo::~ScriptedDecalTypeInfo() = default;

const char* ScriptedDecalTypeInfo::GetName() const
{
  return "ScriptedDecal";
}

void ScriptedDecalTypeInfo::Init()
{
  size_ = sizeof(ScriptedDecal);
  AddBase_CScriptObject(this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs/preregisters RTTI metadata for `moho::ScriptedDecal`.
 */
[[nodiscard]] gpg::RType* preregister_ScriptedDecalTypeInfo()
{
  static ScriptedDecalTypeInfo typeInfo;
  gpg::PreRegisterRType(typeid(ScriptedDecal), &typeInfo);
  return &typeInfo;
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_ScriptedDecalTypeInfo_3ff0a1,
  preregister_ScriptedDecalTypeInfo
)
