// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "application/run/gather/Gather.h"

#include "core/facts/kinds/declaration-lines/DeclarationLineFact.h"
#include "core/model/declaration-text/DeclarationText.h"
#include "core/model/paths/Paths.h"

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <utility>

namespace architecture_guard
{
  namespace
  {
    /**
     * Reads the files that are asked for. Made when each reader has laid its tables.
     */
    class FileFacts
    {
    public:
      FileFacts(
        SourceTree& tree,
        const std::span<const LanguageReader* const> readers,
        FactStore* const store,
        Gathered& gathered,
        Outcome& outcome
      )
        : tree_(tree)
        , readers_(readers)
        , store_(store)
        , recalled_(store == nullptr ? nullptr : store->Open(gathered.names, gathered.facts))
        , gathered_(gathered)
        , outcome_(outcome)
      {}

      bool Reads(
        const std::string_view path
      ) const
      {
        return std::ranges::any_of(readers_, [&](const LanguageReader* each) {
          return each->Reads(path);
        });
      }

      /**
       * The file with its facts on the shelf, when it has any. Each file is asked for once.
       */
      ModuleFile Of(
        const std::string& path,
        const FileKind kind,
        const FilePlace place
      )
      {
        const FileId id{static_cast<std::uint32_t>(files_.size())};
        files_.push_back({path, {}, id});
        ModuleFile file{path, id, kind != FileKind::Plain, Reads(path)};
        file.header = std::ranges::any_of(readers_, [&](const LanguageReader* each) {
          return each->IsHeader(path);
        });
        if (!file.link && file.read) {
          Fill(files_.back(), place);
        }
        return file;
      }

      void Keep()
      {
        if (store_ != nullptr && outcome_.counts.read != 0) {
          std::erase_if(files_, [](const KeptFile& file) {
            return file.state.empty();
          });
          store_->Keep(files_, gathered_.names, gathered_.facts);
        }
      }

    private:
      /**
       * Names the place, too: a file that comes to lie in a module has to be read again for more.
       */
      std::string StateOf(
        const std::string& path,
        const FilePlace place
      )
      {
        auto state = store_ == nullptr ? std::string{} : tree_.StateOf(path);
        return state.empty() || place == FilePlace::InModule ? state : state + " around";
      }

      void Fill(
        KeptFile& file,
        const FilePlace place
      )
      {
        const auto state = StateOf(file.path, place);
        file.state = state;
        if (recalled_ != nullptr && !state.empty() && recalled_->Recall(file)) {
          return;
        }
        ++outcome_.counts.read;
        const auto text = tree_.Text(file.path);
        if (!text || text->contains('\0')) { // no text of ours: UTF-16, or no text at all
          outcome_.hindrances.push_back({Obstacle::UnreadFile, file.path});
          file.state.clear();
          return;
        }
        for (const auto* reader : readers_) { // each finds facts of its own kinds
          if (reader->Reads(file.path)) {
            reader->Read(*text, file.id, place, gathered_.names, gathered_.facts);
          }
        }
        if (!state.empty() && StateOf(file.path, place) != state) {
          file.state.clear(); // somebody wrote it meanwhile: the text may be of either state
        }
      }

      SourceTree& tree_;
      std::span<const LanguageReader* const> readers_;
      FactStore* store_;
      std::unique_ptr<FactSession> recalled_; ///< Null without a store.
      Gathered& gathered_;
      Outcome& outcome_;
      std::vector<KeptFile> files_; ///< Its places are the numbers of the files.
    };

    Declaration DeclarationOf(
      const std::string& path,
      const FileId file,
      const Gathered& gathered
    )
    {
      std::vector<DeclarationLine> lines;
      for (const auto& line : gathered.facts.Of<DeclarationLineFact>(file)) {
        lines.push_back({gathered.names.Spelled(line.text), line.line});
      }
      return DeclarationFrom(path, lines);
    }

    /**
     * What lies where before anything is read: deletions that nobody has committed are left out of `listed`.
     */
    std::vector<FileSight> SightsOf(
      std::vector<std::string>& listed,
      SourceTree& tree
    )
    {
      std::vector<FileSight> sights;
      std::erase_if(listed, [&](const std::string& path) {
        auto sight = tree.Look(path);
        const bool isGone = sight.kind == FileKind::Gone;
        if (!isGone) {
          sights.push_back(std::move(sight));
        }
        return isGone;
      });
      return sights;
    }
  } // namespace

  Gathered Gather(
    SourceTree& tree,
    const std::span<const LanguageReader* const> readers,
    FactStore* const store,
    Outcome& outcome
  )
  {
    Gathered gathered;
    for (const auto* reader : readers) {
      reader->Lay(gathered.facts);
    }
    gathered.listed = tree.Names();
    outcome.counts.listed = gathered.listed.size();
    auto sights = SightsOf(gathered.listed, tree);
    const auto& names = gathered.listed;
    FileFacts facts(tree, readers, store, gathered, outcome);
    std::vector<ModuleFile> declarations; // in the order of the modules
    for (std::size_t at = 0; at < names.size(); ++at) {
      if (const auto last = LastNameOf(names[at]); last == kDeclarationFile) {
        declarations.push_back(facts.Of(names[at], sights[at].kind, FilePlace::InModule));
        gathered.modules.push_back({DeclarationOf(names[at], declarations.back().id, gathered), {}});
      } else if (IsSameButForCase(last, kDeclarationFile)) {
        outcome.hindrances.push_back({Obstacle::MisspelledDeclaration, names[at]});
      }
    }
    for (std::size_t at = 0; at < names.size(); ++at) {
      const auto& name = names[at];
      auto& [kind, target] = sights[at];
      const auto own = std::ranges::find(declarations, name, &ModuleFile::path);
      const bool isInModule = std::ranges::any_of(gathered.modules, [&](const GatheredModule& module) {
        return LiesBelow(name, module.declaration.root);
      });
      if (kind == FileKind::Link && !target.empty()) {
        gathered.links.push_back({name, std::move(target)});
      } else if (kind == FileKind::Link && !isInModule) { // one in a module is refused, whatever it shows
        outcome.hindrances.push_back({Obstacle::UnreadLink, name});
      }
      if (!isInModule && (kind != FileKind::Plain || !facts.Reads(name))) {
        continue;
      }
      const auto file =
        own != declarations.end() ? *own : facts.Of(name, kind, isInModule ? FilePlace::InModule : FilePlace::Around);
      ++(isInModule ? outcome.counts.looked : outcome.counts.around);
      if (file.read && !file.link) {
        gathered.files.push_back({name, file.id});
      }
      for (auto& module : gathered.modules) {
        if (name != module.declaration.file && LiesBelow(name, module.declaration.root)) {
          module.files.push_back(file);
        }
      }
    }
    facts.Keep();
    return gathered;
  }
} // namespace architecture_guard
