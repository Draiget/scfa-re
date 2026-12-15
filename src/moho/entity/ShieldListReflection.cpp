// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/Shield.h"

#include "gpg/core/reflection/RListType.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace moho
{
  /**
   * The `list<Shield*>` reflection type, constructed on first call.
   */
  gpg::RType* preregister_RListType_ShieldPtr();
} // namespace moho

namespace
{
  struct ShieldPtrListReflectionBootstrap
  {
    ShieldPtrListReflectionBootstrap()
    {
      (void)moho::preregister_RListType_ShieldPtr();
    }
  };

  [[maybe_unused]] ShieldPtrListReflectionBootstrap gShieldPtrListReflectionBootstrap;
} // namespace

namespace moho
{
  /**
   * Constructs the `gpg::RListType<moho::Shield*>` static (`Sim::mShields`), which preregisters it for
   * `typeid(fa::list<moho::Shield*>)`, and returns it.
   */
  gpg::RType* preregister_RListType_ShieldPtr()
  {
    static gpg::RListType<moho::Shield*> typeInfo;
    return &typeInfo;
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_RListType_ShieldPtr_095a6f,
  moho::preregister_RListType_ShieldPtr
)
