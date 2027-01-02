// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "project-in-memory/ProjectInMemory.h"

#include <gtest/gtest.h>

using namespace architecture_guard;

namespace
{
  using Lines = std::vector<std::string>;

  /**
   * Two parts, one of which uses the other, and nothing to refuse.
   */
  RunInMemory Pond()
  {
    RunInMemory run;
    run.tree.Write("README.md", "outside every module");
    run.tree.Write(
      "pond/architecture.module",
      "module pond\nduty   Holds fish.\n"
      "layer  water\nduty   Is wet.\npart   water/deep\nduty   Is dark.\npublic Deep.h\n"
      "layer  shore\nduty   Is dry.\npart   shore/reed\nduty   Is green.\nuse    water/deep\n"
    );
    run.tree.Write("pond/water/deep/Deep.h", "int Deep();\n");
    run.tree.Write("pond/shore/reed/Reed.cpp", "#include \"water/deep/Deep.h\"\n");
    return run;
  }

  /**
   * Checks with the facts kept so far and without any, and expects the two to tell the same.
   * @param read The files that the first has to read, which are all whose facts it may not take over.
   */
  Outcome SameFromNothing(
    RunInMemory& run,
    const std::string& after,
    const Lines& read
  )
  {
    const auto kept = run.Check();
    EXPECT_EQ(run.tree.read, read) << after;
    EXPECT_EQ(kept.counts.read, read.size()) << after;
    const auto anew = run.CheckAnew();
    EXPECT_EQ(anew.counts.read, run.tree.read.size()) << after;
    EXPECT_EQ(LinesOf(kept), LinesOf(anew)) << after;
    EXPECT_EQ(kept.hindrances, anew.hindrances) << after;
    EXPECT_EQ(ResultOf(kept), ResultOf(anew)) << after;
    auto counts = kept.counts;
    counts.read = anew.counts.read; // the one that is meant to differ
    EXPECT_EQ(counts, anew.counts) << after;
    return kept;
  }

  std::vector<Hindrance> HindrancesOf(
    RunInMemory& run,
    const std::vector<std::string>& needed = {"pond"}
  )
  {
    const auto outcome = run.Check(needed);
    EXPECT_EQ(ResultOf(outcome), Result::NotJudged);
    return outcome.hindrances;
  }
} // namespace

TEST(
  ArchitectureGuardRun,
  AModuleThatKeepsItsDeclarationPasses
)
{
  auto run = Pond();
  const auto outcome = run.Check({"pond"});
  EXPECT_EQ(LinesOf(outcome), Lines{});
  EXPECT_EQ(ResultOf(outcome), Result::Passed);
  EXPECT_EQ(outcome.counts.listed, 4U);
  EXPECT_EQ(outcome.counts.read, 3U) << "the file outside every module is none of ours";
  EXPECT_EQ(run.report.told, 1);
}

TEST(
  ArchitectureGuardRun,
  OnlyWhatChangedIsReadAgain
)
{
  auto run = Pond();
  run.Check();
  EXPECT_EQ(run.store.writings, 1);

  run.Check();
  EXPECT_EQ(run.tree.read, Lines{}) << "nothing changed";
  EXPECT_EQ(run.store.writings, 1) << "and nothing new was to be kept";

  run.tree.Write("README.md", "changed");
  run.Check();
  EXPECT_EQ(run.tree.read, Lines{});

  run.tree.Write("game/Play.cpp", "int a;\n");
  run.Check();
  EXPECT_EQ(run.tree.read, Lines{"game/Play.cpp"}) << "code around the module";

  run.tree.Write("pond/water/deep/Deep.h", "#include \"shore/reed/Reed.h\"\n");
  run.Check();
  EXPECT_EQ(run.tree.read, Lines{"pond/water/deep/Deep.h"});
}

