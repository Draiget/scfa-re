// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// Files by their last names, so that a path written in the code asks only the files of its own name.
#pragma once

#include <cstddef>
#include <functional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace architecture_guard
{
  /**
   * The steps of `path` that every search path keeps: none of `.` and `..`, and `/` for `\`. A path that
   * begins at the disk still does.
   */
  std::string LastSteps(std::string_view path);

  class FileNames
  {
  public:
    /**
     * `paths` have to stay where they are for as long as this is asked. A file goes by its place among them.
     */
    explicit FileNames(std::vector<std::string_view> paths);

    /**
     * Calls `take` with each file whose path ends in the steps of `end`, in the order of the paths. Some systems find a
     * file whatever the size of its letters, and so does this.
     */
    void EachThatEndsSo(std::string_view end, const std::function<void(std::size_t)>& take) const;

    /**
     * Calls `take` with each file that is called `lastName`.
     */
    void EachOfName(std::string_view lastName, const std::function<void(std::size_t)>& take) const;

    /**
     * The file at `path`, whatever the size of its letters, or how many files there are when none lies there.
     */
    std::size_t At(std::string_view path) const;
    /**
     * The same for a file that is called so letter by letter.
     */
    std::size_t Exactly(std::string_view path) const;

  private:
    using Named = std::pair<std::string, std::size_t>; ///< The last name in small letters.

    std::span<const Named> Of(std::string_view lastName) const;

    std::vector<std::string_view> paths_;
    std::vector<Named> named_;
  };
} // namespace architecture_guard
