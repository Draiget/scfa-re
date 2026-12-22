// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include "moho/app/SharedMods.h"

#include <fstream>
#include <iterator>
#include <system_error>

#include "update/Utf8Path.h"

moho::shared_mods::Taken moho::shared_mods::Take(
  const std::filesystem::path& from,
  const std::filesystem::path& into
)
{
  Taken taken;
  {
    std::ifstream in(from / kListName, std::ios::binary);
    if (!in) {
      return taken;
    }
    taken.list.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
  }
  std::error_code error;
  std::filesystem::create_directories(into, error);
  std::vector<std::filesystem::path> folders;
  for (std::filesystem::directory_iterator entry(from, error), end; !error && entry != end; entry.increment(error)) {
    if (entry->is_directory()) {
      folders.push_back(entry->path());
    }
  }
  for (const std::filesystem::path& folder : folders) {
    const std::filesystem::path target = into / folder.filename();
    std::filesystem::remove_all(target, error);
    std::filesystem::rename(folder, target, error);
    if (error) {
      taken.problems.push_back(PathToUtf8(folder.filename()) + ": " + error.message());
    } else {
      taken.folders.push_back(target);
    }
  }
  // Also what couldn't be moved: the next start would fail on it again.
  std::filesystem::remove_all(from, error);
  return taken;
}
