// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/evidence/ModuleEvidence.h"

#include "core/evidence/Entrances.h"
#include "core/evidence/file-names/FileNames.h"
#include "core/evidence/library-headers/LibraryHeaders.h"
#include "core/facts/kinds/definitions/DefinitionFact.h"
#include "core/facts/kinds/hand-links/HandLinkFact.h"
#include "core/facts/kinds/includes/IncludeFact.h"
#include "core/facts/kinds/types/TypeFact.h"
#include "core/model/paths/Paths.h"

#include <algorithm>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

namespace architecture_guard
{
  namespace
  {
    std::size_t FileAt(
      const std::vector<ModuleFile>& files,
      const std::string_view path
    )
    {
      const auto file = std::ranges::lower_bound(files, path, {}, &ModuleFile::path);
      return file != files.end() && file->path == path ? static_cast<std::size_t>(file - files.begin()) : kNone;
    }

    /**
     * What an include leads to. Fills `fits` with the files of the module that it can mean, the likeliest first.
     */
    Reach Led(
      const ModuleEvidence& module,
      const FileNames& byName,
      const ModuleFile& from,
      const std::string_view path,
      const IncludeFact& include,
      std::vector<std::size_t>& fits
    )
    {
      fits.clear();
      if (path.empty() || include.next || include.byMacro) {
        return Reach::Unreadable;
      }
      const auto take = [&](const std::size_t file) {
        if (!std::ranges::contains(fits, file)) {
          fits.push_back(file);
        }
      };
      const auto look = [&](const std::string_view folder) {
        const auto joined = JoinedPath(folder, path);
        if (const auto file = joined ? FileAt(module.files, *joined) : kNone; file != kNone) {
          take(file);
        }
      };
      // From the folder of the file, but for `<>`, from the module's root, and from each folder above that.
      if (!include.angled) {
        look(FolderOf(from.path));
        if (!fits.empty()) {
          return Reach::OwnFile; // every compiler looks beside the file first
        }
      }
      for (std::string_view folder = module.declaration.root;; folder = FolderOf(folder)) {
        look(folder);
        if (folder.empty()) {
          break;
        }
      }
      const bool isWhole = !fits.empty();
      byName.EachThatEndsSo(LastSteps(path), take); // the order of the search paths decides between them
      if (!isWhole) {
        return fits.empty() ? Reach::Outside : Reach::Shortened;
      }
      return fits.size() == 1 ? Reach::OwnFile : Reach::Unclear;
    }

    /**
     * Whether an include that leads out of the module can mean a file of this project. A name without a folder is one
     * of the system unless its letters are the same. `<string.h>` is the library's also when a file of the project is
     * called so: only a search path that leads to the very folder of that file takes it.
     */
    bool IsInProject(
      const Project& project,
      const ModuleFile& from,
      const std::string_view path,
      const bool angled
    )
    {
      if (angled && IsOfTheStandardLibrary(path)) {
        return false;
      }
      const auto& found = project.Found();
      const auto& paths = project.Paths();
      const auto beside = JoinedPath(FolderOf(from.path), path);
      if (!angled && beside && found.Exactly(*beside) != paths.size()) {
        return true;
      }
      const auto last = LastSteps(path);
      bool fits = false;
      found.EachOfName(LastNameOf(last), [&](const std::size_t file) {
        const auto& other = paths[file];
        const bool isSame = last.contains('/') ? EndsInSteps(other, last) : last == LastNameOf(other);
        fits = fits || isSame || (!beside && EndsInSteps(last, other)); // without `beside` it begins outside
      });
      return fits;
    }

    struct Defined
    {
      Name name;
      std::size_t part;
      bool type;
      bool byBrackets;
    };

    /**
     * What the module's files define of all that they declare by hand, by its name.
     */
    std::vector<Defined> DefinedOfTheDeclared(
      const ModuleEvidence& module
    )
    {
      std::vector<Name> asked;
      for (const auto& file : module.files) {
        for (const auto& link : module.facts.Of<HandLinkFact>(file.id)) {
          asked.push_back(link.what);
          asked.push_back(link.whole);
        }
        for (const auto& type : module.facts.Of<TypeFact>(file.id)) {
          if (!type.defined) {
            asked.push_back(type.name);
          }
        }
      }
      std::ranges::sort(asked);
      std::vector<Defined> all;
      for (const auto& file : module.files) {
        if (asked.empty() || file.part == kNone) {
          continue;
        }
        for (const auto& definition : module.facts.Of<DefinitionFact>(file.id)) {
          if (std::ranges::binary_search(asked, definition.name)) {
            all.push_back({definition.name, file.part, false, definition.byBrackets});
          }
        }
        for (const auto& type : module.facts.Of<TypeFact>(file.id)) {
          if (type.defined && std::ranges::binary_search(asked, type.name)) {
            all.push_back({type.name, file.part, true, false});
          }
        }
      }
      std::ranges::stable_sort(all, {}, &Defined::name);
      return all;
    }

