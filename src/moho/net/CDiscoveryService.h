// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/time/Timer.h"
#include "legacy/containers/Vector.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/net/INetDatagramHandler.h"
#include "moho/net/NetTransportEnums.h"
#include "moho/script/CScriptObject.h"
#include "moho/task/CTask.h"

struct lua_State;
namespace LuaPlus
{
  class LuaObject;
}

namespace moho
{
  class CScrLuaInitForm;
  class INetDatagramSocket;
  struct CMessage;

  /**
   * Runtime lane for one discovered game entry in discovery-service storage.
   *
   * Field layout confirmed against the temp record `CDiscoveryService::Pull`
   * builds on its stack before appending: protocol/address/port are written at
   * +0x00/+0x04/+0x08 with the reply timestamp at +0x0C, and the append helper
   * later copies that same 16-byte shape.
   */
  struct DiscoveredGameRecord
  {
    ENetProtocolType mProtocol{ENetProtocolType::kNone}; // +0x00
    std::uint32_t mHostAddress{0};                       // +0x04
    std::uint16_t mHostPort{0};                          // +0x08
    std::uint16_t mPad0A{0};                             // +0x0A
    float mLastReplyTimeSeconds{0.0f};                   // +0x0C
  };
  SCFA_LAYOUT_ASSERT(offsetof(DiscoveredGameRecord, mHostAddress) == 0x04, "DiscoveredGameRecord::mHostAddress offset");
  SCFA_LAYOUT_ASSERT(offsetof(DiscoveredGameRecord, mHostPort) == 0x08, "DiscoveredGameRecord::mHostPort offset");
  SCFA_LAYOUT_ASSERT(
    offsetof(DiscoveredGameRecord, mLastReplyTimeSeconds) == 0x0C,
    "DiscoveredGameRecord::mLastReplyTimeSeconds offset"
  );
  SCFA_LAYOUT_ASSERT(sizeof(DiscoveredGameRecord) == 0x10, "DiscoveredGameRecord size must be 0x10");

  class CDiscoveryService : public CScriptObject, public INetDatagramHandler
  {
  public:
    /**
     * Initializes Lua/script base lanes, pull/push task subobjects, discovery
     * storage pointers, timer state, and datagram-socket wait-handle wiring.
     */
    explicit CDiscoveryService(const LuaPlus::LuaObject& clazz);

    /**
     * Releases datagram socket/wait-handle ownership, frees discovered-game heap storage, tears down embedded pull/push
     * task subobjects, then continues base `CScriptObject` destruction.
     */
    ~CDiscoveryService() override;

    scfa::RType* GetClass() const override;

    scfa::RRef GetDerivedObjectRef() override;

    /** Vtable slot: slot 0 of `INetDatagramHandler`. */
    void OnDatagram(CMessage* msg, INetDatagramSocket* socket, u_long address, u_short port) override;

    /**
     * Returns current tracked-discovery-game count.
     */
    [[nodiscard]] int GetGameCount() const noexcept;

  private:
    /**
     * Appends `newRecord` to `mGames`. The real body is a thin two-branch dispatcher -- capacity-available fast path
     * copy-constructs in place and bumps the end pointer.
     */
    void AddDiscoveredGame(const DiscoveredGameRecord& newRecord);

  public:
    // The two task subobjects, placement-built by the constructor. Sized from
    // CTask (0x18 / 0x1C on x86) so the x64 build, where CTask is larger, does
    // not overrun the members that follow.
    alignas(CTask) std::uint8_t mPullTaskStorage[sizeof(CTask)]{}; // +0x38
    std::uint8_t mUnknown50_53[0x04]{};                            // +0x50
    alignas(CTask) std::uint8_t mPushTaskStorage
      [(sizeof(CTask) + sizeof(std::int32_t) + alignof(CTask) - 1) / alignof(CTask) * alignof(CTask)]{}; // +0x54

