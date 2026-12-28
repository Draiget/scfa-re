// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// lua_GcUpdate: a sim collection that updates the last one's marks keeps, finalizes and frees what a full mark would.
// lua_GcCheck compares every collection here with a separate walk of the whole heap.

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstring>
#include <functional>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "LuaTestSupport.h"
#include "lua/LuaGcSwitches.h"
#include "lua/LuaRuntimeTypes.h"
#include "moho/sim/SimThreadRole.h"
#include "moho/sim/SimWorkerPool.h"
#include "scfa/core/reflection/Reflection.h"
#include "scfa/core/utils/Logging.h"

namespace moho
{
  extern bool lua_LeanInterpreter; // LuaObjectBaseLib.inl
}

namespace
{
  using LuaPlus::LuaObject;
  using LuaPlus::LuaState;

  /** Counts the differences lua_GcCheck reports. */
  class CheckLog final : public scfa::LogTarget
  {
  public:
    CheckLog()
      : scfa::LogTarget(true)
    {}

    void OnMessage(
      const scfa::LogSeverity,
      const fa::string& message,
      const fa::vector<fa::string>&,
      const int
    ) override
    {
      const std::string_view text(message.c_str());
      std::lock_guard lock(mLock);
      if (text.contains("[GCCHECK] ")) {
        ++differences;
        if (first.empty()) {
          first = text;
        }
      }
    }

    int differences = 0;
    std::string first;

  private:
    std::mutex mLock;
  };

  /** A userdata payload whose destructor, the finalizer, notes its id. */
  std::vector<int> sFinalized;
  std::function<void(int)> sOnFinalize; // the rest of the finalizer

  struct Counted
  {
    int id = 0;
  };

  class CountedType final : public scfa::RType
  {
  public:
    CountedType()
    {
      size_ = sizeof(Counted);
      ctorRefFunc_ = [](void* const memory) {
        return scfa::RRef{new (memory) Counted(), &Instance()};
      };
      dtrFunc_ = [](void* const memory) {
        sFinalized.push_back(static_cast<Counted*>(memory)->id);
        if (sOnFinalize) {
          sOnFinalize(sFinalized.back());
        }
      };
    }

    [[nodiscard]] const char* GetName() const override
    {
      return "LuaGcUpdateCounted";
    }

    static CountedType& Instance()
    {
      static CountedType instance;
      return instance;
    }
  };

