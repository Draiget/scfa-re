// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/debug/CPathDebuggerTypeInfo.h"

#include <typeinfo>

#include "moho/debug/CPathDebugger.h"
#include "moho/debug/RDebugOverlayReflectionHelpers.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace moho
{
  CPathDebuggerTypeInfo::~CPathDebuggerTypeInfo() = default;

  const char* CPathDebuggerTypeInfo::GetName() const
  {
    return "CPathDebugger";
  }

  void CPathDebuggerTypeInfo::Init()
  {
    size_ = sizeof(CPathDebugger);
    AddBase_CScriptObject(this);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Constructs/preregisters RTTI metadata for `moho::CPathDebugger`.
   */
  [[nodiscard]] gpg::RType* preregister_CPathDebuggerTypeInfo()
  {
    static CPathDebuggerTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(CPathDebugger), &typeInfo);
    return &typeInfo;
  }

  void CPathDebuggerTypeInfo::AddBase_CScriptObject(
    gpg::RType* const typeInfo
  )
  {
    debug_reflection::AddBaseCScriptObject(typeInfo);
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CPathDebuggerTypeInfo_7700d8,
  moho::preregister_CPathDebuggerTypeInfo
)
