// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "adapters/input/Archive.h"
#include "core/Workers.h"
#include "moho/sim/DesyncDumpReader.h"
#include "online/Zip.h"
#include "online/Json.h"

#include <atomic>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <memory>
#include <utility>
#include <gtest/gtest.h>

namespace
{
  using namespace scfa::desync;

  TEST(
    DesyncArchive,
    BothContainersDescribeTheSameGame
  )
  {
    Archive source;
    const auto zip = source.Read(SCFA_SAMPLES_DIR "/desync-dump.zip");
    const auto tar = source.Read(SCFA_SAMPLES_DIR "/desync-dump.tar.gz");
    ASSERT_TRUE(zip) << zip.error();
    ASSERT_TRUE(tar) << tar.error();
    EXPECT_EQ(zip->gameId, "424242");
    EXPECT_EQ(SplitLines(zip->logs.at(300).Text()).size(), 4u);
    EXPECT_EQ(zip->state.entities.at(0x00000000u).blueprint, "uel0001");
    EXPECT_EQ(zip->hashes.size(), 4u);
    EXPECT_EQ(tar->logs, zip->logs);
    EXPECT_EQ(tar->fields, zip->fields);
    const Dump dumps[]{*zip, *tar};
    const Report report = Compare(dumps);
    EXPECT_FALSE(report.different);
    EXPECT_EQ(report.hashes.agreed, 250);
    EXPECT_EQ(report.hashes.split, 300);
  }

  TEST(
    DesyncArchive,
    RejectsTruncatedInputBeforeComparison
  )
  {
    EXPECT_FALSE(ReadDump("broken.zip", "PK"));
    EXPECT_FALSE(ReadDump("broken.tgz", "\x1f\x8b"));
  }

  TEST(
    DesyncArchive,
    RefusesUnknownVersionsAndBadBeatNames
  )
  {
    const auto version = scfa::online::WriteZip({{"header.json", R"({"format":99})"}});
    ASSERT_TRUE(version);
    const auto badVersion = ReadDump("version.zip", *version);
    ASSERT_FALSE(badVersion);
    EXPECT_EQ(badVersion.error(), "version.zip: unknown dump format 99");
    const auto bad = scfa::online::WriteZip({{"header.json", R"({"format":1})"}, {"beats/beatX.log", "log"}});
    ASSERT_TRUE(bad);
    const auto badBeat = ReadDump("beat.zip", *bad);
    ASSERT_FALSE(badBeat);
    EXPECT_EQ(badBeat.error(), "a dump is damaged (ValueError: beat log name 'beats/beatX.log')");
  }

  TEST(
    DesyncArchive,
    MapIdentityIgnoresCaseButTheHeaderRetainsTheOriginalSpelling
  )
  {
    const auto zip =
      scfa::online::WriteZip({{"header.json", R"({"format":1,"game":{"map":"\u0414\u044e\u043d\u044b"}})"}});
    ASSERT_TRUE(zip);
    const auto dump = ReadDump("map.zip", *zip);
    ASSERT_TRUE(dump);
    EXPECT_EQ(dump->map, "\xd0\xb4\xd1\x8e\xd0\xbd\xd1\x8b");
    EXPECT_EQ(dump->fields.at("game.map").json, R"("\u0414\u044e\u043d\u044b")");
  }

  TEST(
    DesyncArchive,
    ReportsTheOffendingByteAndItsContextInTheHeader
  )
  {
    const auto check = [](const std::string& text, const std::string& why) {
      SCOPED_TRACE(text);
      const auto zip = scfa::online::WriteZip({{"header.json", text}});
      ASSERT_TRUE(zip);
      const auto result = ReadDump("broken.zip", *zip);
      ASSERT_FALSE(result);
      EXPECT_EQ(result.error(), "broken.zip: not a desync dump (" + why + ")");
    };
    check(R"(["format":1])", "invalid character ':' after array element");
    check(R"({"nested":["a:b", [0] !]})", "invalid character '!' after array element");
    check(R"(["x"\])", R"(invalid character '\\' after array element)");
    check("[0\b]", R"(invalid character '\b' after array element)");
    check("[0\x80]", R"(invalid character '\x80' after array element)");
    check("[0\xe2\x80\xa8]", R"(invalid character '\u2028' after array element)");
    check(R"({"format":1 "map":2})", "invalid character '\"' after object key:value pair");
    check(R"({"format" 1})", "invalid character '1' after object key");
    check("{format:1}", "invalid character 'f' looking for beginning of object key string");
    check(R"({"format":})", "invalid character '}' looking for beginning of value");
    check(" \n", "EOF");
    check("[[42]", "unexpected EOF");
    check("{} false", "extra data after the JSON value");
    const auto ordinary = scfa::online::ParseJson("[0 !]");
    ASSERT_FALSE(ordinary);
    EXPECT_EQ(ordinary.error(), "an array doesn't end");
  }

