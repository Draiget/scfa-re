// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// lua_QuickTables: a list that grows by its next element, and a number that the engine changes in it, leave the same
// table as the general way: the sizes of both parts, the free node and every key and value in its place. Also the slot
// that a name of the engine finds, when the string found last is not that name any more.

#include <gtest/gtest.h>

#include <cstdint>
#include <cstring>
#include <random>
#include <string>
#include <vector>

#include "LuaTestSupport.h"
#include "lua/LuaRuntimeTypes.h"

namespace moho
{
  extern bool lua_QuickTables; // LuaObjectBaseLib.inl
  extern bool lua_NameRecords; // LuaObjectBaseLib.inl
} // namespace moho

namespace
{
  class LuaQuickTables : public scfa_lua_tests::LuaFixture
  {
  protected:
    void TearDown() override
    {
      moho::lua_QuickTables = quick_;
      moho::lua_NameRecords = records_;
      LuaFixture::TearDown();
    }

  private:
    bool quick_ = moho::lua_QuickTables;
    bool records_ = moho::lua_NameRecords;
  };

  void Append(
    std::string& text,
    const int tag,
    const LuaPlus::Value& value
  )
  {
    text += std::to_string(tag);
    if (tag == LUA_TNUMBER) {
      text += '=' + std::to_string(value.n);
    } else if (tag == LUA_TSTRING) {
      text += '=' + std::string(static_cast<const TString*>(value.p)->str);
    }
    text += ' ';
  }

  /**
   * Both parts of the table, slot by slot.
   */
  std::string Shape(
    const LuaPlus::LuaObject& object
  )
  {
    const Table* const table = static_cast<const Table*>(object.m_object.value.p);
    const Node* const nodes = table->node;
    std::string text = std::to_string(table->sizearray) + '/' + std::to_string(table->lsizenode) + '/' +
      std::to_string(static_cast<const Node*>(table->firstfree) - nodes) + '/' + std::to_string(table->flags) + ": ";
    for (int index = 0; index < table->sizearray; ++index) {
      Append(text, table->array[index].tt, table->array[index].value);
    }
    for (int index = 0; index < 1 << table->lsizenode; ++index) {
      text += '[';
      if (nodes[index].i_val.tt != LUA_TNIL) {
        Append(text, nodes[index].KeyTag(), nodes[index].KeyValue());
      }
      Append(text, nodes[index].i_val.tt, nodes[index].i_val.value);
      text += ']';
    }
    return text;
  }

  struct Step
  {
    int what = 0;
    int key = 0;
    float value = 0.0f;
  };

  TEST_F(
    LuaQuickTables,
    ListsGrowTheSameWay
  )
  {
    std::mt19937 random(7u);
    const auto below = [&](const int end) {
      return static_cast<int>(random() % static_cast<unsigned int>(end));
    };
    for (int round = 0; round < 400; ++round) {
      std::vector<Step> steps;
      const int first = below(6);
      int next = 1;
      for (int count = below(80); count >= 0; --count) {
        const int what = below(24);
        // Mostly the next element, else a hole, a far key, a name, a removed element or a changed one.
        if (what < 17) {
          steps.push_back({0, next++, static_cast<float>(below(1000))});
        } else if (what < 18) {
          steps.push_back({0, next + 1 + below(9), 1.5f});
        } else if (what < 19) {
          steps.push_back({1, below(5), 2.5f});
        } else if (what < 21) {
          steps.push_back({2, 1 + below(next), 0.0f});
        } else {
          steps.push_back({3, below(next + 3), static_cast<float>(below(99))});
        }
      }
      std::vector<std::string> plain;
      for (const bool quick : {false, true}) {
        moho::lua_QuickTables = quick;
        LuaPlus::LuaObject table;
        table.AssignNewTable(&state, first, 0u);
        std::size_t at = 0;
        for (const Step& step : steps) {
          lua_State* const raw = L();
          if (step.what == 0) {
            table.PushStack(&state);
            lua_pushnumber(raw, step.value);
            lua_rawseti(raw, -2, step.key);
            lua_settop(raw, -2);
          } else if (step.what == 1) {
            table.SetNumber(("name" + std::to_string(step.key)).c_str(), step.value);
          } else if (step.what == 2) {
            table.PushStack(&state);
            lua_pushnil(raw);
            lua_rawseti(raw, -2, step.key);
            lua_settop(raw, -2);
          } else {
            table.SetNumber(step.key, step.value);
          }
          const std::string shape = Shape(table);
          if (quick) {
            ASSERT_EQ(plain[at], shape) << "round " << round << " step " << at;
          } else {
            plain.push_back(shape);
          }
          ++at;
        }
      }
    }
  }

  /**
   * The engine's store is a script's store: a metatable's __newindex has its say for an absent element only.
   */
  TEST_F(
    LuaQuickTables,
    TheEnginesNumbersGoThroughTheMetatable
  )
  {
    for (const bool quick : {false, true}) {
      moho::lua_QuickTables = quick;
      LuaPlus::LuaObject table = Run(R"lua(
        return setmetatable({ 1, 2, nil, 4 }, { __newindex = function(t, k, v) rawset(t, 'seen', k * 100 + v) end })
      )lua");
      table.SetNumber(2, 7.0f);
      EXPECT_TRUE(table["seen"].IsNil());
      EXPECT_EQ(table[2].GetNumber(), 7.0);
      table.SetNumber(3, 5.0f);
      EXPECT_EQ(table["seen"].GetNumber(), 305.0);
      EXPECT_TRUE(table[3].IsNil());
    }
  }

  TEST_F(
    LuaQuickTables,
    ANameOfTheEngineIsToldByItsText
  )
  {
    moho::lua_NameRecords = true;
    LuaPlus::LuaObject table = Run("return { here = 1, ['here\\0'] = 2, other = 3 }");
    char name[] = "here"; // one address, which gets other texts below
    for (int again = 0; again < 3; ++again) {
      const LuaPlus::TObject* const slot = table.RawSlotByName(name);
      ASSERT_NE(slot, nullptr);
      EXPECT_EQ(slot->value.n, 1.0f);
    }
    std::memcpy(name, "gone", 4);
    EXPECT_TRUE(table.RawSlotByName(name) == nullptr || table.RawSlotByName(name)->tt == LUA_TNIL);
    std::memcpy(name, "here", 4);
    EXPECT_EQ(table.RawSlotByName(name)->value.n, 1.0f);
    table.SetNumber("here", 4.0f);
    EXPECT_EQ(table.RawSlotByName(name)->value.n, 4.0f);
    table.SetNil("here");
    EXPECT_TRUE(table.RawSlotByName(name) == nullptr || table.RawSlotByName(name)->tt == LUA_TNIL);
    const LuaPlus::LuaObject empty = Run("return {}");
    EXPECT_TRUE(empty.RawSlotByName(name) == nullptr || empty.RawSlotByName(name)->tt == LUA_TNIL);
  }
} // namespace
