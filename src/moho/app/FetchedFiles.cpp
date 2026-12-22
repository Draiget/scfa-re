// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/app/FetchedFiles.h"

#include <algorithm>
#include <cctype>
#include <string_view>
#include <system_error>

#include "platform/PlatformDefines.h"
#include "update/Utf8Path.h"
#if SCFA_PLATFORM_ANDROID // setxattr, for the mark Android's storage manager reads
#include <sys/xattr.h>
#endif

namespace
{
  /** Whether FAF's init file mounts the file at `path` of a map or mod somewhere else than in its folder. */
  bool MountedElsewhere(
    std::string path
  )
  {
    std::ranges::transform(path, path.begin(), [](const unsigned char c) {
      return c == '\\' ? '/' : static_cast<char>(std::tolower(c));
    });
    for (const std::string_view top : {"sounds/", "movies/", "custom-strategic-icons/", "custom-strategic-icons.scd"}) {
      if (path.starts_with(top)) {
        return true;
      }
    }
    return false;
  }

  bool HasFolder(
    const std::filesystem::path& folder,
    const std::string& name
  )
  {
    std::error_code error;
    return std::filesystem::is_directory(folder / moho::PathFromUtf8(name), error);
  }
} // namespace

const std::filesystem::path& moho::fetched::Place(
  const Folders& folders,
  const std::vector<std::string>& files,
  const bool forGame
)
{
  return !forGame || std::ranges::any_of(files, MountedElsewhere) ? folders.own : folders.cache;
}

std::filesystem::path moho::fetched::Find(
  const Folders& folders,
  const std::string& name
)
{
  const bool cached = !HasFolder(folders.own, name) && HasFolder(folders.cache, name);
  return (cached ? folders.cache : folders.own) / PathFromUtf8(name);
}

void moho::fetched::KeepWhole(
  [[maybe_unused]] const std::filesystem::path& folder
)
{
#if SCFA_PLATFORM_ANDROID // what StorageManager.setCacheBehaviorGroup sets
  (void)::setxattr(folder.c_str(), "user.cache_group", "1", 1, 0);
#endif
}
