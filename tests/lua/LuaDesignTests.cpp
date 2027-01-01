// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The game's file of the design (design/generated/game/design.lua): the game's own Lua reads every value of it
// as the generator wrote it. The file bears a checksum over all of its values, which the generator took from the
// source; the test goes through what Lua made of the file and works the same checksum out: a number by its bits, a
// truth value or a text by its kind, an empty table by a line of its own (design/checks/generate/game/checksum.ts). The
// checksum the test expects stands in the test, so that a file written wrongly is refused even when the checksum it
// bears agrees.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>
#include <gtest/gtest.h>

#include "LuaTestSupport.h"

namespace
{
  std::string DesignText()
  {
    std::ifstream in(SCFA_DESIGN_LUA, std::ios::binary);
    EXPECT_TRUE(in.good()) << SCFA_DESIGN_LUA;
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
  }

  /** A text as JSON writes it: in quotes, with the signs JSON escapes. */
  std::string JsonString(
    const std::string& value
  )
  {
    std::string out = "\"";
    for (const unsigned char ch : value) {
      switch (ch) {
      case '"':
        out += "\\\"";
        break;
      case '\\':
        out += "\\\\";
        break;
      case '\b':
        out += "\\b";
        break;
      case '\f':
        out += "\\f";
        break;
      case '\n':
        out += "\\n";
        break;
      case '\r':
        out += "\\r";
        break;
      case '\t':
        out += "\\t";
        break;
      default:
        if (ch < 0x20) {
          char text[8];
          std::snprintf(text, sizeof(text), "\\u%04x", ch);
          out += text;
        } else {
          out += static_cast<char>(ch);
        }
      }
    }
    return out + "\"";
  }

  /**
   * A number by the bits that Lua holds of it, in hex: two numbers that differ anywhere differ here.
   */
  std::string NumberText(
    const lua_Number value
  )
  {
    static_assert(sizeof(lua_Number) == sizeof(std::uint32_t), "the generator writes the bits of 32");
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    char text[9];
    std::snprintf(text, sizeof(text), "%08x", static_cast<unsigned>(bits));
    return text;
  }

  /**
   * Adds a line for each value below the one on the top of the stack, `<way>=<kind>:<value>`, and leaves the stack as
   * it was.
   */
  void AddLines(
    lua_State* L,
    const std::string& way,
    std::string& lines
  )
  {
    const int type = lua_type(L, -1);
    if (type == LUA_TBOOLEAN) {
      lines += way + "=b:" + (lua_toboolean(L, -1) != 0 ? "true" : "false") + "\n";
      return;
    }
    if (type == LUA_TNUMBER) {
      lines += way + "=n:" + NumberText(lua_tonumber(L, -1)) + "\n";
      return;
    }
    if (type != LUA_TTABLE) {
      ASSERT_EQ(type, LUA_TSTRING) << way;
      lines += way + "=s:" + JsonString(lua_tostring(L, -1)) + "\n";
      return;
    }
    // A list goes by its numbers, any other table by the bytes of its keys.
    std::vector<std::pair<std::string, int>> keys;
    int numbers = 0;
    lua_pushnil(L);
    while (lua_next(L, -2) != 0) {
      lua_pop(L, 1);
      if (lua_type(L, -1) == LUA_TNUMBER) {
        ++numbers;
      } else {
        ASSERT_EQ(lua_type(L, -1), LUA_TSTRING) << way;
        keys.emplace_back(lua_tostring(L, -1), 0);
      }
    }
    ASSERT_TRUE(numbers == 0 || keys.empty()) << way << " is a list and a table at once";
    if (keys.empty() && numbers == 0) {
      lines += way + "={}\n";
      return;
    }
    std::sort(keys.begin(), keys.end());
    for (int number = 1; number <= numbers; ++number) {
      keys.emplace_back(std::to_string(number), number);
    }
    for (const auto& [name, number] : keys) {
      if (number != 0) {
        lua_rawgeti(L, -1, number);
      } else {
        lua_pushstring(L, name.c_str());
        lua_rawget(L, -2);
      }
      AddLines(L, way + "/" + (number != 0 ? name : JsonString(name)), lines);
      lua_pop(L, 1);
      if (::testing::Test::HasFatalFailure()) {
        return;
      }
    }
  }

  /** FNV-1a with 64 bits, in 16 digits. */
  std::string ChecksumOf(
    const std::string& lines
  )
  {
    std::uint64_t sum = 0xcbf29ce484222325u;
    for (const char byte : lines) {
      sum = (sum ^ static_cast<unsigned char>(byte)) * 0x100000001b3u;
    }
    char text[17];
    std::snprintf(text, sizeof(text), "%016llx", static_cast<unsigned long long>(sum));
    return text;
  }

