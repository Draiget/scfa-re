// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// The facts of one kind in all code, by the name that each is about, so that a module asks for its own names instead of
// going through the facts of the whole project.
#pragma once

#include "core/facts/table/FactTable.h"
#include "core/model/names/NamePool.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace architecture_guard
{
  /**
   * A fact with the file that it stands in, as a place among the files of the project.
   */
  template <class Fact>
  struct FactOfAFile
  {
    const Fact* fact;
    std::uint32_t file;
  };

  template <class Fact>
  class FactsByName
  {
  public:
    using Row = FactOfAFile<Fact>;

    /**
     * @param rows In the order in which those of one name are given back.
     * @param names How many names there are.
     */
    template <class NameOf>
    FactsByName(
      const std::span<const Row> rows,
      const std::size_t names,
      const NameOf& nameOf
    )
      : ends_(names + 1)
      , rows_(rows.size())
    {
      for (const auto& row : rows) {
        ++ends_[static_cast<std::size_t>(nameOf(*row.fact)) + 1];
      }
      for (std::size_t name = 1; name < ends_.size(); ++name) {
        ends_[name] += ends_[name - 1];
      }
      for (const auto& row : rows) { // each name's end stands at its beginning, and moves with every row
        rows_[ends_[static_cast<std::size_t>(nameOf(*row.fact))]++] = row;
      }
    }

    std::span<const Row> Of(
      const Name name
    ) const
    {
      const auto at = static_cast<std::size_t>(name);
      const std::size_t begin = at == 0 ? 0 : ends_[at - 1];
      return std::span<const Row>(rows_).subspan(begin, ends_[at] - begin);
    }

  private:
    std::vector<std::uint32_t> ends_; ///< Where the rows of each name end.
    std::vector<Row> rows_;
  };
} // namespace architecture_guard
