// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// Where code outside a module reaches into it.
#pragma once

#include "core/evidence/ModuleEvidence.h"
#include "core/evidence/project/Project.h"

#include <vector>

namespace architecture_guard
{
  /**
   * Worked out from the files of `module` and those of `project` around them, whatever other rows `module` has.
   */
  std::vector<Entrance> EntrancesOf(const ModuleEvidence& module, const Project& project);
} // namespace architecture_guard