TEST(
  ArchitectureGuardRun,
  ARunWithKeptFactsFindsWhatOneFromNothingFinds
)
{
  auto run = Pond();
  const auto same = [&](const std::string& after, const Lines& read) {
    return LinesOf(SameFromNothing(run, after, read));
  };
  auto& tree = run.tree;
  run.Check();

  tree.Write("pond/water/deep/New.cpp", "#include \"shore/reed/Reed.h\"\n");
  tree.Write("pond/shore/reed/Reed.h", "");
  EXPECT_EQ(
    same("new files", {"pond/shore/reed/Reed.h", "pond/water/deep/New.cpp"}),
    Lines{"pond/water/deep/New.cpp:1 forbidden-part water/deep > shore/reed"}
  );

  tree.Remove("pond/shore/reed/Reed.h");
  EXPECT_NE(same("a file removed", {}), Lines{}) << "the include that led to it has not changed, its answer has";

  tree.Remove("pond/water/deep/New.cpp");
  EXPECT_EQ(same("the other removed", {}), Lines{});

  tree.Remove("pond/shore/reed/Reed.cpp");
  tree.Write("pond/shore/sand/Reed.cpp", "#include \"water/deep/Deep.h\"\n");
  EXPECT_NE(same("a file moved to a folder that is no part", {"pond/shore/sand/Reed.cpp"}), Lines{});

  auto& declaration = tree.TextOf("pond/architecture.module");
  tree.Write("pond/architecture.module", declaration.replace(declaration.find("shore/reed"), 10, "shore/sand"));
  EXPECT_EQ(same("the declaration follows", {"pond/architecture.module"}), Lines{});

  tree.RemoveWithoutTelling("pond/shore/sand/Reed.cpp");
  EXPECT_NE(same("a file is gone that git still names", {}), Lines{}) << "nothing uses the permission any more";

  tree.Write("pond/shore/sand/Reed.cpp", "#include \"water/deep/Deep.h\"\n");
  tree.Write("game/Play.cpp", "int a;\n");
  EXPECT_EQ(same("both are there", {"game/Play.cpp", "pond/shore/sand/Reed.cpp"}), Lines{});
  tree.Rename("pond/shore/sand/Reed.cpp", "pond/shore/sand/Grass.cpp");
  EXPECT_EQ(same("renamed", {"pond/shore/sand/Grass.cpp"}), Lines{});
  tree.Rename("game/Play.cpp", "game/Draw.cpp");
  EXPECT_EQ(same("renamed outside", {"game/Draw.cpp"}), Lines{});

  for (const std::string path : {"pond/shore/sand/Grass.cpp", "game/Draw.cpp"}) {
    tree.Lock(path);
    const auto locked = SameFromNothing(run, "without the right to read", {path});
    EXPECT_EQ(locked.hindrances, (std::vector<Hindrance>{{Obstacle::UnreadFile, path}}));
    EXPECT_EQ(ResultOf(locked), Result::NotJudged);
    SameFromNothing(run, "asked again", {path}); // what could not be read is not kept
    tree.Lock(path, false);
    EXPECT_EQ(ResultOf(SameFromNothing(run, "with the right again", {path})), Result::Passed);
  }
}

TEST(
  ArchitectureGuardRun,
  TheSystemIsAskedOnceForEachFile
)
{
  auto run = Pond();
  auto& tree = run.tree;
  tree.Write("lake/architecture.module", "module lake\n"); // what is shared by modules is not done once for each
  tree.Write("game/Play.cpp", "");
  tree.Link("game/stones", "../stones");
  const auto names = tree.Names();
  const auto once = [](const Lines& paths) {
    std::map<std::string, int> counts;
    for (const auto& path : paths) {
      counts[path] = 1;
    }
    return counts;
  };
  const Lines read{
    "game/Play.cpp",
    "lake/architecture.module",
    "pond/architecture.module",
    "pond/shore/reed/Reed.cpp",
    "pond/water/deep/Deep.h"
  };

  run.CheckAnew();
  EXPECT_EQ(tree.looked, once(names));
  EXPECT_EQ(tree.stated, (std::map<std::string, int>{})) << "nobody keeps anything";

  run.Check();
  auto twice = once(read);
  for (auto& [path, count] : twice) {
    ++count; // whether somebody wrote it meanwhile
  }
  EXPECT_EQ(tree.looked, once(names));
  EXPECT_EQ(tree.stated, twice);

  run.Check();
  EXPECT_EQ(tree.read, Lines{});
  EXPECT_EQ(tree.looked, once(names));
  EXPECT_EQ(tree.stated, once(read));
}

