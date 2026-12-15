// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace LuaPlus
{
  class LuaState;
}
struct lua_Debug;

namespace moho
{
  /**
   * Abstract paused-thread bridge queued by script debug pause handlers.
   */
  class PausedThread
  {
  public:
    virtual ~PausedThread() = 0;
    [[nodiscard]] virtual std::uint32_t GetThreadId() const = 0;
    [[nodiscard]] virtual LuaPlus::LuaState* GetLuaState() const = 0;
    [[nodiscard]] virtual lua_Debug* GetDebugFrame() const = 0;
    [[nodiscard]] virtual std::uintptr_t WaitUntilResumedAndDelete() = 0;
    [[nodiscard]] virtual bool Resume() = 0;
  };

  /**
   * Paused-thread implementation for the engine main thread.
   */
  class PausedMainThread final : public PausedThread
  {
  public:
    /**
     * Captures current thread id, stores Lua state/debug-frame pointers, and allocates one
     * auto-reset resume event.
     */
    PausedMainThread(LuaPlus::LuaState* luaState, lua_Debug* debugFrame);

    /**
     * Closes the resume event lane and tears down the paused-thread object.
     */
    ~PausedMainThread() override;

    [[nodiscard]] std::uint32_t GetThreadId() const override;

    [[nodiscard]] LuaPlus::LuaState* GetLuaState() const override;

    [[nodiscard]] lua_Debug* GetDebugFrame() const override;

    /**
     * Pumps wx pending/idle work until resumed, then self-deletes.
     */
    [[nodiscard]] std::uintptr_t WaitUntilResumedAndDelete() override;

    [[nodiscard]] bool Resume() override;

  public:
    void* mResumeEvent;           // +0x04
    std::uint32_t mThreadId;      // +0x08
    LuaPlus::LuaState* mLuaState; // +0x0C
    lua_Debug* mDebugFrame;       // +0x10
  };

  /**
   * Paused-thread implementation for non-main script threads.
   */
  class PausedChildThread final : public PausedThread
  {
  public:
    /**
     * Stores paused thread id and Lua state/debug-frame pointers and allocates one auto-reset
     * resume event.
     */
    PausedChildThread(std::uint32_t pausedThreadId, LuaPlus::LuaState* luaState, lua_Debug* debugFrame);

    /**
     * Closes the resume event lane and tears down the paused-thread object.
     */
    ~PausedChildThread() override;

    [[nodiscard]] std::uint32_t GetThreadId() const override;

    [[nodiscard]] LuaPlus::LuaState* GetLuaState() const override;

    [[nodiscard]] lua_Debug* GetDebugFrame() const override;

    /**
     * Blocks until resumed, then self-deletes.
     */
    [[nodiscard]] std::uintptr_t WaitUntilResumedAndDelete() override;

    [[nodiscard]] bool Resume() override;

  public:
    void* mResumeEvent;           // +0x04
    std::uint32_t mThreadId;      // +0x08
    LuaPlus::LuaState* mLuaState; // +0x0C
    lua_Debug* mDebugFrame;       // +0x10
  };

#if INTPTR_MAX == INT32_MAX
  SCFA_LAYOUT_ASSERT(sizeof(PausedThread) == 0x04, "PausedThread size must be 0x04");

  SCFA_LAYOUT_ASSERT(
    offsetof(PausedMainThread, mResumeEvent) == 0x04,
    "PausedMainThread::mResumeEvent offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(offsetof(PausedMainThread, mThreadId) == 0x08, "PausedMainThread::mThreadId offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(PausedMainThread, mLuaState) == 0x0C, "PausedMainThread::mLuaState offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(PausedMainThread, mDebugFrame) == 0x10,
    "PausedMainThread::mDebugFrame offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(PausedMainThread) == 0x14, "PausedMainThread size must be 0x14");

  SCFA_LAYOUT_ASSERT(
    offsetof(PausedChildThread, mResumeEvent) == 0x04,
    "PausedChildThread::mResumeEvent offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PausedChildThread, mThreadId) == 0x08,
    "PausedChildThread::mThreadId offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PausedChildThread, mLuaState) == 0x0C,
    "PausedChildThread::mLuaState offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(PausedChildThread, mDebugFrame) == 0x10,
    "PausedChildThread::mDebugFrame offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(PausedChildThread) == 0x14, "PausedChildThread size must be 0x14");
#else
  SCFA_LAYOUT_ASSERT(sizeof(PausedThread) == 0x08, "PausedThread native size must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(PausedMainThread) == 0x28, "PausedMainThread native size must be 0x28");
  SCFA_LAYOUT_ASSERT(sizeof(PausedChildThread) == 0x28, "PausedChildThread native size must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(PausedMainThread, mLuaState) == 0x18, "PausedMainThread native Lua pointer offset");
  SCFA_LAYOUT_ASSERT(offsetof(PausedMainThread, mDebugFrame) == 0x20, "PausedMainThread native debug pointer offset");
  SCFA_LAYOUT_ASSERT(offsetof(PausedChildThread, mLuaState) == 0x18, "PausedChildThread native Lua pointer offset");
  SCFA_LAYOUT_ASSERT(offsetof(PausedChildThread, mDebugFrame) == 0x20, "PausedChildThread native debug pointer offset");
#endif
} // namespace moho
