// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/IAiReconDBTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiReconDB.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] IAiReconDBTypeInfo* AcquireIAiReconDBTypeInfo()
  {
    static IAiReconDBTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

/**
 * Preregisters `IAiReconDB` RTTI into the reflection lookup table.
 */
IAiReconDBTypeInfo::IAiReconDBTypeInfo()
{
  gpg::PreRegisterRType(typeid(IAiReconDB), this);
}

IAiReconDBTypeInfo::~IAiReconDBTypeInfo() = default;

/**
 * Returns `"IAiReconDB"` for reflection name lookup.
 */
const char* IAiReconDBTypeInfo::GetName() const
{
  return "IAiReconDB";
}

/**
 * Sets reflected size to `sizeof(IAiReconDB)`, runs base `RType::Init()`,
 * then closes registration with `Finish()`.
 */
void IAiReconDBTypeInfo::Init()
{
  size_ = sizeof(IAiReconDB);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs the `IAiReconDBTypeInfo` helper and installs process-exit cleanup.
 */
void moho::register_IAiReconDBTypeInfo()
{
  (void)AcquireIAiReconDBTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IAiReconDBTypeInfo_254042,
  moho::register_IAiReconDBTypeInfo
)
