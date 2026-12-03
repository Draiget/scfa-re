#include "moho/app/ReplayFolders.h"

#include <algorithm>
#include <cstdlib>
#include <system_error>

#include "platform/PlatformDefines.h"
#if FAFRE_PLATFORM_POSIX
#include "platform/posix/NativePath.h"
#endif

std::filesystem::path moho::NativeFolder(
  const std::string& engineFolder
)
{
  std::string folder = engineFolder;
  while (folder.size() > 1 && (folder.back() == '/' || folder.back() == '\\')) {
    folder.pop_back();
  }
#if FAFRE_PLATFORM_POSIX
  return platform::posix::NativePath(folder.c_str());
#else
  return folder;
#endif
}

std::vector<std::filesystem::path> moho::FafDataFolders(
  const std::filesystem::path& initFile
)
{
  std::vector<std::filesystem::path> folders;
  std::vector<std::filesystem::path> seen;
  const auto add = [&](const std::filesystem::path& folder) {
    std::error_code error;
    const std::filesystem::path canonical = std::filesystem::weakly_canonical(folder, error);
    const std::filesystem::path& key = error ? folder : canonical;
    if (std::ranges::find(seen, key) == seen.end()) {
      seen.push_back(key);
      folders.push_back(folder);
    }
  };
  std::error_code error;
  if (!initFile.empty()) {
    const std::filesystem::path data = std::filesystem::absolute(initFile, error).parent_path().parent_path();
    add(data);
#if FAFRE_PLATFORM_POSIX
    // Only the link faf-launch made: FAF's own gamedata may be a link to somewhere else in turn.
    if (const std::filesystem::path link = std::filesystem::read_symlink(data / "gamedata", error); !error) {
      add((data / link).lexically_normal().parent_path());
    }
#endif
  }
#if FAFRE_PLATFORM_POSIX
  if (const char* const home = std::getenv("HOME"); home != nullptr && home[0] == '/') {
    add(std::filesystem::path(home) / ".faforever");
  }
#else
  if (const char* const programData = std::getenv("ProgramData"); programData != nullptr && programData[0] != '\0') {
    add(std::filesystem::path(programData) / "FAForever");
  }
#endif
  return folders;
}