  TEST(
    DesyncArchive,
    ReadsThroughTheGzipChecksumAfterTheTarEndMarker
  )
  {
    std::ifstream stream(SCFA_SAMPLES_DIR "/desync-dump.tar.gz", std::ios::binary);
    ASSERT_TRUE(stream);
    std::string bytes(std::istreambuf_iterator<char>{stream}, {});
    ASSERT_GT(bytes.size(), 8u);
    ASSERT_TRUE(ReadDump("ok.tar.gz", bytes));
    bytes[bytes.size() - 8] ^= 1;
    EXPECT_FALSE(ReadDump("bad-crc.tar.gz", bytes));
    bytes.resize(bytes.size() - 8);
    EXPECT_FALSE(ReadDump("short.tar.gz", bytes));
  }

  TEST(
    DesyncArchive,
    ReusesTheVerifiedLogOnlyWhenPackedBytesAndMetadataMatch
  )
  {
    const std::string log(1024 * 1024, 'a');
    const auto zip = scfa::online::WriteZip({{"header.json", R"({"format":1})"}, {"beats/beat00000.log", log}});
    ASSERT_TRUE(zip);
    DumpReader reader;
    const auto a = reader.Read("a.zip", *zip);
    const auto b = reader.Read("b.zip", *zip);
    ASSERT_TRUE(a);
    ASSERT_TRUE(b);
    EXPECT_EQ(a->logs.at(0).Text().data(), b->logs.at(0).Text().data());
    EXPECT_EQ(b->logs.at(0).Text(), log);

    // Changing the payload alone leaves all sizes and the advertised CRC unchanged.
    const auto payload = zip->find("beats/beat00000.log");
    ASSERT_NE(payload, zip->npos);
    auto damaged = *zip;
    damaged[payload + std::string_view("beats/beat00000.log").size() + 20] ^= 1;
    EXPECT_FALSE(reader.Read("changed.zip", damaged));
    const auto directory = zip->rfind("PK\x01\x02");
    ASSERT_NE(directory, zip->npos);
    for (const auto field : {10u, 16u, 24u}) {
      damaged = *zip;
      damaged[directory + field] ^= 1;
      EXPECT_FALSE(reader.Read("invalid.zip", damaged));
    }
    EXPECT_EQ(a->logs.at(0).Text(), log);
  }

  TEST(
    DesyncArchive,
    ConcurrentReadersVerifyTheSamePackedLogOnceAndShareTheOutcome
  )
  {
    const auto zip = scfa::online::WriteZip(
      {{"header.json", R"({"format":1})"},
       {"hashes.csv", "beat,source,name,reported,ours,match\n50,0,A,aaa,aaa,1\n"},
       {"beats/beat00000.log", std::string(1024 * 1024, 'x')}}
    );
    ASSERT_TRUE(zip);
    Workers workers(4);
    std::atomic<unsigned> checks{0};
    DumpReader reader([&](auto verify) {
      ++checks;
      return workers.Try(std::move(verify));
    });
    auto other = reader;
    Dump dumps[2];
    workers.For(2, [&](std::size_t i) {
      auto result = (i == 0 ? reader : other).Read("same.zip", *zip);
      ASSERT_TRUE(result) << result.error();
      dumps[i] = std::move(*result);
    });
    EXPECT_EQ(checks.load(), 1u);
    EXPECT_FALSE(Compare(dumps).different);
    EXPECT_FALSE(dumps[0].logs.at(0).Materialized());
    EXPECT_FALSE(dumps[1].logs.at(0).Materialized());

    auto damaged = *zip;
    const auto directory = damaged.rfind("PK\x01\x02");
    ASSERT_NE(directory, damaged.npos);
    damaged[directory + 16] ^= 1;
    workers.For(2, [&](std::size_t i) {
      const auto result = (i == 0 ? reader : other).Read("bad.zip", damaged);
      ASSERT_FALSE(result);
      EXPECT_TRUE(result.error().contains("zip: checksum error"));
    });
  }

  TEST(
    DesyncArchive,
    ReusedMembersCountTowardTheLimitAndExpireWithTheLastReader
  )
  {
    const auto zip = scfa::online::WriteZip({{"log", std::string(10000, 'x')}});
    ASSERT_TRUE(zip);
    scfa::online::ZipBatch batch;
    std::weak_ptr<const scfa::SharedBytes> log;
    {
      const auto files = batch.Read(*zip, 10000);
      ASSERT_TRUE(files);
      log = files->at("log");
      EXPECT_FALSE(batch.Read(*zip, 9999));
    }
    EXPECT_TRUE(log.expired());
    EXPECT_TRUE(batch.Read(*zip, 10000));
  }

