// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// A small module in memory, for the samples of a rule: its declaration as text, its files, and facts of any kind.
#pragma once

#include "core/evidence/ModuleEvidence.h"
#include "core/evidence/project/Project.h"
#include "core/facts/table/FactTable.h"
#include "core/model/declaration/Declaration.h"
#include "core/model/finding/Finding.h"
#include "core/model/names/NamePool.h"

#include <concepts>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace architecture_guard
{
  class SampleModule
  {
  public:
    /**
     * The module lies in the folder `sample`, its declaration in `sample/architecture.module`.
     */
    explicit SampleModule(std::string_view declaration);

    /**
     * Adds a file, from the module's root. The facts that follow are its facts.
     */
    SampleModule&& File(std::string_view path) &&;
    /**
     * Adds a file whose language no reader knows.
     */
    SampleModule&& UnreadFile(std::string_view path) &&;
    /**
     * Adds a link in the file system.
     */
    SampleModule&& Link(std::string_view path) &&;

    /**
     * Adds a file outside the module, from the project's root. The module lies in the folder `sample` there.
     */
    SampleModule&& Outside(std::string_view path) &&;
    /**
     * Adds another module in `folder`, from the project's root, by its declaration.
     */
    SampleModule&& OtherModule(std::string_view folder, std::string_view declaration) &&;
    /**
     * Adds a link in the file system, outside the module.
     * @param target See ProjectLink.
     */
    SampleModule&& OutsideLink(std::string_view path, std::string_view target) &&;

    /**
     * Adds a fact of the file above. Texts among its cells become names.
     */
    template <class Fact, class... Cells>
    SampleModule&& With(
      const Cells&... cells
    ) &&
    {
      facts_.template Table<Fact>().Add(around_.back().id, Fact{CellOf(cells)...});
      return std::move(*this);
    }

    /**
     * A finding in the declaration, for the expected ones of a sample.
     */
    static Finding Refused(int line, std::string_view refusal, std::string_view subject, std::string_view object);
    /**
     * A finding in the file `path`, from the module's root.
     */
    static Finding RefusedIn(
      std::string_view path,
      int line,
      std::string_view refusal,
      std::string_view subject,
      std::string_view object
    );

    /**
     * A finding in the file `path`, from the project's root.
     */
    static Finding RefusedOutside(
      std::string_view path,
      int line,
      std::string_view refusal,
      std::string_view subject,
      std::string_view object
    );

    ModuleEvidence Evidence(std::span<const Word> words) const;

  private:
    template <class Cell>
    auto CellOf(
      const Cell& cell
    )
    {
      if constexpr (std::convertible_to<const Cell&, std::string_view>) {
        return names_.Keep(cell);
      } else {
        return cell;
      }
    }

    SampleModule&& Add(std::string_view path, bool link, bool read) &&;

    Declaration declaration_;
    std::vector<Declaration> others_;
    NamePool names_;
    FactShelf facts_;
    std::vector<ModuleFile> files_;
    std::vector<ProjectFile> around_; ///< Those of the module, too.
    std::vector<ProjectLink> links_;
  };
} // namespace architecture_guard
