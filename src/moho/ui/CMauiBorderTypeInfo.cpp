// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/CMauiBorderTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ui/UiRuntimeTypes.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CMauiBorderTypeInfo& AcquireCMauiBorderTypeInfo()
  {
    static CMauiBorderTypeInfo sInstance;
    return sInstance;
  }

  struct CMauiBorderTypeInfoBootstrap
  {
    CMauiBorderTypeInfoBootstrap()
    {
      moho::register_CMauiBorderTypeInfoStartup();
    }
  };
  CMauiBorderTypeInfoBootstrap gCMauiBorderTypeInfoBootstrap;

  /**
   * Declares CMauiControl as CMauiBorder's reflected base, at offset 0. Without the base edge the reflection graph has
   * CMauiBorder standing alone.
   */
  void AddCMauiControlBase(
    gpg::RType& typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CMauiControl>(&typeInfo);
  }
} // namespace

CMauiBorderTypeInfo::CMauiBorderTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CMauiBorder), this);
}

CMauiBorderTypeInfo::~CMauiBorderTypeInfo() = default;

const char* CMauiBorderTypeInfo::GetName() const
{
  return "CMauiBorder";
}

/**
 * Sets the reflected size to 372 (0x174), declares the CMauiControl base, then
 * runs the base initialiser and finishes the descriptor.
 */
void CMauiBorderTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CMauiBorder) == 0x174, "moho::CMauiBorder is 0x174 bytes on x86");
  size_ = sizeof(moho::CMauiBorder);
  AddCMauiControlBase(*this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the `CMauiBorder` type-info object.
 */
void moho::register_CMauiBorderTypeInfoStartup()
{
  (void)AcquireCMauiBorderTypeInfo();
}

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CMauiBorderTypeInfoStartup_7848c0,
  moho::register_CMauiBorderTypeInfoStartup
)
