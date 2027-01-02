// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "core/Compare.h"
#include "core/Workers.h"

#include <stdexcept>
#include <thread>
#include <gtest/gtest.h>

namespace
{
  using namespace scfa::desync;

  TEST(
    DesyncCompare,
    OneThreadIsSerialAndNestedWorkCannotExceedTheLimit
  )
  {
    Workers serial(1);
    EXPECT_FALSE(serial.Try([] {}).valid());
    const auto caller = std::this_thread::get_id();
    Workers two(2);
    auto result = two.Try([&] {
      const auto worker = std::this_thread::get_id();
      if (worker == caller || two.Try([] {}).valid())
        return false;
      std::vector<std::thread::id> ids(8);
      two.For(ids.size(), [&](std::size_t i) {
        ids[i] = std::this_thread::get_id();
      });
      for (const auto id : ids)
        if (id != worker)
          return false;
      return true;
    });
    ASSERT_TRUE(result.valid());
    EXPECT_TRUE(result.get());
    EXPECT_THROW(
      two.For(
        16,
        [](std::size_t i) {
      if (i == 3)
        throw std::runtime_error("failed comparison");
    }
      ),
      std::runtime_error
    );
    std::vector<int> visits(33);
    two.For(visits.size(), [&](std::size_t i) {
      ++visits[i];
    });
    EXPECT_EQ(visits, std::vector<int>(33, 1));
  }

  TEST(
    DesyncCompare,
    UnevenStateRangesKeepBothOrdersAndEveryChange
  )
  {
    Dump dumps[2];
    for (std::uint32_t id = 0; id < 33007; ++id) {
      if (id % 7 != 0)
        dumps[0].state.Entity(id).text = "before";
      const auto reverse = 33006 - id;
      if (reverse % 13 != 0)
        dumps[1].state.Entity(reverse).text = reverse % 3 ? "before" : "after";
    }
    dumps[0].state.ArmyBlock("army 01").text = "first";
    dumps[1].state.ArmyBlock("army 1").text = "second";
    const auto expected = ComparePair(dumps[0], dumps[1], 0);
    ASSERT_FALSE(expected.states.changed.empty());
    for (const auto count : {1u, 2u, 4u, 8u}) {
      Workers workers(count);
      const auto actual = ComparePair(dumps[0], dumps[1], 0, &workers);
      EXPECT_EQ(actual.states.leftOnly, expected.states.leftOnly);
      EXPECT_EQ(actual.states.rightOnly, expected.states.rightOnly);
      EXPECT_EQ(actual.states.changed, expected.states.changed);
    }
  }

  TEST(
    DesyncCompare,
    CountsOnlySimulationChangesAndComparesEachAgainstTheFirst
  )
  {
    Dump first;
    first.switches = {{"sim_DesyncRecorder", "1"}, {"ui_scale", "2"}, {"sim_LeadOnSchedule", "0"}};
    first.fields["settings.mxcsr"] = {"1", 1};
    Dump replay;
    replay.replay = true;
    Dump changed = first;
    changed.switches["sim_workers"] = "4";
    const Dump dumps[]{first, replay, changed};
    const Report report = Compare(dumps);
    ASSERT_EQ(report.pairs.size(), 2u);
    ASSERT_EQ(report.pairs[0].header.size(), 3u);
    EXPECT_EQ(report.pairs[0].header[0].reason, Reason::Missing);
    EXPECT_EQ(report.pairs[0].header[1].reason, Reason::Replay);
    EXPECT_EQ(report.pairs[0].header[2].reason, Reason::Client);
    EXPECT_FALSE(Compare(std::span(dumps).first(2)).different);
    ASSERT_EQ(report.pairs[1].header.size(), 1u);
    EXPECT_EQ(report.pairs[1].header[0].reason, Reason::Difference);
    EXPECT_TRUE(report.different);
  }

  TEST(
    DesyncCompare,
    AHashSplitOnlySetsTheSearchBoundary
  )
  {
    Dump a;
    a.hashes = {{50, "Z", "1", "1"}, {100, "Z", "2", "2"}, {150, "Z", "3", "3"}};
    Dump b;
    b.hashes = {{50, "A", "1", "1"}, {100, "A", "1", "2"}, {150, "A", "3", "3"}};
    a.logs = {{0, "earlier"}, {50, "x"}, {100, "same\r\n"}};
    b.logs = {{0, "different"}, {100, "same\n"}};
    const Dump dumps[]{a, b};
    const Report report = Compare(dumps);
    EXPECT_FALSE(report.different);
    EXPECT_EQ(report.hashes.agreed, 50);
    EXPECT_EQ(report.hashes.split, 100);
    ASSERT_EQ(report.hashes.groups.size(), 2u);
    EXPECT_EQ(report.hashes.groups[0].names, Lines{"A"});
    ASSERT_EQ(report.pairs.size(), 1u);
    EXPECT_EQ(report.pairs[0].logs.missing, std::vector<int>{50});
  }

