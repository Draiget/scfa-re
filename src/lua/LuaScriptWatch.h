// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <atomic>
#include <cstdint>

// Added in our engine implementation: ends an interface script that never comes back (ui_ScriptSeconds).
//
// A script in an endless loop used to freeze the game for good. A thread now looks at the interface's thread a few
// times a second. When one call into Lua has kept that thread busy for longer than ui_ScriptSeconds, the interpreter
// raises an ordinary script error at the place the script is at, and the caller handles it as any other error of a
// script. A `pcall` inside the loop catches it, so it comes again until the whole call has ended.
//
// Only states given to `Watch` are looked at, which are the interface's. The simulation's never is: how long a script
// takes differs from PC to PC, so an end by time would make the players' games differ. A watched state's
// interpreter reads a jump table of its own (LuaExecuteTail.inl, LuaExecuteLean.inl), which this module can point at
// the stop. So neither the simulation's scripts nor the interface's test anything for it, instruction by instruction.
//
// What it can't end is a loop inside one engine function: the error comes when that function has returned to the
// script.

struct lua_State;

namespace lua::script_watch
{
  /** The bit of a global_State's hookmask that marks a watched state. No hook uses it. */
  inline constexpr unsigned char kWatchedBit = 0x40;

  /** The game with a window says so on the thread that runs its interface. Elsewhere nothing is ever watched. */
  void WatchThisThread();

  /** From here on scripts of `state`, which this thread runs, are watched. Nothing on any thread but the interface's.
   */
  void Watch(lua_State* state);

  namespace detail
  {
    /// Written by the interface's thread, read by the watching one.
    struct SPlace
    {
      std::atomic<std::uint64_t> call{0};        // counts the outermost calls into Lua
      std::atomic<std::uint32_t> depth{0};       // calls into Lua inside one another, 0 outside of scripts
      std::atomic<bool> inEngineFunction{false}; // the script waits for an engine function
    };

    extern SPlace gPlace;
    extern std::atomic<bool> gStopWanted;
    extern thread_local bool tIsScriptThread;
  } // namespace detail

  /** Whether calls into this state are watched now: a watched state, on its thread, with the limit on. */
  [[nodiscard]] bool Watching(const lua_State* state) noexcept;

  /** One call into Lua of a watched state, by the frame of the interpreter that runs it. */
  class CallScope
  {
  public:
    CallScope() noexcept
      : mWasInEngineFunction(detail::gPlace.inEngineFunction.load(std::memory_order_relaxed))
    {
      const std::uint32_t depth = detail::gPlace.depth.load(std::memory_order_relaxed);
      if (depth == 0) {
        detail::gPlace.call.fetch_add(1, std::memory_order_relaxed);
      }
      detail::gPlace.inEngineFunction.store(false, std::memory_order_relaxed);
      detail::gPlace.depth.store(depth + 1, std::memory_order_relaxed);
    }

    ~CallScope()
    {
      detail::gPlace.depth.store(detail::gPlace.depth.load(std::memory_order_relaxed) - 1, std::memory_order_relaxed);
      detail::gPlace.inEngineFunction.store(mWasInEngineFunction, std::memory_order_relaxed);
    }

    CallScope(const CallScope&) = delete;
    CallScope& operator=(const CallScope&) = delete;

  private:
    bool mWasInEngineFunction;
  };

  /** The interpreter tells when a watched script calls an engine function, and when that function has returned. */
  inline void InEngineFunction(
    const bool now
  ) noexcept
  {
    detail::gPlace.inEngineFunction.store(now, std::memory_order_relaxed);
  }

  inline constexpr int kJumpTableSize = 64;

  /**
   * The jump table that a watched state's interpreter reads: a copy of `plain`, all of whose entries become `stop`
   * while a script has to end. The same table for the same `plain`.
   */
  [[nodiscard]] void* const* JumpTable(void* const* plain, void* stop);

  /**
   * What the interpreter does at `stop`, with the frame's place saved: raises the error when the call that has to end
   * still runs, and returns when it has ended by itself. Once a call was stopped twice, the tables stay on `stop` until
   * it is over.
   */
  void Stop(lua_State* state);

  /** How many scripts were ended so far: a caller that sees it rise knows why its script failed. */
  [[nodiscard]] std::uint32_t Stops() noexcept;
} // namespace lua::script_watch