TEST(
  ArchitectureGuardRun,
  AFileThatComesToLieInAModuleIsReadAgain
)
{
  // Of a file outside less is kept: its words belong to no module.
  auto run = Pond();
  auto& tree = run.tree;
  const auto closed = tree.TextOf("pond/architecture.module");
  tree.Write(
    "game/architecture.module", "module game\nduty Plays.\nlayer x\nduty Is x.\navoid fish\npart x\nduty Is x.\n"
  );
  tree.Write("game/x/Play.cpp", "int fish;\n");
  const auto refused = LinesOf(run.Check());
  EXPECT_EQ(refused, Lines{"game/x/Play.cpp:1 foreign-word x > fish"});
  const auto declaration = tree.TextOf("game/architecture.module");
  tree.Remove("game/architecture.module");
  EXPECT_EQ(LinesOf(SameFromNothing(run, "outside", {"game/x/Play.cpp"})), Lines{});
  tree.Write("game/architecture.module", declaration);
  EXPECT_EQ(LinesOf(SameFromNothing(run, "inside", {"game/architecture.module", "game/x/Play.cpp"})), refused);
}

TEST(
  ArchitectureGuardRun,
  AFileWrittenWhileItIsReadIsNotKept
)
{
  auto run = Pond();
  run.tree.whenRead = [&](const std::string& path) {
    if (path == "pond/water/deep/Deep.h") {
      run.tree.Write(path, "#include \"shore/reed/Reed.h\"\n");
    }
  };
  run.Check();
  EXPECT_FALSE(run.store.Holds("pond/water/deep/Deep.h"));
  EXPECT_TRUE(run.store.Holds("pond/shore/reed/Reed.cpp"));
}

TEST(
  ArchitectureGuardRun,
  AFileThatFitsAnIncludeOfOthersTooIsNamedBesideTheFirst
)
{
  // Which of the two a compiler takes depends on the order of its search paths, which nobody declares.
  RunInMemory run;
  auto& tree = run.tree;
  tree.Write(
    "clock/architecture.module",
    "module clock\nduty   Shows the time.\n"
    "layer  core\nduty   Computes.\npart   core/time\nduty   Adds times.\npublic Time.h\n"
    "layer  outer\nduty   Draws.\npart   outer/private/core/time\nduty   Is nobody else's.\n"
    "part   outer/face\nduty   Is seen.\nuse    core/time\n"
  );
  tree.Write("clock/core/time/Time.h", "");
  tree.Write("clock/outer/private/core/time/Zone.h", "");
  tree.Write("clock/outer/face/Angled.cpp", "#include <core/time/Time.h>\n");
  tree.Write("clock/outer/face/Quoted.cpp", "#include \"core/time/Time.h\"\n");
  EXPECT_EQ(LinesOf(run.Check()), Lines{});

  const std::string other = "clock/outer/private/core/time/Time.h";
  const Lines both{
    "clock/outer/face/Angled.cpp:1 unclear outer/face > core/time/Time.h",
    "clock/outer/face/Angled.cpp:1 unclear outer/face > outer/private/core/time/Time.h",
    "clock/outer/face/Quoted.cpp:1 unclear outer/face > core/time/Time.h",
    "clock/outer/face/Quoted.cpp:1 unclear outer/face > outer/private/core/time/Time.h"
  };
  tree.Write(other, "");
  EXPECT_EQ(LinesOf(run.Check()), both);
  EXPECT_EQ(tree.read, Lines{other}) << "the files that include it have not changed, their answer has";
  EXPECT_EQ(LinesOf(run.CheckAnew()), both);

  tree.Remove(other);
  EXPECT_EQ(LinesOf(run.Check()), Lines{});
  EXPECT_EQ(tree.read, Lines{});
}

TEST(
  ArchitectureGuardRun,
  AFileThatNoReaderKnowsIsJudgedByItsNameAlone
)
{
  auto run = Pond();
  auto& declaration = run.tree.TextOf("pond/architecture.module");
  run.tree.Write("pond/architecture.module", declaration.insert(declaration.find("layer"), "file   CMakeLists.txt\n"));
  run.tree.Write("pond/CMakeLists.txt", "add_library(pond)\n");
  const auto outcome = run.Check();
  EXPECT_EQ(LinesOf(outcome), Lines{});
  EXPECT_EQ(outcome.counts.looked, 4U);
  EXPECT_EQ(outcome.counts.read, 3U);
  EXPECT_FALSE(std::ranges::contains(run.tree.read, "pond/CMakeLists.txt"));
}

