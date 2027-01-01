// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/evidence/Entrances.h"

#include "core/evidence/file-names/FileNames.h"
#include "core/evidence/linker-names/LinkerNames.h"
#include "core/evidence/project/Project.h"
#include "core/facts/kinds/definitions/DefinitionFact.h"
#include "core/facts/kinds/hand-links/HandLinkFact.h"
#include "core/facts/kinds/header-macros/HeaderMacroFact.h"
#include "core/facts/kinds/includes/IncludeFact.h"
#include "core/facts/kinds/language-modules/LanguageModuleFact.h"
#include "core/facts/kinds/types/TypeFact.h"
#include "core/model/paths/Paths.h"

#include <algorithm>
#include <string>
#include <string_view>
#include <utility>

namespace architecture_guard
{
  namespace
  {
    constexpr std::string_view kOfAName = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

    /**
     * Something that a file of the module defines and others can declare by hand.
     */
    struct Defined
    {
      Name name;
      std::size_t file;
      bool type;
      bool byBrackets;
    };

    std::vector<Defined> DefinedIn(
      const ModuleEvidence& module
    )
    {
      std::vector<Defined> all;
      for (std::size_t at = 0; at < module.files.size(); ++at) {
        const auto& file = module.files[at];
        for (const auto& definition : module.facts.Of<DefinitionFact>(file.id)) {
          all.push_back({definition.name, at, false, definition.byBrackets});
        }
        for (const auto& type : module.facts.Of<TypeFact>(file.id)) {
          if (type.defined) {
            all.push_back({type.name, at, true, false});
          }
        }
      }
      std::ranges::stable_sort(all, {}, &Defined::name);
      return all;
    }

    /**
     * The files that nobody outside may take in unasked: those of the module, and behind them, those of its tests,
     * which may reach inside.
     */
    std::vector<std::string_view> Kept(
      const ModuleEvidence& module,
      const Project& project
    )
    {
      auto kept = PathsOf(module.files);
      for (const auto& entry : module.declaration.entries) {
        if (entry.word != "tests") {
          continue;
        }
        for (const std::string_view path : project.Paths()) {
          if (IsTest(entry, path) && !LiesBelow(path, module.declaration.root)) {
            kept.push_back(path);
          }
        }
      }
      return kept;
    }

    /**
     * Whether one of the two is or holds the other one.
     */
    bool Share(
      const std::string_view one,
      const std::string_view other
    )
    {
      const auto first = InSmallLetters(one);
      const auto second = InSmallLetters(other);
      return first == second || LiesBelow(first, second) || LiesBelow(second, first);
    }

    /**
     * What an include writes, without the macros on the way to it.
     */
    struct Written
    {
      std::string_view path;
      bool angled;
      bool next;
    };

    /**
     * Finds all places around one module that reach a file of it, and those in it that reach one of its tests. It goes
     * by the names of the module, so that the rest of the project costs nothing.
     */
    class Surroundings
    {
    public:
      Surroundings(
        const ModuleEvidence& module,
        const Project& project
      )
        : module_(module)
        , project_(project)
        , keptPaths_(Kept(module, project))
        , kept_(keptPaths_)
        , defined_(DefinedIn(module))
      {}

      std::vector<Entrance> Entrances()
      {
        Includes();
        for (const auto& [include, file] : project_.IncludesByMacro()) {
          std::vector<Name> known;
          ByMacro(include->path, {&project_.Files()[file], include->line, EntranceKind::Macro}, *include, known);
        }
        for (const auto& [import, file] : project_.LanguageModules()) {
          Import({&project_.Files()[file], import->line, EntranceKind::Header}, *import);
        }
        Declarations();
        for (const auto& [link, file] : project_.LinkerNames()) {
          for (const auto& spelled : NamesOfSymbol(module_.names.Spelled(link->what))) {
            if (const auto name = module_.names.Known(spelled)) {
              ByHand(project_.Files()[file], {*name, *name}, link->line, false, false);
            }
          }
        }
        for (const auto& link : project_.Links()) {
          Link(link);
        }
        return std::move(entrances_);
      }

