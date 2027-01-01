// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// Turns the text of a file into facts.
// https://github.com/Draiget/scfa-re/blob/master/docs/development/architecture-guard/GROWTH.md#a-kind-of-check-with-its-language-facts-and-word
#pragma once

#include "core/facts/table/FactTable.h"
#include "core/model/names/NamePool.h"

#include <cstdint>
#include <string_view>

namespace architecture_guard
{
  /**
   * Where a file lies. What only the rules for the inside of a module ask is not looked for around the modules.
   */
  enum class FilePlace : std::uint8_t
  {
    InModule,
    Around
  };

  class LanguageReader
  {
  public:
    virtual ~LanguageReader() = default;
    /**
     * Whether this reader finds facts in the file at `path`. Each reader that says so reads it.
     */
    virtual bool Reads(std::string_view path) const = 0;
    /**
     * Whether others take in the file at `path` for what it declares.
     */
    virtual bool IsHeader(
      std::string_view // path
    ) const
    {
      return false;
    }
    /**
     * Puts an empty table on the shelf for each kind of facts that the reader finds.
     */
    virtual void Lay(FactShelf& facts) const = 0;
    virtual void Read(std::string_view text, FileId file, FilePlace place, NamePool& names, FactShelf& facts) const = 0;
  };
} // namespace architecture_guard