TEST(
  ArchitectureGuardRun,
  AFileThatCannotBeReadOutweighsARefusal
)
{
  auto run = Pond();
  run.tree.Write("pond/water/deep/New.cpp", "#include \"shore/reed/Reed.cpp\"\n");
  EXPECT_EQ(ResultOf(run.Check()), Result::Refused);
  run.tree.Write("pond/water/deep/Locked.cpp", "");
  run.tree.Lock("pond/water/deep/Locked.cpp");
  const auto outcome = run.Check();
  EXPECT_EQ(LinesOf(outcome), Lines{"pond/water/deep/New.cpp:1 forbidden-part water/deep > shore/reed"});
  EXPECT_EQ(outcome.hindrances, (std::vector<Hindrance>{{Obstacle::UnreadFile, "pond/water/deep/Locked.cpp"}}));
  EXPECT_EQ(ResultOf(outcome), Result::NotJudged);
}

TEST(
  ArchitectureGuardRun,
  NothingToJudgeIsNoPass
)
{
  RunInMemory empty;
  EXPECT_EQ(HindrancesOf(empty, {}), (std::vector<Hindrance>{{Obstacle::NoFiles, ""}}));

  auto none = Pond();
  none.tree.Remove("pond/architecture.module");
  EXPECT_EQ(HindrancesOf(none, {}), (std::vector<Hindrance>{{Obstacle::NoModule, ""}}));

  auto gone = Pond();
  gone.tree.RemoveWithoutTelling("pond/architecture.module");
  EXPECT_EQ(HindrancesOf(gone, {}), (std::vector<Hindrance>{{Obstacle::NoModule, ""}}));

  auto other = Pond();
  EXPECT_EQ(HindrancesOf(other, {"pond", "lake"}), (std::vector<Hindrance>{{Obstacle::NeededModule, "lake"}}));

  auto twice = Pond();
  twice.tree.Write("lake/architecture.module", twice.tree.TextOf("pond/architecture.module"));
  EXPECT_EQ(HindrancesOf(twice), (std::vector<Hindrance>{{Obstacle::SameModuleName, "pond"}}));

  auto unnamed = Pond();
  EXPECT_EQ(HindrancesOf(unnamed, {}), (std::vector<Hindrance>{{Obstacle::UnaskedModule, "pond"}}));
  unnamed.tree.Write("lake/architecture.module", "module lake\n");
  EXPECT_EQ(HindrancesOf(unnamed), (std::vector<Hindrance>{{Obstacle::UnaskedModule, "lake"}}));

  for (const std::string name : {"Architecture.module", "architecture.MODULE"}) {
    auto otherwise = Pond();
    otherwise.tree.Write("lake/" + name, "module lake\n");
    EXPECT_EQ(HindrancesOf(otherwise), (std::vector<Hindrance>{{Obstacle::MisspelledDeclaration, "lake/" + name}}));
    otherwise.tree.RemoveWithoutTelling("lake/" + name);
    EXPECT_TRUE(otherwise.Check().hindrances.empty()) << "a file that is gone";
  }

  auto noText = Pond();
  noText.tree.Write("pond/water/deep/Deep.h", std::string("int a;\0#include \"b.h\"", 21));
  EXPECT_EQ(HindrancesOf(noText), (std::vector<Hindrance>{{Obstacle::UnreadFile, "pond/water/deep/Deep.h"}}));
  EXPECT_FALSE(noText.store.Holds("pond/water/deep/Deep.h"));

  auto locked = Pond();
  locked.tree.Lock("pond/water/deep/Deep.h");
  EXPECT_EQ(HindrancesOf(locked), (std::vector<Hindrance>{{Obstacle::UnreadFile, "pond/water/deep/Deep.h"}}));
  EXPECT_FALSE(locked.store.Holds("pond/water/deep/Deep.h"));

  auto withoutRules = Pond();
  withoutRules.rules.clear();
  EXPECT_EQ(HindrancesOf(withoutRules), (std::vector<Hindrance>{{Obstacle::NoRule, ""}}));
}

TEST(
  ArchitectureGuardRun,
  ARuleWithoutItsProofEndsTheRunBeforeTheProject
)
{
  auto run = Pond();
  run.rules.back().samples = [] {
    return std::vector<Sample>{};
  };
  run.tree.Write("pond/water/deep/Deep.h", "#include \"shore/reed/Reed.cpp\"\n");
  const auto outcome = run.Check();
  EXPECT_EQ(ResultOf(outcome), Result::NotJudged);
  EXPECT_FALSE(outcome.unproven.empty());
  EXPECT_EQ(LinesOf(outcome), Lines{});
  EXPECT_EQ(run.tree.read, Lines{}) << "the run ends before the project is judged";
  EXPECT_EQ(run.report.told, 1);
}

