// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>

#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/containers/TDatList.h"
#include "moho/script/CScriptEvent.h"

namespace scfa
{
  class RType;
}

namespace moho
{
  class AudioEngine;
  class CSndParams;
  class IXACTCue;

  /**
   * Sound handle object shared by sim/user audio paths.
   *
   * facts:
   * - object size: 0x58
   * - RTTI exposes two HSound vtables (`col.offset` 0 and 16), indicating
   *   an internal secondary subobject/view
   * - intrusive loop-list node at +0x44 (used by CSimSoundManager)
   *
   * Only fields consumed by sim audio code are semantically named.
   */
  class HSound : public CScriptEvent
  {
  public:
    static scfa::RType* sType;

    /**
     * Builds one script-backed loop-handle object and binds its owner
     * `CSndParams` context pointer for follow-up loop-state checks.
     */
    explicit HSound(CSndParams* ownerParams);

    /**
     * Unlinks this handle from the intrusive loop list, runs base
     * `CScriptEvent` teardown, and optionally frees object storage.
     */
    virtual HSound* Destroy(std::uint8_t flags);

  public:
    TDatListItem<HSound, void> mSimLoopLink; // +0x44
    IXACTCue* mLoopCue;                      // +0x4C
    CSndParams* mLoopOwnerContext;           // +0x50
    std::uint8_t mAffectsDucking;            // +0x54
    std::uint8_t mOpaque55[0x03];            // +0x55

    /**
     * Checks whether the active loop cue has stopped (or lost engine context) and signals this task-event when the
     * handle is complete.
     */
    [[nodiscard]] bool UpdateLoopCompletionState(const std::shared_ptr<AudioEngine>& engine);
  };

  SCFA_LAYOUT_ASSERT(sizeof(HSound) == 0x58, "HSound size must be 0x58");
  SCFA_LAYOUT_ASSERT(offsetof(HSound, mSimLoopLink) == 0x44, "HSound::mSimLoopLink offset must be 0x44");
  SCFA_LAYOUT_ASSERT(offsetof(HSound, mLoopCue) == 0x4C, "HSound::mLoopCue offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(offsetof(HSound, mLoopOwnerContext) == 0x50, "HSound::mLoopOwnerContext offset must be 0x50");
  SCFA_LAYOUT_ASSERT(offsetof(HSound, mAffectsDucking) == 0x54, "HSound::mAffectsDucking offset must be 0x54");

  template <>
  class CScrLuaMetatableFactory<HSound> final : public CScrLuaObjectFactory
  {
  public:
    static CScrLuaMetatableFactory& Instance();

  protected:
    /**
     * Builds the default metatable for `HSound` Lua userdata.
     */
    LuaPlus::LuaObject Create(LuaPlus::LuaState* state) override;

  private:
    CScrLuaMetatableFactory();
    static CScrLuaMetatableFactory sInstance;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<HSound>) == 0x8,
    "CScrLuaMetatableFactory<HSound> size must be 0x8"
  );

  /**
   * Returns cached `HSound` metatable object from Lua object-factory storage.
   */
  LuaPlus::LuaObject* func_CreateLuaHSound(LuaPlus::LuaObject* object, LuaPlus::LuaState* state);

  /**
   * Creates and binds Lua userdata/object state for one script-visible
   * `HSound` instance.
   */
  void func_CreateLuaHSoundObject(LuaPlus::LuaState* state, HSound* sound);
} // namespace moho
