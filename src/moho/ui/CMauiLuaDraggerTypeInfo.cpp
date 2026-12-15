// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/CMauiLuaDraggerTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/reflection/StaticInitPhase.h"
#include "moho/script/CScriptObject.h"
#include "moho/ui/UiRuntimeTypes.h"

using namespace moho;

namespace
{
  [[nodiscard]] CMauiLuaDraggerTypeInfo& AcquireCMauiLuaDraggerTypeInfo()
  {
    static CMauiLuaDraggerTypeInfo sInstance;
    return sInstance;
  }

  struct CMauiLuaDraggerTypeInfoBootstrap
  {
    CMauiLuaDraggerTypeInfoBootstrap()
    {
      moho::register_CMauiLuaDraggerTypeInfoStartup();
    }
  };
  CMauiLuaDraggerTypeInfoBootstrap gCMauiLuaDraggerTypeInfoBootstrap;

  /**
   * Declares CScriptObject as CMauiLuaDragger's reflected base, at offset 0. The lineage is what lets `REF_UpcastPtr`
   * walk from the `CScriptObject` reference `SCR_MakeScriptObjectRef` builds down to this class.
   */
  void AddCScriptObjectBase(
    gpg::RType& typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<moho::CScriptObject>(&typeInfo);
  }
} // namespace

/**
 * Runs the `gpg::RType` base constructor over the static descriptor storage, installs the `CMauiLuaDraggerTypeInfo`
 * vtable, and pre-registers the descriptor against `CMauiLuaDragger`'s RTTI type descriptor.
 */
CMauiLuaDraggerTypeInfo::CMauiLuaDraggerTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CMauiLuaDragger), this);
}

CMauiLuaDraggerTypeInfo::~CMauiLuaDraggerTypeInfo() = default;

const char* CMauiLuaDraggerTypeInfo::GetName() const
{
  return "CMauiLuaDragger";
}

/**
 * Sets the reflected size to 60 (0x3C), declares the CScriptObject base, then
 * runs the base initialiser and finishes the descriptor.
 */
void CMauiLuaDraggerTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CMauiLuaDragger) == 0x3C, "moho::CMauiLuaDragger is 0x3C bytes on x86");
  size_ = sizeof(moho::CMauiLuaDragger);
  AddCScriptObjectBase(*this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the static `CMauiLuaDragger` type-info object.
 */
void moho::register_CMauiLuaDraggerTypeInfoStartup()
{
  (void)AcquireCMauiLuaDraggerTypeInfo();
}

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CMauiLuaDraggerTypeInfoStartup_078dc70,
  moho::register_CMauiLuaDraggerTypeInfoStartup
)
