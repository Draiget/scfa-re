// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

#include "moho/app/SharedMods.h"

#include <fstream>
#include <iterator>
#include <system_error>

#include "update/Utf8Path.h"

namespace
{
  namespace fs = std::filesystem;

  /** In `from`, the player's folders that a new one is taking the place of: until it is in, or for good if it isn't. */
  constexpr const char* kReplaced = ".replaced";

  /**
   * Moves `folder` to `target`; `replaced` holds the one that was there meanwhile, and only when it can't be put back
   * is it still there afterwards. An error says that `folder` isn't in.
   */
  std::error_code Replace(
    const fs::path& folder,
    const fs::path& target,
    const fs::path& replaced
  )
  {
    std::error_code error;
    std::error_code ignored;
    if (fs::exists(target, ignored)) {
      fs::remove_all(replaced, ignored); // what a start that was cut off left: `target` is in place
      fs::create_directories(replaced.parent_path(), ignored);
      fs::rename(target, replaced, error);
      if (error) {
        return error;
      }
    }
    fs::rename(folder, target, error);
    if (error) {
      fs::rename(replaced, target, ignored);
    } else {
      fs::remove_all(replaced, ignored);
    }
    return error;
  }
} // namespace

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
  fs::create_directories(into, error);
  std::vector<fs::path> folders;
  for (fs::directory_iterator entry(from, error), end; !error && entry != end; entry.increment(error)) {
    if (entry->is_directory() && entry->path().filename() != kReplaced) {
      folders.push_back(entry->path());
    }
  }
  bool stranded = false;
  for (const fs::path& folder : folders) {
    const fs::path target = into / folder.filename();
    const fs::path replaced = from / kReplaced / folder.filename();
    if (const std::error_code failed = Replace(folder, target, replaced)) {
      taken.problems.push_back(PathToUtf8(folder.filename()) + ": " + failed.message());
      stranded = stranded || (!fs::exists(target, error) && fs::exists(replaced, error));
    } else {
      taken.folders.push_back(target);
    }
  }
  // Also what couldn't be moved: the next start would fail on it again. Not a folder of the player's that couldn't go
  // back: that start tries once more.
  if (!stranded) {
    fs::remove_all(from, error);
  }
  return taken;
}
