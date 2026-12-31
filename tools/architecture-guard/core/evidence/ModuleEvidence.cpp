// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/evidence/ModuleEvidence.h"

#include "core/facts/kinds/definitions/DefinitionFact.h"
#include "core/facts/kinds/hand-links/HandLinkFact.h"
#include "core/facts/kinds/includes/IncludeFact.h"
#include "core/facts/kinds/types/TypeFact.h"
#include "core/model/paths/Paths.h"

#include <algorithm>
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
     * Whether the last steps of `path` are `end`. Some systems find a file whatever the size of its letters.
     */
    bool EndsSo(
      const std::string_view path,
      const std::string_view end
    )
    {
      return path.size() >= end.size() && (path.size() == end.size() || path[path.size() - end.size() - 1] == '/') &&
        IsSameButForCase(path.substr(path.size() - end.size()), end);
    }

    /**
     * `path` without the steps in front that only lead through folders.
     */
    std::string_view LastSteps(
      std::string_view path
    )
    {
      while (path.starts_with("./") || path.starts_with("../")) {
        path = path.substr(path.find('/') + 1);
      }
      return path;
    }

    std::pair<Reach, std::size_t> Led(
      const ModuleEvidence& module,
      const ModuleFile& from,
      const std::string_view path,
      const bool angled
    )
    {
      if (path.empty()) {
        return {Reach::Unreadable, kNone};
      }
      // From the folder of the file, but for `<>`, from the module's root, and from each folder above that.
      std::size_t found = kNone;
      const auto look = [&](const std::string_view folder) {
        const auto joined = JoinedPath(folder, path);
        const auto file = joined ? FileAt(module.files, *joined) : kNone;
        const bool another = file != kNone && found != kNone && file != found;
        found = file == kNone ? found : file;
        return another;
      };
      bool unclear = !angled && look(FolderOf(from.path));
      for (std::string_view folder = module.declaration.root;; folder = FolderOf(folder)) {
        unclear = look(folder) || unclear;
        if (folder.empty()) {
          break;
        }
      }
      if (found != kNone) {
        return {unclear ? Reach::Unclear : Reach::OwnFile, found};
      }
      std::string written(LastSteps(path));
      std::ranges::replace(written, '\\', '/');
      const auto file = std::ranges::find_if(module.files, [&](const ModuleFile& own) {
        return EndsSo(own.path, written);
      });
      return file == module.files.end()
        ? std::pair{Reach::Outside, kNone}
        : std::pair{Reach::Shortened, static_cast<std::size_t>(file - module.files.begin())};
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
     * The part that defines `what`: `from` itself, else one that it may use, else any other one, else kNone.
     */
    std::size_t OwnerOf(
      const ModuleEvidence& module,
      const std::vector<Defined>& defined,
      const Defined& what,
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
      for (const auto& each : std::ranges::equal_range(defined, what.name, {}, &Defined::name)) {
        const bool fits = each.type == what.type && (what.byBrackets || !each.byBrackets);
        if (fits && rank(each.part) > rank(owner)) {
          owner = each.part;
        }
      }
      return owner;
    }
  } // namespace

  ModuleEvidence EvidenceOf(
    const Declaration& declaration,
    const std::span<const Word> words,
    const NamePool& names,
    const FactShelf& facts,
    std::vector<ModuleFile> files
  )
  {
    ModuleEvidence module{declaration, words, names, facts, std::move(files), {}, {}};
    std::ranges::sort(module.files, {}, &ModuleFile::path);
    for (auto& file : module.files) {
      file.part = PartIn(declaration, FolderOf(InModule(declaration, file.path)));
    }
    for (std::size_t from = 0; from < module.files.size(); ++from) {
      const auto& file = module.files[from];
      if (file.part == kNone) {
        continue; // it has no permissions to judge its includes by, and is refused for its place
      }
      for (const auto& include : facts.Of<IncludeFact>(file.id)) {
        const auto [reach, to] = Led(module, file, names.Spelled(include.path), include.angled);
        module.inclusions.push_back({from, to, include.path, include.line, reach});
      }
    }
    const auto defined = DefinedOfTheDeclared(module);
    for (std::size_t from = 0; from < module.files.size(); ++from) {
      const auto& file = module.files[from];
      if (file.part == kNone) {
        continue;
      }
      for (const auto& link : facts.Of<HandLinkFact>(file.id)) {
        const auto owner = OwnerOf(module, defined, {link.what, kNone, false, !link.function}, file.part);
        if (owner != file.part) {
          module.outsideLinks.push_back({from, link.what, link.line, link.named, owner});
        }
      }
      for (const auto& type : facts.Of<TypeFact>(file.id)) {
        const auto owner = type.defined ? kNone : OwnerOf(module, defined, {type.name, kNone, true, false}, file.part);
        if (owner != kNone && owner != file.part) { // a type from outside brings no code by its name alone
          module.outsideLinks.push_back({from, type.name, type.line, true, owner});
        }
      }
    }
    return module;
  }
} // namespace architecture_guard
