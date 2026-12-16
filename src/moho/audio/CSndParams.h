// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/String.h"
#include "moho/audio/CSndVar.h"
#include "moho/misc/WeakObject.h"

struct lua_State;

namespace LuaPlus
{
  class LuaObject;
  class LuaState;
} // namespace LuaPlus

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
} // namespace scfa

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class AudioEngine;
  class CScrLuaInitForm;
  class CSndParams;

  /**
   * The handle an entity (or the shared ambient cache) holds for one looping
   * sound: which `CSndParams` it plays and which `CUserSoundManager` slot is
   * playing it.
   *
   * The slot's `SoundHandleRecord::mLoop` is a `WeakPtr` to this handle, so the
   * handle is a `WeakObject`: its chain head is the word at +0x00, which
   * `~UserEntity` drains for the handle it embeds at +0x30 and
   * `SND_DestroyEntityLoop` walks to unlink the record.
   */
  struct HSndEntityLoop : WeakObject
  {
    /**
     * Every construction inlines it -- `func_GetSndLoop`'s `new`, the default shared handle the audio constructor group
     * builds and `UserEntity`'s ambient loop.
     */
    explicit HSndEntityLoop(
      CSndParams* const params = nullptr
    ) noexcept
      : WeakObject()
      , mLoopIndex(-1)
      , mParams(params)
    {}

    std::int32_t mLoopIndex; // +0x04 (the playing `SoundHandleRecord` slot, -1 when none)
    CSndParams* mParams;     // +0x08
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(HSndEntityLoop, weakLinkHead_) == 0x00,
    "HSndEntityLoop's weak chain head must be at 0x00"
  );
  SCFA_LAYOUT_ASSERT(offsetof(HSndEntityLoop, mLoopIndex) == 0x04, "HSndEntityLoop::mLoopIndex offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(HSndEntityLoop, mParams) == 0x08, "HSndEntityLoop::mParams offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(HSndEntityLoop) == 0x0C, "HSndEntityLoop size must be 0x0C");

  /**
   * Parsed bank/cue playback descriptor used by user-side audio playback.
   */
  class CSndParams
  {
  public:
    /**
     * Reads the `SParamKey` and hands back the shared descriptor for it, owned by the
     * descriptor cache. Inlined into `SerConstructHelper<CSndParams>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves this descriptor's `SParamKey`, so both ends of a stream share one
     * descriptor per key.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    inline static scfa::RType* sType = nullptr;
    inline static scfa::RType* sType2 = nullptr;
    static scfa::RType* sPointerType;

    /**
     * fa::string const&, fa::string const&, moho::CSndVar*, moho::CSndVar*, boost::weak_ptr<moho::AudioEngine> const&
     * Stores bank/cue strings, optional variable selectors, and captures engine ownership for later playback.
     */
    CSndParams(
      const fa::string& bankName,
      const fa::string& cueName,
      CSndVar* lodCutoffVar,
      CSndVar* rpcLoopVar,
      const std::weak_ptr<AudioEngine>& engine
    );

    /**
     * Releases retained weak-engine/string lanes for one sound-parameter
     * descriptor instance.
     */
    ~CSndParams();

    /**
     * Lazily resolves and caches the reflection descriptor for `CSndParams*`.
     */
    [[nodiscard]] static scfa::RType* GetPointerType();

    /**
     * boost::shared_ptr<moho::AudioEngine>* outEngine
     *
     * Copies/returns the retained playback engine handle for this cue set.
     */
    std::shared_ptr<AudioEngine>* GetEngine(std::shared_ptr<AudioEngine>* outEngine) const;

  private:
    /**
     * Resolves bank/cue ids and returns a strong `AudioEngine` handle when the
     * current descriptor can be bound to one loaded engine.
     */
    [[nodiscard]] std::shared_ptr<AudioEngine> DoResolve() const;

  public:
    fa::string mBank;                             // +0x00
    fa::string mCue;                              // +0x1C
    CSndVar* mLodCutoff;                          // +0x38
    CSndVar* mRpcLoopVariable;                    // +0x3C
    mutable std::uint32_t mResolvePolicy;         // +0x40
    mutable std::uint16_t mBankId;                // +0x44
    mutable std::uint16_t mCueId;                 // +0x46
    mutable std::weak_ptr<AudioEngine> mEngine;   // +0x48
  };

  SCFA_LAYOUT_ASSERT(offsetof(CSndParams, mBank) == 0x00, "CSndParams::mBank offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CSndParams, mCue) == 0x1C, "CSndParams::mCue offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(CSndParams, mLodCutoff) == 0x38, "CSndParams::mLodCutoff offset must be 0x38");
  SCFA_LAYOUT_ASSERT(
    offsetof(CSndParams, mRpcLoopVariable) == 0x3C,
    "CSndParams::mRpcLoopVariable offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CSndParams, mResolvePolicy) == 0x40, "CSndParams::mResolvePolicy offset must be 0x40");
  SCFA_LAYOUT_ASSERT(offsetof(CSndParams, mBankId) == 0x44, "CSndParams::mBankId offset must be 0x44");
  SCFA_LAYOUT_ASSERT(offsetof(CSndParams, mCueId) == 0x46, "CSndParams::mCueId offset must be 0x46");
  SCFA_LAYOUT_ASSERT(offsetof(CSndParams, mEngine) == 0x48, "CSndParams::mEngine offset must be 0x48");
  SCFA_LAYOUT_ASSERT(sizeof(CSndParams) == 0x50, "CSndParams size must be 0x50");

  /**
   * Wraps one `CSndParams*` slot as Lua userdata and assigns the
   * `CSndParams` metatable before returning the destination Lua object.
   */
  LuaPlus::LuaObject*
  func_NewCSndParams(LuaPlus::LuaState* state, LuaPlus::LuaObject* outObject, CSndParams** paramsSlot);

#if SCFA_SERVER_MODE
  /**
   * Added in our engine implementation, server mode: the process's interned params for these names, as
   * `Sound{Cue, Bank, LodCutoff}` (and `RPCSound`, with the RPC loop variable) make them.
   */
  [[nodiscard]] CSndParams* SND_FindOrCreateParams(
    const fa::string& bankName,
    const fa::string& cueName,
    const fa::string& lodCutoffName,
    const fa::string& rpcLoopName
  );
#endif

  /**
   * Resolves one Lua object/table `_c_object` payload and returns the
   * underlying `CSndParams*` slot pointer.
   */
  CSndParams** func_GetCObj_CSndParams(LuaPlus::LuaObject object);

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_SoundL`.
   */
  int cfunc_Sound(lua_State* luaContext);

  /**
   * Builds one `CSndParams` from `{Cue,Bank,LodCutoff}` and returns it to Lua.
   */
  int cfunc_SoundL(LuaPlus::LuaState* state);

  /**
   * Publishes the global Lua binder definition for `Sound`.
   */
  CScrLuaInitForm* func_Sound_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_RPCSoundL`.
   */
  int cfunc_RPCSound(lua_State* luaContext);

  /**
   * Builds one RPC-loop-enabled `CSndParams` from Lua and returns it.
   */
  int cfunc_RPCSoundL(LuaPlus::LuaState* state);

  /**
   * Publishes the global Lua binder definition for `RPCSound`.
   */
  CScrLuaInitForm* func_RPCSound_LuaFuncDef();

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_GetCueBankL`.
   */
  int cfunc_GetCueBank(lua_State* luaContext);

  /**
   * Extracts cue/bank strings from one `CSndParams` Lua object and returns both.
   */
  int cfunc_GetCueBankL(LuaPlus::LuaState* state);

  /**
   * Returns one process-global shared ambient-loop handle for the supplied
   * `CSndParams` descriptor.
   */
  HSndEntityLoop* SND_GetSharedAmbientHandle(CSndParams* params);

  /**
   * Publishes the global Lua binder definition for `GetCueBank`.
   */
  CScrLuaInitForm* func_GetCueBank_LuaFuncDef();
} // namespace moho
