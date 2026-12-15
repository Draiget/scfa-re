// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiTargetTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiTarget.h"

#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiTargetTypeInfo* AcquireCAiTargetTypeInfo()
  {
    static CAiTargetTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

/**
 * Preregisters `CAiTarget` RTTI so lookup resolves to this type helper.
 */
CAiTargetTypeInfo::CAiTargetTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CAiTarget), this);
}

CAiTargetTypeInfo::~CAiTargetTypeInfo() = default;

/**
 * Returns the reflection type name literal for CAiTarget.
 */
const char* CAiTargetTypeInfo::GetName() const
{
  return "CAiTarget";
}

/**
 * Writes `size_` for CAiTarget, then performs base-init/finalization.
 */
void CAiTargetTypeInfo::Init()
{
  size_ = sizeof(CAiTarget);
  gpg::RType::Init();
  Finish();
}

/**
 * Registers `CAiTarget` type-info object and installs process-exit cleanup.
 */
void moho::register_CAiTargetTypeInfo()
{
  (void)AcquireCAiTargetTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiTargetTypeInfo_7df6d1,
  moho::register_CAiTargetTypeInfo
)
