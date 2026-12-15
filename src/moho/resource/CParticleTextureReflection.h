// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CParticleTexture;
}

namespace gpg
{
  /**
   * Builds one typed reflection reference for a `CParticleTexture*` lane,
   * resolving derived runtime type + base adjustment when needed.
   */
  gpg::RRef* RRef_CParticleTexture(gpg::RRef* outRef, moho::CParticleTexture* value);

} // namespace gpg
