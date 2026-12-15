// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include <cstddef>
#include "gpg/core/reflection/Reflection.h"
#include "moho/ai/CAiAttackerImplTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiAttackerImpl.h"
#include "moho/ai/LAiAttackerImplTypeInfo.h"
#include "moho/ai/IAiAttacker.h"
#include "moho/script/CScriptObject.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiAttackerImplTypeInfo* AcquireCAiAttackerImplTypeInfo()
  {
    static CAiAttackerImplTypeInfo sInstance;
    return &sInstance;
  }

  struct AiAttackerRecoveryBootstrap
  {
    AiAttackerRecoveryBootstrap()
    {
      (void)moho::register_CAiAttackerImplTypeInfo();
      (void)moho::register_LAiAttackerImplTypeInfo();
    }
  };

  [[maybe_unused]] AiAttackerRecoveryBootstrap gAiAttackerRecoveryBootstrap;
} // namespace

/**
 * Preregisters `CAiAttackerImpl` RTTI so the reflection table resolves to the
 * helper.
 */
CAiAttackerImplTypeInfo::CAiAttackerImplTypeInfo()
{
  gpg::PreRegisterRType(typeid(CAiAttackerImpl), this);
}

CAiAttackerImplTypeInfo::~CAiAttackerImplTypeInfo() = default;

const char* CAiAttackerImplTypeInfo::GetName() const
{
  return "CAiAttackerImpl";
}

void CAiAttackerImplTypeInfo::AddBase_IAiAttacker(
  gpg::RType* const typeInfo
)
{
  gpg::AddBaseIfPresent(typeInfo, gpg::RTypeOf<IAiAttacker>(), 0x00);
}

/**
 * Offset 0x0C: CScriptObject is the second base, after IAiAttacker at 0.
 */
void CAiAttackerImplTypeInfo::AddBase_CScriptObject(
  gpg::RType* const typeInfo
)
{
  gpg::AddBaseIfPresent(
    typeInfo, gpg::RTypeOf<CScriptObject>(), gpg::BaseSubobjectOffset<CAiAttackerImpl, CScriptObject>()
  );
}

void CAiAttackerImplTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CAiAttackerImpl) == 0xA4, "moho::CAiAttackerImpl is 0xA4 bytes on x86");
  size_ = sizeof(moho::CAiAttackerImpl);
  gpg::RType::Init();

  AddBase_IAiAttacker(this);
  AddBase_CScriptObject(this);

  Finish();
}

/**
 * Registers `CAiAttackerImpl` type-info object and installs process-exit
 * cleanup.
 */
void moho::register_CAiAttackerImplTypeInfo()
{
  (void)AcquireCAiAttackerImplTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiAttackerImplTypeInfo_5671da,
  moho::register_CAiAttackerImplTypeInfo
)
