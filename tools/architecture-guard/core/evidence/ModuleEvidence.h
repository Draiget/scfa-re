// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// All that a rule may look at: one module's declaration, its files, and the facts of those files with each include
// already led to the file that it means. It is worked out once for a module, and every rule reads the same rows.
#pragma once

#include "core/evidence/project/Project.h"
#include "core/facts/table/FactTable.h"
#include "core/model/declaration/Declaration.h"
#include "core/model/names/NamePool.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace architecture_guard
{
  struct ModuleFile
  {
    std::string path;    ///< From the project's root.
    FileId id;           ///< Under which its facts stand on the shelf.
    bool link;           ///< A link in the file system, which shows a file of another place.
    bool read;           ///< Whether a reader knows its language.
    bool header = false; ///< Whether others take it in for what it declares.
    std::size_t part = kNone;
  };

  /**
   * What an include leads to.
   */
  enum class Reach : std::uint8_t
  {
    OwnFile,
    Outside,
    Unreadable, ///< Nobody can read which file the line names.
    Unclear,    ///< More than one file of the module fits, and the search paths of a compiler choose.
    Shortened   ///< No file from here, but a file of the module ends so: only a compiler's search path knows.
  };

  struct Inclusion
  {
    std::size_t from; ///< Which file.
    std::size_t to;   ///< Which file, for OwnFile and Shortened.
    Name path;
    int line;
    Reach reach;
    bool inProject = false; ///< For Outside: whether a file of this project can be meant.
  };

  /**
   * A file of the module that an inclusion may mean: one row for an OwnFile, more for an Unclear one.
   */
  struct Fit
  {
    std::size_t inclusion;
    std::size_t file;
  };

  /**
   * A declaration by hand whose other side does not lie in the same part.
   */
  struct OutsideLink
  {
    std::size_t from; ///< Which file.
    Name what;
    int line;
    bool named;                ///< Whether `what` tells it from every other one.
    std::size_t owner = kNone; ///< The part that defines it, or kNone when it lies outside the module.
  };

  enum class EntranceKind : std::uint8_t
  {
    Header,     ///< An include, or an `import` of a header.
    Macro,      ///< An include of a macro that names a header.
    Unfollowed, ///< An include of a macro that puts its header together, so that it can be any.
    Code,       ///< A function or variable, declared by hand.
    Type,       ///< A type, named as one without its header.
    Link        ///< A link in the file system.
  };

  /**
   * A place outside the module that reaches one of its files, or a place in the module that reaches one of its tests.
   */
  struct Entrance
  {
    std::string from; ///< The path of the file there, from the project's root.
    int line;
    EntranceKind kind;
    std::size_t to; ///< Which file, or kNone for all of them.
    bool certain;   ///< Whether nothing else can be meant.
    std::string
      proof{}; ///< Instead of a file of the module: one of its tests, or their folder, from the project's root.

    bool operator==(const Entrance&) const = default;
  };

  struct ModuleEvidence
  {
    const Declaration& declaration;
    std::span<const Word> words; ///< Those that the rules bring.
    const NamePool& names;
    const FactShelf& facts;
    std::vector<ModuleFile> files; ///< By their paths.
    std::vector<Inclusion> inclusions;
    std::vector<Fit> fits;
    std::vector<OutsideLink> outsideLinks;
    std::vector<Entrance> entrances;
    /**
     * Those that belong to another module, from the project's root: the one that it lies in, and those of its tests.
     */
    std::vector<std::string> otherFolders;

    const Part& PartOf(
      const std::size_t file
    ) const
    {
      return declaration.parts[files[file].part];
    }
  };

  std::vector<std::string_view> PathsOf(const std::vector<ModuleFile>& files);

  /**
   * Whether the declaration permits `entrance`: to a header that the module offers, or as one of a test to any header.
   * What is offered is offered by its header, so a declaration by hand needs the latter. `tests` opens no way for
   * others, so a link in the folder of the tests is judged like any other one.
   * @param without Entries, by their places, that count as not written.
   */
  bool IsPermitted(const ModuleEvidence& module, const Entrance& entrance, std::span<const std::size_t> without = {});

  /**
   * Whether `entry` says that the file at `path`, outside the module, is one of its tests.
   */
  bool IsTest(const Entry& entry, std::string_view path);

  /**
   * @param files Those below the module's root, but for its declaration.
   * @param modules The declarations of all modules in the project. Whether this one is among them makes no difference.
   */
  ModuleEvidence EvidenceOf(
    const Declaration& declaration,
    std::span<const Word> words,
    const NamePool& names,
    const FactShelf& facts,
    std::vector<ModuleFile> files,
    const Project& project,
    std::span<const Declaration* const> modules
  );
} // namespace architecture_guard
