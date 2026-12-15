// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/CMauiMeshTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ui/UiRuntimeTypes.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CMauiMeshTypeInfo& AcquireCMauiMeshTypeInfo()
  {
    static CMauiMeshTypeInfo sInstance;
    return sInstance;
  }

  struct CMauiMeshTypeInfoBootstrap
  {
    CMauiMeshTypeInfoBootstrap()
    {
      moho::register_CMauiMeshTypeInfoStartup();
    }
  };
  CMauiMeshTypeInfoBootstrap gCMauiMeshTypeInfoBootstrap;

  /**
   * Declares CMauiControl as CMauiMesh's reflected base, at offset 0. Without the base edge the reflection graph has
   * CMauiMesh standing alone.
   */
  void AddCMauiControlBase(
    gpg::RType& typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CMauiControl>(&typeInfo);
  }
} // namespace

CMauiMeshTypeInfo::CMauiMeshTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CMauiMesh), this);
}

CMauiMeshTypeInfo::~CMauiMeshTypeInfo() = default;

const char* CMauiMeshTypeInfo::GetName() const
{
  return "CMauiMesh";
}

/**
 * Sets the reflected size to 320 (0x140), declares the CMauiControl base, then
 * runs the base initialiser and finishes the descriptor.
 */
void CMauiMeshTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CMauiMesh) == 0x140, "moho::CMauiMesh is 0x140 bytes on x86");
  size_ = sizeof(moho::CMauiMesh);
  AddCMauiControlBase(*this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the `CMauiMesh` type-info object.
 */
void moho::register_CMauiMeshTypeInfoStartup()
{
  (void)AcquireCMauiMeshTypeInfo();
}

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CMauiMeshTypeInfoStartup_79dc60,
  moho::register_CMauiMeshTypeInfoStartup
)
