// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

// Added in our engine implementation (issue #650): maps made by FAF's map generator (Neroxis) aren't in FAF's map
// vault; FAF's client makes them again from their name, which holds the generator's version and everything it needs.
// These are the decisions the launcher takes for that (moho/app/LauncherLibrary.cpp, FafLibrary_GenerateMap) as
// functions of their inputs alone, so tests/online/MapGeneratorTests.cpp covers them without a network, Java or a
// game.

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace moho::mapgen
{
  /** A generated map's name, neroxis_map_generator_<version>_<options>, split. */
  struct GeneratedMapName
  {
    std::string version; ///< "1.21.2"
    int major = 0;       ///< 1
  };

  /**
   * `folder` as a generated map's name (as replays and lobbies give it), or nothing: the prefix in any case, a version
   * of three numbers of one to three digits, and after it '_' and the generator's part (letters, digits, '_', '-').
   */
  [[nodiscard]] std::optional<GeneratedMapName> ParseGeneratedMapName(std::string_view folder);

  /**
   * Whether this engine can run the generator of that version: 1.x, whose command line takes the map's name, as FAF's
   * client runs it (0.x took other arguments, and FAF's client takes no 2.x).
   */
  [[nodiscard]] bool SupportedGenerator(const GeneratedMapName& map);

  /** The generator's file in FAF's map_generator folder, the name FAF's client keeps it under: MapGenerator_<v>.jar. */
  [[nodiscard]] std::string GeneratorFileName(std::string_view version);

  /** The generator's download: the release file on GitHub, as FAF's client fetches it. Fixed, so nothing redirects it.
   */
  [[nodiscard]] std::string GeneratorUrl(std::string_view version);

  /** Where a Java runtime can be: FAF's client's own folders, JAVA_HOME and PATH, as this system has them. */
  struct JavaPlaces
  {
    std::vector<std::filesystem::path> fafClientFolders; ///< FAF client installs, each holding jre/
    std::string javaHome;                                ///< JAVA_HOME, UTF-8
    std::string path;                                    ///< PATH, UTF-8
    bool windows = false;                                ///< java.exe, and PATH split at ';'
  };

  /**
   * The Java programs to try, in order: FAF client's own runtime first (the one it runs the generator with), then
   * JAVA_HOME's, then each PATH folder's. Empty entries are left out; whether a file is there is the caller's check.
   */
  [[nodiscard]] std::vector<std::filesystem::path> JavaCandidates(const JavaPlaces& places);
} // namespace moho::mapgen
