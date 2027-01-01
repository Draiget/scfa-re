// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// Finds the modules of a project, and the facts of their files and of all code around them.
#pragma once

#include "application/outcome/Outcome.h"
#include "application/ports/outbound/FactStore.h"
#include "application/ports/outbound/LanguageReader.h"
#include "application/ports/outbound/SourceTree.h"
#include "core/evidence/ModuleEvidence.h"
#include "core/evidence/project/Project.h"
#include "core/facts/table/FactTable.h"
#include "core/model/declaration/Declaration.h"
#include "core/model/names/NamePool.h"

#include <span>
#include <string>
#include <vector>

namespace architecture_guard
{
  struct GatheredModule
  {
    Declaration declaration;
    std::vector<ModuleFile> files;
  };

  struct Gathered
  {
    std::vector<std::string> listed; ///< The names of all files that are there.
    std::vector<ProjectFile> files;  ///< Every one that a reader knows, in modules and outside of them.
    std::vector<ProjectLink> links;
    NamePool names;
    FactShelf facts;
    std::vector<GatheredModule> modules;
  };

  /**
   * @param store May be null.
   * @param outcome Takes the counts, and each file that could not be read.
   */
  Gathered Gather(SourceTree& tree, std::span<const LanguageReader* const> readers, FactStore* store, Outcome& outcome);
} // namespace architecture_guard
