// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Reconstructed from FA binary evidence.
#pragma once

#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/containers/String.h"
#include "moho/containers/SCoordsVec2.h"
#include "moho/containers/TDatList.h"
#include "moho/entity/EntityCategoryReflection.h"

namespace LuaPlus
{
  class LuaObject;
  class LuaState;
} // namespace LuaPlus

namespace moho
{
  class CAiFormationInstance;
  class RRuleGameRules;
  class Unit;
  template <class T>
  class EntitySetTemplate;

  /**
   * Formation script bucket type used by `/lua/formations.lua`.
   */
  enum class EFormationType : std::int32_t
  {
    Surface = 0,
    Air = 1,
    Mixed = 2,
  };

  /**
   * One entry of the slot table `/lua/formations.lua` hands back: the
   * script-space offset from the formation centre, the unit category allowed
   * to take that slot, and the slot's ordering weight.
   *
   * Layout is proven instruction-by-instruction from `FORMATION_RunScript`,
   * which builds one of these in its own frame at `entry_esp-0x530` and appends
   * it.
   *
   * The form value-initializes them - nothing reads them.
   */
  struct SFormationScriptSlot
  {
    SCoordsVec2 mOffset{};         // +0x00
    EntityCategorySet mCategory{}; // +0x08
    float mWeight{0.0f};           // +0x30
    std::uint32_t mReserved34{0}; // +0x34
  };
  SCFA_LAYOUT_ASSERT(sizeof(SFormationScriptSlot) == 0x38, "SFormationScriptSlot size must be 0x38");
  SCFA_LAYOUT_ASSERT(
    offsetof(SFormationScriptSlot, mOffset) == 0x00,
    "SFormationScriptSlot::mOffset offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SFormationScriptSlot, mCategory) == 0x08,
    "SFormationScriptSlot::mCategory offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SFormationScriptSlot, mWeight) == 0x30,
    "SFormationScriptSlot::mWeight offset must be 0x30"
  );

  /**
   * The emitted destroy-range for `SFormationScriptSlot`: for every slot in `[first, last)` it releases the category
   * word lane's heap buffer when one is active and rebinds the lane to its inline run.
   */
  void ReleaseFormationScriptSlotCategoryStorage(SFormationScriptSlot* first, SFormationScriptSlot* last) noexcept;

  /**
   * The value `FORMATION_RunScript` returns: whether the script reported
   * success, plus the slot table it produced.
   *
   * Layout proven from the `FORMATION_RunScript` frame; the capacity lane is set
   * to `inline + 0x460`, `capacity = dst+0x10+0x460`.
   *
   * The four bytes at +0x04 are never written; the vector simply starts at the
   * next 8-byte boundary.
   */
  struct SFormationScriptResult
  {
    bool mSuccess{false};                                // +0x00
    std::uint8_t mPad01[3]{};                            // +0x01
    std::uint32_t mReserved04{0};                        // +0x04
    scfa::fastvector_n<SFormationScriptSlot, 20> mObjs{}; // +0x08

    SFormationScriptResult() = default;
    SFormationScriptResult(const SFormationScriptResult&) = default;
    SFormationScriptResult& operator=(const SFormationScriptResult&) = default;

    /**
     * Destroys every produced slot's category word lane, then releases the slot
     * vector's heap buffer and rebinds it to the inline run.
     */
    ~SFormationScriptResult();
  };
  SCFA_LAYOUT_ASSERT(sizeof(SFormationScriptResult) == 0x478, "SFormationScriptResult size must be 0x478");
  SCFA_LAYOUT_ASSERT(
    offsetof(SFormationScriptResult, mSuccess) == 0x00,
    "SFormationScriptResult::mSuccess offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SFormationScriptResult, mObjs) == 0x08,
    "SFormationScriptResult::mObjs offset must be 0x08"
  );

  /**
   * Loads `/lua/formations.lua`, resolves a formation bucket table, and returns
   * the number of scripts in that bucket.
   */
  unsigned int FORMATION_GetNumScripts(LuaPlus::LuaState* state, EFormationType formationType);

  /**
   * Loads `/lua/formations.lua`, resolves a formation bucket table, and returns
   * one script-name string for the requested index.
   */
  const char* FORMATION_GetScriptName(LuaPlus::LuaState* state, int scriptIndex, EFormationType formationType);

  /**
   * Loads `/lua/formations.lua`, resolves a formation bucket table, and returns
   * the zero-based index for one script name (`-1` when missing).
   */
  int FORMATION_GetScriptIndex(LuaPlus::LuaState* state, scfa::StrArg scriptName, EFormationType formationType);

  /**
   * Calls `/lua/formations.lua`::`PickBestTravelFormationIndex(formationTypeName, dist)` and returns the chosen
   * travel-formation index (or `0` on import/lookup/call failure).
   */
  int FORMATION_PickTravelFormation(LuaPlus::LuaState* state, EFormationType formationType, float dist);

  /**
   * Calls `/lua/formations.lua` helper `PickBestFinalFormationIndex` and returns
   * the selected formation index.
   */
  int FORMATION_PickBestFormation(LuaPlus::LuaState* state, EFormationType formationType, float radius);

  /**
   * Imports `/lua/formations.lua`, calls the named formation function with the caller's table of unit Lua objects, and
   * converts the returned array of `{offsetX, offsetZ, category, weight, flag}` tuples into slot descriptors.
   */
  [[nodiscard]] SFormationScriptResult FORMATION_RunScript(
    LuaPlus::LuaState* state,
    RRuleGameRules* gameRules,
    scfa::StrArg scriptName,
    const LuaPlus::LuaObject& unitTable
  );

  class IAiFormationDB
  {
  public:
    /**
     * Initializes one IAiFormationDB interface subobject vtable lane.
     */
    IAiFormationDB();

    /**
     * Base deleting-destructor thunk for formation DB interface.
     */
    virtual ~IAiFormationDB();

    /**
     * Returns the script-name string for a formation script index, selecting the formation bucket from the passed unit
     * set's composition.
     */
    virtual const char* GetScriptName(int scriptIndex, const EntitySetTemplate<Unit>* unitSet) = 0;

    /**
     * Resolves a formation script name into its zero-based index within the bucket derived from the passed unit set. As
     * with GetScriptName, the second parameter is the unit set, which the PDB mislabels as `EFormationType`.
     */
    virtual int GetScriptIndex(scfa::StrArg scriptName, const EntitySetTemplate<Unit>* unitSet) = 0;

    /**
     * Removes one formation-instance pointer from the DB storage.
     */
    virtual void RemoveFormation(CAiFormationInstance* formation) = 0;

    /**
     * Advances all live formation instances for the current sim tick.
     */
    virtual void Update() = 0;

    /**
     * Builds the formation's `WeakPtr<IUnit>` run from the unit set,
     * constructs a new formation instance, then appends it to this DB.
     */
    virtual CAiFormationInstance* NewFormation(
      const EntitySetTemplate<Unit>* unitSet,
      const char* scriptName,
      const SCoordsVec2* formationCenter,
      float orientX,
      float orientY,
      float orientZ,
      float orientW,
      int commandType
    ) = 0;
  };

  SCFA_LAYOUT_ASSERT(sizeof(IAiFormationDB) == 0x04, "IAiFormationDB size must be 0x04");
} // namespace moho