TEST(
  ArchitectureGuardRun,
  ALinkIsNeitherReadNorKept
)
{
  auto run = Pond();
  run.tree.Link("pond/water/deep/Else.h");
  EXPECT_NE(LinesOf(run.Check()), Lines{});
  EXPECT_FALSE(std::ranges::contains(run.tree.read, "pond/water/deep/Else.h"));
  EXPECT_FALSE(run.store.Holds("pond/water/deep/Else.h"));
}

TEST(
  ArchitectureGuardRun,
  CodeOutsideAModuleTakesOnlyWhatItOffers
)
{
  auto run = Pond();
  auto& tree = run.tree;
  const auto same = [&](const std::string& after) {
    const auto kept = run.Check();
    const auto anew = run.CheckAnew();
    EXPECT_EQ(LinesOf(kept), LinesOf(anew)) << after;
    EXPECT_EQ(kept.hindrances, anew.hindrances) << after;
    EXPECT_EQ(ResultOf(kept), ResultOf(anew)) << after;
    return LinesOf(kept);
  };
  const Lines refused{"game/Play.cpp:1 inner-header pond > water/deep/Deep.h"};
  for (const std::string include :
       {"\"pond/water/deep/Deep.h\"", "<water/deep/Deep.h>", "\"../pond/water/deep/Deep.h\"", "\"Deep.h\""}) {
    tree.Write("game/Play.cpp", "#include " + include + "\n");
    EXPECT_EQ(same(include), refused) << "`public` offers it to the parts of the module alone";
  }

  // Another module is outside too, and its `header` is a permission of its own, not one of the pond.
  tree.Write(
    "lake/architecture.module", "module lake\nduty Is big.\nlayer x\nduty Is x.\npart x\nduty Is x.\nheader Deep.h\n"
  );
  tree.Write("lake/x/Lake.cpp", "#include <Deep.h>\n");
  tree.Remove("game/Play.cpp");
  EXPECT_EQ(same("another module"), Lines{"lake/x/Lake.cpp:1 perhaps-inner-header pond > water/deep/Deep.h"});

  const auto closed = tree.TextOf("pond/architecture.module");
  tree.Write("pond/architecture.module", closed + "part shore/gate\nduty Opens.\napi Gate.h\n");
  tree.Write("pond/shore/gate/Gate.h", "namespace pond { void Open(); }\n");
  tree.Write("pond/shore/gate/Gate.cpp", "#include \"shore/gate/Gate.h\"\nnamespace pond { void Open() {} }\n");
  tree.Write("lake/x/Lake.cpp", "#include <pond/shore/gate/Gate.h>\n");
  tree.Write(
    "lake/architecture.module",
    "module lake\nduty Is big.\nlayer x\nduty Is x.\npart x\nduty Is x.\nheader pond/shore/gate/Gate.h\n"
  );
  EXPECT_EQ(same("the module offers a header"), Lines{});

  tree.Write("game/Play.cpp", "namespace pond { extern void Open(); }\n");
  EXPECT_EQ(same("declared by hand"), Lines{"game/Play.cpp:1 inner-code pond > shore/gate/Gate.cpp"});
  tree.Write("game/Play.cpp", "#define DEEP <water/deep/Deep.h>\n#include DEEP\n");
  EXPECT_EQ(same("by a macro"), Lines{"game/Play.cpp:2 inner-header-macro pond > water/deep/Deep.h"});
  tree.Write("game/Play.cpp", "#define DEEP <water/deep/Deep.h>\nexport import DEEP;\n");
  EXPECT_EQ(same("by `import` of a macro"), Lines{"game/Play.cpp:2 inner-header-macro pond > water/deep/Deep.h"});
  const Lines pieces{
    "game/Play.cpp:3 unfollowed-include lake > all of it", "game/Play.cpp:3 unfollowed-include pond > all of it"
  };
  tree.Write("game/Play.cpp", "#define NOTHING\n#define DEEP \"water/deep/Deep.h\" NOTHING\n#include DEEP\n");
  EXPECT_EQ(same("a header and more"), pieces);
  tree.Write("game/Play.cpp", "#define NOTHING\n#define DEEP <water/deep/NOTHING/Deep.h>\n#include DEEP\n");
  EXPECT_EQ(same("a macro within the header"), pieces);
  tree.Write("game/Play.cpp", "import \"water/deep/Deep.h\";\n");
  EXPECT_EQ(same("by `import`"), refused);

  tree.Write("game/deep/Deep.h", "");
  tree.Write("game/Play.cpp", "#include <Deep.h>\n");
  EXPECT_EQ(same("two fit"), Lines{"game/Play.cpp:1 perhaps-inner-header pond > water/deep/Deep.h"});
  tree.Write("game/Play.cpp", "#include \"deep/Deep.h\"\n");
  EXPECT_EQ(same("one beside it"), Lines{});

  tree.RemoveWithoutTelling("game/deep/Deep.h");
  EXPECT_EQ(same("one beside it that git still names"), refused);
  tree.Write("game/deep/deep.h", "");
  EXPECT_EQ(
    same("one beside it in other letters"), Lines{"game/Play.cpp:1 perhaps-inner-header pond > water/deep/Deep.h"}
  ) << "only some disks take it for the one that is written";
  tree.Remove("game/deep/deep.h");

  tree.Write("game/Play.cpp", "#include \"/home/me/project/pond/shore/../water/deep/Deep.h\"\n");
  EXPECT_EQ(same("from the root of a disk"), refused);
  tree.Write("game/Play.cpp", "const char* text = \"Deep.h\";\n#define TEXT \"water/deep/Deep.h\"\n");
  EXPECT_EQ(same("a text that no include takes in"), Lines{});
  tree.Write("game/Names.h", "#define DEEP(x) <water/deep/x.h>\n");
  tree.Write("game/Play.cpp", "#include \"Names.h\"\n#include DEEP(Deep)\n");
  const Lines unfollowed{
    "game/Play.cpp:2 unfollowed-include lake > all of it", "game/Play.cpp:2 unfollowed-include pond > all of it"
  };
  EXPECT_EQ(same("put together"), unfollowed);
}

