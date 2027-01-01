// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "adapters/outbound/tree/DiskTree.h"
#include "adapters/outbound/tree/FileState.h"
#include "temporary-folder/TemporaryFolder.h"

#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <system_error>
#include <vector>

using namespace architecture_guard;

namespace
{
  std::vector<std::string> NamesIn(
    const std::string& text
  )
  {
    std::istringstream names(text);
    return NamesFrom(names);
  }
} // namespace

TEST(
  ArchitectureGuardDiskTree,
  TakesTheNamesAsGitWritesThem
)
{
  using namespace std::string_literals;
  EXPECT_EQ(NamesIn("b\0a b\0b\0c\nd\0"s), (std::vector<std::string>{"a b", "b", "c\nd"}));
  EXPECT_EQ(NamesIn(""), std::vector<std::string>{});
  EXPECT_THROW(NamesIn("a\0b"s), std::runtime_error) << "whoever wrote it was stopped";
}

TEST(
  ArchitectureGuardDiskTree,
  TellsAFileFromWhatIsNone
)
{
  const TemporaryFolder folder;
  const std::string name = "a/\xc3\xa4.h"; // a name with a letter outside ASCII, as git writes it
  folder.Write("a/\xc3\xa4.h", "int a;\r\n");
  DiskTree tree(folder.Path(), {name});
  EXPECT_EQ(tree.Names(), std::vector<std::string>{name});
  EXPECT_EQ(tree.Look(name).kind, FileKind::Plain);
  EXPECT_EQ(tree.Text(name), "int a;\r\n");
  EXPECT_EQ(tree.Look("a").kind, FileKind::Folder) << "a folder, as a project inside the project is one";
  EXPECT_EQ(tree.Look("b").kind, FileKind::Gone);
  EXPECT_EQ(tree.Text("b"), std::nullopt);
}

TEST(
  ArchitectureGuardDiskTree,
  TellsWhatALinkShows
)
{
  const TemporaryFolder folder;
  const TemporaryFolder other;
  folder.Write("a/b.h", "");
  const auto away = other.Write("c.h", "");
  DiskTree tree(folder.Path(), {});
  const auto shownBy = [&](const std::filesystem::path& target) {
    const auto link = folder.Path() / "d" / "link.h";
    std::filesystem::create_directories(link.parent_path());
    std::filesystem::remove(link);
    std::filesystem::create_symlink(target, link);
    const auto sight = tree.Look("d/link.h");
    EXPECT_EQ(sight.kind, FileKind::Link) << target;
    return sight.target;
  };
  EXPECT_EQ(tree.Look("a").target, "") << "a folder is no link";
  try {
    shownBy("../a/b.h");
  } catch (const std::filesystem::filesystem_error& error) {
    constexpr int kPrivilegeNotHeld = 1314; // ERROR_PRIVILEGE_NOT_HELD
    if (error.code() == std::error_code(kPrivilegeNotHeld, std::system_category())) {
      FAIL() << "Windows lets nobody but an administrator or a developer make a link. Turn on its mode for developers.";
    }
    throw;
  }
  EXPECT_EQ(shownBy("../a/b.h"), "a/b.h") << "from the root of the project, not from the link";
  EXPECT_EQ(shownBy(folder.Path() / "a" / "b.h"), "a/b.h") << "from the root of the disk";
  EXPECT_EQ(shownBy(folder.Path() / "a" / ".." / "a" / "b.h"), "a/b.h");
  const auto name = folder.Path().filename();
  EXPECT_EQ(shownBy(std::filesystem::path("..") / ".." / name / "a" / "b.h"), "a/b.h") << "out of it and back";
  EXPECT_EQ(shownBy("../a/gone.h"), "a/gone.h") << "a file that is not there";
  EXPECT_EQ(shownBy(".."), ".") << "the project itself";
  EXPECT_EQ(shownBy(away), std::filesystem::weakly_canonical(away).generic_string()) << "outside of the project";
  EXPECT_EQ(shownBy("link.h"), "") << "in a circle";
  std::filesystem::create_symlink("link.h", folder.Path() / "d" / "other.h");
  EXPECT_EQ(shownBy("other.h"), "") << "in a circle of two";
  std::filesystem::create_directory_symlink(folder.Path() / "a", folder.Path() / "e");
  EXPECT_EQ(shownBy("../e/b.h"), "a/b.h") << "by way of another link";

  // Whether `..` leads out of `f/child` or out of `d` is for the system to say: whoever opens the link gets that file.
  folder.Write("d/b.h", "d/b.h");
  folder.Write("f/b.h", "f/b.h");
  std::filesystem::create_directory(folder.Path() / "f" / "child");
  const auto child = std::filesystem::path("../f/child").make_preferred();
  std::filesystem::create_directory_symlink(child, folder.Path() / "d" / "via");
  const auto shown = shownBy(std::filesystem::path("via/../b.h").make_preferred());
  std::string opened;
  std::getline(std::ifstream(folder.Path() / "d" / "link.h"), opened);
  EXPECT_NE(opened, "");
  EXPECT_EQ(shown, opened) << "out of the folder that a link shows";
}