    /**
     * Discovered-game storage. Bare 3-pointer, 12-byte instantiation
     * (`HasDebugProxy=false`, see `fa::vector`'s class doc in Vector.h) -- the
     * ctor, destructor, and the destructor's EH-unwind cleanup funclet each
     * touch exactly 3 consecutive pointer-sized slots at +0x70/+0x74/+0x78,
     * never a 4th, and the group sits directly against `mTimer`'s
     * 8-byte-aligned `LONGLONG` with no room for a reserved debug-iterator
     * lane. `mUnknown7C` is that unrelated alignment gap, not part of this
     * vector.
     */
    fa::vector<DiscoveredGameRecord, false> mGames; // +0x70 (0x70 begin, 0x74 end, 0x78 capacityEnd)
    std::uint8_t mUnknown7C[0x04]{};                // +0x7C
    scfa::time::Timer mTimer;                       // +0x80
    float mNextDiscoveryBroadcastTimeSeconds{0.0f}; // +0x88
    INetDatagramSocket* mDatagramSocket{nullptr};   // +0x8C
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CDiscoveryService, mPullTaskStorage) == 0x38,
    "CDiscoveryService::mPullTaskStorage must be +0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiscoveryService, mUnknown50_53) == 0x50,
    "CDiscoveryService::mUnknown50_53 must be +0x50"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiscoveryService, mPushTaskStorage) == 0x54,
    "CDiscoveryService::mPushTaskStorage must be +0x54"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CDiscoveryService, mGames) == 0x70, "CDiscoveryService::mGames must be +0x70");
  SCFA_LAYOUT_ASSERT(
    sizeof(decltype(CDiscoveryService::mGames)) == 0x0C,
    "CDiscoveryService::mGames (no VC8 debug-iterator lane) must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CDiscoveryService, mUnknown7C) == 0x7C, "CDiscoveryService::mUnknown7C must be +0x7C");
  SCFA_LAYOUT_ASSERT(offsetof(CDiscoveryService, mTimer) == 0x80, "CDiscoveryService::mTimer must be +0x80");
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiscoveryService, mNextDiscoveryBroadcastTimeSeconds) == 0x88,
    "CDiscoveryService::mNextDiscoveryBroadcastTimeSeconds must be +0x88"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDiscoveryService, mDatagramSocket) == 0x8C,
    "CDiscoveryService::mDatagramSocket must be +0x8C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CDiscoveryService) == 0x90, "CDiscoveryService size must be 0x90");

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CDiscoveryServiceGetGameCountL`.
   */
  int cfunc_CDiscoveryServiceGetGameCount(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CDiscoveryService:GetGameCount()`.
   */
  CScrLuaInitForm* func_CDiscoveryServiceGetGameCount_LuaFuncDef();

  /**
   * Validates one `self` arg and returns tracked discovery-game count.
   */
  int cfunc_CDiscoveryServiceGetGameCountL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CDiscoveryServiceResetL`.
   */
  int cfunc_CDiscoveryServiceReset(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CDiscoveryService:Reset()`.
   */
  CScrLuaInitForm* func_CDiscoveryServiceReset_LuaFuncDef();

  /**
   * Validates one `self` arg and dispatches callback-based game-list reset.
   */
  int cfunc_CDiscoveryServiceResetL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CDiscoveryServiceDestroyL`.
   */
  int cfunc_CDiscoveryServiceDestroy(lua_State* luaContext);

  /**
   * Publishes Lua binder metadata for `CDiscoveryService:Destroy()`.
   */
  CScrLuaInitForm* func_CDiscoveryServiceDestroy_LuaFuncDef();

  /**
   * Validates one `self` arg, resolves optional object, and destroys it.
   */
  int cfunc_CDiscoveryServiceDestroyL(LuaPlus::LuaState* state);

  CScrLuaInitForm* register_CDiscoveryServiceGetGameCount_LuaFuncDef();

  CScrLuaInitForm* register_CDiscoveryServiceReset_LuaFuncDef();

  CScrLuaInitForm* register_CDiscoveryServiceDestroy_LuaFuncDef();
} // namespace moho
