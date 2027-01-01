// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "adapters/outbound/readers/cpp/CppReader.h"
#include "adapters/outbound/store/FlatBuffersStore.h"
#include "adapters/outbound/store/StoredBytesOnDisk.h"
#include "core/facts/kinds/definitions/DefinitionFact.h"
#include "core/facts/kinds/hand-links/HandLinkFact.h"
#include "core/facts/kinds/header-macros/HeaderMacroFact.h"
#include "core/facts/kinds/includes/IncludeFact.h"
#include "core/facts/kinds/language-modules/LanguageModuleFact.h"
#include "core/facts/kinds/types/TypeFact.h"
#include "core/facts/kinds/words/WordFact.h"
#include "project-in-memory/BytesInMemory.h"
#include "project-in-memory/ProjectInMemory.h"
#include "temporary-folder/TemporaryFolder.h"

#include <gtest/gtest.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <iterator>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace architecture_guard;

namespace
{
  const KeptFile kFirst{"a b.h", "state 1", FileId{0}};
  const KeptFile kSecond{"c.h", "state 2", FileId{1}};

  struct Facts
  {
    Facts()
    {
      shelf.Table<IncludeFact>();
      shelf.Table<WordFact>();
    }

    NamePool names;
    FactShelf shelf;
  };

  void KeepTwo(
    StoredBytes& place,
    const std::string& program = "program 1",
    const std::string_view word = "a word"
  )
  {
    Facts facts;
    facts.shelf.Table<IncludeFact>().Add(kFirst.id, {facts.names.Keep(""), 7});
    facts.shelf.Table<WordFact>().Add(kFirst.id, {facts.names.Keep(word), 9, true});
    FlatBuffersStore(place, program).Keep(std::vector{kFirst, kSecond}, facts.names, facts.shelf);
  }

  /**
   * Whether the first file comes back; when it does, it must be whole.
   */
  bool ComesBack(
    StoredBytes& place,
    const std::string& program = "program 1"
  )
  {
    Facts facts;
    FlatBuffersStore store(place, program);
    const KeptFile now{kFirst.path, kFirst.state, FileId{5}}; // another run, another number
    if (!store.Open(facts.names, facts.shelf)->Recall(now)) {
      return false;
    }
    EXPECT_EQ(facts.shelf.Of<IncludeFact>(now.id).size(), 1U);
    EXPECT_EQ(facts.names.Spelled(facts.shelf.Of<IncludeFact>(now.id)[0].path), "");
    EXPECT_EQ(facts.shelf.Of<IncludeFact>(now.id)[0].line, 7);
    EXPECT_EQ(facts.shelf.Of<WordFact>(now.id).size(), 1U);
    EXPECT_EQ(facts.names.Spelled(facts.shelf.Of<WordFact>(now.id)[0].word), "a word");
    EXPECT_TRUE(facts.shelf.Of<WordFact>(now.id)[0].text);
    return true;
  }

  template <class... Cells>
  std::string RowOf(
    const Cells&... cells
  )
  {
    std::ostringstream row;
    ((row << cells << '|'), ...);
    return row.str();
  }

  // `Fields()` is what the store itself goes by, so a field that is missing there would be missing in a comparison by
  // it too. Each kind is taken apart by all its members instead, which does not compile when one is added here.
  std::string Told(
    const NamePool& names,
    const IncludeFact& fact
  )
  {
    const auto& [path, line, angled, next, byMacro] = fact;
    return RowOf(names.Spelled(path), line, angled, next, byMacro);
  }

  std::string Told(
    const NamePool& names,
    const HeaderMacroFact& fact
  )
  {
    const auto& [macro, path, line, angled, through] = fact;
    return RowOf(names.Spelled(macro), names.Spelled(path), line, angled, through);
  }

  std::string Told(
    const NamePool& names,
    const LanguageModuleFact& fact
  )
  {
    const auto& [what, line] = fact;
    return RowOf(names.Spelled(what), line);
  }

  std::string Told(
    const NamePool& names,
    const HandLinkFact& fact
  )
  {
    const auto& [what, whole, line, named, function, linker] = fact;
    return RowOf(names.Spelled(what), names.Spelled(whole), line, named, function, linker);
  }

  std::string Told(
    const NamePool& names,
    const DefinitionFact& fact
  )
  {
    const auto& [name, line, byBrackets] = fact;
    return RowOf(names.Spelled(name), line, byBrackets);
  }