TEST(
  ArchitectureGuardRun,
  OfAModuleOfTheLanguageOnlyAHeaderIsFollowed
)
{
  // `import pond.deep;` takes in what some file exports under that name. The guard knows no file by such a name.
  auto run = Pond();
  run.tree.Write("game/Play.cpp", "import pond.deep;\n");
  EXPECT_EQ(LinesOf(run.Check()), Lines{});
  run.tree.Write("game/Play.cpp", "import <water/deep/Deep.h>;\n");
  EXPECT_EQ(LinesOf(run.Check()), Lines{"game/Play.cpp:1 inner-header pond > water/deep/Deep.h"});
}

TEST(
  ArchitectureGuardRun,
  CodeOutsideTheTestsTakesNothingOfThem
)
{
  auto run = Pond();
  auto& tree = run.tree;
  const auto closed = tree.TextOf("pond/architecture.module");
  tree.Write("pond/architecture.module", std::string(closed).insert(closed.find("layer"), "tests  tests/pond\n"));
  tree.Write("tests/pond/DeepTests.cpp", "#include \"Fish.h\"\n#include \"pond/water/deep/Deep.h\"\n");
  tree.Write("tests/pond/Fish.h", "#include \"water/deep/Deep.h\"\n");
  EXPECT_EQ(LinesOf(run.Check()), Lines{});
  tree.Write("game/Play.cpp", "#include \"tests/pond/Fish.h\"\n");
  EXPECT_EQ(LinesOf(run.Check()), Lines{"game/Play.cpp:1 test-header pond > tests/pond/Fish.h"});
  tree.Remove("game/Play.cpp");
  tree.Link("game/Fish.h", "../tests/pond/Fish.h");
  EXPECT_EQ(LinesOf(run.Check()), Lines{"game/Fish.h:1 test-header pond > tests/pond/Fish.h"});
  tree.Remove("game/Fish.h");
  const auto reed = tree.TextOf("pond/shore/reed/Reed.cpp");
  tree.Write("pond/shore/reed/Reed.cpp", reed + "#include \"tests/pond/Fish.h\"\n");
  EXPECT_TRUE(
    std::ranges::contains(LinesOf(run.Check()), "pond/shore/reed/Reed.cpp:2 test-header pond > tests/pond/Fish.h")
  ) << "the module itself is none of its tests";
}

