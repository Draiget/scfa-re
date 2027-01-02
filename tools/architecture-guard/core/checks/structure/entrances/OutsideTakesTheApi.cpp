// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/checks/structure/entrances/OutsideTakesTheApi.h"

#include "core/evidence/ModuleEvidence.h"
#include "core/facts/kinds/definitions/DefinitionFact.h"
#include "core/facts/kinds/hand-links/HandLinkFact.h"
#include "core/facts/kinds/header-macros/HeaderMacroFact.h"
#include "core/facts/kinds/includes/IncludeFact.h"
#include "core/facts/kinds/language-modules/LanguageModuleFact.h"
#include "core/facts/kinds/types/TypeFact.h"
#include "core/model/declaration/Declaration.h"
#include "core/model/paths/Paths.h"
#include "core/rule/contract/Rule.h"
#include "core/rule/sample/SampleModule.h"

#include <algorithm>
#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace architecture_guard
{
  namespace
  {
    /**
     * The project's folder for tests, from its root.
     */
    constexpr std::string_view kTestsFolder = "tests";

    constexpr std::array kRefusals{
      Refusal{
        "inner-header",
        "code outside the module `{subject}` takes in `{object}`, which the module keeps to itself",
        "The module could no longer change its inside without breaking code that it does not know.",
        "Include a header of the module's `api`. When it offers nothing for this, let the module offer it: declare "
        "`api` "
        "for the header that says it."
      },
      Refusal{
        "perhaps-inner-header",
        "code outside the module `{subject}` may take in `{object}`, which the module keeps to itself, and another "
        "file "
        "fits too",
        "Which one is taken depends on the options of the compiler.",
        "Write a longer path, which only one file ends with. When both end alike, rename one of the two."
      },
      Refusal{
        "inner-header-macro",
        "an `#include` of a macro takes in, or may take in, `{object}`, which the module `{subject}` keeps to itself",
        "Nobody who reads the line sees that it reaches the inside of the module.",
        "Write the header into the `#include` itself, and let it be one of the module's `api`."
      },
      Refusal{
        "unfollowed-include",
        "an `#include` puts its header together by macros, and may take in `{object}` of the module `{subject}`",
        "Nobody can tell which file it is, so nobody would notice when it is an inner one.",
        "Write the header into the `#include`, or into a macro whose whole text it is."
      },
      Refusal{
        "test-header",
        "code that is no test of the module `{subject}` takes in, or may take in, `{object}`, which belongs to its "
        "tests",
        "The tests may take in every header of the module, so whoever takes in one of theirs reaches its inside too, "
        "and the module itself would no longer build without its tests.",
        "Move what both need out of the folder of the tests."
      },
      Refusal{
        "source-in-a-test",
        "a test of the module `{subject}` takes in, or declares or names without a header, what lies in `{object}`, "
        "which is no header",
        "`tests` opens the headers alone. A source that is taken in stands in the program a second time, and what no "
        "header declares can change without the test noticing.",
        "Include the header that declares it. When there is none, test it through what a header declares, or move it "
        "into a header of its own."
      },
      Refusal{
        "tests-overlap",
        "the module `{subject}` names a folder of tests that is, holds or lies in `{object}`",
        "`tests` opens the whole module to a folder. It would open it to another module, or to itself, or one of two "
        "such lines would be needless.",
        "Name a folder that holds the tests of this module and nothing else, and name it once."
      },
      Refusal{
        "tests-elsewhere",
        "the module `{subject}` names a folder for its tests that does not lie below `{object}`, the project's folder "
        "for tests",
        "`tests` opens every header of the module to that folder. Code of the game or of another tool would reach the "
        "inside of the module as its test.",
        "Move the tests of the module into a folder of their own below `{object}`, and name that one."
      },
      Refusal{
        "inner-code",
        "code outside the module `{subject}` declares by hand what `{object}` defines",
        "It calls into the module past its headers, and nobody notices when the two no longer agree.",
        "Include the header of the module's `api` that declares it. When there is none, let the module offer one."
      },
      Refusal{
        "perhaps-inner-name",
        "code outside the module `{subject}` declares by hand or names what `{object}` defines, and a file outside "
        "defines one of that name too",
        "Which one is meant is known to the linker alone, or to the compiler in the files that see both.",
        "Include the header that defines the one that is meant, or give one of the two a name or a namespace of its "
        "own."
      },
      Refusal{
        "inner-type",
        "code outside the module `{subject}` names a type of `{object}`, which the module keeps to itself",
        "The module could no longer rename or remove it without breaking code that it does not know.",
        "Use a type that the module's `api` defines, or let the module offer the header of this one."
      },
      Refusal{
        "inner-link",
        "a link outside the module `{subject}` shows, or may show, `{object}`",
        "An include by way of the link would not tell that it reaches the inside of the module.",
        "Delete the link, and name the file where it lies."
      }
    };
    constexpr std::array kWords{
      Word{"api", Owner::Part, {}, "A header of this part that all code outside the module may include."},
      Word{
        "tests",
        Owner::Module,
        {},
        "A folder outside the module, from the project's root and below the project's folder for tests. The code "
        "in and below it tests the module, and may take in every header."
      }
    };

    /**
     * @param entrance One that the declaration does not permit.
     */
    std::string_view RefusalOf(
      const Declaration& declaration,
      const Entrance& entrance
    )
    {
      if (!entrance.proof.empty()) {
        return "test-header";
      }
      const bool isOfATest = std::ranges::any_of(declaration.entries, [&](const Entry& entry) {
        return IsTest(entry, entrance.from);
      });
      if (isOfATest && entrance.to != kNone && entrance.kind != EntranceKind::Link) {
        return "source-in-a-test";
      }
      switch (entrance.kind) {
      case EntranceKind::Macro:
        return "inner-header-macro";
      case EntranceKind::Unfollowed:
        return "unfollowed-include";
      case EntranceKind::Code:
        return entrance.certain ? "inner-code" : "perhaps-inner-name";
      case EntranceKind::Type:
        return entrance.certain ? "inner-type" : "perhaps-inner-name";
      case EntranceKind::Link:
        return "inner-link";
      case EntranceKind::Header:
        break;
      }
      return entrance.certain ? "inner-header" : "perhaps-inner-header";
    }

    /**
     * Whether one of the two folders is or holds the other one. Some systems do not tell their letters apart by size.
     */
    bool Overlap(
      const std::string_view one,
      const std::string_view other
    )
    {
      const auto first = InSmallLetters(one);
      const auto second = InSmallLetters(other);
      return first == second || LiesBelow(first, second) || LiesBelow(second, first);
    }

    /**
     * Refuses each folder of tests that is not for the tests of this module alone.
     */
    void JudgeTheFolders(
      const ModuleEvidence& module,
      Verdict& verdict
    )
    {
      const auto& declaration = module.declaration;
      auto others = module.otherFolders;
      others.push_back(declaration.root);
      for (const auto& entry : declaration.entries) {
        if (entry.owner != Owner::Module || entry.word != "tests" || entry.value.empty()) {
          continue;
        }
        bool isItsOwn = true;
        for (const auto& other : others) {
          if (Overlap(entry.value, other)) {
            isItsOwn = false;
            verdict.Judged();
            verdict.Refuse("tests-overlap", declaration.file, entry.line, declaration.module, other);
          }
        }
        if (isItsOwn && !LiesBelow(entry.value, kTestsFolder)) {
          verdict.Judged();
          verdict.Refuse("tests-elsewhere", declaration.file, entry.line, declaration.module, kTestsFolder);
        }
        others.push_back(entry.value); // and with each folder that is named further down
      }
    }

    void Judge(
      const ModuleEvidence& module,
      Verdict& verdict
    )
    {
      const auto& declaration = module.declaration;
      JudgeTheFolders(module, verdict);
      for (const auto& entrance : module.entrances) {
        verdict.Judged();
        if (IsPermitted(module, entrance)) {
          continue;
        }
        const auto inside = !entrance.proof.empty() ? std::string_view(entrance.proof)
          : entrance.to == kNone                    ? "all of it"
                                                    : InModule(declaration, module.files[entrance.to].path);
        verdict.Refuse(RefusalOf(declaration, entrance), entrance.from, entrance.line, declaration.module, inside);
      }
    }

    // Of the samples.
    constexpr int kLine = 4;
    constexpr std::string_view kGame = "game/Play.cpp";

    std::vector<Sample> Samples()
    {
      const auto module = [] {
        return SampleModule("module m\ntests tests/m\nlayer x\npart x/a\napi A.h")
          .File("x/a/A.h")
          .With<TypeFact>("m::Open", kLine, true)
          .With<DefinitionFact>("m::Offered", kLine)
          .File("x/a/Inner.h")
          .With<TypeFact>("m::Shut", kLine, true)
          .With<DefinitionFact>("m::Run", kLine);
      };
      const auto refused =
        [&](SampleModule made, const std::string_view refusal, const std::string_view object = "x/a/Inner.h") {
        return Sample{std::move(made), {SampleModule::RefusedOutside(kGame, kLine, refusal, "m", object)}};
      };
      const auto linked =
        [&](const std::string_view target, const std::string_view refusal, const std::string_view object) {
        return Sample{
          module().OutsideLink("game/link", target),
          {SampleModule::RefusedOutside("game/link", 1, refusal, "m", object)}
        };
      };
      const auto inATest = [&](SampleModule made, const std::string_view refusal, const std::string_view object) {
        return Sample{
          std::move(made), {SampleModule::RefusedOutside("tests/m/Tests.cpp", kLine, refusal, "m", object)}
        };
      };
      const auto withASource = [&] {
        return module().File("x/a/A.cpp").With<DefinitionFact>("m::Hidden", kLine).Outside("tests/m/Tests.cpp");
      };
      const auto linkedInATest = [&](const std::string_view target, const std::string_view object) {
        return Sample{
          module().OutsideLink("tests/m/In.h", target),
          {SampleModule::RefusedOutside("tests/m/In.h", 1, "inner-link", "m", object)}
        };
      };
      const auto takingATest = [&](const std::string_view path) { // a file of the module itself
        return Sample{
          module().Outside("tests/m/Tests.h").File("x/a/B.cpp").With<IncludeFact>(path, kLine),
          {SampleModule::RefusedIn("x/a/B.cpp", kLine, "test-header", "m", "tests/m/Tests.h")}
        };
      };
      const auto withTestsIn = [](const std::string_view folder) {
        return SampleModule("module m\ntests " + std::string(folder) + "\nlayer x\npart x/a").File("x/a/A.h");
      };
      const auto besideTestsIn = [&](const std::string_view folder) { // those of another module
        return withTestsIn("tests/m").OtherModule("other", "module n\ntests " + std::string(folder));
      };
      const auto importing = [&](const std::string_view said, const std::string_view path) {
        return module()
          .Outside("game/Names.h")
          .With<HeaderMacroFact>("M", path, 1)
          .Outside(kGame)
          .With<LanguageModuleFact>(said, kLine);
      };
      const auto byMacro = [&](const std::string_view path, const bool through) {
        return module()
          .Outside("game/Names.h")
          .With<HeaderMacroFact>("M", path, 1, false, through)
          .With<HeaderMacroFact>("SECOND", "x/a/Inner.h", 2)
          .Outside(kGame)
          .With<IncludeFact>("M", kLine, false, false, true);
      };
      const auto including = [&](const std::string_view path) {
        return module().Outside(kGame).With<IncludeFact>(path, kLine);
      };
      return {
        {including("x/a/A.h")},
        {including("game/Other.h"), {}, false},
        {module().Outside("tests/m/Tests.cpp").With<IncludeFact>("x/a/Inner.h", kLine)},
        {module().Outside("game/Inner.h").Outside(kGame).With<IncludeFact>("Inner.h", kLine), {}, false}, // beside it
        {module().Outside(kGame).With<TypeFact>("m::Open", kLine, false)},
        {module()
           .Outside("game/Run.cpp")
           .With<DefinitionFact>("m::Run", kLine)
           .With<TypeFact>("m::Shut", kLine, true)
           .With<HandLinkFact>("m::Run", "m::Run", kLine)
           .With<TypeFact>("m::Shut", kLine, false),
         {},
         false}, // its own ones
        {module().OutsideLink("game/A.h", "sample/x/a/A.h")},
        {module().OutsideLink("game/Away.h", "/elsewhere/Inner.h"), {}, false},
        refused(including("x/a/Inner.h"), "inner-header"),
        refused(including("Inner.h"), "inner-header"),
        refused(including("../sample/x/a/Inner.h"), "inner-header"),
        refused(including("../../sample/x/a/Inner.h"), "inner-header"),
        refused(including("/home/me/project/sample/x/b/../a/Inner.h"), "inner-header"),
        refused(including("inner.h"), "perhaps-inner-header"),
        refused(module().Outside("game/inner.h").Outside(kGame).With<IncludeFact>("Inner.h", kLine), "perhaps-inner-header"),
        {module().Outside(kGame).With<IncludeFact>("inner.h", kLine, true), {}, false}, // a header of the system
        refused(module().Outside(kGame).With<IncludeFact>("Inner.h", kLine, true), "perhaps-inner-header"),
        refused( // `#include_next` does not look beside the file
          module().Outside("game/Inner.h").Outside(kGame).With<IncludeFact>("Inner.h", kLine, false, true),
          "perhaps-inner-header"
        ),
        refused(module().Outside("tests/m/Tests.h").Outside(kGame).With<IncludeFact>("tests/m/Tests.h", kLine), "test-header", "tests/m/Tests.h"),
        {SampleModule("module m\ntests sample/x\nlayer x\npart x/a").File("x/a/A.h"),
         {SampleModule::Refused(2, "tests-overlap", "m", "sample")}},
        {SampleModule("module m\ntests tests/m tests\nlayer x\npart x/a").File("x/a/A.h"),
         {SampleModule::Refused(2, "tests-overlap", "m", "tests/m")}},
        {SampleModule("module m\ntests Proof\nlayer x\npart x/a").File("x/a/A.h").Outside("proof/n/architecture.module"),
         {SampleModule::Refused(2, "tests-overlap", "m", "proof/n")}},
        {withTestsIn("src/m"), {SampleModule::Refused(2, "tests-elsewhere", "m", "tests")}},
        {withTestsIn("tests"), {SampleModule::Refused(2, "tests-elsewhere", "m", "tests")}},
        {withTestsIn("tests/m"), {}, false},
        {besideTestsIn("tests/m"), {SampleModule::Refused(2, "tests-overlap", "m", "tests/m")}},
        {besideTestsIn("tests/M/deep"), {SampleModule::Refused(2, "tests-overlap", "m", "tests/M/deep")}},
        {besideTestsIn("tests"), {SampleModule::Refused(2, "tests-overlap", "m", "tests")}},
        {besideTestsIn("tests/n"), {}, false},
        takingATest("tests/m/Tests.h"),
        takingATest("../../../tests/m/Tests.h"),
        takingATest("Tests.h"),
        {module()
           .Outside("tests/m/Tests.h")
           .Outside("game/Names.h")
           .With<HeaderMacroFact>("M", "tests/m/Tests.h", 1)
           .File("x/a/B.cpp")
           .With<IncludeFact>("M", kLine, false, false, true),
         {SampleModule::RefusedIn("x/a/B.cpp", kLine, "test-header", "m", "tests/m/Tests.h")}},
        {module()
           .Outside("tests/m/Names.h")
           .File("x/b/Names.h")
           .File("x/a/B.cpp")
           .With<IncludeFact>("Names.h", kLine),
         {},
         false}, // its own one
        {module().OutsideLink("sample/x/a/link", "tests/m"),
         {SampleModule::RefusedIn("x/a/link", 1, "test-header", "m", "tests/m")}},
        inATest(withASource().With<IncludeFact>("x/a/A.cpp", kLine), "source-in-a-test", "x/a/A.cpp"),
        inATest(
          withASource().With<HandLinkFact>("m::Hidden", "m::Hidden", kLine), "source-in-a-test", "x/a/A.cpp"
        ),
        {withASource().With<HandLinkFact>("m::Run", "m::Run", kLine)},
        inATest(
          withASource().With<IncludeFact>("", kLine, false, false, true), "unfollowed-include", "all of it"
        ),
        linkedInATest("sample", "all of it"),
        linkedInATest("sample/x/a/Inner.h", "x/a/Inner.h"),
        {module().OutsideLink("tests/m/A.h", "sample/x/a/A.h")},
        refused(including("..\\sample\\x\\a\\INNER.H"), "inner-header"),
        refused(including("/home/me/project/sample/x/a/Inner.h"), "inner-header"),
        refused(byMacro("x/a/Inner.h", false), "inner-header-macro"),
        refused(byMacro("SECOND", true), "inner-header-macro"),
        refused(byMacro("", false), "unfollowed-include", "all of it"),
        {byMacro("x/a/A.h", false)},
        {module().Outside(kGame).With<IncludeFact>("LIBRARY_H", kLine, false, false, true), {}, false},
        {module().File("x/a/Names.h").With<HeaderMacroFact>("M", "x/a/Inner.h", kLine), {}, false}, // a mere text
        refused(
          module().Outside(kGame).With<IncludeFact>("", kLine, false, false, true), "unfollowed-include", "all of it"
        ),
        {module().Outside(kGame).With<LanguageModuleFact>("import game.bridge", kLine), {}, false}, // says no file
        {importing("import N", "x/a/Inner.h"), {}, false},
        {importing("import M.N", "x/a/Inner.h"), {}, false},
        {importing("import M", "x/a/A.h")},
        refused(importing("import M", "x/a/Inner.h"), "inner-header-macro"),
        refused(importing("export import M", "x/a/Inner.h"), "inner-header-macro"),
        refused(importing("import M[[maybe_unused]]", "x/a/Inner.h"), "inner-header-macro"),
        refused(importing("import M", ""), "unfollowed-include", "all of it"),
        refused(importing("import N(a)", "x/a/A.h"), "unfollowed-include", "all of it"),
        refused(
          module()
            .Outside("game/Names.h")
            .With<HeaderMacroFact>("M", "N(x)/Inner.h", 1, true)
            .Outside(kGame)
            .With<IncludeFact>("M", kLine, false, false, true),
          "unfollowed-include",
          "all of it"
        ),
        refused(
          module()
            .Outside("game/Names.h")
            .With<HeaderMacroFact>("M", "x/ N /Inner.h", 1, true)
            .With<HeaderMacroFact>("N", "", 2)
            .Outside(kGame)
            .With<IncludeFact>("M", kLine, false, false, true),
          "unfollowed-include",
          "all of it"
        ),
        refused(module().Outside(kGame).With<LanguageModuleFact>("import \"x/a/Inner.h\"", kLine), "inner-header"),
        refused(module().Outside(kGame).With<LanguageModuleFact>("import <x/a/Inner.h>", kLine), "inner-header"),
        refused(
          module().Outside("other/Inner.h").Outside(kGame).With<IncludeFact>("Inner.h", kLine), "perhaps-inner-header"
        ),
        refused( // in `<>` a compiler does not look beside the file
          module().Outside("game/Inner.h").Outside(kGame).With<IncludeFact>("Inner.h", kLine, true),
          "perhaps-inner-header"
        ),
        refused(
          module().Outside(kGame).With<HandLinkFact>("m::Offered", "m::Offered", kLine), "inner-code", "x/a/A.h"
        ),
        refused(module().Outside(kGame).With<HandLinkFact>("m::Run", "m::Run", kLine), "inner-code"),
        refused(
          module().Outside(kGame).With<HandLinkFact>("_ZN1m3RunEv", "_ZN1m3RunEv", kLine, true, false, true),
          "inner-code"
        ),
        refused(
          module().Outside(kGame).With<HandLinkFact>("?Run@m@@YAXXZ", "?Run@m@@YAXXZ", kLine, true, false, true),
          "inner-code"
        ),
        refused(
          module()
            .Outside(kGame)
            .With<HandLinkFact>("__imp_?Run@m@@YAXXZ", "__imp_?Run@m@@YAXXZ", kLine, true, false, true),
          "inner-code"
        ),
        refused( // of a double in the tests nobody takes a name
          module()
            .Outside("tests/m/Double.cpp")
            .With<DefinitionFact>("m::Run", kLine)
            .Outside(kGame)
            .With<HandLinkFact>("m::Run", "m::Run", kLine),
          "inner-code"
        ),
        refused( // `T Run(int);` declares and may define, so it says nothing about a function
          module()
            .Outside(kGame)
            .With<HandLinkFact>("m::Run", "m::Run", kLine, true, true)
            .With<DefinitionFact>("m::Run", kLine, true),
          "inner-code"
        ),
        refused(
          module()
            .Outside("game/Run.cpp")
            .With<DefinitionFact>("m::Run", kLine)
            .Outside(kGame)
            .With<HandLinkFact>("m::Run", "m::Run", kLine),
          "perhaps-inner-name"
        ),
        refused(
          module()
            .Outside("game/Shut.h")
            .With<TypeFact>("m::Shut", kLine, true)
            .Outside(kGame)
            .With<TypeFact>("m::Shut", kLine, false),
          "perhaps-inner-name"
        ),
        refused(module().Outside(kGame).With<TypeFact>("m::Shut", kLine, false), "inner-type"),
        linked("sample/x/a/Inner.h", "inner-link", "x/a/Inner.h"),
        linked("/home/me/other/sample/x/a/Inner.h", "inner-link", "x/a/Inner.h"),
        linked("C:/other/Sample", "inner-link", "all of it"),
        linked("sample/x", "inner-link", "all of it"),
        linked("Sample/X", "inner-link", "all of it"),
        linked(".", "inner-link", "all of it"),
        linked("tests", "test-header", "tests/m"),
      };
    }
  } // namespace

  Rule OutsideTakesTheApi()
  {
    return {
      "outside-takes-the-api",
      "Code outside a module takes of it only what the module offers.",
      kRefusals,
      kWords,
      Judge,
      Samples
    };
  }
} // namespace architecture_guard