    private:
      /**
       * The line that takes something in.
       */
      struct Place
      {
        const ProjectFile* file;
        int line;
        EntranceKind kind;
      };

      bool IsOutside(
        const std::string_view path
      ) const
      {
        return !LiesBelow(path, module_.declaration.root);
      }

      bool IsOfTheTests(
        const std::string_view path
      ) const
      {
        return std::ranges::any_of(module_.declaration.entries, [&](const Entry& entry) {
          return IsTest(entry, path);
        });
      }

      void Add(
        Entrance entrance
      )
      {
        if (!std::ranges::contains(entrances_, entrance)) { // both ways of an #if can end in the same place
          entrances_.push_back(std::move(entrance));
        }
      }

      /**
       * Whoever is no test may take in none of the tests. The files of the module belong to that too; what they take
       * in of each other is judged by the parts.
       * @param kept A place among `kept_`.
       */
      void Add(
        const Place& from,
        const std::size_t kept,
        const bool certain
      )
      {
        if (kept < module_.files.size()) {
          if (IsOutside(from.file->path)) {
            Add({from.file->path, from.line, from.kind, kept, certain});
          }
        } else if (!IsOfTheTests(from.file->path)) {
          Add({from.file->path, from.line, from.kind, kNone, certain, std::string(keptPaths_[kept])});
        }
      }

      void Includes()
      {
        std::vector<std::string> names;
        for (const auto path : keptPaths_) {
          names.push_back(InSmallLetters(LastNameOf(path)));
        }
        std::ranges::sort(names);
        names.erase(std::ranges::unique(names).begin(), names.end());
        for (const auto& name : names) {
          for (const auto& [last, path] : project_.WrittenWith(name)) {
            for (const auto& [include, file] : project_.Includes().Of(path)) {
              Header(
                {&project_.Files()[file], include->line, EntranceKind::Header},
                {module_.names.Spelled(path), include->angled, include->next}
              );
            }
          }
        }
      }

      void Header(
        const Place& from,
        const Written& written
      )
      {
        const auto& found = project_.Found();
        if (!written.angled && !written.next) {
          const auto beside = JoinedPath(FolderOf(from.file->path), written.path);
          if (beside && found.Exactly(*beside) != project_.Paths().size()) { // every compiler looks there first
            if (const auto file = kept_.Exactly(*beside); file != keptPaths_.size()) {
              Add(from, file, true);
            }
            return;
          }
        }
        const auto last = LastSteps(written.path);
        const bool isNameAlone = !last.contains('/');
        std::vector<std::size_t> fits;
        kept_.EachThatEndsSo(last, [&](const std::size_t file) {
          // <time.h> is a header of the system, whatever Time.h a module has.
          if (!written.angled || !isNameAlone || LastNameOf(keptPaths_[file]) == last) {
            fits.push_back(file);
          }
        });
        bool isCertain = !written.next;
        if (isNameAlone) {
          isCertain = isCertain && !written.angled && !fits.empty() && LastNameOf(keptPaths_[fits.front()]) == last;
        }
        found.EachThatEndsSo(last, [&](const std::size_t file) {
          isCertain = isCertain && kept_.Exactly(project_.Paths()[file]) != keptPaths_.size();
        });
        if (fits.empty()) { // a path that begins further outside than the project, or at a disk
          fits = At(last);
        }
        const auto isOfTheModule = [&](const std::size_t file) {
          return file < module_.files.size();
        };
        if (!IsOutside(from.file->path) && std::ranges::any_of(fits, isOfTheModule)) {
          return; // it means a file of its own
        }
        for (const auto file : fits) {
          Add(from, file, isCertain && fits.size() == 1);
        }
      }

      /**
       * The files that lie at `path` in a project that lies somewhere else.
       */
      std::vector<std::size_t> At(
        const std::string_view path
      ) const
      {
        std::vector<std::size_t> fits;
        kept_.EachOfName(LastNameOf(path), [&](const std::size_t file) {
          if (EndsInSteps(path, keptPaths_[file])) {
            fits.push_back(file);
          }
        });
        return fits;
      }

