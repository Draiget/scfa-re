// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/evidence/file-names/FileNames.h"

#include "core/model/paths/Paths.h"

#include <algorithm>

namespace architecture_guard
{
  std::string LastSteps(
    const std::string_view path
  )
  {
    std::string last(path);
    std::ranges::replace(last, '\\', '/');
    const auto written = std::exchange(last, {});
    for (std::size_t at = 0; at < written.size();) {
      const auto end = std::min(written.find('/', at), written.size());
      const auto step = std::string_view(written).substr(at, end - at);
      at = end + 1;
      if (step == "..") {
        last.resize(FolderOf(last).size());
      } else if (!step.empty() && step != ".") {
        last += last.empty() ? "" : "/";
        last += step;
      }
    }
    return written.starts_with('/') ? "/" + last : last; // no search path stands before such a one
  }

  FileNames::FileNames(
    std::vector<std::string_view> paths
  )
    : paths_(std::move(paths))
  {
    named_.reserve(paths_.size());
    for (std::size_t file = 0; file < paths_.size(); ++file) {
      named_.emplace_back(InSmallLetters(LastNameOf(paths_[file])), file);
    }
    std::ranges::sort(named_);
  }

  std::span<const FileNames::Named> FileNames::Of(
    const std::string_view lastName
  ) const
  {
    return std::ranges::equal_range(named_, InSmallLetters(lastName), {}, &Named::first);
  }

  void FileNames::EachThatEndsSo(
    const std::string_view end,
    const std::function<void(std::size_t)>& take
  ) const
  {
    for (const auto& [name, file] : Of(LastNameOf(end))) {
      if (EndsInSteps(paths_[file], end)) {
        take(file);
      }
    }
  }

  void FileNames::EachOfName(
    const std::string_view lastName,
    const std::function<void(std::size_t)>& take
  ) const
  {
    for (const auto& [name, file] : Of(lastName)) {
      take(file);
    }
  }

  std::size_t FileNames::Exactly(
    const std::string_view path
  ) const
  {
    for (const auto& [name, file] : Of(LastNameOf(path))) {
      if (paths_[file] == path) {
        return file;
      }
    }
    return paths_.size();
  }

  std::size_t FileNames::At(
    const std::string_view path
  ) const
  {
    for (const auto& [name, file] : Of(LastNameOf(path))) {
      if (IsSameButForCase(paths_[file], path)) {
        return file;
      }
    }
    return paths_.size();
  }
} // namespace architecture_guard