  // A program that changes its heap in every way a script can, then collects; the numbers come from its own generator.
  constexpr const char* kProgram = R"(
    local seed = 12345
    local function rnd(n) seed = math.mod(seed * 1103 + 12289, 1048573) return math.mod(seed, n) + 1 end
    slots = {}
    weak = { setmetatable({}, {__mode = 'k'}), setmetatable({}, {__mode = 'v'}), setmetatable({}, {__mode = 'kv'}) }
    classes = {}
    for i = 1, 6 do classes[i] = { name = 'class' .. i } classes[i].__index = classes[i] end
    threads = {}
    local function pick() return slots[rnd(400)] end
    local ops = {
      function() slots[rnd(400)] = { rnd(100), 'text' .. rnd(3000) } end,
      function() slots[rnd(400)] = nil end,
      function() local a, b = pick(), pick() if a then a.link = b end end,
      function() local a, b = pick(), pick() if a and b then a[b] = 'key' .. rnd(500) end end,
      function() local a, b = pick(), pick() if a and b then a[b] = nil end end,
      function() local a = pick() if a then a['k' .. rnd(60)] = {} end end,
      function() local a = pick() if a then a['k' .. rnd(60)] = nil end end,
      function() local a = pick() if a then setmetatable(a, classes[rnd(6)]) end end,
      function() local a = pick() if a then a.self = a a.ring = { back = a } end end,
      function() local a, b = pick(), pick() if a and b then weak[1][a] = { of = b } end end,
      function() local a = pick() if a then weak[2][rnd(200)] = a end end,
      function() local a, b = pick(), pick() if a and b then weak[3][a] = b weak[3]['s' .. rnd(90)] = b end end,
      function() weak[1]['name' .. rnd(200)] = 'value' .. rnd(200) weak[2]['n' .. rnd(50)] = {} end,
      function() -- closures sharing an upvalue that is written after the collection
        local held = pick()
        local i = rnd(400)
        slots[i] = { get = function() return held end, set = function(v) held = v end }
      end,
      function() local a = pick() if a and a.set then a.set(pick()) end end,
      function() -- a coroutine that waits with values on its stack
        local mine = { pick() }
        local co = coroutine.create(function(x) while true do local y = { x, mine } x = coroutine.yield(y[1]) end end)
        threads[rnd(40)] = co
      end,
      function() local co = threads[rnd(40)] if co then coroutine.resume(co, pick()) end end,
      function() threads[rnd(40)] = nil end,
      function() local a = pick() if a then a.f = loadstring('local a = "c' .. rnd(400) .. '" return function() return a end') end end,
      function() local a = pick() if a and a.f then a.g = a.f() a.f = nil end end,
      function() classes[rnd(6)]['m' .. rnd(20)] = function() end end,
      function() for i = 1, 40 do local t = { {} } end end,
    }
    function round(n) for i = 1, n do ops[rnd(table.getn(ops))]() end collectgarbage() end
  )";

  struct LuaGcUpdate : testing::Test
  {
    /** Runs `body(state)` as the sim, with workers, every collection compared; returns the differences. */
    template <class Body>
    int Compared(
      Body&& body
    )
    {
      CheckLog log;
      std::thread sim([&] {
        moho::tIsSimThread = true;
        LuaState state(LuaState::LIB_BASE);
        body(state);
      });
      sim.join();
      first = log.first;
      return log.differences;
    }

    static void Run(
      LuaState& state,
      const std::string& source
    )
    {
      lua_State* const lua = state.GetCState();
      ASSERT_EQ(luaL_loadbuffer(lua, source.c_str(), source.size(), "=test"), 0) << lua_tostring(lua, -1);
      ASSERT_EQ(LuaCallProtected(lua, 0, 0), 0) << lua_tostring(lua, -1);
    }

    void SetUp() override
    {
#if INTPTR_MAX == INT32_MAX
      GTEST_SKIP() << "64-bit only";
#endif
      moho::sim_Workers = 3;
      moho::lua_GcWorkers = 0;
      moho::lua_GcCheck = true;
      moho::lua_GcUpdate = true;
      mStart = moho::LuaGcUpdateGetStats();
      sFinalized.clear();
      sOnFinalize = nullptr;
    }

    void TearDown() override
    {
      moho::sim_Workers = mWorkers;
      moho::lua_GcWorkers = mCollectors;
      moho::lua_GcCheck = mCheck;
      moho::lua_GcUpdate = mUpdate;
      moho::gLuaGcUpdateListSegments = mSegments;
      moho::gLuaGcUpdateBytes = 0;
      moho::gLuaGcUpdateHoldUs = 0;
      moho::gLuaGcUpdateTidyFails = 0;
    }

    [[nodiscard]] moho::SLuaGcUpdateStats Stats() const
    {
      const moho::SLuaGcUpdateStats now = moho::LuaGcUpdateGetStats();
      return {
        now.collections - mStart.collections,
        now.fullMarks - mStart.fullMarks,
        now.failures - mStart.failures,
        now.spreads - mStart.spreads,
        now.rereads - mStart.rereads,
        now.checked - mStart.checked,
        now.unchecked - mStart.unchecked
      };
    }

    std::string first; // the first difference

  private:
    const int mWorkers = moho::sim_Workers;
    const int mCollectors = moho::lua_GcWorkers;
    const bool mCheck = moho::lua_GcCheck;
    const bool mUpdate = moho::lua_GcUpdate;
    const unsigned mSegments = moho::gLuaGcUpdateListSegments;
    moho::SLuaGcUpdateStats mStart{};
  };

  TEST_F(
    LuaGcUpdate,
    EveryKindOfChangeGivesTheFullMarksResult
  )
  {
    const int differences = Compared([](LuaState& state) {
      Run(state, kProgram);
      Run(state, "for i = 1, 400 do round(300) end round(20000) for i = 1, 50 do round(5) end");
    });
    EXPECT_EQ(differences, 0) << first;
    EXPECT_GE(Stats().collections, 450);             // a heap's first collection runs the shipped way
    EXPECT_EQ(Stats().checked, Stats().collections); // and each was compared
    EXPECT_LE(Stats().fullMarks, 3) << "the marks were not kept between collections";
    EXPECT_EQ(Stats().failures, 0);
  }

  // The same program with and without it: the same bytes counted after every collection, so the same next one.
  TEST_F(
    LuaGcUpdate,
    TheHeapCountsAreTheShippedOnes
  )
  {
    std::vector<int> counts[2];
    for (int update = 0; update < 2; ++update) {
      moho::lua_GcUpdate = update != 0;
      EXPECT_EQ(
        Compared([&](LuaState& state) {
        Run(state, kProgram);
        for (int i = 0; i < 120; ++i) {
          Run(state, "round(400)");
          counts[update].push_back(static_cast<int>(state.GetCState()->l_G->nblocks));
          counts[update].push_back(static_cast<int>(state.GetCState()->l_G->GCthreshold));
        }
      }),
        0
      ) << first;
    }
    EXPECT_EQ(counts[0], counts[1]);
  }

  TEST_F(
    LuaGcUpdate,
    BigTablesAreReadInRanges
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, R"(
        big = {} for i = 1, 40000 do big[i] = { i } big['k' .. i] = { i } end
        weak = setmetatable({}, { __mode = 'v' }) for i = 1, 40000 do weak[i] = big[i] weak['w' .. i] = big['k' .. i] end
        collectgarbage()
        for r = 1, 12 do
          for i = r, 40000, 17 do big[i] = nil big['k' .. i] = nil end
          for i = r, 40000, 23 do big[i] = { r } end
          collectgarbage()
          for i = 1, 40000 do assert(weak[i] == nil or weak[i] == big[i]) end
        end
      )");
    }),
      0
    ) << first;
    EXPECT_EQ(Stats().fullMarks, 1);
  }

  // A table that becomes weak, or strong again, by a write to its metatable alone.
  TEST_F(
    LuaGcUpdate,
    AChangedModeIsSeen
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, R"(
        local meta = {}
        held = setmetatable({}, meta)
        for i = 1, 50 do held[i] = { i } end
        collectgarbage() collectgarbage()
        assert(held[1])
        meta.__mode = 'v'
        collectgarbage()
        assert(held[1] == nil and held[50] == nil)
        for i = 1, 50 do held[i] = { i } end
        meta.__mode = nil
        collectgarbage() collectgarbage()
        assert(held[1] and held[50])
      )");
    }),
      0
    ) << first;
    EXPECT_GE(Stats().fullMarks, 3); // the first, and one for each change
  }

  // Two objects that name each other lose the container they were found through; another one names the second. Were
  // each made the other's parent, both would stay when that one lets go.
  TEST_F(
    LuaGcUpdate,
    ARingFoundThroughAnotherContainerIsStillFreed
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, R"(
        watch = setmetatable({}, { __mode = 'v' })
        first = {} second = {}
        for i = 1, 5000 do
          local u, v = {}, {}
          u.other = v v.other = u
          first[i] = u watch[i] = u
        end
        collectgarbage()
        for i = 1, 5000 do second[i] = first[i].other first[i] = nil end
        for r = 1, 3 do
          collectgarbage()
          for i = 1, 5000 do assert(watch[i] == second[i].other) end
        end
        for i = 1, 5000, 2 do second[i] = nil end
        collectgarbage()
        for i = 1, 5000 do assert((watch[i] == nil) == (math.mod(i, 2) == 1)) end
        -- the same with a chain below each, through containers that change places at every collection
        for r = 1, 20 do
          for i = 1, 5000 do first[i], second[i] = second[i], first[i] end
          first[math.mod(r * 37, 5000) + 1] = nil second[math.mod(r * 37, 5000) + 1] = nil
          collectgarbage()
        end
        first = nil second = nil
        collectgarbage()
        assert(next(watch) == nil)
      )");
    }),
      0
    ) << first;
    EXPECT_EQ(Stats().fullMarks, 1);
  }

  // 29,524 tables below a chain of 3,000: by its end the threads without work have left, and come back for the rest.
  TEST_F(
    LuaGcUpdate,
    ABranchBelowAChainBringsTheThreadsBack
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, R"(
        local function branch(depth)
          local t = {}
          if depth > 0 then for i = 1, 3 do t[i] = branch(depth - 1) end end
          return t
        end
        local top = branch(9)
        for i = 1, 3000 do top = { top } end
        first = { held = top } second = {} top = nil
        collectgarbage()
        for r = 1, 8 do
          second.held, first.held = first.held, nil
          collectgarbage()
          first, second = second, first
        end
        first.held[1][1] = nil
        collectgarbage()
        first = nil
        collectgarbage()
      )");
    }),
      0
    ) << first;
    EXPECT_EQ(Stats().fullMarks, 1);
    EXPECT_GT(Stats().spreads, 0);
  }

  // The heap triples between two collections, so its side tables are put in place meanwhile.
  TEST_F(
    LuaGcUpdate,
    AHeapThatGrowsBetweenCollections
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, R"(
        all = {}
        local count = 0
        for r = 1, 5 do
          for i = 1, 20000 * r do count = count + 1 all[count] = { i, { r } } end
          collectgarbage()
          assert(all[1][2][1] == 1 and all[count][2][1] == r)
        end
        all = nil
        collectgarbage()
      )");
    }),
      0
    ) << first;
    EXPECT_EQ(Stats().fullMarks, 1);
    EXPECT_EQ(Stats().failures, 0);
  }

  // Userdata, their finalizers and the order of those, and values only C++ holds.
  TEST_F(
    LuaGcUpdate,
    FinalizersRunInTheShippedOrder
  )
  {
    std::vector<int> order[2];
    for (int update = 0; update < 2; ++update) {
      moho::lua_GcUpdate = update != 0;
      sFinalized.clear();
      EXPECT_EQ(
        Compared([&](LuaState& state) {
        std::vector<LuaObject> held(64);
        LuaObject table;
        table.AssignNewTable(&state, 0, 0);
        LuaObject metatable;
        for (int id = 1; id <= 6000; ++id) {
          LuaObject userdata;
          const scfa::RRef ref = userdata.AssignNewUserData(&state, &CountedType::Instance());
          static_cast<Counted*>(ref.mObj)->id = id;
          if (id % 7 == 0) {
            metatable.AssignNewTable(&state, 0, 0);
          }
          if (id % 3 == 0 && id >= 7) {
            userdata.SetMetaTable(metatable); // only the userdata may hold it later
          }
          if (id % 2 == 0) {
            table.SetObject(id % 500 + 1, userdata);
          }
          if (id % 5 == 0) {
            held[static_cast<std::size_t>(id) % held.size()] = userdata;
          }
          if (id % 100 == 0) {
            Run(state, "collectgarbage()");
          }
        }
      }),
        0
      ) << first;
      order[update] = sFinalized;
    }
    EXPECT_FALSE(order[0].empty());
    EXPECT_EQ(order[0], order[1]);
  }

  // A finalizer that changes the heap and collects while others still wait for theirs.
  TEST_F(
    LuaGcUpdate,
    ACollectionInsideAFinalizer
  )
  {
    std::vector<int> results[2];
    for (int update = 0; update < 2; ++update) {
      moho::lua_GcUpdate = update != 0;
      sFinalized.clear();
      EXPECT_EQ(
        Compared([&](LuaState& state) {
        lua_State* const lua = state.GetCState();
        Run(state, kProgram);
        Run(state, "keyed = setmetatable({}, { __mode = 'k' }) round(300)");
        sOnFinalize = [&](const int id) {
          if (id % 10 == 0) {
            Run(state, "made = { made } round(20)"); // it ends with a collection
          } else if (id % 10 == 5) {
            Run(state, "for key, value in keyed do assert(value.id) end"); // those waiting are still there as keys
          }
        };
        for (int id = 1; id <= 3000; ++id) {
          {
            LuaObject userdata;
            const scfa::RRef ref = userdata.AssignNewUserData(&state, &CountedType::Instance());
            static_cast<Counted*>(ref.mObj)->id = id;
            LuaObject metatable; // only the userdata holds it, and what is below it
            metatable.AssignNewTable(&state, 0, 0);
            LuaObject below;
            below.AssignNewTable(&state, 0, 0);
            below.SetInteger("id", id);
            metatable.SetObject("below", below);
            userdata.SetMetaTable(metatable);
            state.GetGlobal("keyed").SetObject(userdata, below);
          }
          if (id % 60 == 0) {
            Run(state, "round(100)");
            results[update].push_back(static_cast<int>(lua->l_G->nblocks));
            results[update].push_back(static_cast<int>(sFinalized.size()));
          }
        }
        sOnFinalize = nullptr;
      }),
        0
      ) << first;
      results[update].insert(results[update].end(), sFinalized.begin(), sFinalized.end());
    }
    EXPECT_EQ(results[0], results[1]);
    EXPECT_GE(results[0].size(), 3000u);
    EXPECT_GE(Stats().collections, 10);
  }

  // The kept edge lists outgrow what they may take: the shipped mark runs, and the updates go on once there is room.
  TEST_F(
    LuaGcUpdate,
    WithoutRoomForItsListsTheShippedMarkRuns
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, "all = {} for i = 1, 120000 do all[i] = { { i } } end collectgarbage() collectgarbage()");
      moho::gLuaGcUpdateListSegments = 6u;
      Run(
        state,
        "local a = {} for r = 1, 2 do for i = 1, 120000 do"
        " all[i] = { { i }, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a }"
        " end collectgarbage() end" // more references than the spare lists take for a heap of that size
      );
      moho::gLuaGcUpdateListSegments = 1280u;
      Run(state, "for r = 1, 4 do for i = r, 120000, 9 do all[i] = { { i } } end collectgarbage() end");
      Run(state, "for i = 1, 120000 do assert(all[i][1][1] == i) end");
    }),
      0
    ) << first;
    EXPECT_GE(Stats().failures, 1);
    EXPECT_GE(Stats().fullMarks, 2);
    EXPECT_LT(Stats().fullMarks, Stats().collections);
  }

  // The room ends while the thread between two collections moves a list, whose first part then stands there twice: the
  // kept data are given up, nothing compares them, the next collection marks everything and the heap is the shipped
  // one.
  TEST_F(
    LuaGcUpdate,
    ATidyingWithoutRoomGivesTheMarksUp
  )
  {
    std::vector<int> heap[2];
    for (int update = 0; update < 2; ++update) {
      moho::lua_GcUpdate = update != 0;
      sFinalized.clear();
      const int differences = Compared([&](LuaState& state) {
        moho::SLuaGcUpdateStats last = Stats();
        bool gaveUp = false; // after the last collection
        const auto collect = [&](const std::string& change) {
          Run(state, "collectgarbage(1000000)"); // else a collection on the way: `gaveUp` is about the last one
          Run(state, change);
          Run(state, "collectgarbage()");
          const moho::SLuaGcUpdateStats now = Stats();
          if (gaveUp && now.collections != last.collections) { // or too little room left it to the shipped mark
            EXPECT_GT(now.fullMarks, last.fullMarks);
          }
          gaveUp = now.unchecked != last.unchecked;
          last = now;
          heap[update].push_back(static_cast<int>(state.GetCState()->l_G->nblocks));
          heap[update].push_back(static_cast<int>(sFinalized.size()));
        };
        const auto change = [&] {
          LuaObject userdata;
          const scfa::RRef ref = userdata.AssignNewUserData(&state, &CountedType::Instance());
          static_cast<Counted*>(ref.mObj)->id = static_cast<int>(heap[update].size());
          state.GetGlobals().SetObject("counted", userdata);
          userdata = LuaObject();
          // The list of `all` is longer than three pieces of the lists' memory; it shares them, as do those of every
          // third table, with lists that go at once.
          collect(R"(
            local one = {}
            all = {}
            for i = 1, 200000 do all[i] = i <= 20000 and { {}, {}, {}, {} } or one end
          )");
          collect("for i = 1, 20000 do if math.mod(i, 3) ~= 0 then for k = 1, 4 do all[i][k] = nil end end end");
          collect("counted = nil");
          collect("for i = 1, 20000, 7 do all[i] = { { i } } end");
          collect("for i = 1, 20000, 7 do assert(all[i][1][1] == i) end");
        };
        change();
        for (const int list : {1, 2, 3, 30, 500}) {
          const long before = Stats().unchecked;
          moho::gLuaGcUpdateTidyFails = update != 0 ? list : 0;
          change(); // five collections, and lua_GcCheck finishes the tidying after every second one: twice is enough
          change();
          EXPECT_EQ(moho::gLuaGcUpdateTidyFails.load(), 0) << list;
          EXPECT_EQ(Stats().unchecked, before + update) << list;
        }
        for (const unsigned room : {5u, 9u, 14u}) { // and for real, where the threads happen to end up
          moho::gLuaGcUpdateListSegments = room;
          change();
          moho::gLuaGcUpdateListSegments = 1280u;
          change();
        }
        heap[update].insert(heap[update].end(), sFinalized.begin(), sFinalized.end());
      });
      EXPECT_EQ(differences, 0) << first;
    }
    EXPECT_EQ(heap[0], heap[1]);
    EXPECT_GT(Stats().checked, 40);
  }

  /** Waits for the thread between two collections to give all memory back. */
  [[nodiscard]] bool MemoryIsGone()
  {
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(20);
    while (moho::LuaGcUpdateGetStats().memory != 0u && std::chrono::steady_clock::now() < end) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    return moho::LuaGcUpdateGetStats().memory == 0u;
  }

  /** The memory beside the heap once the thread that makes it ready has stopped. */
  [[nodiscard]] std::size_t SettledMemory()
  {
    std::size_t memory = moho::LuaGcUpdateGetStats().memory;
    for (int same = 0; same < 30;) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
      const std::size_t now = moho::LuaGcUpdateGetStats().memory;
      same = now == memory ? same + 1 : 0;
      memory = now;
    }
    return memory;
  }

  // The room for the lists ends at another place of the mark each time, while the heap goes on changing.
  TEST_F(
    LuaGcUpdate,
    AMarkThatRunsOutOfRoomAnywhere
  )
  {
    constexpr int kLimits = 22;
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, kProgram);
      Run(state, R"(
        local a = {} more = {}
        for i = 1, 60000 do more[i] = { {}, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a, a } end
      )");
      for (int limit = 1; limit <= kLimits; ++limit) {
        moho::lua_GcUpdate = false;
        Run(state, "round(100)");
        EXPECT_TRUE(MemoryIsGone()); // what is there may be used beyond the limit
        moho::gLuaGcUpdateListSegments = static_cast<unsigned>(limit);
        moho::lua_GcUpdate = true;
        Run(state, "round(100) round(100) round(100)");
      }
      moho::gLuaGcUpdateListSegments = 1280u;
      Run(state, "for i = 1, 6 do round(100) end for i = 1, 60000 do assert(more[i][25]) end");
    }),
      0
    ) << first;
    EXPECT_EQ(Stats().failures, kLimits);
    EXPECT_GE(Stats().collections, kLimits + 5);
  }

  // A heap that needs more room than there is costs one failed mark, not one at every collection. Once it is clearly
  // smaller, its marks are kept again.
  TEST_F(
    LuaGcUpdate,
    AHeapTooLargeIsTriedOnce
  )
  {
    moho::gLuaGcUpdateListSegments = 6u;
    EXPECT_EQ(
      Compared([this](LuaState& state) {
      Run(state, kProgram);
      Run(state, "all = {} for i = 1, 120000 do all[i] = { { i }, {}, {}, {}, {}, {}, {}, {} } end");
      Run(state, "for i = 1, 12 do round(100) end");
      const moho::SLuaGcUpdateStats failed = Stats();
      EXPECT_GE(failed.failures, 1);
      EXPECT_TRUE(MemoryIsGone());
      Run(state, "for i = 1, 12 do round(100) end");
      EXPECT_EQ(Stats().failures, failed.failures);
      EXPECT_EQ(Stats().collections, failed.collections);
      Run(state, "all = nil for i = 1, 12 do round(100) end"); // the first of them still sees the large heap
      EXPECT_EQ(Stats().failures, failed.failures);
      EXPECT_GE(Stats().collections, failed.collections + 10); // and the second still runs the shipped mark
      EXPECT_EQ(Stats().fullMarks, failed.fullMarks + 1);
    }),
      0
    ) << first;
  }

  // A phone's memory gives its tables and lists less room than a PC's. In a heap beyond it the shipped mark runs.
  TEST_F(
    LuaGcUpdate,
    ASmallComputerGivesItLessRoom
  )
  {
    constexpr std::uint64_t kGiB = std::uint64_t{1} << 30;
    EXPECT_EQ(moho::LuaGcUpdateMaxBytes(0u), std::size_t{512} << 20); // unknown
    EXPECT_EQ(moho::LuaGcUpdateMaxBytes(4u * kGiB), std::size_t{128} << 20);
    EXPECT_EQ(moho::LuaGcUpdateMaxBytes(8u * kGiB), std::size_t{256} << 20);
    EXPECT_EQ(moho::LuaGcUpdateMaxBytes(16u * kGiB), std::size_t{512} << 20);
    EXPECT_EQ(moho::LuaGcUpdateMaxBytes(64u * kGiB), std::size_t{512} << 20);
    EXPECT_EQ(
      Compared([this](LuaState& state) {
      Run(state, "all = {} for i = 1, 120000 do all[i] = { { i } } end for i = 1, 4 do collectgarbage() end");
      const moho::SLuaGcUpdateStats before = Stats();
      EXPECT_GE(before.collections, 2);
      moho::gLuaGcUpdateBytes = std::size_t{1} << 20;
      Run(state, "for r = 1, 4 do for i = r, 120000, 9 do all[i] = { { i } } end collectgarbage() end");
      EXPECT_EQ(Stats().collections, before.collections);
      EXPECT_TRUE(MemoryIsGone());
      Run(state, "for i = 1, 120000 do assert(all[i][1][1] == i) end");
    }),
      0
    ) << first;
  }

  // The memory beside the heap goes with the heap and with the switch, whatever the thread that frees it is doing, and
  // the next heap or the switch brings it back.
  TEST_F(
    LuaGcUpdate,
    ItsMemoryGoesWithTheHeapAndTheSwitch
  )
  {
    const auto game = [](LuaState& state) {
      Run(state, kProgram);
      Run(state, "all = {} for i = 1, 60000 do all[i] = { { i } } end for i = 1, 4 do round(200) end");
      EXPECT_GT(moho::LuaGcUpdateGetStats().memory, 0u);
    };
    for (int i = 0; i < 3; ++i) {
      EXPECT_EQ(Compared(game), 0) << first;
      EXPECT_TRUE(MemoryIsGone());
    }
    EXPECT_EQ(
      Compared([&](LuaState& state) {
      for (int i = 0; i < 6; ++i) {
        game(state);
        moho::lua_GcUpdate = false;
        Run(state, "round(200)");
        EXPECT_TRUE(i % 2 != 0 || MemoryIsGone()); // or it is wanted again before it is gone
        Run(state, "round(200)");
        moho::lua_GcUpdate = true;
      }
      for (int i = 0; i < 20; ++i) { // closed while the thread is at the work a collection left
        LuaState second(LuaState::LIB_BASE);
        Run(second, kProgram);
        Run(second, "for i = 1, 3 do round(400) end");
      }
      EXPECT_TRUE(MemoryIsGone());
      Run(state, "for i = 1, 60000 do assert(all[i][1][1] == i) end round(200)");
    }),
      0
    ) << first;
    EXPECT_EQ(Stats().failures, 0);
    EXPECT_TRUE(MemoryIsGone());
  }

  // A state that closes while the side tables are being made ready for it.
  TEST_F(
    LuaGcUpdate,
    AShortLivedStateLeavesNoMemory
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, "collectgarbage()");
      EXPECT_GT(moho::LuaGcUpdateGetStats().memory, 0u);
    }),
      0
    ) << first;
    EXPECT_TRUE(MemoryIsGone());
  }

  // Script errors that leave a function, a coroutine and a collection's caller half way.
  TEST_F(
    LuaGcUpdate,
    ScriptErrorsAroundACollection
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, kProgram);
      Run(state, R"(
        round(300) round(300)
        local function fails(depth)
          local mine = { slots[depth] }
          if depth > 0 then fails(depth - 1) end
          round(60)
          error({ mine, 'left behind' })
        end
        for r = 1, 25 do
          local ok, message = pcall(fails, math.mod(r, 7))
          assert(not ok)
          slots[r] = { failed = message }
          local co = coroutine.create(function() round(40) local held = { {} } fails(3) end)
          assert(not coroutine.resume(co))
          threads[r] = co
          round(80)
        end
      )");
    }),
      0
    ) << first;
    EXPECT_EQ(Stats().fullMarks, 1);
    EXPECT_EQ(Stats().failures, 0);
  }

  // A host's own allocator may hand out blocks outside the Lua range, where the side tables have no place for them.
  ReallocFunction sShippedRealloc = nullptr;

  void* HostRealloc(
    void* const block,
    const int oldBytes,
    const int newBytes,
    void* const data,
    const char* const name,
    const unsigned int flags
  )
  {
    return sShippedRealloc(block, oldBytes, newBytes, data, name, flags);
  }

  TEST_F(
    LuaGcUpdate,
    WithAHostsAllocatorTheShippedMarkRuns
  )
  {
    long during = 0;
    EXPECT_EQ(
      Compared([&](LuaState& state) {
      Run(state, kProgram);
      Run(state, "for i = 1, 5 do round(300) end");
      global_State* const shared = state.GetCState()->l_G;
      sShippedRealloc = shared->reallocFunc;
      shared->reallocFunc = &HostRealloc;
      const long before = moho::LuaGcUpdateGetStats().collections;
      Run(state, "for i = 1, 5 do round(300) end");
      during = moho::LuaGcUpdateGetStats().collections - before;
      shared->reallocFunc = sShippedRealloc;
      Run(state, "for i = 1, 5 do round(300) end");
    }),
      0
    ) << first;
    EXPECT_EQ(during, 0);
    EXPECT_GE(Stats().collections, 10);
    EXPECT_EQ(Stats().fullMarks, 2); // the first of each stretch
  }

  // Objects made on another thread while the sim waits are missing from the sim's log of new ones.
  TEST_F(
    LuaGcUpdate,
    ObjectsLinkedOnAnotherThreadAreFound
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, kProgram);
      Run(state, "for i = 1, 5 do round(300) end");
      for (int i = 0; i < 10; ++i) {
        std::thread other([&] {
          Run(
            state, "for i = 1, 50 do slots[i] = { {}, 'other' .. i } threads[i] = coroutine.create(function() end) end"
          );
        });
        other.join();
        Run(state, "round(50)");
      }
    }),
      0
    ) << first;
  }

  // Another thread collects the sim's heap while the sim waits: the shipped way, so what it frees is unknown to what is
  // kept, and new objects come to those addresses. The thread between two collections waits, or is in the middle of its
  // work.
  TEST_F(
    LuaGcUpdate,
    ACollectionOnAnotherThread
  )
  {
    std::vector<int> heap[2];
    for (int update = 0; update < 2; ++update) {
      moho::lua_GcUpdate = update != 0;
      sFinalized.clear();
      const int differences = Compared([&](LuaState& state) {
        const auto note = [&] {
          heap[update].push_back(static_cast<int>(state.GetCState()->l_G->nblocks));
          heap[update].push_back(static_cast<int>(sFinalized.size()));
        };
        Run(state, kProgram);
        Run(state, "big = {} for i = 1, 60000 do big[i] = { { i }, 'big' .. i } end for i = 1, 5 do round(300) end");
        for (int turn = 1; turn <= 40; ++turn) {
          moho::gLuaGcUpdateHoldUs = turn % 4 == 0 ? 3000 : 0;
          const std::string at = std::to_string(turn);
          LuaObject userdata;
          const scfa::RRef ref = userdata.AssignNewUserData(&state, &CountedType::Instance());
          static_cast<Counted*>(ref.mObj)->id = turn;
          state.GetGlobals().SetObject(("counted" + std::to_string(turn % 3)).c_str(), userdata);
          userdata = LuaObject();
          // Many lists go, so that the thread between two collections has much to tidy.
          Run(state, "for i = " + at + ", 60000, 3 do big[i] = nil end round(50)");
          note();
          std::thread([&] {
            Run(state, "for i = " + at + ", 400, 5 do slots[i] = nil threads[i] = nil end collectgarbage()");
            if (turn % 2 == 0) {
              Run(state, "for i = " + at + ", 400, 7 do slots[i] = { {}, 'other' .. i } end collectgarbage()");
            }
          }).join();
          note();
          if (turn % 5 != 0) { // else nothing new until the next collection
            Run(state, "for i = " + at + ", 60000, 3 do big[i] = { { i }, 'new' .. i } end");
            Run(state, "for i = " + at + ", 400, 9 do threads[i] = coroutine.create(function() end) end");
          }
          Run(state, "collectgarbage()");
          note();
          Run(state, "for i = " + at + ", 60000, 3 do if big[i] then assert(big[i][1][1] == i) end end round(50)");
          note();
        }
        heap[update].insert(heap[update].end(), sFinalized.begin(), sFinalized.end());
      });
      EXPECT_EQ(differences, 0) << first;
    }
    EXPECT_EQ(heap[0], heap[1]);
    EXPECT_GE(Stats().fullMarks, 40); // one after each
    EXPECT_GE(Stats().collections, 2 * Stats().fullMarks);
    EXPECT_EQ(Stats().failures, 0);
  }

  // The sim moves to another thread and back: neither one's log of new objects has what the other made.
  TEST_F(
    LuaGcUpdate,
    TheSimsThreadChanges
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      constexpr const char* kNew =
        "for i = 1, 40 do slots[i] = { {}, 'new' .. i } threads[i] = coroutine.create(function() end) end";
      Run(state, kProgram);
      Run(state, "for i = 1, 5 do round(300) end");
      for (int turn = 0; turn < 20; ++turn) {
        Run(state, kNew);
        std::thread([&] {
          moho::tIsSimThread = true;
          Run(state, turn % 2 == 0 ? "round(40)" : "collectgarbage()");
          Run(state, kNew);
        }).join();
        if (turn % 3 != 0) {
          Run(state, kNew);
        }
        Run(state, "collectgarbage() round(40)");
      }
    }),
      0
    ) << first;
    EXPECT_GE(Stats().fullMarks, 40);
    EXPECT_EQ(Stats().failures, 0);
  }

  // A closing state takes the userdata that wait for their finalizer off their list, and the last finalizer collects.
  TEST_F(
    LuaGcUpdate,
    ACollectionWhileTheStateCloses
  )
  {
    std::vector<int> heap[2];
    for (int update = 0; update < 2; ++update) {
      moho::lua_GcUpdate = update != 0;
      sFinalized.clear();
      const int differences = Compared([&](LuaState&) {
        for (int turn = 0; turn < 4; ++turn) {
          constexpr int kCount = 300;
          {
            LuaState closing(LuaState::LIB_BASE);
            Run(closing, "held = {} many = {} for i = 1, 5000 do many[i] = { { i } } end");
            LuaObject held = closing.GetGlobal("held");
            for (int id = 1; id <= kCount; ++id) {
              LuaObject userdata;
              const scfa::RRef ref = userdata.AssignNewUserData(&closing, &CountedType::Instance());
              static_cast<Counted*>(ref.mObj)->id = id;
              held.SetObject(id, userdata);
            }
            held = LuaObject();
            Run(closing, "for i = 1, 10 do many[i] = nil collectgarbage() end");
            const std::size_t before = sFinalized.size();
            sOnFinalize = [&, before](int) {
              if (sFinalized.size() == before + kCount) {
                Run(closing, "for i = 1, 5 do for k = 1, 900 do many[k] = { { k } } end collectgarbage() end");
                heap[update].push_back(static_cast<int>(closing.GetCState()->l_G->nblocks));
              }
            };
          }
          sOnFinalize = nullptr;
        }
        heap[update].insert(heap[update].end(), sFinalized.begin(), sFinalized.end());
      });
      EXPECT_EQ(differences, 0) << first;
    }
    EXPECT_EQ(heap[0], heap[1]);
    EXPECT_GE(Stats().fullMarks, 8); // for each state its first, and one while it closes
    EXPECT_EQ(Stats().failures, 0);
  }

  // More new tables than the log takes: they are read from their links, and everything is as before. So is it when
  // another thread makes a few in the middle, with the sim's before and behind them.
  TEST_F(
    LuaGcUpdate,
    NewObjectsMissingFromTheLogAreReadFromTheLinks
  )
  {
    std::array<long, 4> rereads{};
    EXPECT_EQ(
      Compared([&](LuaState& state) {
      Run(state, kProgram);
      Run(state, "for i = 1, 5 do round(300) end collectgarbage()");
      rereads[0] = Stats().rereads;
      Run(state, "collectgarbage(1000000) many = {}"); // no collection on the way
      Run(state, "for i = 7, 700000, 7 do for k = 1, 6 do local t = {} end many[i] = {} end");
      Run(state, "collectgarbage()");
      rereads[1] = Stats().rereads;
      Run(state, "for i = 7, 700000, 14 do many[i] = nil end collectgarbage() many = nil collectgarbage()");
      Run(state, "for i = 1, 5 do round(300) end collectgarbage()");
      rereads[2] = Stats().rereads;
      Run(state, "between = { {}, {}, {} }");
      std::thread([&] {
        Run(state, "between[4] = {} between[5] = { {} }");
      }).join();
      Run(state, "between[6] = {} between[2] = nil collectgarbage() assert(between[5][1] and between[6])");
      rereads[3] = Stats().rereads;
      Run(state, "between = nil collectgarbage() for i = 1, 5 do round(300) end");
    }),
      0
    ) << first;
    EXPECT_GT(rereads[1], rereads[0]);
    EXPECT_EQ(rereads[2], rereads[1]);
    EXPECT_GT(rereads[3], rereads[2]);
    EXPECT_EQ(Stats().fullMarks, 1);
    EXPECT_EQ(Stats().failures, 0);
  }

  // Two states collected in turn by one thread, and a closed one's address used again.
  TEST_F(
    LuaGcUpdate,
    AnotherHeapStartsWithAFullMark
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, kProgram);
      for (int i = 0; i < 6; ++i) {
        LuaState second(LuaState::LIB_BASE);
        Run(second, kProgram);
        Run(second, "round(200) round(200)");
        Run(state, "round(200) round(200)");
        Run(second, "round(200)");
      }
    }),
      0
    ) << first;
  }

  // Two heaps in turn: both get the shipped mark every time, and the memory beside them neither grows nor goes. Once
  // one is collected twice in a row, its marks are kept.
  TEST_F(
    LuaGcUpdate,
    TwoHeapsInTurnAreMarkedTheShippedWay
  )
  {
    EXPECT_EQ(
      Compared([this](LuaState& state) {
      LuaState second(LuaState::LIB_BASE);
      Run(state, kProgram);
      Run(second, kProgram);
      Run(state, "all = {} for i = 1, 30000 do all[i] = { { i } } end round(200)");
      Run(second, "round(200)");
      const std::size_t memory = SettledMemory();
      const moho::SLuaGcUpdateStats before = Stats(); // building the first one collected it several times in a row
      EXPECT_GT(memory, 0u);
      for (int i = 0; i < 20; ++i) {
        Run(state, "round(20)");
        Run(second, "round(20)");
        EXPECT_EQ(SettledMemory(), memory);
      }
      EXPECT_EQ(Stats().collections, before.collections);
      Run(second, "for i = 1, 8 do round(20) end"); // the smaller one, but so often that it takes over
      EXPECT_EQ(Stats().collections, before.collections + 1);
      Run(state, "round(20) round(20) round(20)");
      EXPECT_EQ(Stats().collections, before.collections + 3);
      EXPECT_EQ(Stats().fullMarks, before.fullMarks + 2);
    }),
      0
    ) << first;
  }

  // A small state that is collected once and closes takes nothing from the large heap: the memory made ready for that
  // one's first mark is still there.
  TEST_F(
    LuaGcUpdate,
    ASmallStateLeavesTheLargeHeapsMemory
  )
  {
    EXPECT_EQ(
      Compared([this](LuaState& state) {
      Run(state, "all = {} for i = 1, 100000 do all[i] = { { i } } end collectgarbage()");
      const std::size_t memory = SettledMemory();
      const moho::SLuaGcUpdateStats before = Stats();
      EXPECT_GT(memory, 0u);
      {
        LuaState small(LuaState::LIB_BASE);
        Run(small, "some = { {} } collectgarbage()");
      }
      EXPECT_EQ(SettledMemory(), memory);
      Run(state, "collectgarbage()");
      EXPECT_EQ(Stats().collections, before.collections);
      Run(state, "collectgarbage()"); // everything, into the memory that stands ready
      EXPECT_EQ(Stats().collections, before.collections + 1);
      EXPECT_EQ(Stats().fullMarks, before.fullMarks + 1);
      EXPECT_EQ(moho::LuaGcUpdateGetStats().memory, memory);
      Run(state, "collectgarbage()");
      EXPECT_EQ(Stats().fullMarks, before.fullMarks + 1);
    }),
      0
    ) << first;
  }

  // The thread between two collections gets no core for three seconds before each piece of its work: no collection
  // waits for it, and what it left undone changes nothing.
  TEST_F(
    LuaGcUpdate,
    ACollectionDoesNotWaitForALateThread
  )
  {
    moho::gLuaGcUpdateHoldUs = 3000000;
    std::chrono::steady_clock::duration longest{};
    EXPECT_EQ(
      Compared([&](LuaState& state) {
      Run(state, kProgram);
      Run(state, "for i = 1, 5 do round(300) end");
      for (int i = 0; i < 60; ++i) {
        const auto start = std::chrono::steady_clock::now();
        Run(state, "round(300)");
        longest = std::max(longest, std::chrono::steady_clock::now() - start);
      }
      Run(state, "for i = 1, 300 do slots[i] = {} end round(5)"); // and what was left is no less right later
      moho::gLuaGcUpdateHoldUs = 0;
      Run(state, "for i = 1, 20 do round(300) end");
    }),
      0
    ) << first;
    EXPECT_LT(longest, std::chrono::milliseconds(2500));
    EXPECT_EQ(Stats().fullMarks, 1);
    EXPECT_EQ(Stats().failures, 0);
  }

  // Collections right after a heap's first, before the thread has put any memory in place for them.
  TEST_F(
    LuaGcUpdate,
    ASecondCollectionBeforeAnythingIsReady
  )
  {
    std::vector<int> heap[2];
    for (int update = 0; update < 2; ++update) {
      moho::lua_GcUpdate = update != 0;
      EXPECT_EQ(
        Compared([&](LuaState& state) {
        for (int round = 0; round < 6; ++round) {
          moho::gLuaGcUpdateHoldUs = round < 3 ? 3000000 : 0; // no core at all, or whatever it gets by then
          LuaState another(LuaState::LIB_BASE);
          Run(another, "all = {} for i = 1, 100000 do all[i] = { { i } } end");
          for (int i = 0; i < 4; ++i) {
            Run(another, "collectgarbage() for i = 1, 100000, 9 do all[i] = { { i } } end");
            heap[update].push_back(static_cast<int>(another.GetCState()->l_G->nblocks));
          }
          Run(another, "for i = 1, 100000 do assert(all[i][1][1] == i) end");
        }
        moho::gLuaGcUpdateHoldUs = 0;
        Run(state, "collectgarbage()");
      }),
        0
      ) << first;
    }
    EXPECT_EQ(heap[0], heap[1]);
    EXPECT_GE(Stats().collections, 6 * 3);
    EXPECT_EQ(Stats().failures, 0);
  }

  // Two heaps, one of them written on a thread of its own during every step of the other's collections. Then its tables
  // go, and the other heap's take their addresses. A report left behind would hide the next write to those.
  TEST_F(
    LuaGcUpdate,
    AHeapOfAnotherThreadLeavesNothingBehind
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, "old = {} for i = 1, 5000 do old[i] = { i } end");
      for (int round = 0; round < 4; ++round) {
        LuaState second(LuaState::LIB_BASE);
        Run(second, "ring = {} for i = 1, 100000 do ring[i] = { x = 0 } end");
        Run(second, "collectgarbage() collectgarbage()"); // from here on a table's first write is reported
        Run(state, "collectgarbage() collectgarbage()");
        std::atomic<bool> written{false};
        std::thread other([&] {
          for (int at = 1; at < 100000; at += 100) {
            Run(second, "for i = " + std::to_string(at) + ", " + std::to_string(at + 99) + " do ring[i].x = i end");
          }
          written.store(true);
          Run(second, "ring = nil collectgarbage()");
        });
        while (!written.load()) {
          Run(state, "for i = 1, 50 do old[i] = { i } end collectgarbage()");
        }
        other.join();
        Run(state, R"(
          taken = {} for i = 1, 150000 do taken[i] = { x = 0 } end
          collectgarbage() collectgarbage()
          for i = 1, 150000 do taken[i].x = { i } end
          collectgarbage()
          for i = 1, 150000 do assert(taken[i].x[1] == i) end
          taken = nil
          collectgarbage()
        )");
      }
    }),
      0
    ) << first;
  }

  // The same with the sim's state closing first: its marks are still there when another thread's tables take their
  // place.
  TEST_F(
    LuaGcUpdate,
    AClosedHeapsMarksAreNotAnotherHeaps
  )
  {
    std::atomic<bool> stop{false};
    std::thread other([&] {
      LuaState interface(LuaState::LIB_BASE);
      Run(interface, "ring = {}");
      for (int i = 1; !stop.load(); i = i % 9 + 1) {
        Run(interface, "for i = 1, " + std::to_string(i * 5000) + " do local t = {} t.x = i ring[i] = t end");
        Run(interface, "ring = {} collectgarbage()");
      }
    });
    EXPECT_EQ(
      Compared([](LuaState&) {
      for (int round = 0; round < 12; ++round) {
        LuaState state(LuaState::LIB_BASE);
        Run(state, "all = {} for i = 1, 20000 do all[i] = { x = 0 } end collectgarbage() collectgarbage()");
        Run(state, R"(
          for r = 1, 10 do
            for i = r, 20000, 3 do all[i].x = { i } end
            collectgarbage()
            for i = r, 20000, 3 do assert(all[i].x[1] == i) end
          end
        )");
      }
    }),
      0
    ) << first;
    stop.store(true);
    other.join();
  }

  // The switch off and on again, and workers gone and back: the serial collector's own lists come in between.
  TEST_F(
    LuaGcUpdate,
    ItCanBeSwitchedWhileTheHeapLives
  )
  {
    EXPECT_EQ(
      Compared([](LuaState& state) {
      Run(state, kProgram);
      for (int i = 0; i < 40; ++i) {
        moho::lua_GcUpdate = i % 4 != 1;
        moho::sim_Workers = i % 5 == 2 ? 0 : 3;
        Run(state, "round(200) round(100)");
      }
      moho::sim_Workers = 3;
    }),
      0
    ) << first;
  }

  /** Compiles `source`, a function's text, and calls it with the value on top of the stack, which it pops. */
  void Give(
    lua_State* const lua,
    const std::string& source
  )
  {
    const std::string chunk = "return " + source;
    ASSERT_EQ(luaL_loadbuffer(lua, chunk.c_str(), chunk.size(), "=test"), 0) << lua_tostring(lua, -1);
    ASSERT_EQ(LuaCallProtected(lua, 0, 1), 0) << lua_tostring(lua, -1);
    lua_insert(lua, -2);
    ASSERT_EQ(LuaCallProtected(lua, 1, 0), 0) << lua_tostring(lua, -1);
  }

  /** Pushes the global `name` below the value on top. */
  void Under(
    lua_State* const lua,
    const char* const name
  )
  {
    lua_getglobal(lua, name);
    lua_insert(lua, -2);
  }

  /** The value on top as an object, popped. */
  [[nodiscard]] LuaObject Popped(
    LuaState& state
  )
  {
    LuaObject value(&state, -1);
    lua_pop(state.GetCState(), 1);
    return value;
  }

  /** One way to store the value on top of the stack where only that place holds it; it pops the value. */
  struct Way
  {
    const char* name;
    void (*store)(LuaState& state, lua_State* lua);
  };

  int sReference = LUA_NOREF;
  constexpr int kRegistrySlot = 77;

  const Way kWays[] = {
    {"lua_settable",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "h1");
    lua_pushstring(lua, "k");
    lua_insert(lua, -2);
    lua_settable(lua, -3);
    lua_pop(lua, 1);
  }},
    {"lua_rawset",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "h2");
    lua_pushstring(lua, "k");
    lua_insert(lua, -2);
    lua_rawset(lua, -3);
    lua_pop(lua, 1);
  }},
    {"lua_rawseti, array",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "h3");
    lua_rawseti(lua, -2, 1);
    lua_pop(lua, 1);
  }},
    {"lua_rawseti, node",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "h4");
    lua_rawseti(lua, -2, 5000);
    lua_pop(lua, 1);
  }},
    {"SetObject, name",
     [](LuaState& state, lua_State*) {
    const LuaObject value = Popped(state);
    state.GetGlobal("h5").SetObject("k", value);
  }},
    {"SetObject, index",
     [](LuaState& state, lua_State*) {
    const LuaObject value = Popped(state);
    state.GetGlobal("h6").SetObject(1, value);
  }},
    {"SetObject, object",
     [](LuaState& state, lua_State*) {
    const LuaObject value = Popped(state);
    state.GetGlobal("h7").SetObject(state.GetGlobal("h1"), value);
  }},
    {"SetMetaTable, table",
     [](LuaState& state, lua_State*) {
    const LuaObject value = Popped(state);
    state.GetGlobal("h8").SetMetaTable(value);
  }},
    {"SetMetaTable, userdata",
     [](LuaState& state, lua_State*) {
    const LuaObject value = Popped(state);
    state.GetGlobal("u1").SetMetaTable(value);
  }},
    {"lua_setmetatable, table",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "h9");
    (void)lua_setmetatable(lua, -2);
    lua_pop(lua, 1);
  }},
    {"lua_setmetatable, userdata",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "u2");
    (void)lua_setmetatable(lua, -2);
    lua_pop(lua, 1);
  }},
    {"lua_replace, registry slot",
     [](LuaState&, lua_State* const lua) {
    lua_replace(lua, -40000 - kRegistrySlot);
  }},
    {"luaL_ref",
     [](LuaState&, lua_State* const lua) {
    luaL_unref(lua, LUA_REGISTRYINDEX, sReference);
    sReference = luaL_ref(lua, LUA_REGISTRYINDEX);
  }},
    {"lua_setfenv",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "f1");
    (void)lua_setfenv(lua, -2);
    lua_pop(lua, 1);
  }},
    {"lua_setupvalue, script function",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "f2");
    EXPECT_NE(lua_setupvalue(lua, -2, 1), nullptr);
    lua_pop(lua, 1);
  }},
    {"lua_setupvalue, C function",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "c1");
    EXPECT_NE(lua_setupvalue(lua, -2, 1), nullptr);
    lua_pop(lua, 1);
  }},
    {"lua_replace, upvalue",
     [](LuaState&, lua_State* const lua) {
    Under(lua, "c2");
    ASSERT_EQ(LuaCallProtected(lua, 1, 0), 0) << lua_tostring(lua, -1);
  }},
    {"lua_xmove, a waiting coroutine's stack",
     [](LuaState&, lua_State* const lua) {
    lua_getglobal(lua, "t1");
    lua_State* const thread = lua_tothread(lua, -1);
    lua_pop(lua, 1);
    lua_settop(thread, 1);
    lua_xmove(lua, thread, 1);
  }},
    {"lua_replace, a coroutine's globals",
     [](LuaState&, lua_State* const lua) {
    lua_getglobal(lua, "t2");
    lua_State* const thread = lua_tothread(lua, -1);
    lua_pop(lua, 1);
    lua_xmove(lua, thread, 1);
    lua_replace(thread, LUA_GLOBALSINDEX);
  }},
    {"lua_setdefaultmetatable",
     [](LuaState&, lua_State* const lua) {
    lua_setdefaultmetatable(lua, LUA_TLIGHTUSERDATA);
  }},
