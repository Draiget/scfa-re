// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/String.h"
#include "scfa/core/reflection/Reflection.h"
#include "lua/LuaObject.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/misc/Listener.h"
#include "moho/script/CScriptObject.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/ECommandEvent.h"

namespace moho
{
  class CScrLuaInitForm;
  class CUnitCommand;
  class IAiCommandDispatchImpl;

  /**
   * RTTI hierarchy evidence:
   * - base `CCommandTask` at +0x00.
   * - base `CScriptObject` at +0x30.
   * - base `Listener<ECommandEvent>` at +0x64.
   */
  class CUnitScriptTask : public CCommandTask, public CScriptObject, public Listener<ECommandEvent>
  {
  public:
    /**
     * Constructs command-task/script-object/listener subobjects and clears
     * script-task runtime members.
     */
    CUnitScriptTask();

    /**
     * Constructs a script task bound to one dispatch task context, resolves the current source command, links
     * command-event listener lanes, creates Lua task object state, and runs `OnCreate(sourceArgs)`.
     */
    CUnitScriptTask(IAiCommandDispatchImpl* dispatchTask, const LuaPlus::LuaObject& sourceArgs);

    /**
     * Allocates one script-task object and constructs it from dispatch/source
     * Lua arguments.
     */
    [[nodiscard]] static CUnitScriptTask* Create(IAiCommandDispatchImpl* dispatchTask, LuaPlus::LuaObject* sourceArgs);

    ~CUnitScriptTask() override;

    [[nodiscard]]
    scfa::RType* GetClass() const override;

    scfa::RRef GetDerivedObjectRef() override;

    /**
     * Loads command-task/script-object base lanes plus source-command and Lua
     * payload members from archive storage.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version);

    /**
     * Saves command-task/script-object base lanes plus source-command and Lua
     * payload members into archive storage.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version);

    /**
     * Executes `TaskTick` script callback with weak-guard handling and returns
     * integer script result (`-1` on callback exception).
     */
    int Execute() override;

    /**
     * Resets the task state and wakes the owner thread when the command
     * changes.
     */
    void OnEvent(ECommandEvent event) override;

  public:
    static scfa::RType* sType;

    CUnitCommand* mSourceCommand;     // +0x70
    LuaPlus::LuaObject mSourceLuaObj; // +0x74
    LuaPlus::LuaObject mTaskClassLua; // +0x88
    fa::string mTaskScriptPath;       // +0x9C
  };

  template <>
  class CScrLuaMetatableFactory<CUnitScriptTask> final : public CScrLuaObjectFactory
  {
  public:
    static CScrLuaMetatableFactory& Instance();

  protected:
    /**
     * Builds the metatable object used for `CUnitScriptTask` Lua userdata.
     */
    LuaPlus::LuaObject Create(LuaPlus::LuaState* state) override;

  private:
    CScrLuaMetatableFactory();
    static CScrLuaMetatableFactory sInstance;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<CUnitScriptTask>) == 0x8,
    "CScrLuaMetatableFactory<CUnitScriptTask> size must be 0x8"
  );

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CUnitScriptTaskGetUnitL`.
   */
  int cfunc_CUnitScriptTaskGetUnit(lua_State* luaContext);

  /**
   * Publishes the `CUnitScriptTask:GetUnit()` Lua binder.
   */
  CScrLuaInitForm* func_CUnitScriptTaskGetUnit_LuaFuncDef();

  /**
   * Resolves one `CUnitScriptTask` and pushes owner-unit Lua userdata.
   */
  int cfunc_CUnitScriptTaskGetUnitL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to
   * `cfunc_CUnitScriptTaskSetAIResultL`.
   */
  int cfunc_CUnitScriptTaskSetAIResult(lua_State* luaContext);

  /**
   * Publishes the `CUnitScriptTask:SetAIResult(result)` Lua binder.
   */
  CScrLuaInitForm* func_CUnitScriptTaskSetAIResult_LuaFuncDef();

  /**
   * Resolves one `CUnitScriptTask` and writes one integer AI-result lane.
   */
  int cfunc_CUnitScriptTaskSetAIResultL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_LUnitMoveL`.
   */
  int cfunc_LUnitMove(lua_State* luaContext);

  /**
   * Publishes the global `ScriptTask.LUnitMove(self,target)` Lua binder.
   */
  CScrLuaInitForm* func_LUnitMove_LuaFuncDef();

  /**
   * Lua-bound script-task move helper. Resolves one `CUnitScriptTask` plus one AI-target argument, then issues a
   * one-cell navigator move to the target's gun-aim position adjusted by the unit's footprint origin.
   */
  int cfunc_LUnitMoveL(LuaPlus::LuaState* state);

  /**
   * Unwraps raw Lua callback context and forwards to `cfunc_LUnitMoveNearL`.
   */
  int cfunc_LUnitMoveNear(lua_State* luaContext);

  /**
   * Publishes the global `ScriptTask.LUnitMoveNear(self,target,range)` Lua binder.
   */
  CScrLuaInitForm* func_LUnitMoveNear_LuaFuncDef();

  /**
   * Resolves the bound `CUnitScriptTask`, parses a Lua AI-target and integer range, and moves the task's unit toward
   * the target cell rect expanded by `range`.
   */
  int cfunc_LUnitMoveNearL(LuaPlus::LuaState* state);

  SCFA_LAYOUT_ASSERT(sizeof(CUnitScriptTask) == 0xB8, "CUnitScriptTask size must be 0xB8");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitScriptTask, mSourceCommand) == 0x70,
    "CUnitScriptTask::mSourceCommand offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitScriptTask, mSourceLuaObj) == 0x74,
    "CUnitScriptTask::mSourceLuaObj offset must be 0x74"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitScriptTask, mTaskClassLua) == 0x88,
    "CUnitScriptTask::mTaskClassLua offset must be 0x88"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitScriptTask, mTaskScriptPath) == 0x9C,
    "CUnitScriptTask::mTaskScriptPath offset must be 0x9C"
  );
} // namespace moho

namespace scfa
{
} // namespace scfa
