// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// Where the files of the project come from.
// https://github.com/Draiget/scfa-re/blob/master/docs/development/architecture-guard/GROWTH.md#a-source-of-files
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace architecture_guard
{
  enum class FileKind : std::uint8_t
  {
    Gone, ///< The tree names it, and it is not there: a deletion that nobody has committed.
    Link,
    Folder, ///< The tree names the folder alone: a project of its own inside this one.
    Plain
  };

  struct FileSight
  {
    FileKind kind = FileKind::Gone;
    /**
     * Of a link: the place that it shows, from the project's root and with `/`, or from the disk's when it lies outside
     * of the project. Empty when that cannot be told.
     */
    std::string target{};

    bool operator==(const FileSight&) const = default;
  };

  class SourceTree
  {
  public:
    virtual ~SourceTree() = default;
    /**
     * All files of the project, from its root and with `/`.
     */
    virtual std::vector<std::string> Names() = 0;
    /**
     * What the file is, without reading it.
     */
    virtual FileSight Look(const std::string& path) = 0;
    /**
     * The same as long as the content of the file is the same. Empty when that cannot be told, so that nobody relies on
     * it.
     */
    virtual std::string StateOf(const std::string& path) = 0;
    /**
     * The text of the file, or nothing when it cannot be read.
     */
    virtual std::optional<std::string> Text(const std::string& path) = 0;
  };
} // namespace architecture_guard
