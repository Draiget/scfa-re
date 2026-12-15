// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiPersonalityTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiPersonality.h"
#include "moho/script/CScriptObject.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiPersonalityTypeInfo* AcquireCAiPersonalityTypeInfo()
  {
    static CAiPersonalityTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Constructs static CAiPersonality RTTI storage and preregisters it.
   */
  [[nodiscard]] gpg::RType* preregister_CAiPersonalityTypeInfo()
  {
    CAiPersonalityTypeInfo* const typeInfo = AcquireCAiPersonalityTypeInfo();
    gpg::PreRegisterRType(typeid(CAiPersonality), typeInfo);
    return typeInfo;
  }

  /**
   * Registers `CScriptObject` as one reflected base lane for
   * `CAiPersonality` at offset `+0x00`.
   */
  void AddCScriptObjectBaseToCAiPersonalityType(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<CScriptObject>(typeInfo);
  }
} // namespace

CAiPersonalityTypeInfo::~CAiPersonalityTypeInfo() = default;

const char* CAiPersonalityTypeInfo::GetName() const
{
  return "CAiPersonality";
}

void CAiPersonalityTypeInfo::Init()
{
  size_ = sizeof(CAiPersonality);
  gpg::RType::Init();
  AddCScriptObjectBaseToCAiPersonalityType(this);
  Finish();
}

/**
 * Constructs/preregisters static CAiPersonality RTTI storage.
 */
void moho::register_CAiPersonalityTypeInfo()
{
  (void)preregister_CAiPersonalityTypeInfo();
}

namespace
{
  struct CAiPersonalityTypeInfoBootstrap
  {
    CAiPersonalityTypeInfoBootstrap()
    {
      moho::register_CAiPersonalityTypeInfo();
    }
  };

  [[maybe_unused]] CAiPersonalityTypeInfoBootstrap gCAiPersonalityTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiPersonalityTypeInfo_7b34c0,
  moho::register_CAiPersonalityTypeInfo
)

GPG_PREREGISTER_INIT(
  AcquireCAiPersonalityTypeInfo_7b34c0,
  AcquireCAiPersonalityTypeInfo
)
