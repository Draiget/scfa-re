// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/IAiFormationDBTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiFormationDB.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] IAiFormationDBTypeInfo* AcquireIAiFormationDBTypeInfo()
  {
    static IAiFormationDBTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

/**
 * Preregisters `IAiFormationDB` RTTI so lookup resolves to this type helper.
 */
IAiFormationDBTypeInfo::IAiFormationDBTypeInfo()
{
  gpg::PreRegisterRType(typeid(IAiFormationDB), this);
}

IAiFormationDBTypeInfo::~IAiFormationDBTypeInfo() = default;

const char* IAiFormationDBTypeInfo::GetName() const
{
  return "IAiFormationDB";
}

void IAiFormationDBTypeInfo::Init()
{
  size_ = sizeof(IAiFormationDB);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs startup-owned `IAiFormationDBTypeInfo` storage and installs
 * process-exit cleanup.
 */
void moho::register_IAiFormationDBTypeInfo()
{
  (void)AcquireIAiFormationDBTypeInfo();
}

namespace
{
  struct IAiFormationDBTypeInfoBootstrap
  {
    IAiFormationDBTypeInfoBootstrap()
    {
      (void)moho::register_IAiFormationDBTypeInfo();
    }
  };

  [[maybe_unused]] IAiFormationDBTypeInfoBootstrap gIAiFormationDBTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IAiFormationDBTypeInfo_86cce9,
  moho::register_IAiFormationDBTypeInfo
)
