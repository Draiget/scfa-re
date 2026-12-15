// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/IAiBuilderTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiBuilder.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] IAiBuilderTypeInfo* AcquireIAiBuilderTypeInfo()
  {
    static IAiBuilderTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

/**
 * Preregisters `IAiBuilder` RTTI so lookup resolves to this type helper.
 */
IAiBuilderTypeInfo::IAiBuilderTypeInfo()
{
  gpg::PreRegisterRType(typeid(IAiBuilder), this);
}

IAiBuilderTypeInfo::~IAiBuilderTypeInfo() = default;

const char* IAiBuilderTypeInfo::GetName() const
{
  return "IAiBuilder";
}

void IAiBuilderTypeInfo::Init()
{
  size_ = sizeof(IAiBuilder);
  gpg::RType::Init();
  Finish();
}

/**
 * Constructs startup-owned `IAiBuilderTypeInfo` storage and installs
 * process-exit cleanup.
 */
void moho::register_IAiBuilderTypeInfo()
{
  (void)AcquireIAiBuilderTypeInfo();
}

namespace
{
  struct IAiBuilderTypeInfoBootstrap
  {
    IAiBuilderTypeInfoBootstrap()
    {
      (void)moho::register_IAiBuilderTypeInfo();
    }
  };

  [[maybe_unused]] IAiBuilderTypeInfoBootstrap gIAiBuilderTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IAiBuilderTypeInfo_d780e1,
  moho::register_IAiBuilderTypeInfo
)