      /**
       * Follows `macro` through all that the project defines it as. One that the project does not define is a
       * library's.
       * @param known Those on the way here.
       */
      void ByMacro(
        const Name macro,
        const Place& from,
        const IncludeFact& include,
        std::vector<Name>& known
      )
      {
        if (std::ranges::contains(known, macro)) {
          return;
        }
        known.push_back(macro);
        const auto unfollowed = [&] {
          Unfollowed(from);
        };
        if (module_.names.Spelled(macro).empty()) {
          unfollowed();
          return;
        }
        for (const auto& [header, file] : project_.HeaderMacros().Of(macro)) {
          const auto path = module_.names.Spelled(header->path);
          if (header->through) {
            ByMacro(header->path, from, include, known);
          } else if (path.empty() || (header->angled && NamesAMacro(path))) {
            unfollowed();
          } else {
            Header(from, {path, header->angled, include.next});
          }
        }
      }

      /**
       * Takes down a line that can take in any file. One of the module itself is refused by the rules of its inside.
       */
      void Unfollowed(
        const Place& from
      )
      {
        if (IsOutside(from.file->path)) {
          Add({from.file->path, from.line, EntranceKind::Unfollowed, kNone, false});
        }
      }

      /**
       * Whether a piece of `path` is a macro: in a text between `<>` they are replaced.
       */
      bool NamesAMacro(
        const std::string_view path
      ) const
      {
        if (path.contains('(')) { // as a macro with parameters is written
          return true;
        }
        for (std::size_t at = 0; (at = path.find_first_of(kOfAName, at)) != std::string_view::npos;) {
          const auto end = std::min(path.find_first_not_of(kOfAName, at), path.size());
          const auto name = module_.names.Known(path.substr(at, end - at));
          if (name && !project_.HeaderMacros().Of(*name).empty()) {
            return true;
          }
          at = end;
        }
        return false;
      }

      /**
       * `import "a.h";` and `import <a.h>;` take in a header too, and so does `import A;` by a macro that says one.
       */
      void Import(
        const Place& from,
        const LanguageModuleFact& import
      )
      {
        const auto said = module_.names.Spelled(import.what);
        const auto open = said.find_first_of("\"<");
        if (open == std::string_view::npos) {
          ImportByMacro({from.file, from.line, EntranceKind::Macro}, said);
          return;
        }
        const bool angled = said[open] == '<';
        const auto close = said.find(angled ? '>' : '"', open + 1);
        const auto path = said.substr(open + 1, close == std::string_view::npos ? close : close - open - 1);
        Header(from, {path, angled, false});
      }

      /**
       * @param said The whole line, as in `export import A;`. A name that is no macro of the project is that of a
       * module of the language.
       */
      void ImportByMacro(
        const Place& from,
        const std::string_view said
      )
      {
        constexpr std::string_view kImport = "import ";
        const auto import = said.find(kImport);
        if (import == std::string_view::npos) { // `export module a`
          return;
        }
        const auto what = said.substr(import + kImport.size());
        const auto end = std::min(what.find_first_not_of(kOfAName), what.size());
        const auto behind = what.substr(end);
        if (behind.starts_with('(')) {
          Unfollowed(from);
        } else if (
          const auto macro = module_.names.Known(what.substr(0, end));
          macro && (behind.empty() || behind.starts_with('['))
        ) { // `[[...]]` may follow
          std::vector<Name> known;
          ByMacro(*macro, from, {}, known);
        }
      }

      /**
       * What the files outside declare by hand or name without its header, of all that the module defines.
       */
      void Declarations()
      {
        for (auto each = defined_.begin(); each != defined_.end(); ++each) {
          if (each != defined_.begin() && std::prev(each)->name == each->name) {
            continue;
          }
          for (const auto& [type, file] : project_.Types().Of(each->name)) {
            if (!type->defined) {
              ByHand(project_.Files()[file], {type->name, type->name}, type->line, true, false);
            }
          }
          for (const auto* const rows : {&project_.HandLinks(), &project_.HandLinksByWhole()}) {
            for (const auto& [link, file] : rows->Of(each->name)) {
              ByHand(project_.Files()[file], {link->what, link->whole}, link->line, false, !link->function);
            }
          }
        }
      }

