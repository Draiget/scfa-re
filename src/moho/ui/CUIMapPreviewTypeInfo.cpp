// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/CUIMapPreviewTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ui/UiRuntimeTypes.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CUIMapPreviewTypeInfo& AcquireCUIMapPreviewTypeInfo()
  {
    static CUIMapPreviewTypeInfo sInstance;
    return sInstance;
  }

  struct CUIMapPreviewTypeInfoBootstrap
  {
    CUIMapPreviewTypeInfoBootstrap()
    {
      moho::register_CUIMapPreviewTypeInfoStartup();
    }
  };
  CUIMapPreviewTypeInfoBootstrap gCUIMapPreviewTypeInfoBootstrap;

  /**
   * Declares CMauiControl as CUIMapPreview's reflected base, at offset 0. Without the base edge the reflection graph
   * has CUIMapPreview standing alone.
   */
  void AddCMauiControlBase(
    gpg::RType& typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CMauiControl>(&typeInfo);
  }
} // namespace

CUIMapPreviewTypeInfo::CUIMapPreviewTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CUIMapPreview), this);
}

CUIMapPreviewTypeInfo::~CUIMapPreviewTypeInfo() = default;

const char* CUIMapPreviewTypeInfo::GetName() const
{
  return "CUIMapPreview";
}

/**
 * Sets the reflected size to 292 (0x124), declares the CMauiControl base, then
 * runs the base initialiser and finishes the descriptor.
 */
void CUIMapPreviewTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CUIMapPreview) == 0x124, "moho::CUIMapPreview is 0x124 bytes on x86");
  size_ = sizeof(moho::CUIMapPreview);
  AddCMauiControlBase(*this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the `CUIMapPreview` type-info object.
 */
void moho::register_CUIMapPreviewTypeInfoStartup()
{
  (void)AcquireCUIMapPreviewTypeInfo();
}

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUIMapPreviewTypeInfoStartup_850620,
  moho::register_CUIMapPreviewTypeInfoStartup
)
