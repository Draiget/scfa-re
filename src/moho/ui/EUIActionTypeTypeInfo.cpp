// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/EUIActionTypeTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] EUIActionTypeTypeInfo& Acquire()
  {
    static EUIActionTypeTypeInfo sInstance;
    return sInstance;
  }

  struct Bootstrap
  {
    Bootstrap()
    {
      moho::register_EUIActionTypeTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;
} // namespace

EUIActionTypeTypeInfo::EUIActionTypeTypeInfo()
  : gpg::REnumType()
{
  gpg::PreRegisterRType(typeid(EUIActionType), this);
}

EUIActionTypeTypeInfo::~EUIActionTypeTypeInfo() = default;

const char* EUIActionTypeTypeInfo::GetName() const
{
  return "EUIActionType";
}

/**
 * Sets size = sizeof(EUIActionType), populates enum values, finalizes.
 */
void EUIActionTypeTypeInfo::Init()
{
  size_ = sizeof(EUIActionType);
  gpg::RType::Init();
  AddEnums(this);
  Finish();
}

void EUIActionTypeTypeInfo::AddEnums(
  gpg::REnumType* const enumType
)
{
  enumType->mPrefix = "EUIAT";
  enumType->AddEnum(enumType->StripPrefix("EUIAT_None"), 0);
  enumType->AddEnum(enumType->StripPrefix("EUIAT_Command"), 1);
  enumType->AddEnum(enumType->StripPrefix("EUIAT_Build"), 2);
  enumType->AddEnum(enumType->StripPrefix("EUIAT_BuildAnchored"), 3);
  enumType->AddEnum(enumType->StripPrefix("EUIAT_Select"), 4);
  enumType->AddEnum(enumType->StripPrefix("EUIAT_EditGraphDrag"), 5);
  enumType->AddEnum(enumType->StripPrefix("EUIAT_Cancel"), 7);
}

/**
 * Constructs the `EUIActionType` enum type-info object.
 */
void moho::register_EUIActionTypeTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EUIActionTypeTypeInfoStartup_4d556a,
  moho::register_EUIActionTypeTypeInfoStartup
)
