// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/animation/CAniPoseSharedPtrReflection.h"

#include "moho/animation/CAniPose.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace gpg
{
  gpg::RType* preregister_SharedPtrCAniPoseTypeStartup()
  {
    static RSharedPointerType<moho::CAniPose> sType;
    return &sType;
  }
} // namespace gpg

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SharedPtrCAniPoseTypeStartup_4971d6,
  gpg::preregister_SharedPtrCAniPoseTypeStartup
)