  TEST(
    DesyncArchive,
    SkipsMaterializingLargeLogsBeforeTheSharedWindow
  )
  {
    const std::string initial(1024 * 1024, 'x');
    const auto make = [&](char last) {
      return scfa::online::WriteZip(
        {{"header.json", R"({"format":1})"},
         {"hashes.csv", "beat,source,name,reported,ours,match\n50,0,A,aaa,aaa,1\n50,1,B,aaa,aaa,1\n"},
         {"beats/beat00000.log", initial + last},
         {"beats/beat00050.log", "current"}}
      );
    };
    DumpReader reader;
    const auto first = make('a');
    const auto second = make('b');
    ASSERT_TRUE(first);
    ASSERT_TRUE(second);
    const auto a = reader.Read("a.zip", *first);
    const auto b = reader.Read("b.zip", *second);
    ASSERT_TRUE(a);
    ASSERT_TRUE(b);
    Dump dumps[]{*a, *b};
    const auto report = Compare(dumps);
    ASSERT_EQ(report.hashes.agreed, 50);
    EXPECT_FALSE(report.different);
    EXPECT_FALSE(dumps[0].logs.at(0).Materialized());
    EXPECT_FALSE(dumps[1].logs.at(0).Materialized());

    // If the hash window is unavailable, the very same logs must still be readable.
    dumps[0].hashes.clear();
    dumps[1].hashes.clear();
    const auto full = Compare(dumps);
    ASSERT_TRUE(full.pairs.at(0).logs.first);
    EXPECT_EQ(full.pairs.at(0).logs.first->beat, 0);
    EXPECT_EQ(dumps[0].logs.at(0).Text(), initial + 'a');
    EXPECT_EQ(dumps[1].logs.at(0).Text(), initial + 'b');
    EXPECT_TRUE(dumps[0].logs.at(0).Materialized());

    auto damaged = *first;
    const auto offset = damaged.find("beats/beat00000.log");
    ASSERT_NE(offset, damaged.npos);
    damaged[offset + std::string_view("beats/beat00000.log").size() + 20] ^= 1;
    EXPECT_FALSE(reader.Read("bad.zip", damaged));

    const auto directory = first->rfind("beats/beat00000.log");
    ASSERT_NE(directory, first->npos);
    ASSERT_GE(directory, 46u);
    for (const auto field : {16u, 24u}) {
      damaged = *first;
      damaged[directory - 46 + field] ^= 1;
      const auto invalid = reader.Read("invalid.zip", damaged);
      ASSERT_FALSE(invalid);
      if (field == 16u)
        EXPECT_EQ(invalid.error(), "invalid.zip: not a desync dump (zip: checksum error)");
    }
  }

  TEST(
    DesyncArchive,
    AvoidsDecodingTheLastReportedBeatTwice
  )
  {
    const std::string log(1024 * 1024, 'x');
    const auto zip = scfa::online::WriteZip(
      {{"header.json", R"({"format":1})"},
       {"hashes.csv", "beat,source,name,reported,ours,match\r\n50,0,A,aaa,aaa,1\r\n50,1,B,aaa,aaa,1\r\n"},
       {"beats/beat00049.log", log + 'a'},
       {"beats/beat00050.log", log + 'b'},
       {"beats/beat00051.log", log + 'c'}}
    );
    ASSERT_TRUE(zip);
    const auto dump = ReadDump("logs.zip", *zip);
    ASSERT_TRUE(dump);
    EXPECT_FALSE(dump->logs.at(49).Materialized());
    EXPECT_TRUE(dump->logs.at(50).Materialized());
    EXPECT_TRUE(dump->logs.at(51).Materialized());
    EXPECT_EQ(dump->logs.at(49).Text(), log + 'a');
  }

  TEST(
    DesyncArchive,
    DecodesTheInitialLogOnceWhenTheFirstHashesAlreadyDisagree
  )
  {
    const auto zip = scfa::online::WriteZip(
      {{"header.json", R"({"format":1})"},
       {"hashes.csv", "beat,source,name,reported,ours,match\n50,0,A,aaa,aaa,1\n50,1,B,bbb,aaa,0\n"},
       {"beats/beat00000.log", std::string(1024 * 1024, 'x')}}
    );
    ASSERT_TRUE(zip);
    const auto dump = ReadDump("split.zip", *zip);
    ASSERT_TRUE(dump);
    EXPECT_TRUE(dump->logs.at(0).Materialized());
  }

