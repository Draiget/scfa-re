// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "adapters/report/Text.h"
#include "adapters/input/Archive.h"

#include "platform/Process.h"
#include "online/Zip.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <gtest/gtest.h>

namespace
{
  using namespace scfa::desync;

  TEST(
    DesyncReport,
    LocatesAnEntityAndShowsOnlyTheRequestedContext
  )
  {
    const auto sample = Archive().Read(SCFA_SAMPLES_DIR "/desync-dump.zip");
    ASSERT_TRUE(sample);
    Dump dumps[]{*sample, *sample};
    std::string log(dumps[1].logs.at(300).Text());
    ASSERT_TRUE(log.contains("12000.0"));
    log.replace(log.find("12000.0"), 7, "11000.0");
    dumps[1].logs.at(300) = std::move(log);
    std::ostringstream out;
    ASSERT_TRUE(Text(out).Write(dumps, Compare(dumps), {1, 0}));
    const auto text = out.str();
    EXPECT_TRUE(text.contains(
      "first difference: beat 300, line 4\n  about: entity 0x00000000 bp=uel0001 army 0 Alpha [ARMY_1]\n  field: "
      "health\n"
    ));
    EXPECT_FALSE(text.contains("Dirty Entities"));
    EXPECT_TRUE(text.ends_with("Result: the dumps differ\n"));
  }

  TEST(
    DesyncReport,
    ForceReportsDifferentGamesButDoesNotCountTheIds
  )
  {
    Dump dumps[2];
    dumps[0].gameId = "2";
    dumps[1].gameId = "1";
    const auto report = Compare(dumps);
    std::ostringstream out;
    const Text sink(out);
    EXPECT_FALSE(sink.Write(dumps, report, {}));
    EXPECT_TRUE(out.str().empty());
    ASSERT_TRUE(sink.Write(dumps, Compare(dumps, true), {}));
    EXPECT_TRUE(out.str().starts_with("warning: the dumps come from different FAF games: 1, 2\n"));
    EXPECT_TRUE(out.str().ends_with("Result: no difference between the dumps\n"));
  }