  std::string Told(
    const NamePool& names,
    const TypeFact& fact
  )
  {
    const auto& [name, line, defined] = fact;
    return RowOf(names.Spelled(name), line, defined);
  }

  std::string Told(
    const NamePool& names,
    const WordFact& fact
  )
  {
    const auto& [word, line, text] = fact;
    return RowOf(names.Spelled(word), line, text);
  }

  /**
   * Each row of one file with all its fields, whatever numbers its names have.
   */
  template <class Fact>
  std::vector<std::string> RowsOf(
    const Facts& facts,
    const FileId file
  )
  {
    std::vector<std::string> rows;
    for (const auto& fact : facts.shelf.Of<Fact>(file)) {
      rows.push_back(Told(facts.names, fact));
    }
    return rows;
  }

  /**
   * `text` with the digest that its bytes have now, as somebody would write it who means to.
   */
  std::string Sealed(
    std::string text
  )
  {
    // The root is a number at the start, its row of offsets lies before it, and the digest is its first field.
    const auto number = [&](const std::size_t at, const std::size_t size) {
      std::uint32_t value = 0;
      std::memcpy(&value, text.data() + at, size);
      return value;
    };
    const auto root = number(0, 4);
    const auto digest = root + number(root - number(root, 4) + 4, 2);
    std::uint64_t value = 0xcbf29ce484222325;
    text.replace(digest, sizeof(value), sizeof(value), '\0');
    for (const char sign : text) {
      value = (value ^ static_cast<unsigned char>(sign)) * 0x100000001b3;
    }
    std::memcpy(text.data() + digest, &value, sizeof(value));
    return text;
  }
} // namespace

TEST(
  ArchitectureGuardStore,
  GivesBackTheFactsOfAFileThatIsAsItWas
)
{
  BytesInMemory place;
  EXPECT_FALSE(ComesBack(place)) << "nothing kept yet";
  KeepTwo(place);
  EXPECT_TRUE(ComesBack(place));
  EXPECT_FALSE(ComesBack(place, "program 2")) << "another program may read other facts";

  Facts facts;
  FlatBuffersStore store(place, "program 1");
  EXPECT_TRUE(store.Open(facts.names, facts.shelf)->Recall(kSecond)) << "a file without facts is known too";
  EXPECT_FALSE(store.Open(facts.names, facts.shelf)->Recall({kFirst.path, "state 3", FileId{0}}));
  EXPECT_FALSE(store.Open(facts.names, facts.shelf)->Recall({"d.h", kFirst.state, FileId{0}}));
}

TEST(
  ArchitectureGuardStore,
  GivesBackEachFieldOfEachKind
)
{
  constexpr std::string_view kText =
    "#include \"a.h\"\n#include <b.h>\n#include_next <c.h>\n#include HEADER\n"
    "#define HEADER <d.h>\n#define OTHER HEADER\n#define PIECES JOINED(e, f)\n"
    "import <g.h>;\nextern int h;\nint i() __asm__(\"_j\");\nint k(1);\nstruct L {};\nstruct M;\n";
  const CppReader reader;
  Facts before;
  reader.Lay(before.shelf);
  reader.Read(kText, kFirst.id, FilePlace::InModule, before.names, before.shelf);
  BytesInMemory place;
  FlatBuffersStore(place, "program").Keep(std::vector{kFirst}, before.names, before.shelf);

  Facts after;
  reader.Lay(after.shelf);
  after.names.Keep("so that no name has the same number");
  FlatBuffersStore store(place, "program");
  const KeptFile now{kFirst.path, kFirst.state, FileId{3}};
  ASSERT_TRUE(store.Open(after.names, after.shelf)->Recall(now));
  const auto same = [&]<class Fact>(const std::size_t rows) {
    const auto kept = RowsOf<Fact>(before, kFirst.id);
    EXPECT_EQ(kept.size(), rows);
    EXPECT_EQ(RowsOf<Fact>(after, now.id), kept);
  };
  EXPECT_FALSE(RowsOf<WordFact>(before, kFirst.id).empty());
  EXPECT_EQ(RowsOf<WordFact>(after, now.id), RowsOf<WordFact>(before, kFirst.id));
  same.operator()<IncludeFact>(4);
  same.operator()<HeaderMacroFact>(3);
  same.operator()<LanguageModuleFact>(1);
  same.operator()<HandLinkFact>(3);
  same.operator()<DefinitionFact>(1);
  same.operator()<TypeFact>(2);
}