TEST(
  ArchitectureGuardRun,
  TheTestsOfAModuleReachItsHeadersAlone
)
{
  auto run = Pond();
  auto& tree = run.tree;
  const auto closed = tree.TextOf("pond/architecture.module");
  tree.Write("pond/architecture.module", std::string(closed).insert(closed.find("layer"), "tests  tests/pond\n"));
  const std::string header = "#include \"pond/water/deep/Deep.h\"\n";
  const auto refusedFor = [&](const std::string& behind) {
    tree.Write("tests/pond/DeepTests.cpp", header + behind);
    return LinesOf(run.Check());
  };
  EXPECT_EQ(refusedFor(""), Lines{});
  EXPECT_EQ(
    refusedFor("#include \"pond/shore/reed/Reed.cpp\"\n"),
    Lines{"tests/pond/DeepTests.cpp:2 source-in-a-test pond > shore/reed/Reed.cpp"}
  );
  EXPECT_EQ(
    refusedFor("#include DEEP(Deep)\n"), Lines{"tests/pond/DeepTests.cpp:2 unfollowed-include pond > all of it"}
  );
  tree.Write("tests/pond/DeepTests.cpp", header);
  tree.Link("tests/pond/in", "../../pond");
  EXPECT_EQ(LinesOf(run.Check()), Lines{"tests/pond/in:1 inner-link pond > all of it"})
    << "who includes by way of it is seen nowhere";
  tree.Remove("tests/pond/in");

  // Whoever is a test of two modules reaches into both, and nobody decided the second.
  for (const std::string folder : {"tests/pond", "tests/pond/lake", "tests"}) {
    tree.Write(
      "lake/architecture.module",
      "module lake\nduty Is big.\ntests " + folder + "\nlayer x\nduty Is x.\npart x\nduty Is x.\n"
    );
    tree.Write("lake/x/Lake.cpp", "");
    const auto lines = LinesOf(run.Check());
    EXPECT_TRUE(std::ranges::contains(lines, "lake/architecture.module:3 tests-overlap lake > tests/pond")) << folder;
    EXPECT_TRUE(std::ranges::contains(lines, "pond/architecture.module:3 tests-overlap pond > " + folder)) << folder;
  }
  tree.Remove("lake/architecture.module");
  tree.Remove("lake/x/Lake.cpp");

  tree.Write("pond/architecture.module", std::string(closed).insert(closed.find("layer"), "tests  game\n"));
  tree.Write("game/Play.cpp", header);
  tree.Write("tests/pond/DeepTests.cpp", "");
  EXPECT_EQ(LinesOf(run.Check()), Lines{"pond/architecture.module:3 tests-elsewhere pond > tests"});
}

TEST(
  ArchitectureGuardRun,
  ALinkToAModuleIsRefusedAndAnyOtherIsNot
)
{
  auto run = Pond();
  run.tree.Link("game/Deep.h", "../pond/water/deep/Deep.h");
  run.tree.Link("game/fish", "../pond/water");
  run.tree.Link("game/stones", "../stones");
  run.tree.Link("game/else", "/elsewhere/stones");
  run.tree.Link("game/copy", "../../other/pond/water/deep/Deep.h");
  run.tree.Submodule("dependencies"); // a project inside the project, which shows nothing
  EXPECT_EQ(
    LinesOf(run.Check()),
    (Lines{
      "game/Deep.h:1 inner-link pond > water/deep/Deep.h",
      "game/copy:1 inner-link pond > water/deep/Deep.h",
      "game/fish:1 inner-link pond > all of it"
    })
  );
}

TEST(
  ArchitectureGuardRun,
  WhatCannotBeReadAroundAModuleIsNoPass
)
{
  auto run = Pond();
  run.tree.Write("game/Play.cpp", "");
  EXPECT_EQ(run.Check().counts.around, 1U);
  const std::vector<Hindrance> unread{{Obstacle::UnreadFile, "game/Play.cpp"}};

  run.tree.Lock("game/Play.cpp");
  EXPECT_EQ(HindrancesOf(run), unread) << "without the right to read";

  run.tree.Write("game/Play.cpp", std::string("int a;\0", 7));
  EXPECT_EQ(HindrancesOf(run), unread) << "no text";

  run.tree.Write("game/Play.cpp", "");
  run.tree.Link("game/Deep.h");
  EXPECT_EQ(HindrancesOf(run), (std::vector<Hindrance>{{Obstacle::UnreadLink, "game/Deep.h"}}));
}