      /**
       * @param names Of something that `from` declares without its header.
       * @param variable Or what may be one, so that `T x(1);` defines it.
       */
      void ByHand(
        const ProjectFile& from,
        const std::pair<Name, Name> names,
        const int line,
        const bool type,
        const bool variable
      )
      {
        if (!IsOutside(from.path)) {
          return;
        }
        for (const auto name : {names.first, names.second}) {
          for (const auto& each : std::ranges::equal_range(defined_, name, {}, &Defined::name)) {
            if (each.type != type || (each.byBrackets && !variable)) {
              continue;
            }
            const auto [isOwn, isElsewhere] = OtherDefinitions(from, name, type, variable);
            if (!isOwn) {
              Add({from.path, line, type ? EntranceKind::Type : EntranceKind::Code, each.file, !isElsewhere});
            }
            return;
          }
        }
      }

      struct Others
      {
        bool inTheFile = false;
        bool elsewhere = false;
      };

      /**
       * Whether a file outside defines `name` too: `from` itself, which means its own one then, or another one. A
       * double in the tests of the module is none.
       */
      Others OtherDefinitions(
        const ProjectFile& from,
        const Name name,
        const bool type,
        const bool variable
      ) const
      {
        Others others;
        const auto take = [&](const ProjectFile& file) {
          if (file.path == from.path) {
            others.inTheFile = true;
          } else if (IsOutside(file.path) && !IsOfTheTests(file.path)) {
            others.elsewhere = true;
          }
        };
        if (type) {
          for (const auto& [each, file] : project_.Types().Of(name)) {
            if (each->defined) {
              take(project_.Files()[file]);
            }
          }
        } else {
          for (const auto& [each, file] : project_.Definitions().Of(name)) {
            if (variable || !each->byBrackets) {
              take(project_.Files()[file]);
            }
          }
        }
        return others;
      }

      /**
       * A link to a file shows that file; one to its folder, or to one around it, shows all of them.
       */
      void Link(
        const ProjectLink& link
      )
      {
        const auto& root = module_.declaration.root;
        const bool isOutside = IsOutside(link.path); // one of the module itself may show no test
        const ProjectFile from{link.path, {}};
        const Place place{&from, 1, EntranceKind::Link};
        const auto inside = JoinedPath({}, link.target);
        if (!inside) { // another copy of the project, or this one by a way that does not show it
          const auto fits = At(link.target);
          for (const auto file : fits) {
            Add(place, file, false);
          }
          const auto steps = InSmallLetters(link.target) + "/";
          if (isOutside && fits.empty() && steps.contains("/" + InSmallLetters(root) + "/")) {
            Add({link.path, 1, EntranceKind::Link, kNone, false});
          }
          return;
        }
        if (const auto file = kept_.At(*inside); file != keptPaths_.size()) {
          Add(place, file, true);
          return;
        }
        const bool isAll = inside->empty() || *inside == ".";
        if (isOutside && (isAll || Share(*inside, root))) {
          Add({link.path, 1, EntranceKind::Link, kNone, true});
          return;
        }
        for (const auto& entry : module_.declaration.entries) {
          const bool isTests = entry.owner == Owner::Module && entry.word == "tests" && !entry.value.empty();
          if (isTests && (isAll || Share(*inside, entry.value)) && !IsOfTheTests(link.path)) {
            Add({link.path, 1, EntranceKind::Link, kNone, true, entry.value});
          }
        }
      }

      const ModuleEvidence& module_;
      const Project& project_;
      std::vector<std::string_view> keptPaths_; ///< Those of the module by the numbers of its files, then the tests.
      FileNames kept_;
      std::vector<Defined> defined_;
      std::vector<Entrance> entrances_;
    };
  } // namespace

  std::vector<Entrance> EntrancesOf(
    const ModuleEvidence& module,
    const Project& project
  )
  {
    return Surroundings(module, project).Entrances();
  }
} // namespace architecture_guard
