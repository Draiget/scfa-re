// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/evidence/project/Project.h"

#include "core/model/paths/Paths.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace architecture_guard
{
  struct Project::Rows
  {
    std::vector<FactOfAFile<IncludeFact>> includes;
    std::vector<FactOfAFile<IncludeFact>> includesByMacro;
    std::vector<FactOfAFile<HeaderMacroFact>> headerMacros;
    std::vector<FactOfAFile<LanguageModuleFact>> languageModules;
    std::vector<FactOfAFile<HandLinkFact>> handLinks;
    std::vector<FactOfAFile<HandLinkFact>> linkerNames;
    std::vector<FactOfAFile<DefinitionFact>> definitions;
    std::vector<FactOfAFile<TypeFact>> types;

    Rows(
      const std::vector<ProjectFile>& files,
      const FactShelf& facts
    )
    {
      for (std::uint32_t at = 0; at < files.size(); ++at) {
        const auto id = files[at].id;
        for (const auto& fact : facts.Of<IncludeFact>(id)) {
          (fact.byMacro ? includesByMacro : includes).push_back({&fact, at});
        }
        for (const auto& fact : facts.Of<HandLinkFact>(id)) {
          (fact.linker ? linkerNames : handLinks).push_back({&fact, at});
        }
        const auto all = [&]<class Fact>(std::vector<FactOfAFile<Fact>>& rows) {
          for (const auto& fact : facts.Of<Fact>(id)) {
            rows.push_back({&fact, at});
          }
        };
        all(headerMacros);
        all(languageModules);
        all(definitions);
        all(types);
      }
    }
  };

  Project::Project(
    std::vector<std::string> paths,
    std::vector<ProjectFile> files,
    std::vector<ProjectLink> links,
    const NamePool& names,
    const FactShelf& facts
  )
    : Project(std::move(paths), std::move(files), std::move(links), names, Rows(files, facts))
  {}

  Project::Project(
    std::vector<std::string> paths,
    std::vector<ProjectFile>&& files,
    std::vector<ProjectLink> links,
    const NamePool& names,
    Rows rows
  )
    : paths_(std::move(paths))
    , files_(std::move(files))
    , links_(std::move(links))
    , found_({paths_.begin(), paths_.end()})
    , includesByMacro_(std::move(rows.includesByMacro))
    , languageModules_(std::move(rows.languageModules))
    , linkerNames_(std::move(rows.linkerNames))
    , includes_(
        rows.includes,
        names.Size(),
        [](const IncludeFact& fact) {
          return fact.path;
        }
      )
    , headerMacros_(
        rows.headerMacros,
        names.Size(),
        [](const HeaderMacroFact& fact) {
          return fact.macro;
        }
      )
    , handLinks_(
        rows.handLinks,
        names.Size(),
        [](const HandLinkFact& fact) {
          return fact.what;
        }
      )
    , handLinksByWhole_(
        rows.handLinks,
        names.Size(),
        [](const HandLinkFact& fact) {
          return fact.whole;
        }
      )
    , definitions_(
        rows.definitions,
        names.Size(),
        [](const DefinitionFact& fact) {
          return fact.name;
        }
      )
    , types_(rows.types, names.Size(), [](const TypeFact& fact) {
      return fact.name;
    })
  {
    for (std::uint32_t at = 0; at < names.Size(); ++at) {
      if (const Name path{at}; !includes_.Of(path).empty()) {
        written_.emplace_back(InSmallLetters(LastNameOf(LastSteps(names.Spelled(path)))), path);
      }
    }
    std::ranges::sort(written_);
  }

  const std::vector<std::string>& Project::Paths() const
  {
    return paths_;
  }

  const std::vector<ProjectFile>& Project::Files() const
  {
    return files_;
  }

  const std::vector<ProjectLink>& Project::Links() const
  {
    return links_;
  }

  const FileNames& Project::Found() const
  {
    return found_;
  }

  std::span<const std::pair<std::string, Name>> Project::WrittenWith(
    const std::string_view lastName
  ) const
  {
    return std::ranges::equal_range(written_, lastName, {}, &std::pair<std::string, Name>::first);
  }

  const FactsByName<IncludeFact>& Project::Includes() const
  {
    return includes_;
  }

  std::span<const FactOfAFile<IncludeFact>> Project::IncludesByMacro() const
  {
    return includesByMacro_;
  }

  const FactsByName<HeaderMacroFact>& Project::HeaderMacros() const
  {
    return headerMacros_;
  }

  std::span<const FactOfAFile<LanguageModuleFact>> Project::LanguageModules() const
  {
    return languageModules_;
  }

  const FactsByName<HandLinkFact>& Project::HandLinks() const
  {
    return handLinks_;
  }

  const FactsByName<HandLinkFact>& Project::HandLinksByWhole() const
  {
    return handLinksByWhole_;
  }

  std::span<const FactOfAFile<HandLinkFact>> Project::LinkerNames() const
  {
    return linkerNames_;
  }

  const FactsByName<DefinitionFact>& Project::Definitions() const
  {
    return definitions_;
  }

  const FactsByName<TypeFact>& Project::Types() const
  {
    return types_;
  }
} // namespace architecture_guard
