// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// The design shows the typeface that the game packs: the files that files.json lists are the files of SCFA_UI_FONTS
// (cmake/ScfaUiFonts.cmake, handed over by this folder's CMakeLists.txt as CMake reads it), byte for byte those of the
// library exo2. The digest of its release stands once, in cmake/settings/tools.cmake, so the files themselves are
// compared here.

#include "Rules.h"

#include <optional>
#include <sstream>

using namespace rules;

namespace
{
  constexpr const char* kManifest = "design/source/foundations/typeface/files.json";
  constexpr const char* kDesignFolder = "design/source/foundations/typeface";
  constexpr const char* kLibraryFolder = "dependencies/exo2";

  using Bytes = std::map<std::string, std::string>;

  /**
   * The bytes of a file, whole; nothing when it cannot be read. A missing file
   * stays missing, never empty.
   */
  std::optional<std::string> BytesOf(
    const std::filesystem::path& file
  )
  {
    std::ifstream in(file, std::ios::binary);
    if (!in.good()) {
      return std::nullopt;
    }
    return std::string{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
  }

  /**
   * The names files.json lists, in the order it lists them.
   */
  std::vector<std::string> ListedFaces(
    const std::string& manifest
  )
  {
    static const std::regex name(R"re("name"\s*:\s*"([^"]+)")re");
    std::vector<std::string> names;
    for (std::sregex_iterator at(manifest.begin(), manifest.end(), name), end; at != end; ++at) {
      names.push_back(at->str(1));
    }
    return names;
  }

  /**
   * Where below the library's folder each file of the interface's typeface stands, by its name. `fonts` is CMake's
   * list, its parts divided by ':', as a definition of CMake takes no list.
   */
  std::map<std::string, std::string> LibraryPaths(
    const std::string& fonts
  )
  {
    std::map<std::string, std::string> paths;
    std::istringstream parts(fonts);
    for (std::string path; std::getline(parts, path, ':');) {
      paths[std::filesystem::path(path).filename().string()] = path;
    }
    return paths;
  }

  /**
   * The files as they stand on disk: the listed names with their lines in
   * files.json, the bytes of the design's copies and of the library's files. A
   * file that cannot be read is absent here; the rule below refuses it.
   */
  struct FaceFiles
  {
    Bytes design;
    Bytes library;
    std::map<std::string, std::string> paths;
    std::map<std::string, int> lines;
    Breaches unread;
  };

  /**
   * The names that the design's list and CMake's list give, without the files. What this reader would take for
   * another name, or for one name instead of two, is refused and not passed over.
   */
  FaceFiles NamedFaces(
    const std::string& manifest,
    const std::string& fonts
  )
  {
    FaceFiles faces;
    faces.paths = LibraryPaths(fonts);
    for (const std::string& name : ListedFaces(manifest)) {
      faces.lines[name] = LineAt(manifest, manifest.find("\"" + name + "\""));
    }
    if (const auto at = manifest.find('\\'); at != std::string::npos) {
      faces.unread.push_back(
        {kManifest,
         LineAt(manifest, at),
         "writes a letter as an escape",
         "the design reads it as another name than this rule, and a file is compared with nothing",
         "Write the letter itself"}
      );
    }
    if (std::ranges::count(fonts, ':') + 1 != std::ssize(faces.paths)) {
      faces.unread.push_back(
        {"cmake/ScfaUiFonts.cmake",
         1,
         "names two files of one name",
         "the game packs one of them, and this rule compares the other",
         "Name each file once"}
      );
    }
    return faces;
  }

  FaceFiles ReadFaces()
  {
    FaceFiles faces = NamedFaces(BytesOf(kSource / kManifest).value_or(""), SCFA_TEST_FONTS);
    for (const auto& [name, line] : faces.lines) {
      if (const auto bytes = BytesOf(kSource / kDesignFolder / name)) {
        faces.design[name] = *bytes;
      }
      if (const auto at = faces.paths.find(name); at != faces.paths.end()) {
        if (const auto bytes = BytesOf(std::filesystem::path(SCFA_TEST_FONT_LIBRARY) / at->second)) {
          faces.library[name] = *bytes;
        }
      }
    }
    return faces;
  }

  /**
   * Each listed file against the library's file of the same name: there on both
   * sides, and equal byte for byte. A library file with no listed copy is refused
   * too, so that neither side can drift on its own.
   */
  Breaches DifferentFromTheLibrary(
    const FaceFiles& faces
  )
  {
    Breaches breaches = faces.unread;
    if (faces.lines.empty()) {
      return {
        {kManifest,
         1,
         "lists no file that could be read",
         "this rule would pass having compared nothing",
         "Put the manifest back at "
         "design/source/foundations/typeface/files.json, with its files "
         "listed"}
      };
    }
    for (const auto& [name, line] : faces.lines) {
      const std::string place = std::string(kDesignFolder) + "/" + name;
      const auto design = faces.design.find(name);
      if (design == faces.design.end()) {
        breaches.push_back(
          {place,
           line,
           "is not there",
           "files.json lists a file that the design cannot show",
           "Put the library's file beside files.json under this name"}
        );
        continue;
      }
      const auto path = faces.paths.find(name);
      if (path == faces.paths.end()) {
        breaches.push_back(
          {place,
           line,
           "has no file in the library exo2",
           "the design's copy has nothing in the pinned release "
           "to be compared with",
           "List the file in cmake/ScfaUiFonts.cmake with its "
           "path below dependencies/exo2, or take it out of "
           "files.json"}
        );
        continue;
      }
      const std::string libraryPlace = std::string(kLibraryFolder) + "/" + path->second;
      const auto library = faces.library.find(name);
      if (library == faces.library.end()) {
        breaches.push_back(
          {place,
           line,
           libraryPlace + " is not there",
           "nobody hears that the library's folder is incomplete",
           "Configure again, so that the row exo2 of "
           "cmake/settings/tools.cmake brings dependencies/exo2 in"}
        );
      } else if (library->second != design->second) {
        breaches.push_back(
          {place,
           line,
           "differs from " + libraryPlace + " byte for byte",
           "the design shows another face than the game packs "
           "from the library, and says nothing",
           "Take the file anew from the library's release: "
           "delete dependencies/exo2 and configure again"}
        );
      }
    }
    for (const auto& [name, path] : faces.paths) {
      if (!faces.lines.contains(name)) {
        breaches.push_back(
          {std::string(kLibraryFolder) + "/" + path,
           1,
           "stands there without a copy in the design",
           "the game packs a file that the design does not show",
           "List it in files.json and put its file beside the others"}
        );
      }
    }
    return breaches;
  }

  TEST(
    TypefaceRules,
    EachListedFileIsTheLibrarysFile
  )
  {
    const Breaches breaches = DifferentFromTheLibrary(ReadFaces());
    EXPECT_TRUE(breaches.empty()) << Tell(breaches);
  }

  /**
   * The rule finds each planted defect: a changed byte, a file missing on either side, a
   * file that the game packs and the design does not list, and the other way round.
   */
  TEST(
    TypefaceRules,
    EachListedFileIsTheLibrarysFile_FindsEachMistake
  )
  {
    const auto refusedAt = [](const FaceFiles& faces, const std::string& place, const std::string& part) {
      ExpectFound([&](const Texts&) {
        return DifferentFromTheLibrary(faces);
      }, {}, place, part);
    };
    FaceFiles faces;
    faces.lines = {{"Exo2-Bold.ttf", 20}, {"OFL.txt", 26}};
    faces.paths = {{"Exo2-Bold.ttf", "fonts/ttf/Exo2-Bold.ttf"}, {"OFL.txt", "OFL.txt"}};
    faces.design = {{"Exo2-Bold.ttf", "abc"}, {"OFL.txt", "licence"}};
    faces.library = faces.design;
    EXPECT_TRUE(DifferentFromTheLibrary(faces).empty());

    const std::string row = R"({"name": "Exo2-Bold.ttf"})";
    EXPECT_TRUE(NamedFaces(row, "fonts/ttf/Exo2-Bold.ttf").unread.empty());
    refusedAt(NamedFaces("", "fonts/ttf/Exo2-Bold.ttf"), kManifest, "lists no file");
    refusedAt(NamedFaces(row + R"({"na\u006de": "OFL.txt"})", "fonts/ttf/Exo2-Bold.ttf"), kManifest, "as an escape");
    refusedAt(NamedFaces(row, "old/Exo2-Bold.ttf:fonts/ttf/Exo2-Bold.ttf"), "cmake/ScfaUiFonts.cmake", "two files");

    faces.library["Exo2-Bold.ttf"] = "abd";
    refusedAt(faces, "design/source/foundations/typeface/Exo2-Bold.ttf", "differs from");
    faces.library["Exo2-Bold.ttf"] = "abc";

    faces.library.erase("OFL.txt");
    refusedAt(faces, "design/source/foundations/typeface/OFL.txt", "dependencies/exo2/OFL.txt is not there");
    faces.library["OFL.txt"] = "licence";

    faces.design.erase("Exo2-Bold.ttf");
    refusedAt(faces, "design/source/foundations/typeface/Exo2-Bold.ttf", "is not there");
    faces.design["Exo2-Bold.ttf"] = "abc";

    faces.paths["Exo2-Regular.ttf"] = "fonts/ttf/Exo2-Regular.ttf";
    refusedAt(faces, "dependencies/exo2/fonts/ttf/Exo2-Regular.ttf", "without a copy in the design");
    faces.paths.erase("Exo2-Regular.ttf");

    faces.paths.erase("OFL.txt");
    refusedAt(faces, "design/source/foundations/typeface/OFL.txt", "has no file in the library");
  }
} // namespace
