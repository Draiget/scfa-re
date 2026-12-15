// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/CUIWorldViewTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/reflection/StaticInitPhase.h"
#include "moho/ui/UiRuntimeTypes.h"

using namespace moho;

namespace
{
  [[nodiscard]] CUIWorldViewTypeInfo& AcquireCUIWorldViewTypeInfo()
  {
    static CUIWorldViewTypeInfo sInstance;
    return sInstance;
  }

  struct CUIWorldViewTypeInfoBootstrap
  {
    CUIWorldViewTypeInfoBootstrap()
    {
      moho::register_CUIWorldViewTypeInfoStartup();
    }
  };
  CUIWorldViewTypeInfoBootstrap gCUIWorldViewTypeInfoBootstrap;

  /**
   * Declares CMauiControl as CUIWorldView's reflected base at offset 0. The lineage is what lets `REF_UpcastPtr` walk a
   * control reference down to this class.
   */
  void AddCMauiControlBase(
    gpg::RType& typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<moho::CMauiControl>(&typeInfo);
  }
} // namespace

/**
 * Runs the `gpg::RType` base constructor over the static descriptor storage, installs the `CUIWorldViewTypeInfo`
 * vtable, and pre-registers the descriptor against `CUIWorldView`'s RTTI type descriptor.
 */
CUIWorldViewTypeInfo::CUIWorldViewTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CUIWorldView), this);
}

CUIWorldViewTypeInfo::~CUIWorldViewTypeInfo() = default;

const char* CUIWorldViewTypeInfo::GetName() const
{
  return "CUIWorldView";
}

/**
 * Sets the reflected size to 0x2A8 - declares the CMauiControl base, then runs
 * the base initialiser and finishes the descriptor.
 */
void CUIWorldViewTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CUIWorldView) == 0x2A8, "moho::CUIWorldView is 0x2A8 bytes on x86");
  size_ = sizeof(moho::CUIWorldView);
  AddCMauiControlBase(*this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the static `CUIWorldView` type-info object.
 */
void moho::register_CUIWorldViewTypeInfoStartup()
{
  (void)AcquireCUIWorldViewTypeInfo();
}

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUIWorldViewTypeInfoStartup_086dca0,
  moho::register_CUIWorldViewTypeInfoStartup
)
