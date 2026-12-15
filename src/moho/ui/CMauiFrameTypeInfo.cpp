// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/CMauiFrameTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ui/UiRuntimeTypes.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CMauiFrameTypeInfo& AcquireCMauiFrameTypeInfo()
  {
    static CMauiFrameTypeInfo sInstance;
    return sInstance;
  }

  struct CMauiFrameTypeInfoBootstrap
  {
    CMauiFrameTypeInfoBootstrap()
    {
      moho::register_CMauiFrameTypeInfoStartup();
    }
  };
  CMauiFrameTypeInfoBootstrap gCMauiFrameTypeInfoBootstrap;

  /**
   * Declares CMauiControl as CMauiFrame's reflected base, at offset 0.
   *
   * Without this the reflection graph has CMauiFrame standing alone.
   */
  [[nodiscard]] gpg::RType* CachedCMauiControlType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::CMauiControl));
    }
    return cached;
  }

  void AddCMauiControlBase(
    gpg::RType& typeInfo
  )
  {
    gpg::RType* const baseType = CachedCMauiControlType();

    gpg::RField baseField{};
    baseField.mName = baseType->GetName();
    baseField.mType = baseType;
    baseField.mOffset = 0;
    baseField.mFlags = 0;
    baseField.mDesc = nullptr;
    typeInfo.AddBase(baseField);
  }
} // namespace

CMauiFrameTypeInfo::CMauiFrameTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CMauiFrame), this);
}

CMauiFrameTypeInfo::~CMauiFrameTypeInfo() = default;

const char* CMauiFrameTypeInfo::GetName() const
{
  return "CMauiFrame";
}

void CMauiFrameTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CMauiFrame) == 0x134, "moho::CMauiFrame is 0x134 bytes on x86");
  size_ = sizeof(moho::CMauiFrame);
  AddCMauiControlBase(*this);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the `CMauiFrame` type-info object.
 */
void moho::register_CMauiFrameTypeInfoStartup()
{
  (void)AcquireCMauiFrameTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CMauiFrameTypeInfoStartup_050fa0,
  moho::register_CMauiFrameTypeInfoStartup
)