TEST(
  ArchitectureGuardStore,
  GivesBackNothingFromAFileThatIsNotWhole
)
{
  BytesInMemory place;
  KeepTwo(place);
  const auto whole = place.bytes;
  for (std::size_t length = 0; length < whole.size(); ++length) {
    place.bytes = whole.substr(0, length);
    EXPECT_FALSE(ComesBack(place)) << "cut after " << length;
  }
  place.bytes = whole;
  EXPECT_TRUE(ComesBack(place));
}

TEST(
  ArchitectureGuardStore,
  KeepsFactsInAFileAndNothingBesideIt
)
{
  const TemporaryFolder folder;
  StoredBytesOnDisk file(folder.Path() / "facts");
  EXPECT_FALSE(ComesBack(file)) << "no file yet";
  KeepTwo(file, "program 0");
  KeepTwo(file); // in place of the first
  EXPECT_TRUE(ComesBack(file));
  EXPECT_TRUE(file.Read(1).All().empty()) << "more than somebody wants to have";
  StoredBytesOnDisk nowhere(folder.Path() / "no such folder" / "facts");
  KeepTwo(nowhere);
  EXPECT_FALSE(ComesBack(nowhere));
  EXPECT_EQ(std::distance(std::filesystem::directory_iterator(folder.Path()), {}), 1);
}

TEST(
  ArchitectureGuardStore,
  GivesBackNothingWhenOneFactIsOfNoKindOnTheShelf
)
{
  BytesInMemory place;
  KeepTwo(place);
  NamePool names;
  FactShelf shelf;
  shelf.Table<IncludeFact>(); // and none for words
  FlatBuffersStore store(place, "program 1");
  EXPECT_FALSE(store.Open(names, shelf)->Recall(kSecond)) << "though this file has no such fact";
  EXPECT_FALSE(store.Open(names, shelf)->Recall(kFirst));
  EXPECT_TRUE(shelf.Of<IncludeFact>(kFirst.id).empty()) << "nothing half taken stays";
}

TEST(
  ArchitectureGuardStore,
  GivesBackEachTextAsItWas
)
{
  BytesInMemory place;
  for (const std::string_view word :
       {std::string_view("two\nlines"), std::string_view("two\x1f cells"), std::string_view("a\0b", 3)}) {
    KeepTwo(place, "program 1", word);
    Facts facts;
    FlatBuffersStore store(place, "program 1");
    ASSERT_TRUE(store.Open(facts.names, facts.shelf)->Recall(kFirst));
    EXPECT_EQ(facts.names.Spelled(facts.shelf.Of<WordFact>(kFirst.id)[0].word), word);
  }
}

TEST(
  ArchitectureGuardStore,
  GivesBackNothingFromAFileWithAnotherByte
)
{
  BytesInMemory place;
  KeepTwo(place);
  const auto whole = place.bytes;
  EXPECT_EQ(Sealed(whole), whole) << "the digest of these tests is that of the store";
  for (std::size_t at = 0; at < whole.size(); ++at) {
    auto text = whole;
    text[at] ^= 1;
    place.bytes = text;
    Facts facts;
    FlatBuffersStore store(place, "program 1");
    EXPECT_FALSE(store.Open(facts.names, facts.shelf)->Recall(kFirst)) << at;
    EXPECT_FALSE(store.Open(facts.names, facts.shelf)->Recall(kSecond)) << at;
  }
  place.bytes = whole + std::string(1, '\0');
  EXPECT_FALSE(ComesBack(place)) << "something behind the end";
  place.bytes = whole;
  EXPECT_TRUE(ComesBack(place));
}

TEST(
  ArchitectureGuardStore,
  GivesBackNothingFromAnotherVersionOfTheSchema
)
{
  BytesInMemory place;
  KeepTwo(place);
  const auto now = place.bytes;
  ASSERT_EQ(now.substr(4, 4), "AGF2") << "where FlatBuffers has the identifier of a schema";
  for (const char version : {'1', '3'}) { // the one before this, and the next
    auto text = now;
    text[7] = version;
    place.bytes = Sealed(text);
    EXPECT_FALSE(ComesBack(place)) << version;
  }
}

