// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "adapters/outbound/tree/DiskTree.h"

#include "adapters/outbound/tree/FileState.h"

#include <algorithm>
#include <fstream>
#include <istream>
#include <iterator>
#include <optional>
#include <stdexcept>
#include <system_error>
#include <utility>

namespace architecture_guard
{
  DiskTree::DiskTree(
    std::filesystem::path root,
    std::vector<std::string> names
  )
    : root_(std::move(root))
    , names_(std::move(names))
  {}

  std::filesystem::path DiskTree::Place(
    const std::string& path
  ) const
  {
    return root_ / std::filesystem::path(std::u8string(path.begin(), path.end())); // git writes UTF-8 everywhere
  }

  std::string DiskTree::TargetOf(
    const std::filesystem::path& link
  ) const
  {
    std::error_code unread; // a link of a kind that the library cannot follow says nothing
    const auto said = std::filesystem::read_symlink(link, unread);
    if (unread || said.empty()) {
      return {};
    }
    // Where the way through all links ends, as the system walks it: a `..` leads out of the folder that a link before
    // it shows, not out of the one in which that link lies.
    auto shown = std::filesystem::canonical(link, unread);
    if (unread) { // not there, or written with signs that only Git for Windows reads: as far as it goes
      shown = std::filesystem::weakly_canonical(std::filesystem::absolute(link.parent_path() / said), unread);
    }
    if (unread) { // a circle ends nowhere, and a folder that nobody may open does not tell
      return {};
    }
    const auto fromRoot = shown.lexically_relative(std::filesystem::weakly_canonical(root_));
    const bool isInside = !fromRoot.empty() && *fromRoot.begin() != "..";
    auto target = (isInside ? fromRoot : shown).generic_u8string();
    if (target.ends_with(u8'/')) { // as a link to a folder may be written
      target.pop_back();
    }
    return {target.begin(), target.end()};
  }

  std::vector<std::string> DiskTree::Names()
  {
    return names_;
  }

  FileSight DiskTree::Look(
    const std::string& path
  )
  {
    const auto place = Place(path);
    const auto status = std::filesystem::symlink_status(place);
    if (!std::filesystem::exists(status)) {
      return {FileKind::Gone};
    }
    if (std::filesystem::is_regular_file(status)) {
      return {FileKind::Plain};
    }
    if (std::filesystem::is_directory(status)) {
      return {FileKind::Folder};
    }
    return {FileKind::Link, TargetOf(place)}; // Windows has more kinds of links than the library knows by name
  }

  std::string DiskTree::StateOf(
    const std::string& path
  )
  {
    return StateOfFile(Place(path));
  }

  std::optional<std::string> DiskTree::Text(
    const std::string& path
  )
  {
    std::ifstream file(Place(path), std::ios::binary);
    std::string text{std::istreambuf_iterator<char>(file), {}};
    return file.is_open() && !file.bad() ? std::optional(std::move(text)) : std::nullopt;
  }

  std::vector<std::string> NamesFrom(
    std::istream& names
  )
  {
    std::vector<std::string> files;
    for (std::string name; std::getline(names, name, '\0');) {
      if (names.eof()) {
        throw std::runtime_error("the list of files ends in the middle of `" + name + "`");
      }
      if (!name.empty()) {
        files.push_back(std::move(name));
      }
    }
    std::ranges::sort(files);
    files.erase(std::ranges::unique(files).begin(), files.end());
    return files;
  }
} // namespace architecture_guard
