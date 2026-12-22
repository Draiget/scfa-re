// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <filesystem>
#include <string>
#include <vector>

/**
 * Added in our engine implementation: where the maps and mods go that the launcher downloads. On Android what the game
 * fetched for itself, to play a replay or a match, goes into the app's cache: nobody chose to keep it, and it can be
 * fetched again. Elsewhere there is no cache folder and all of it is the player's, as with FAF's client.
 */
namespace moho::fetched
{
  /** The two folders for maps, or for mods; the same one where there is no cache folder. */
  struct Folders
  {
    std::filesystem::path own; ///< the player's (FAF's vault folder)
    std::filesystem::path cache;
  };

  /**
   * Which of the two a map or mod goes into; `files` are its files' paths in its folder. The player's folder takes what
   * the player chose (`forGame` false) and whatever brings sounds, movies or strategic icons of its own: FAF's init
   * file mounts those when the game starts, and only from there. Another version of a mod the player has stays theirs:
   * the one in the cache is mounted in its place until the game ends.
   */
  [[nodiscard]] const std::filesystem::path&
  Place(const Folders& folders, const std::vector<std::string>& files, bool forGame);

  /** The folder of the map or mod `name`, in the cache if it is only there; else in the player's, there or not. */
  [[nodiscard]] std::filesystem::path Find(const Folders& folders, const std::string& name);

  /**
   * Has Android take a cached folder away whole or not at all when the storage runs low, not file by file. Does nothing
   * on other systems.
   */
  void KeepWhole(const std::filesystem::path& folder);
} // namespace moho::fetched