    /**
     * The part that defines what goes by either of `names`: `from` itself, else one that it may use, else any other
     * one, else kNone.
     */
    std::size_t OwnerOf(
      const ModuleEvidence& module,
      const std::vector<Defined>& defined,
      const std::pair<Name, Name> names,
      const bool type,
      const bool byBrackets,
      const std::size_t from
    )
    {
      const auto rank = [&](const std::size_t part) {
        const auto isUsed = [&] {
          return Permits(module.declaration, from, "use", module.declaration.parts[part].folder);
        };
        return part == kNone ? 0 : part == from ? 3 : isUsed() ? 2 : 1;
      };
      std::size_t owner = kNone;
      for (const auto name : {names.first, names.second}) {
        for (const auto& each : std::ranges::equal_range(defined, name, {}, &Defined::name)) {
          const bool fits = each.type == type && (byBrackets || !each.byBrackets);
          if (fits && rank(each.part) > rank(owner)) {
            owner = each.part;
          }
        }
      }
      return owner;
    }
  } // namespace

  std::vector<std::string_view> PathsOf(
    const std::vector<ModuleFile>& files
  )
  {
    return {std::from_range, files | std::views::transform(&ModuleFile::path)};
  }

  bool IsTest(
    const Entry& entry,
    const std::string_view path
  )
  {
    return entry.owner == Owner::Module && entry.word == "tests" && !entry.value.empty() &&
      LiesBelow(path, entry.value);
  }

  bool IsPermitted(
    const ModuleEvidence& module,
    const Entrance& entrance,
    const std::span<const std::size_t> without
  )
  {
    const bool isOfferable = entrance.to != kNone && entrance.kind != EntranceKind::Code;
    const bool isOpenToTests =
      entrance.to != kNone && entrance.kind != EntranceKind::Link && module.files[entrance.to].header;
    const auto& entries = module.declaration.entries;
    for (std::size_t at = 0; at < entries.size(); ++at) {
      const auto& entry = entries[at];
      const bool isOffered = isOfferable && entry.owner == Owner::Part && entry.word == "api" &&
        entry.at == module.files[entrance.to].part && entry.value == LastNameOf(module.files[entrance.to].path);
      const bool isOfATest = isOpenToTests && IsTest(entry, entrance.from);
      if ((isOffered || isOfATest) && !std::ranges::contains(without, at)) {
        return true;
      }
    }
    return false;
  }

  ModuleEvidence EvidenceOf(
    const Declaration& declaration,
    const std::span<const Word> words,
    const NamePool& names,
    const FactShelf& facts,
    std::vector<ModuleFile> files,
    const Project& project,
    const std::span<const Declaration* const> modules
  )
  {
    ModuleEvidence module{declaration, words, names, facts, std::move(files), {}, {}, {}, {}, {}};
    std::ranges::sort(module.files, {}, &ModuleFile::path);
    for (auto& file : module.files) {
      file.part = PartIn(declaration, FolderOf(InModule(declaration, file.path)));
    }
    const FileNames byName(PathsOf(module.files));
    std::vector<std::size_t> fits;
    for (std::size_t from = 0; from < module.files.size(); ++from) {
      const auto& file = module.files[from];
      if (file.part == kNone) {
        continue; // it has no permissions to judge its includes by, and is refused for its place
      }
      for (const auto& include : facts.Of<IncludeFact>(file.id)) {
        const auto path = names.Spelled(include.path);
        const auto reach = Led(module, byName, file, path, include, fits);
        if (reach == Reach::OwnFile || reach == Reach::Unclear) {
          for (const auto each : fits) {
            module.fits.push_back({module.inclusions.size(), each});
          }
        }
        const bool inProject = reach == Reach::Outside && IsInProject(project, file, path, include.angled);
        module.inclusions.push_back(
          {from, fits.empty() ? kNone : fits.front(), include.path, include.line, reach, inProject}
        );
      }
    }
    const auto defined = DefinedOfTheDeclared(module);
    for (std::size_t from = 0; from < module.files.size(); ++from) {
      const auto& file = module.files[from];
      if (file.part == kNone) {
        continue;
      }
      for (const auto& link : facts.Of<HandLinkFact>(file.id)) {
        if (link.linker) { // the line has another row, which is judged
          continue;
        }
        const auto owner = OwnerOf(module, defined, {link.what, link.whole}, false, !link.function, file.part);
        if (owner != file.part) {
          module.outsideLinks.push_back({from, link.what, link.line, link.named, owner});
        }
      }
      for (const auto& type : facts.Of<TypeFact>(file.id)) {
        const auto owner =
          type.defined ? kNone : OwnerOf(module, defined, {type.name, type.name}, true, false, file.part);
        if (owner != kNone && owner != file.part) { // a type from outside brings no code by its name alone
          module.outsideLinks.push_back({from, type.name, type.line, true, owner});
        }
      }
    }
    for (const auto& path : project.Paths()) {
      if (LastNameOf(path) == LastNameOf(declaration.file) && path != declaration.file) {
        module.otherFolders.emplace_back(FolderOf(path));
      }
    }
    for (const auto* const other : modules) {
      if (other->file == declaration.file) {
        continue;
      }
      for (const auto& entry : other->entries) {
        if (entry.owner == Owner::Module && entry.word == "tests" && !entry.value.empty()) {
          module.otherFolders.push_back(entry.value);
        }
      }
    }
    module.entrances = EntrancesOf(module, project);
    return module;
  }
} // namespace architecture_guard