  TEST(
    DesyncArchive,
    SnapshotCopiesShareTheTextAndOutliveTheArchive
  )
  {
    Dump copy;
    {
      const auto zip = scfa::online::WriteZip(
        {{"header.json", R"({"format":1})"},
         {"state.txt",
          "Beat 50\r\nArmies\r\n  1 \"Alpha\"\r\nEntities\r\n"
          "0x00000009 bp=uel0001 army=1\r\n  health: 123.5\r\n"
          "0x00000002 bp=uel0002 army=2\n  health: 42\n"
          "0x00000009 bp=uel0003 army=3\n  fuel: 0"}}
      );
      ASSERT_TRUE(zip);
      const auto original = ReadDump("state.zip", *zip);
      ASSERT_TRUE(original);
      copy = *original;
      const auto& before = original->state.entities.at(0x00000009u);
      const auto& after = copy.state.entities.at(0x00000009u);
      EXPECT_EQ(before.text.data(), after.text.data());
      EXPECT_EQ(before.blueprint.data(), after.blueprint.data());
    }
    const auto moved = std::move(copy);
    EXPECT_EQ(moved.state.heading, "Beat 50");
    EXPECT_EQ(moved.state.order, (Snapshot::Keys{{0, false}, {9, true}, {2, true}}));
    const auto& block = moved.state.entities.at(0x00000009u);
    EXPECT_EQ(block.blueprint, "uel0001");
    EXPECT_EQ(block.text, "0x00000009 bp=uel0001 army=1\r\n  health: 123.5\r\n");
    EXPECT_EQ(block.army, 1);
    ASSERT_EQ(block.repeated.size(), 1u);
    EXPECT_EQ(block.repeated.front(), "0x00000009 bp=uel0003 army=3\n  fuel: 0");
    EXPECT_EQ(moved.state.armies.at("army 1").text, "  1 \"Alpha\"\r\n");
  }

  TEST(
    DesyncArchive,
    KeepsFullEntityIdsSeparateFromArmyKeys
  )
  {
    const auto zip = scfa::online::WriteZip(
      {{"header.json", R"({"format":1})"},
       {"state.txt",
        "Armies\n  1 \"Alpha\"\n  01 \"Other\"\nEntities\n"
        "0xffffffff bp=last army=-1\n0x00000000 bp=first army=0\n0x80000000 bp=high army=1\n"}}
    );
    ASSERT_TRUE(zip);
    const auto dump = ReadDump("keys.zip", *zip);
    ASSERT_TRUE(dump);
    EXPECT_EQ(dump->state.order.size(), 5u);
    EXPECT_EQ(dump->state.entities.at(0xffffffffu).blueprint, "last");
    EXPECT_EQ(dump->state.entities.at(0x80000000u).blueprint, "high");
    EXPECT_EQ(dump->state.entities.at(0x00000000u).blueprint, "first");
  }

  TEST(
    DesyncArchive,
    ReportsTheEarliestBadMemberEvenIfItsVerificationFinishesLast
  )
  {
    const auto zip = scfa::online::WriteZip(
      {{"header.json", R"({"format":1})"},
       {"hashes.csv", "beat,source,name,reported,ours,match\n50,0,A,a,a,1\n50,1,B,a,a,1\n"},
       {"beats/beat00000.log", std::string(1024 * 1024, 'a')},
       {"state.txt", "snapshot"}}
    );
    ASSERT_TRUE(zip);
    auto damaged = *zip;
    const auto first = damaged.rfind("beats/beat00000.log");
    const auto last = damaged.rfind("state.txt");
    ASSERT_NE(first, damaged.npos);
    ASSERT_NE(last, damaged.npos);
    ASSERT_GE(first, 46u);
    ASSERT_GE(last, 46u);
    damaged[first - 46 + 16] ^= 1;
    damaged[last - 46 + 10] = 99;
    DumpReader reader;
    const auto result = reader.Read("bad.zip", damaged);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.error(), "bad.zip: not a desync dump (zip: checksum error)");
    EXPECT_TRUE(reader.Read("ok.zip", *zip));
  }

  TEST(
    DesyncArchive,
    MetadataReadLeavesLogsAndSnapshotForTheFullRead
  )
  {
    Archive source;
    for (const auto* path : {SCFA_SAMPLES_DIR "/desync-dump.zip", SCFA_SAMPLES_DIR "/desync-dump.tar.gz"}) {
      const auto preview = source.Read(path, DumpRead::Metadata);
      ASSERT_TRUE(preview);
      EXPECT_TRUE(preview->logs.empty());
      EXPECT_FALSE(preview->state.storage);
      EXPECT_EQ(preview->hashes.size(), 4u);
      const auto full = source.Read(path);
      ASSERT_TRUE(full);
      EXPECT_FALSE(full->logs.empty());
      EXPECT_TRUE(full->state.storage);
      EXPECT_EQ(full->gameId, preview->gameId);
      EXPECT_EQ(full->hashes.size(), preview->hashes.size());
      EXPECT_EQ(full->inputBytes, preview->inputBytes);
      EXPECT_GT(preview->inputBytes, std::filesystem::file_size(path));
    }
  }
} // namespace