#define SCRIPT_WAY(text)                                                                                               \
  {text, [](LuaState&, lua_State* const lua) {                                                                         \
    Give(lua, text);                                                                                                   \
  }}
    SCRIPT_WAY("function(v) s1.k = v end"),
    SCRIPT_WAY("function(v) s2[1] = v end"),
    SCRIPT_WAY("function(v) local key = 'k' .. 1 s3[key] = v end"),
    SCRIPT_WAY("function(v) s4[h1] = v end"),
    SCRIPT_WAY("function(v) for k in s5 do s5[k] = nil end s5[v] = true end"),
    SCRIPT_WAY("function(v) held = v end"),
    SCRIPT_WAY("function(v) rawset(s6, 'k', v) end"),
    SCRIPT_WAY("function(v) table.remove(s7) table.insert(s7, v) end"),
    SCRIPT_WAY("function(v) table.remove(s8, 1) table.insert(s8, 1, v) end"),
    SCRIPT_WAY("function(v) s9.k = nil s9.k = v end"), // through __newindex into another table
    SCRIPT_WAY("function(v) s10.k = v end"),           // through a __newindex function's rawset
    SCRIPT_WAY("function(v) s11 = { { 1, 2, v, last = 1 } } end"),
    SCRIPT_WAY("function(v) for i = 1, 40 do s12[i * 9] = i end s12.k = v for i = 1, 40 do s12[i * 9] = nil end end"),
    SCRIPT_WAY("function(v) setmetatable(s13, v) end"),
    SCRIPT_WAY("function(v) setfenv(f3, v) end"),
    SCRIPT_WAY("function(v) put(v) end"),                  // an upvalue two functions share
    SCRIPT_WAY("function(v) coroutine.resume(t3, v) end"), // a local of a coroutine
    SCRIPT_WAY("function(v) f4 = function() return v end end"),
    SCRIPT_WAY("function(v) debug.setupvalue(f5, 1, v) end"),