  TEST(
    DesyncCompare,
    FindsTheFirstUnequalLineIncludingAnEarlyEnd
  )
  {
    Dump dumps[2];
    dumps[0].logs = {{3, "same"}, {8, "a"}};
    dumps[1].logs = {{3, "same\nextra"}, {8, "b"}};
    const Report report = Compare(dumps);
    ASSERT_TRUE(report.different);
    ASSERT_EQ(report.pairs.size(), 1u);
    const auto& first = report.pairs[0].logs.first;
    ASSERT_TRUE(first);
    EXPECT_EQ(first->beat, 3);
    EXPECT_EQ(first->line, 1u);
  }

  TEST(
    DesyncCompare,
    KeepsSnapshotOrderAndDistinguishesAbsenceFromChange
  )
  {
    Dump dumps[2];
    Snapshot& a = dumps[0].state;
    a.ArmyBlock("army 1").text = "old";
    a.Entity(9).text = "old";
    a.Entity(2).text = "old";
    Snapshot& b = dumps[1].state;
    b.Entity(9).text = "new";
    b.ArmyBlock("army 1").text = "new";
    b.Entity(3).text = "new";
    const Report report = Compare(dumps);
    EXPECT_TRUE(report.different);
    ASSERT_EQ(report.pairs.size(), 1u);
    const auto& states = report.pairs[0].states;
    EXPECT_EQ(states.changed, (Snapshot::Keys{{0, false}, {9, true}}));
    EXPECT_EQ(states.leftOnly, (Snapshot::Keys{{2, true}}));
    EXPECT_EQ(states.rightOnly, (Snapshot::Keys{{3, true}}));
  }

  TEST(
    DesyncCompare,
    LocalizesHashesCallsAndArmyEconomyWithoutCrossingSections
  )
  {
    const std::string log = "  0x00000001\n    bp:uel0001\n    energy[1] = 250\n    1234567890abcdef1234567890abcdef\n"
                            "Armies\n  \"Alpha\" [ARMY_1]\n  stored: 400";
    const auto hash = Locate(log, log.find("    123"));
    EXPECT_EQ(hash.after, "energy[1] = 250");
    EXPECT_EQ(hash.entity, "0x00000001");
    EXPECT_EQ(hash.blueprint, "uel0001");
    const auto economy = Locate(log, log.find("  stored"));
    EXPECT_EQ(economy.economy, "Alpha [ARMY_1]");
    EXPECT_EQ(economy.field, "stored");
    const std::string section = "  0x00000001\nDirty Entities\n  count: 1";
    EXPECT_TRUE(Locate(section, section.find("  count")).entity.empty());
    const auto call = Locate("0x0ff0abcd->SetTarget(3)", 0);
    EXPECT_EQ(call.entity, "0x0ff0abcd");
    EXPECT_EQ(call.field, "SetTarget");
  }

  TEST(
    DesyncCompare,
    RefusesUnrelatedDumpsBeforeLookingAtTheirLogs
  )
  {
    Dump dumps[2];
    dumps[0].map = "first";
    dumps[1].map = "second";
    dumps[0].logs = {{0, "earlier"}};
    dumps[1].logs = {{0, "later"}};
    const auto refused = Compare(dumps);
    EXPECT_TRUE(refused.refused);
    EXPECT_TRUE(refused.pairs.empty());
    const auto allowed = Compare(dumps, true);
    EXPECT_FALSE(allowed.refused);
    EXPECT_TRUE(allowed.different);
  }

  TEST(
    DesyncCompare,
    FindsEveryLineBreakAtVectorBoundaries
  )
  {
    for (const auto length : {0u, 1u, 15u, 16u, 17u, 31u, 32u, 63u, 64u, 127u, 255u}) {
      for (bool binary : {false, true}) {
        std::string line(length, 'x');
        if (binary && length > 2) {
          line[1] = '\0';
          line[2] = static_cast<char>(0xff);
        }
        for (auto separator : {"\r", "\r\n", "\n", "\v", "\f", "\x1c", "\x1d", "\x1e"}) {
          const auto bytes = line + separator + "another line beyond the first vector";
          std::string_view rest = bytes;
          EXPECT_EQ(NextLine(rest), line);
          EXPECT_EQ(rest, "another line beyond the first vector");
        }
        std::string_view rest = line;
        EXPECT_EQ(NextLine(rest), line);
        EXPECT_TRUE(rest.empty());
      }
    }
  }
} // namespace
