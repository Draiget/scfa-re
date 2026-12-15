// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"
#include "moho/sim/CInfluenceMap.h"

namespace moho
{
  struct SThreatSerializer : gpg::SerSaveLoadHelper<SThreat>
  {};
} // namespace moho
