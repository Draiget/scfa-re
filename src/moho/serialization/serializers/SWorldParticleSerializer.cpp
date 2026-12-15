// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include <cstddef>
#include "gpg/core/reflection/Reflection.h"
#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "moho/particles/SWorldParticle.h"

namespace
{

  /**
   * Default-constructs the `gpg::SerHelperBase` base and binds the
   * load/save callback fields (vtable slot 0 `Init()` dispatched later by
   * `gpg::SerHelperBase::InitNewHelpers`). The previous raw-struct stand-in
   * for this helper required an explicit
   * `register_SWorldParticleBlendModePrimitiveSerializer()` call from a
   * bootstrap struct to run its equivalent logic; the real binary never
   * does that -- the global's own dynamic initializer is the entire
   * registration.
   *
   * Doxygen block on `gpg::PrimitiveSerHelper` in Reflection.h.
   *
   * No dead low-address duplicate found for this one.
   */
  gpg::PrimitiveSerHelper<moho::SWorldParticle::BlendMode, int> gSWorldParticleBlendModePrimitiveSerializer;

  /**
   * Default-constructs the `gpg::SerHelperBase` base and binds the load/save
   * callback fields (vtable slot 0 `Init()` dispatched later by
   * `gpg::SerHelperBase::InitNewHelpers`).
   *
   * Doxygen block on `gpg::PrimitiveSerHelper` in Reflection.h.
   *
   * No dead low-address duplicate found for this one.
   */
  gpg::PrimitiveSerHelper<moho::SWorldParticle::ZMode, int> gSWorldParticleZModePrimitiveSerializer;

} // namespace

namespace moho
{
} // namespace moho