TEST(
  ArchitectureGuardDiskTree,
  TellsAnotherStateOfAChangedFile
)
{
  const TemporaryFolder folder;
  DiskTree tree(folder.Path(), {});
  EXPECT_EQ(tree.StateOf("gone.h"), "");

  const std::string old = "tests/architecture-guard/adapters/tree/DiskTreeTests.cpp"; // older than this program
  DiskTree project(ARCHITECTURE_GUARD_PROJECT, {old});
  const auto marks = MarksOf(std::filesystem::path(ARCHITECTURE_GUARD_PROJECT) / old);
  ASSERT_TRUE(marks);
  EXPECT_EQ(project.StateOf(old), StateFrom(*marks, marks->changed + std::chrono::hours(1)));

  // Right after a change too, by a clock of its own: how long this program stands still here is for the system to say.
  const auto file = folder.Write("a.h", "int a;");
  const auto before = MarksOf(file);
  folder.Write("a.h", "int ab;");
  const auto after = MarksOf(file);
  ASSERT_TRUE(before && after);
  const auto later = after->changed + std::chrono::hours(1);
  EXPECT_EQ(StateFrom(*after, after->changed), "");
  EXPECT_NE(StateFrom(*before, later), StateFrom(*after, later));
}

TEST(
  ArchitectureGuardFileState,
  IsAnotherOneWhenAnyMarkDiffers
)
{
  const FileMarks marks{"1.2", 6, 100, FileTime(std::chrono::seconds(1000))};
  constexpr FileTime kLater(std::chrono::hours(1));
  // The binding names each mark: one that is added has to be added here.
  const auto differs = [&](auto change) {
    auto other = marks;
    auto& [place, size, written, changed] = other;
    change(place, size, written, changed);
    return StateFrom(other, kLater) != StateFrom(marks, kLater);
  };
  EXPECT_FALSE(differs([](auto&...) {}));
  EXPECT_TRUE(differs([](auto& place, auto&...) {
    place = "1.3";
  }));
  EXPECT_TRUE(differs([](auto&, auto& size, auto&...) {
    ++size;
  }));
  EXPECT_TRUE(differs([](auto&, auto&, auto& written, auto&) {
    ++written;
  }));
  EXPECT_TRUE(differs([](auto&, auto&, auto&, auto& changed) {
    changed += FileTime::duration(1);
  }));
}

TEST(
  ArchitectureGuardFileState,
  IsUnknownUntilTheClockHasMovedOnAfterTheChange
)
{
  const FileMarks marks{"1.2", 6, 100, FileTime(std::chrono::seconds(1000))};
  EXPECT_EQ(StateFrom(marks, marks.changed), "");
  EXPECT_EQ(StateFrom(marks, marks.changed + kRest - FileTime::duration(1)), "");
  EXPECT_EQ(StateFrom(marks, marks.changed + kRest), "");
  EXPECT_NE(StateFrom(marks, marks.changed + kRest + FileTime::duration(1)), "");
}

TEST(
  ArchitectureGuardFileState,
  HasTheMarksOfAFileFromTheSystem
)
{
  const TemporaryFolder folder;
  const auto file = folder.Write("a.h", "int a;");
  const auto first = MarksOf(file);
  const auto other = MarksOf(folder.Write("b.h", "int a;"));
  ASSERT_TRUE(first && other);
  EXPECT_NE(first->place, other->place);
  EXPECT_EQ(first->size, 6);

  // Whoever writes a file and puts an old time back does not reach the time of the change.
  const auto old = std::filesystem::last_write_time(file) - std::chrono::years(10);
  std::filesystem::last_write_time(file, old);
  const auto after = MarksOf(file);
  std::filesystem::last_write_time(file, old + std::chrono::hours(1));
  const auto again = MarksOf(file);
  ASSERT_TRUE(after && again);
  EXPECT_EQ(after->place, first->place);
  EXPECT_NE(after->written, first->written);
  EXPECT_NE(after->written, again->written);
  EXPECT_GE(after->changed, first->changed);

  EXPECT_FALSE(MarksOf(folder.Path() / "c.h"));
  EXPECT_FALSE(MarksOf(folder.Path()));
  EXPECT_EQ(StateOfFile(folder.Path() / "c.h"), "");
}
