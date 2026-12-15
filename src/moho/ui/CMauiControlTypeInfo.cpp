// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/CMauiControlTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ui/UiRuntimeTypes.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CMauiControlTypeInfo& AcquireCMauiControlTypeInfo()
  {
    static CMauiControlTypeInfo sInstance;
    return sInstance;
  }

  struct CMauiControlTypeInfoBootstrap
  {
    CMauiControlTypeInfoBootstrap()
    {
      moho::register_CMauiControlTypeInfoStartup();
    }
  };
  CMauiControlTypeInfoBootstrap gCMauiControlTypeInfoBootstrap;
  /**
   * Declares CScriptObject as CMauiControl's reflected base, at offset 0. It is the link that lets IsDerivedFrom walk
   * CMauiFrame -> CMauiControl -> CScriptObject.
   */
  void AddCScriptObjectBase(
    gpg::RType& typeInfo
  )
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::CScriptObject));
    }

    gpg::RField baseField{};
    baseField.mName = cached->GetName();
    baseField.mType = cached;
    baseField.mOffset = 0;
    baseField.mFlags = 0;
    baseField.mDesc = nullptr;
    typeInfo.AddBase(baseField);
  }
} // namespace

CMauiControlTypeInfo::CMauiControlTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CMauiControl), this);
}

CMauiControlTypeInfo::~CMauiControlTypeInfo() = default;

const char* CMauiControlTypeInfo::GetName() const
{
  return "CMauiControl";
}

void CMauiControlTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CMauiControl) == 0x11C, "moho::CMauiControl is 0x11C bytes on x86");
  size_ = sizeof(moho::CMauiControl);
  AddCScriptObjectBase(*this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the `CMauiControl` type-info object.
 */
void moho::register_CMauiControlTypeInfoStartup()
{
  (void)AcquireCMauiControlTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CMauiControlTypeInfoStartup_6e4932,
  moho::register_CMauiControlTypeInfoStartup
)
