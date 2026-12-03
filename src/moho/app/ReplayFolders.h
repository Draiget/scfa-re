#pragma once

// Engine addition (in-game launcher, issue #522): FAF's client's data folders, where the launcher finds its replays
// and game files, and the engine's own folders as std::filesystem takes them.

#include <filesystem>
#include <string>
#include <vector>

namespace moho
{
  /**
   * One of the engine's own folders (USER_GetReplayDir()) as std::filesystem takes it, without a separator at its
   * end. The engine writes those paths with backslashes on every system; on POSIX only the Win32 file calls read them
   * so, and a '\' is a letter of a name to std::filesystem.
   */
  [[nodiscard]] std::filesystem::path NativeFolder(const std::string& engineFolder);

  /**
   * FAF's client's data folders (replays, gamedata, bin below them), each once: the one whose bin folder the init file
   * is in, and the client's default, %ProgramData%\FAForever on Windows and ~/.faforever elsewhere. On POSIX also the
   * one the init file's gamedata links into: faf-launch starts the game with an init file in a folder of its own.
   */
  [[nodiscard]] std::vector<std::filesystem::path> FafDataFolders(const std::filesystem::path& initFile);
} // namespace moho