  TEST(
    DesyncReport,
    DamagedHashesKeepTheHeaderOnStandardOutput
  )
  {
    Dump dumps[2];
    dumps[1].hashError = "KeyError: 'ours'";
    std::ostringstream out;
    const auto result = Text(out).Write(dumps, Compare(dumps), {});
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), "a dump is damaged (KeyError: 'ours')");
    EXPECT_TRUE(out.str().ends_with("== 2. Hashes\n"));
  }

  TEST(
    DesyncReport,
    StateLimitHidesDetailsButKeepsTheFullCounts
  )
  {
    Dump dumps[2];
    for (auto& dump : dumps) {
      auto& state = dump.state;
      state.ArmyBlock("army 0").text = "  0 \"Alpha\"\n  mass: 50";
      state.Entity(1).text = "0x00000001 bp=uel0001 army=0\n  health: 10";
    }
    dumps[1].state.armies.at("army 0").text = "  0 \"Alpha\"\n  mass: 60";
    dumps[1].state.entities.at(1).text = "0x00000001 bp=uel0001 army=0\n  health: 5";
    std::ostringstream out;
    ASSERT_TRUE(Text(out).Write(dumps, Compare(dumps), {0, 1}));
    const auto text = out.str();
    EXPECT_TRUE(text.contains("entities: 1 in A, 1 in B; 1 differ"));
    EXPECT_TRUE(text.contains("armies that differ: army 0"));
    EXPECT_TRUE(text.contains("    A mass: 50\n    B mass: 60\n  ... 1 more\n"));
    EXPECT_FALSE(text.contains("health:"));
    EXPECT_TRUE(text.ends_with("Result: the dumps differ\n"));
  }

  TEST(
    DesyncCommand,
    ThreadLimitKeepsTheCompleteReportInArgumentOrder
  )
  {
    const std::string zip = SCFA_SAMPLES_DIR "/desync-dump.zip";
    const std::string tar = SCFA_SAMPLES_DIR "/desync-dump.tar.gz";
    for (const Lines& paths : {Lines{zip, tar}, Lines{zip, tar, zip, zip, tar, zip, tar, tar, zip, tar}}) {
      auto args = paths;
      args.insert(args.end(), {"--threads", "1"});
      const auto serial = platform::process::Run(SCFA_DESYNC_EXE, args, std::chrono::seconds(20));
      ASSERT_TRUE(serial) << serial.error();
      ASSERT_EQ(serial->exitCode, 0) << serial->err;
      ASSERT_TRUE(serial->out.contains("no difference between the dumps"));
      for (const auto count : {"2", "4", "8"}) {
        args = paths;
        args.emplace_back(std::string("--threads=") + count);
        const auto run = platform::process::Run(SCFA_DESYNC_EXE, args, std::chrono::seconds(20));
        ASSERT_TRUE(run) << run.error();
        EXPECT_EQ(run->exitCode, serial->exitCode);
        EXPECT_EQ(run->out, serial->out);
        EXPECT_EQ(run->err, serial->err);
      }
    }
  }

  TEST(
    DesyncCommand,
    RejectsInvalidThreadCountsBeforeOpeningFiles
  )
  {
    for (const auto value : {"-1", "0", "9", "2x", "999999999999", ""}) {
      const auto run = platform::process::Run(
        SCFA_DESYNC_EXE, {"a.zip", "b.zip", std::string("--threads=") + value}, std::chrono::seconds(20)
      );
      ASSERT_TRUE(run) << run.error();
      EXPECT_EQ(run->exitCode, 2);
      EXPECT_TRUE(run->out.empty());
      EXPECT_TRUE(run->err.contains("--threads expects a number from 1 to 8")) << run->err;
    }
  }

  TEST(
    DesyncCommand,
    UnknownOptionPrintsTheWholeUsageToStandardError
  )
  {
    const auto result =
      platform::process::Run(SCFA_DESYNC_EXE, {"compare", "a.zip", "b.zip", "--unknown"}, std::chrono::seconds(20));
    ASSERT_TRUE(result) << result.error();
    EXPECT_EQ(result->exitCode, 2);
    EXPECT_TRUE(result->out.empty());
    std::string error = result->err;
    std::erase(error, '\r');
    EXPECT_EQ(
      error,
      "usage: desync-diff [compare] A.zip B.zip [C.zip ...] [-C LINES] [--states N] [--force]\n"
      "       desync-diff rebuild A.zip --exe HEADLESS.exe --replay FILE --init FILE [--out DIR]\n"
      "                   [--timeout SECONDS] [--no-compare] [-- ENGINE ARGS...]\n"
      "       desync-diff serve [--host 127.0.0.1] [--port 4319] [--prefix /dumps] [--out DIR]\n"
      "                   [--token T] [--read-token R] [--max-mb 64]\n"
      "error: unrecognized arguments: --unknown\n"
    );
  }

  TEST(
    DesyncReport,
    FindsDistantSubjectsAndPrintsOnlyTheContextAroundAnUnequalLine
  )
  {
    Dump dumps[2];
    std::string prefix = "Dirty Entities\r\n  0x00200001\r\n    bp:uel0001\r\n";
    for (int i = 0; i < 10000; ++i)
      prefix += "    same\n";
    dumps[0].logs[42] = prefix + "before\r\n\nhealth: 1\rthen A\nlast A\nhidden";
    dumps[1].logs[42] = prefix + "before\n\nhealth: 2\nthen B\r\nlast B";
    const auto report = Compare(dumps);
    ASSERT_TRUE(report.pairs.at(0).logs.first);
    const auto& first = *report.pairs[0].logs.first;
    EXPECT_EQ(first.line, 10005u);
    EXPECT_EQ(first.location.blueprint, "uel0001");
    std::ostringstream out;
    ASSERT_TRUE(Text(out).Write(dumps, report, {2, 0}));
    EXPECT_TRUE(out.str().contains(
      "    before\n    \n  A health: 1\n  B health: 2\n"
      "    -- then on A:\n    then A\n    last A\n    -- then on B:\n    then B\n    last B\n"
    ));
    EXPECT_FALSE(out.str().contains("hidden"));
    EXPECT_FALSE(out.str().contains("    same"));
  }

  TEST(
    DesyncReport,
    EmptyLineAndEndOfLogAreDifferent
  )
  {
    Dump dumps[2];
    dumps[0].logs[7] = "x\r\n";
    dumps[1].logs[7] = "x\n\n";
    std::ostringstream out;
    ASSERT_TRUE(Text(out).Write(dumps, Compare(dumps), {0, 0}));
    EXPECT_TRUE(out.str().contains("first difference: beat 7, line 2"));
    EXPECT_TRUE(out.str().contains("  A (end of log)\n  B \n"));
  }

  TEST(
    DesyncReport,
    ComparesRepeatedStateBlocksByLineAndDistinguishesBlankFromMissing
  )
  {
    Dump dumps[2];
    auto& a = dumps[0].state.Entity(1);
    auto& b = dumps[1].state.Entity(1);
    a.text = "0x00000001 bp=uel0001 army=0\r\n  health: 10\r\n";
    b.text = "0x00000001 bp=uel0001 army=0\n  health: 10\n";
    a.repeated = {"0x00000001 bp=uel0001 army=0\r  fuel: 1\r"};
    b.repeated = {"0x00000001 bp=uel0001 army=0\n  fuel: 1"};
    EXPECT_FALSE(Compare(dumps).different);

    b.repeated.back() = "0x00000001 bp=uel0001 army=0\n  fuel: 1\n\n";
    const auto report = Compare(dumps);
    ASSERT_TRUE(report.different);
    std::ostringstream out;
    ASSERT_TRUE(Text(out).Write(dumps, report, {0, 1}));
    EXPECT_TRUE(out.str().contains("    A (none)\n    B \n"));
  }

  TEST(
    DesyncCommand,
    UsesTheLastPlayersHashesBeforePrintingTheFirstPair
  )
  {
    const auto folder = std::filesystem::path(testing::TempDir()) /
      ("desync-diff-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    ASSERT_TRUE(std::filesystem::create_directory(folder));
    struct Cleanup
    {
      std::filesystem::path folder;
      ~Cleanup()
      {
        std::error_code error;
        std::filesystem::remove_all(folder, error);
      }
    } cleanup{folder};

    Lines args{"compare"};
    for (const std::string name : {"a.zip", "b.zip", "c.zip"}) {
      // A and B disagree at 10. C supplies the second matching hash at 50, so 10 is outside the window.
      const auto zip = scfa::online::WriteZip(
        {{"header.json", R"({"format":1})"},
         {"hashes.csv",
          std::string("beat,source,name,reported,ours,match\n") +
            (name == "c.zip" ? "50,1,B,aaa,aaa,1\n" : "50,0,A,aaa,aaa,1\n")},
         {"beats/beat00010.log", name},
         {"beats/beat00050.log", "equal"}}
      );
      ASSERT_TRUE(zip);
      args.push_back((folder / name).string());
      ASSERT_TRUE(std::ofstream(args.back(), std::ios::binary) << *zip);
    }
    const auto result = platform::process::Run(SCFA_DESYNC_EXE, args, std::chrono::seconds(20));
    ASSERT_TRUE(result) << result.error();
    EXPECT_EQ(result->exitCode, 0) << result->out << result->err;
    EXPECT_TRUE(result->out.contains("last beat every hash matched: 50"));
    EXPECT_FALSE(result->out.contains("first difference:"));

    args.push_back((folder / "missing.zip").string());
    const auto missing = platform::process::Run(SCFA_DESYNC_EXE, args, std::chrono::seconds(20));
    ASSERT_TRUE(missing) << missing.error();
    EXPECT_EQ(missing->exitCode, 2);
    EXPECT_TRUE(missing->out.empty());
    EXPECT_TRUE(missing->err.contains("missing.zip"));

    // The missing file is noticed during the preview, but a peer before it has a corrupt log.
    auto damaged = scfa::online::WriteZip({{"header.json", R"({"format":1})"}, {"beats/beat00010.log", "bad"}});
    ASSERT_TRUE(damaged);
    const auto directory = damaged->rfind("PK\x01\x02");
    ASSERT_NE(directory, damaged->npos);
    (*damaged)[directory + 16] ^= 1;
    ASSERT_TRUE(std::ofstream(args[3], std::ios::binary) << *damaged);
    const auto earlier = platform::process::Run(SCFA_DESYNC_EXE, args, std::chrono::seconds(20));
    ASSERT_TRUE(earlier) << earlier.error();
    EXPECT_EQ(earlier->exitCode, 2);
    EXPECT_TRUE(earlier->out.empty());
    EXPECT_TRUE(earlier->err.contains("c.zip: not a desync dump (zip: checksum error)")) << earlier->err;
  }
} // namespace