TEST(
  ArchitectureGuardStore,
  AMacroOfAMacroIsFollowedByTheKeptFactsAlone
)
{
  RunInMemory run;
  auto& tree = run.tree;
  tree.Write(
    "pond/architecture.module",
    "module pond\nduty Holds fish.\nlayer water\nduty Is wet.\npart water/deep\nduty Is dark.\n"
  );
  tree.Write("pond/water/deep/Deep.h", "int Deep();\n");
  tree.Write("game/First.h", "#define FIRST SECOND\n");
  tree.Write("game/Second.h", "#define SECOND <pond/water/deep/Deep.h>\n");
  tree.Write("game/Play.cpp", "#include FIRST\n");
  BytesInMemory place;
  const auto check = [&] { // each time with a store of its own, as two runs of the program have
    FlatBuffersStore store(place, "program");
    tree.Forget();
    return LinesOf(CheckProject({run.rules, run.readers, &tree, &store, &run.report}).Check({"pond"}));
  };
  using Lines = std::vector<std::string>;
  const Lines refused{"game/Play.cpp:1 inner-header-macro pond > water/deep/Deep.h"};
  EXPECT_EQ(check(), refused);
  EXPECT_EQ(tree.read.size(), 5U);
  EXPECT_EQ(check(), refused);
  EXPECT_EQ(tree.read, Lines{});

  tree.Write("game/Other.cpp", "int other;\n");
  EXPECT_EQ(check(), refused);
  EXPECT_EQ(tree.read, Lines{"game/Other.cpp"});
  EXPECT_EQ(LinesOf(run.CheckAnew()), refused);

  tree.Write("game/Second.h", "#define SECOND <game/Second.h>\n");
  EXPECT_EQ(check(), Lines{});
  EXPECT_EQ(tree.read, Lines{"game/Second.h"});
  EXPECT_EQ(LinesOf(run.CheckAnew()), Lines{});
}

/**
 * The digest is right in each case, so that nothing but the verifier and the look at the facts can refuse.
 */
TEST(
  ArchitectureGuardStore,
  ReadsNothingBesideAFileWhoseOffsetsAreWrong
)
{
  BytesInMemory place;
  KeepTwo(place);
  const auto whole = place.bytes;
  // What lies before leads to the digest: without it nobody could seal the file.
  const std::size_t behindTheRoot = static_cast<unsigned char>(whole[0]) + 4U;
  std::size_t refused = 0;
  for (std::size_t at = behindTheRoot; at < whole.size(); ++at) {
    for (const int sign : {0x00, 0x01, 0x7f, 0xff}) {
      auto text = whole;
      text[at] = static_cast<char>(sign);
      place.bytes = Sealed(text);
      Facts facts;
      FlatBuffersStore store(place, "program 1");
      refused += store.Open(facts.names, facts.shelf)->Recall(kFirst) ? 0U : 1U;
      for (const auto& fact : facts.shelf.Of<WordFact>(kFirst.id)) {
        EXPECT_LT(static_cast<std::size_t>(fact.word), facts.names.Size()) << at;
      }
    }
  }
  EXPECT_GT(refused, 0U);
}

TEST(
  ArchitectureGuardStore,
  GivesBackTextsWhereTheyLieInTheFile
)
{
  BytesInMemory place;
  Facts facts;
  for (const std::string_view word : {"one word", "another word"}) {
    facts.shelf.Table<WordFact>().Add(kFirst.id, {facts.names.Keep(word), 1, false});
  }
  facts.shelf.Table<WordFact>().Add(kSecond.id, {facts.names.Keep("of the second file"), 1, false});
  FlatBuffersStore(place, "program 1").Keep(std::vector{kFirst, kSecond}, facts.names, facts.shelf);
  const auto content = place.bytes;

  Facts again;
  FlatBuffersStore store(place, "program 1");
  ASSERT_TRUE(store.Open(again.names, again.shelf)->Recall(kFirst));
  EXPECT_EQ(again.names.Size(), 2U) << "a name that only another file says is not taken";
  const auto words = again.shelf.Of<WordFact>(kFirst.id);
  const auto one = again.names.Spelled(words[0].word);
  const auto another = again.names.Spelled(words[1].word);
  EXPECT_EQ(
    another.data() - one.data(),
    static_cast<std::ptrdiff_t>(content.find("another word")) - static_cast<std::ptrdiff_t>(content.find("one word"))
  ) << "a copy would lie elsewhere";
}
