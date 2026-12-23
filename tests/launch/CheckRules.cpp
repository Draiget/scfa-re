// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
//
// Guards the workflow that looks whether each workflow of a pull request is connected to `scfa check`, and
// that runs the tests of this folder, both for each pull request. Its look fails when these tests no longer run, and
// these fail when it is gone or switched off: whoever ends one of them hears from the other. No test here names a
// workflow, except by what it runs.
//
// Engine addition: https://github.com/Draiget/scfa-re/issues/610

#include "Rules.h"

namespace
{
  using namespace rules;

  constexpr const char* kLook = "cmake -P cmake/launch/check-files.cmake";
  constexpr const char* kProof = "cmake -DPROVE=ON -P cmake/launch/check-files.cmake";
  constexpr const char* kRules =
    "ctest --test-dir build/linux-clang-x64-release-plain --output-on-failure --no-tests=error -R \"^launch$\"";
  constexpr const char* kOnPurpose =
    "CONTRIBUTING.md, \"How to connect a check\", says how to change this rule on purpose";

  /**
   * The text of a workflow without its comments, so that a step which is commented out counts as gone. It knows no
   * strings: a `#` after a blank inside quotes ends the line here too. In the lines that these tests look for, that can
   * only make a rule fail that should hold, and never the other way round.
   */
  std::string WithoutComments(
    const std::string& yaml
  )
  {
    return std::regex_replace(yaml, std::regex(R"((\n *| +)#[^\n]*)"), "");
  }

  /** The workflow that runs `command` as a step, "" without one. */
  std::string WorkflowThatRuns(
    const Texts& texts,
    const std::string& command
  )
  {
    for (const auto& [file, text] : texts) {
      if (file.starts_with(".github/workflows/") && WithoutComments(text).contains("- run: " + command + "\n")) {
        return file;
      }
    }
    return "";
  }

  /**
   * The three steps run for each pull request, and nothing switches them off. A list of paths would have to name every
   * file that a rule reads: a pull request that changed only a workflow, a guide or the mode of a script started none
   * of these rules (https://github.com/Draiget/scfa-re/issues/825).
   */
  Breaches WaysPastTheCheck(
    const Texts& texts
  )
  {
    const std::string why =
      "what breaks a rule, such as a version in a workflow or one that `scfa check` does not know, would go "
      "unseen until somebody else's pull request fails";
    Breaches breaches;
    for (const char* const command : {kLook, kProof, kRules}) {
      const std::string file = WorkflowThatRuns(texts, command);
      if (file.empty()) {
        breaches.push_back(
          {".github/workflows", 1, std::string("no workflow runs `") + command + "`", why, kOnPurpose}
        );
        continue;
      }
      const std::string text = WithoutComments(texts.at(file));
      if (!std::regex_search(text, std::regex(R"(\n  pull_request: *\n+(  )?[a-z])"))) {
        breaches.push_back({file, 1, "not each pull request starts it", why, kOnPurpose});
      }
      static const std::regex off(
        R"(\n *(?:- )?(if: [^\n]*|continue-on-error: [^\n]*|paths-ignore:|branches[a-z-]*:))"
      );
      for (std::sregex_iterator it(text.begin(), text.end(), off), end; it != end; ++it) {
        if ((*it)[1].str() != "if: github.repository == 'Draiget/scfa-re'") {
          breaches.push_back({file, 1, "`" + (*it)[1].str() + "` can switch it off", why, kOnPurpose});
        }
      }
    }
    return breaches;
  }

  TEST(
    CheckRules,
    NothingGoesPastTheCheckOfTheWorkflows
  )
  {
    ExpectKept(WaysPastTheCheck);
  }

  TEST(
    CheckRules,
    NothingGoesPastTheCheckOfTheWorkflows_FindsEachWay
  )
  {
    const std::string file = WorkflowThatRuns(Checkout(), kLook);
    ASSERT_FALSE(file.empty());
    Texts gone = Checkout();
    gone.erase(file);
    ExpectFound(WaysPastTheCheck, gone, ".github/workflows", kLook);
    ExpectFound(WaysPastTheCheck, gone, ".github/workflows", kProof);
    ExpectFound(WaysPastTheCheck, gone, ".github/workflows", kRules);
    for (const char* const command : {kLook, kProof, kRules}) {
      const Texts without = Planted(Checkout(), file, std::string("- run: ") + command + "\n", "- run: true\n");
      ExpectFound(WaysPastTheCheck, without, ".github/workflows", command);
      const Texts ignored = Planted(Checkout(), file, std::string(command) + "\n", std::string(command) + " || true\n");
      ExpectFound(WaysPastTheCheck, ignored, ".github/workflows", command);
    }
    for (const char* const filter : {"paths: [\"src/**\"]", "paths:\n      - \"**\"", "branches: [master]"}) {
      const std::string all = "  pull_request:\n";
      ExpectFound(WaysPastTheCheck, Planted(Checkout(), file, all, all + "    " + filter + "\n"), file, "not each");
    }
    ExpectFound(WaysPastTheCheck, Planted(Checkout(), file, "  pull_request:", "  schedule:"), file, "not each");
    for (const char* const word : {"if: false", "continue-on-error: true", "paths-ignore:"}) {
      ExpectFound(WaysPastTheCheck, Planted(Checkout(), file, "", std::string("\n    ") + word + "\n"), file, word);
    }
  }

  TEST(
    CheckRules,
    TheCheckOfTheWorkflowsFindsEachMistake
  )
  {
    // It plants them itself, in the files that are there, and reads and prints only.
    const std::string said =
      Prints("-DPROVE=ON -P \"" + (kSource / "cmake/launch/check-files.cmake").generic_string() + "\"");
    EXPECT_TRUE(std::regex_search(said, std::regex(R"((^|\n)[1-9][0-9]+ mistakes were planted, and each was found\.)")))
      << said;
  }
} // namespace
