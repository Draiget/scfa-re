// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation (issue #650): what the launcher decides about a replay's generated map
// (moho/app/MapGenerator.h). A replay on neroxis_map_generator_1.21.2_psztgyl7tqz44_ asked FAF's map vault, which
// never has generated maps.

#include <gtest/gtest.h>

#include <filesystem>
#include <vector>

#include "moho/app/MapGenerator.h"

using moho::mapgen::GeneratedMapName;
using moho::mapgen::JavaCandidates;
using moho::mapgen::JavaPlaces;
using moho::mapgen::ParseGeneratedMapName;

TEST(
  MapGenerator,
  TheIssuesMapNameIsAGeneratedMapOfVersion1
)
{
  const auto map = ParseGeneratedMapName("neroxis_map_generator_1.21.2_psztgyl7tqz44_");
  ASSERT_TRUE(map.has_value());
  EXPECT_EQ(map->version, "1.21.2");
  EXPECT_EQ(map->major, 1);
  EXPECT_TRUE(moho::mapgen::SupportedGenerator(*map));
}

TEST(
  MapGenerator,
  OtherNamesAreNoGeneratedMaps
)
{
  for (const char* const name : {
         "scmp_009",
         "",
         "neroxis_map_generator_",
         "neroxis_map_generator_1.21.2",        // nothing after the version
         "neroxis_map_generator_1.21.2_",       // a separator and still nothing
         "neroxis_map_generator_1.21_abc",      // two numbers
         "neroxis_map_generator_1.21.2222_abc", // four digits
         "neroxis_map_generator_a.b.c_abc",
         "neroxis_map_generator_1.21.2_ab/../c", // leaves the maps folder
         "neroxis_map_generator_1.21.2_ab c",    // a space
         "neroxis_map_generator_1.21.2_ab\\c",
         "my_neroxis_map_generator_1.21.2_abc",
       }) {
    EXPECT_FALSE(ParseGeneratedMapName(name).has_value()) << name;
  }
}

TEST(
  MapGenerator,
  TheGeneratorsPartMayHoldDashesAndAnyCase
)
{
  const auto map = ParseGeneratedMapName("Neroxis_Map_Generator_1.12.0_ABCD-efgh_ijkl");
  ASSERT_TRUE(map.has_value());
  EXPECT_EQ(map->version, "1.12.0");
}

TEST(
  MapGenerator,
  OnlyVersion1RunsWithTheMapsName
)
{
  EXPECT_FALSE(moho::mapgen::SupportedGenerator(*ParseGeneratedMapName("neroxis_map_generator_0.8.8_abc")));
  EXPECT_FALSE(moho::mapgen::SupportedGenerator(*ParseGeneratedMapName("neroxis_map_generator_2.0.0_abc")));
  EXPECT_TRUE(moho::mapgen::SupportedGenerator(*ParseGeneratedMapName("neroxis_map_generator_1.0.0_abc")));
}

TEST(
  MapGenerator,
  TheGeneratorsFileAndDownloadAreFafClientsOnes
)
{
  EXPECT_EQ(moho::mapgen::GeneratorFileName("1.21.2"), "MapGenerator_1.21.2.jar");
  EXPECT_EQ(
    moho::mapgen::GeneratorUrl("1.21.2"),
    "https://github.com/FAForever/Neroxis-Map-Generator/releases/download/1.21.2/NeroxisGen_1.21.2.jar"
  );
}

TEST(
  MapGenerator,
  JavaComesFromFafsClientThenJavaHomeThenPath
)
{
  JavaPlaces places;
  places.windows = true;
  places.fafClientFolders = {std::filesystem::path("C:/Program Files/FAF Client")};
  places.javaHome = "C:/jdk21";
  places.path = "C:/Windows;;\"C:/Program Files/Java/bin\";C:/tools";
  const std::vector<std::filesystem::path> want = {
    std::filesystem::path("C:/Program Files/FAF Client") / "jre" / "bin" / "java.exe",
    std::filesystem::path("C:/jdk21") / "bin" / "java.exe",
    std::filesystem::path("C:/Windows") / "java.exe",
    std::filesystem::path("C:/Program Files/Java/bin") / "java.exe",
    std::filesystem::path("C:/tools") / "java.exe",
  };
  EXPECT_EQ(JavaCandidates(places), want);
}

TEST(
  MapGenerator,
  PosixPathSplitsAtColonsAndTakesPlainJava
)
{
  JavaPlaces places;
  places.path = "/usr/local/bin:/usr/bin:";
  const std::vector<std::filesystem::path> want = {
    std::filesystem::path("/usr/local/bin") / "java",
    std::filesystem::path("/usr/bin") / "java",
  };
  EXPECT_EQ(JavaCandidates(places), want);
}