  class LuaDesign : public scfa_lua_tests::LuaFixture
  {
  protected:
    /**
     * The checksum of the values that Lua reads from `source`, beside the one that the file bears.
     */
    std::pair<std::string, std::string> Checksums(
      const std::string& source
    )
    {
      const LuaPlus::LuaObject whole = Run(source);
      whole.PushStack(L());
      lua_pushstring(L(), "design");
      lua_rawget(L(), -2);
      std::string lines;
      AddLines(L(), "", lines);
      lua_pushstring(L(), "checksum");
      lua_rawget(L(), -3);
      const char* const borne = lua_tostring(L(), -1);
      std::string bears = borne != nullptr ? borne : "";
      lua_pop(L(), 3);
      return {ChecksumOf(lines), std::move(bears)};
    }
  };
} // namespace

TEST_F(
  LuaDesign,
  ReadsEachValueAsTheGeneratorWroteIt
)
{
  const auto [read, borne] = Checksums(DesignText());
  EXPECT_EQ(read, borne);
}

TEST_F(
  LuaDesign,
  BearsTheChecksumWorkedOutFromTheSource
)
{
  const auto [read, borne] = Checksums(DesignText());
  // The checksum the generator works out from the source itself, of the file in the repository.
  const std::string expected = "ba3c23238c21ea5d";
  EXPECT_EQ(read, expected);
  EXPECT_EQ(borne, expected);
}

TEST_F(
  LuaDesign,
  GivesEachValueWithItsKind
)
{
  const std::string script = "local file = (function() " + DesignText() +
    " end)()\n"
    "local design = file.design\n"
    "local large\n"
    "for _, group in design.values do\n"
    "  if group.by and group.by[1] == 'space' and group.values.large then large = group.values.large end\n"
    "end\n"
    "return {\n"
    "  height = large['button-height'],\n"
    "  launch = design.texts['actions/launch'],\n"
    "  kind = design.parts['components/actions/button'].properties.kind.first,\n"
    "  lit = design.parts['components/actions/button'].properties.lit.first,\n"
    "  countKind = design.parts['components/status/count'].properties.kind.first,\n"
    "  countEvents = design.parts['components/status/count'].events,\n"
    "  madeOf = design.parts['components/actions/button']['made-of'],\n"
    "  capitalsWhen = design.parts['components/actions/button'].rules.capitals.when,\n"
    "  iconBox = design.icons.faction.aeon.box,\n"
    "  roomHead = design.pages.room.parts[2],\n"
    "}\n";
  const LuaPlus::LuaObject answer = Run(script);
  ASSERT_TRUE(answer.IsTable());
  EXPECT_TRUE(answer["height"].IsNumber());
  EXPECT_DOUBLE_EQ(answer["height"].GetNumber(), 40.0);
  EXPECT_TRUE(answer["launch"].IsString());
  EXPECT_STREQ(answer["launch"].GetString(), "Launch");
  EXPECT_STREQ(answer["kind"].GetString(), "plain");
  EXPECT_TRUE(answer["lit"].IsBoolean());
  EXPECT_FALSE(answer["lit"].GetBoolean());
  EXPECT_STREQ(answer["countKind"].GetString(), "mass");
  EXPECT_TRUE(answer["countEvents"].IsTable());
  ASSERT_TRUE(answer["madeOf"].IsTable());
  EXPECT_STREQ(answer["madeOf"][1].GetString(), "primitives/interaction/pressable");
  EXPECT_STREQ(answer["capitalsWhen"].GetString(), "The button is the main one");
  EXPECT_TRUE(answer["iconBox"].IsNumber());
  EXPECT_DOUBLE_EQ(answer["iconBox"].GetNumber(), 60.0);
  EXPECT_STREQ(answer["roomHead"].GetString(), "widgets/bars/room-head");
}

TEST_F(
  LuaDesign,
  SeesOneChangedValue
)
{
  std::string source = DesignText();
  const std::string value = "[\"control-height\"] = ";
  const std::size_t at = source.find(value);
  ASSERT_NE(at, std::string::npos);
  source.insert(at + value.size(), "1");
  const auto [read, borne] = Checksums(source);
  EXPECT_NE(read, borne);
}

TEST_F(
  LuaDesign,
  GivesTheHeightOfAButtonByItsName
)
{
  const std::string script = "local file = (function() " + DesignText() +
    " end)()\n"
    "for _, group in file.design.values do\n"
    "  if group.by and group.by[1] == 'space' and group.values.large['button-height'] then\n"
    "    return { height = group.values.large['button-height'] }\n"
    "  end\n"
    "end";
  const LuaPlus::LuaObject answer = Run(script);
  ASSERT_TRUE(answer.IsTable());
  EXPECT_GT(answer["height"].GetNumber(), 0.0);
}