#undef SCRIPT_WAY
  };

  // Every way to store a value, into containers that earlier collections know: the object stays while it is there and
  // goes once the same way has put another one in its place.
  TEST_F(
    LuaGcUpdate,
    EveryWayOfStoringIsSeen
  )
  {
    for (const bool lean : {true, false}) {
      const bool shipped = std::exchange(moho::lua_LeanInterpreter, lean);
      sReference = LUA_NOREF;
      EXPECT_EQ(
        Compared([](LuaState& state) {
        lua_State* const lua = state.GetCState();
        Run(state, R"(
          other = {} watch = setmetatable({}, { __mode = 'v' })
          for i = 1, 9 do _G['h' .. i] = {} end
          for i = 1, 13 do _G['s' .. i] = {} end
          s7[1] = other s8[1] = other s8[2] = other
          setmetatable(s9, { __newindex = {} })
          setmetatable(s10, { __newindex = function(t, k, v) rawset(s10under, k, v) end }) s10under = {}
          f1 = function() end f3 = function() end
          do local up = other f2 = function() return up end end
          do local up = other f5 = function() return up end end
          do local up = other put = function(v) up = v end get = function() return up end end
          t1 = coroutine.create(function() end) t2 = coroutine.create(function() end)
          t3 = coroutine.create(function(v) while true do v = coroutine.yield() end end) coroutine.resume(t3, other)
        )");
        for (const char* const name : {"u1", "u2"}) {
          LuaObject userdata;
          (void)userdata.AssignNewUserData(&state, &CountedType::Instance());
          state.GetGlobals().SetObject(name, userdata);
        }
        lua_getglobal(lua, "other");
        lua_pushcclosure(lua, [](lua_State*) {
          return 0;
        }, 1);
        lua_setglobal(lua, "c1");
        lua_getglobal(lua, "other");
        lua_pushcclosure(lua, [](lua_State* const L) {
          lua_replace(L, lua_upvalueindex(1));
          return 0;
        }, 1);
        lua_setglobal(lua, "c2");
        lua_getglobal(lua, "other");
        lua_rawseti(lua, LUA_REGISTRYINDEX, kRegistrySlot);
        const auto collect = [&] {
          lua_setgcthreshold(lua, 0);
        }; // from here, so no chunk's registers hold anything
        collect();
        collect();
        for (int round = 0; round < 2; ++round) {
          for (const Way& way : kWays) {
            SCOPED_TRACE(way.name);
            Run(state, "fresh = { inner = { 'here' } } watch[1] = fresh");
            lua_getglobal(lua, "fresh");
            Run(state, "fresh = nil");
            way.store(state, lua);
            EXPECT_EQ(lua_gettop(lua), 0);
            for (int i = 0; i < 2; ++i) {
              collect();
              Run(state, "assert(watch[1].inner[1] == 'here')");
            }
            lua_getglobal(lua, "other");
            way.store(state, lua);
            EXPECT_EQ(lua_gettop(lua), 0);
            collect();
            Run(state, "assert(watch[1] == nil)");
          }
        }
      }),
        0
      ) << first;
      moho::lua_LeanInterpreter = shipped;
    }
    EXPECT_EQ(Stats().checked, Stats().collections);
    EXPECT_GE(Stats().collections, 2 * 2 * 3 * static_cast<int>(std::size(kWays)));
    EXPECT_EQ(Stats().failures, 0);
  }

  // What the comparison is for: a store the hook does not see leaves an object out of the marks.
  TEST_F(
    LuaGcUpdate,
    AStorePastTheHookIsReported
  )
  {
    const int differences = Compared([](LuaState& state) {
      Run(state, "holder = { a = {}, b = false } other = { x = {} } collectgarbage() collectgarbage()");
      LuaObject holder = state.GetGlobal("holder");
      LuaObject other = state.GetGlobal("other");
      auto* const table = static_cast<Table*>(holder.m_object.value.p);
      auto* const victim = static_cast<Table*>(other.m_object.value.p);
      for (int index = 0; index < (1 << table->lsizenode); ++index) {
        Node& node = table->node[index];
        if (node.i_val.tt == LUA_TBOOLEAN) {
          for (int from = 0; from < (1 << victim->lsizenode); ++from) {
            if (victim->node[from].i_val.tt == LUA_TTABLE) {
              node.i_val = victim->node[from].i_val; // no LuaTableWritten
            }
          }
        }
      }
      moho::lua_GcWorkers = 0;
      Run(state, "other.x = nil collectgarbage()");
      for (int index = 0; index < (1 << table->lsizenode); ++index) { // it was freed: take the reference out again
        if (table->node[index].i_val.tt == LUA_TTABLE) {
          table->node[index].i_val.tt = LUA_TNIL;
        }
      }
    });
    EXPECT_GT(differences, 0);
  }
} // namespace
