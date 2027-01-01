// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// What lies in the whole project: the names of all files, and the facts of those that a reader knows, put once in the
// order in which every module asks for them.
#pragma once

#include "core/evidence/file-names/FileNames.h"
#include "core/evidence/project/FactsByName.h"
#include "core/facts/kinds/definitions/DefinitionFact.h"
#include "core/facts/kinds/hand-links/HandLinkFact.h"
#include "core/facts/kinds/header-macros/HeaderMacroFact.h"
#include "core/facts/kinds/includes/IncludeFact.h"
#include "core/facts/kinds/language-modules/LanguageModuleFact.h"
#include "core/facts/kinds/types/TypeFact.h"
#include "core/facts/table/FactTable.h"
#include "core/model/names/NamePool.h"

#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace architecture_guard
{
  struct ProjectFile
  {
    std::string path; ///< From the project's root.
    FileId id;        ///< Under which its facts stand on the shelf.
  };

  /**
   * A link in the file system, which shows what lies in another place.
   */
  struct ProjectLink
  {
    std::string path;
    std::string target; ///< As the link of a FileSight.
  };

  class Project
  {
  public:
    /**
     * @param paths All files of the project that are there, from its root and in order.
     * @param files Those that a reader knows, in modules and outside of them.
     * @param facts Has to stay as it is for as long as this is asked.
     */
    Project(
      std::vector<std::string> paths,
      std::vector<ProjectFile> files,
      std::vector<ProjectLink> links,
      const NamePool& names,
      const FactShelf& facts
    );
    Project(const Project&) = delete; ///< `Found` looks into the paths of this one.
    Project& operator=(const Project&) = delete;

    const std::vector<std::string>& Paths() const;
    const std::vector<ProjectFile>& Files() const;
    const std::vector<ProjectLink>& Links() const;
    /**
     * All paths by their ends. A file goes by its place in `Paths`.
     */
    const FileNames& Found() const;

    /**
     * What the includes write that end in `lastName`, which is in small letters.
     */
    std::span<const std::pair<std::string, Name>> WrittenWith(std::string_view lastName) const;
    /**
     * By what they write. Those by a macro stand in `IncludesByMacro`.
     */
    const FactsByName<IncludeFact>& Includes() const;
    std::span<const FactOfAFile<IncludeFact>> IncludesByMacro() const;
    const FactsByName<HeaderMacroFact>& HeaderMacros() const;
    std::span<const FactOfAFile<LanguageModuleFact>> LanguageModules() const;

    const FactsByName<HandLinkFact>& HandLinks() const; ///< By `what`.
    const FactsByName<HandLinkFact>& HandLinksByWhole() const;
    std::span<const FactOfAFile<HandLinkFact>> LinkerNames() const; ///< They stand in neither of the two above.
    const FactsByName<DefinitionFact>& Definitions() const;
    const FactsByName<TypeFact>& Types() const;

  private:
    struct Rows; ///< The facts file by file, on their way into the order of names.
    /**
     * @param files A reference, so that the rows can be read from it before it is moved.
     */
    Project(
      std::vector<std::string> paths,
      std::vector<ProjectFile>&& files,
      std::vector<ProjectLink> links,
      const NamePool& names,
      Rows rows
    );

    std::vector<std::string> paths_;
    std::vector<ProjectFile> files_;
    std::vector<ProjectLink> links_;
    FileNames found_;
    std::vector<FactOfAFile<IncludeFact>> includesByMacro_;
    std::vector<FactOfAFile<LanguageModuleFact>> languageModules_;
    std::vector<FactOfAFile<HandLinkFact>> linkerNames_;
    FactsByName<IncludeFact> includes_;
    FactsByName<HeaderMacroFact> headerMacros_;
    FactsByName<HandLinkFact> handLinks_;
    FactsByName<HandLinkFact> handLinksByWhole_;
    FactsByName<DefinitionFact> definitions_;
    FactsByName<TypeFact> types_;
    std::vector<std::pair<std::string, Name>> written_; ///< The last name of each path that an include writes.
  };
} // namespace architecture_guard
