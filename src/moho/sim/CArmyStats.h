// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/utils/NonCopyable.h"
#include "moho/entity/EntityCategoryReflection.h"
#include "../misc/StatItem.h"
#include "../misc/Stats.h"
#include "legacy/containers/Map.h"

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
  class CArmyStatItem;
  class CAiBrain;
  struct RUnitBlueprint;
  struct STrigger;
  enum ETriggerOperator : std::int32_t;

  /**
   * The per-blueprint stat table is a plain `std::map<const RUnitBlueprint*, float>`
   * in the original: the node is 0x18 with the links at 0/4/8, the key pointer at
   * +0x0C, the float at +0x10 and the colour/nil pair at +0x14/+0x15, which is
   * exactly what `fa::map` lays out for an 8-byte `value_type`. The consumers read
   * the key's `mBlueprintId` (+0x08), `mDescription` (+0x24) and `mBlueprintOrdinal`
   * (+0x5C); callers pass unit blueprints.
   */
  using ArmyBlueprintStatTree = fa::map<const RUnitBlueprint*, float>;
  // The 0x18 node is not nameable from here -- `fa::map` keeps `node_type`
  // private -- but it is pinned by construction: links at 0/4/8, an 8-byte
  // `pair<const RUnitBlueprint*, float>` at +0x0C, colour at +0x14 and
  // nil at +0x15, which the RbTree node template lays out exactly.
  SCFA_LAYOUT_ASSERT(sizeof(ArmyBlueprintStatTree) == 0x0C, "ArmyBlueprintStatTree size must be 0x0C");

  struct ArmyNameIndexNode
  {
    ArmyNameIndexNode* left;   // +0x00
    ArmyNameIndexNode* parent; // +0x04
    ArmyNameIndexNode* right;  // +0x08
    fa::string key;            // +0x0C
    CArmyStatItem* value;      // +0x28
    std::uint8_t color;        // +0x2C
    std::uint8_t isNil;        // +0x2D
    std::uint8_t pad_002E[2];
  };
  SCFA_LAYOUT_ASSERT(offsetof(ArmyNameIndexNode, key) == 0x0C, "ArmyNameIndexNode::key offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(ArmyNameIndexNode, value) == 0x28, "ArmyNameIndexNode::value offset must be 0x28");
  SCFA_LAYOUT_ASSERT(sizeof(ArmyNameIndexNode) == 0x30, "ArmyNameIndexNode size must be 0x30");

  /**
   * The by-name item index is `std::map<std::string, CArmyStatItem*>`: the
   * node is 0x30 with links at 0/4/8, the 0x1C-byte key string at +0x0C, the
   * item pointer at +0x28 and the colour/nil pair at +0x2C/+0x2D -- what
   * `fa::map` lays out for a 0x20-byte `value_type`.
   *
   * The header is 0x0C, not the 0x10 this was modelled as. The fourth dword
   * belonged to the trigger list that follows: 0x14 + 0x0C = 0x20, and the
   * trigger list's own 0x0C head then runs 0x20..0x2B, which is
   * `sizeof(CArmyStats) == 0x2C`.
   */
  using ArmyNameIndexTree = fa::map<fa::string, CArmyStatItem*>;

  SCFA_LAYOUT_ASSERT(sizeof(ArmyNameIndexTree) == 0x0C, "ArmyNameIndexTree size must be 0x0C");

  /**
   * The army's triggers. The 0x0C `{proxy, head, size}` head at `+0x20` sits
   * over a 0x10 `{next, prev, shared_ptr<STrigger>}` node, which is exactly
   * `fa::list`'s node for an 8-byte element: the sentinel allocator asks for 16
   * bytes and self-links `{next, prev}`.
   */
  using ArmyTriggerList = fa::list<std::shared_ptr<STrigger>>;
  SCFA_LAYOUT_ASSERT(sizeof(ArmyTriggerList) == 0x0C, "ArmyTriggerList size must be 0x0C");

  class CArmyStatItem : public StatItem
  {
  public:
    SCFA_TYPE_POOLED(
      CArmyStatItem
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;
    static scfa::RType* sPointerType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Lazily resolves and caches reflected RTTI for `CArmyStatItem*`.
     */
    [[nodiscard]] static scfa::RType* GetPointerType();

    explicit CArmyStatItem(const char* name);

    ~CArmyStatItem() override;

    void ToLua(LuaPlus::LuaState* state, LuaPlus::LuaObject* outObject) override;

    /**
     * Sums blueprint-lane values whose blueprint ordinal is present in the
     * provided category bitset.
     */
    [[nodiscard]] float SumCategory(const EntityCategorySet* categorySet) const;

    /**
     * Resolves one per-blueprint float lane in `mBlueprintStats`, inserting a zero-initialized node when the key is
     * missing, and returns a writable pointer to that lane.
     */
    [[nodiscard]] float* FindOrCreateBlueprintStatValue(const RUnitBlueprint* blueprint);

    /**
     * Copy-constructs this item's per-blueprint stat map (`mBlueprintStats`, `this + 0xA0`) into the caller-supplied,
     * still-uninitialized `destination` lane and returns that lane.
     */
    ArmyBlueprintStatTree* CopyBlueprintStatsInto(ArmyBlueprintStatTree* destination) const;

  private:
    void DestroyBlueprintTree();

  public:
    ArmyBlueprintStatTree mBlueprintStats; // +0xA0
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(CArmyStatItem, mBlueprintStats) == 0xA0,
    "CArmyStatItem::mBlueprintStats offset must be 0xA0"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CArmyStatItem) == 0xAC, "CArmyStatItem size must be 0xAC");

  class CArmyStats : public Stats<CArmyStatItem>
  {
  public:
    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    explicit CArmyStats(CAiBrain* ownerArmy);

    ~CArmyStats();

    void Delete(const char* statPath) override;

    /**
     * Reads the owning `CAiBrain` and builds a new `CArmyStats` for an archive load and hands it back unowned;
     * its members are loaded over it afterwards. Inlined into `SerConstructHelper<CArmyStats>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves `mOwnerArmy` unowned for `MemberConstruct` to read back. Inlined
     * into `SerSaveConstructHelper<CArmyStats>::SaveConstructArgs`.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    /**
     * Loads base stats storage, name-index map runtime lane, and trigger-list
     * runtime lane from archive using cached reflection RTTI.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes base stats storage, name-index map runtime lane, and trigger-list
     * runtime lane to archive using cached reflection RTTI.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Resolves one army-stat item by path through cached map lanes and falls
     * back to stat-tree lookup without creating missing paths.
     */
    [[nodiscard]] CArmyStatItem* GetStat(const char* statPath);

    /**
     * Resolves one army-stat item by path from the name-index cache and
     * creates/caches missing items through token-table traversal.
     */
    [[nodiscard]] CArmyStatItem* GetItem(const char* statPath);

    /**
     * Builds one indented `<Army>` XML subtree containing per-blueprint unit,
     * category summary, and economy summary stats for sync submission.
     */
    [[nodiscard]] fa::string ArmyXmlStatsNode(const fa::string& indent);

    /** Writes one human-readable army snapshot to `<dumpDir>/SnapShot<N>.txt` and mirrors it to the engine log. */
    void DumpStats();

    /**
     * Resolves one army-stat item by path, resolves one per-blueprint float
     * lane in that item, applies `delta`, and returns the updated lane pointer.
     */
    [[nodiscard]] float* AddBlueprintStatDelta(const char* statPath, const RUnitBlueprint* blueprint, float delta);

    /**
     * Resolves one stat item by path, coerces it to integer type, and applies
     * one atomic add to the integer counter lane.
     */
    [[nodiscard]] std::int32_t UpdateUnitStat(const char* statPath, const std::int32_t* delta);

    /**
     * Sets one float stat counter to `max(current, *candidate)` using an
     * atomic compare-exchange loop over the bitwise float lane.
     */
    void SetUnitStatGreaterFloat(const char* statPath, const float* candidate);
    void SetUnitStatGreaterFloat(CArmyStatItem* item, float candidate);

    /**
     * Finds one trigger by case-insensitive name from trigger-list lanes and
     * returns one retained shared pointer in `outTrigger`.
     */
    std::shared_ptr<STrigger>* GetTrigger(std::shared_ptr<STrigger>* outTrigger, const char* triggerName);

    /**
     * Resolves trigger/stat lanes, builds one `SCondition` record, and appends
     * it to the target trigger condition vector.
     */
    static void SetArmyStatsTrigger(
      const EntityCategorySet* categorySet,
      CArmyStats* armyStats,
      const char* triggerName,
      const char* statPath,
      ETriggerOperator triggerOperator,
      float triggerValue
    );

    /**
     * Ensures one named trigger exists in the trigger-list lane, creating and
     * appending it when missing.
     */
    void EnsureTriggerExists(const char* triggerName);

    /**
     * Finds one trigger by case-insensitive name and removes the first match
     * from the trigger list.
     */
    void RemoveArmyStatsTrigger(const char* triggerName);

    /**
     * Evaluates all trigger conditions and dispatches `OnStatsTrigger` for
     * each trigger whose conditions all pass in this update.
     */
    void Update();

    /**
     * Resolves one string-stat path through the CArmyStats name-index cache and
     * creates/caches missing entries on demand.
     */
    [[nodiscard]] CArmyStatItem* GetStringItemCached(scfa::StrArg statPath);

    /**
     * Resolves one string-stat path through the cached lookup and writes one
     * string value to that stat item.
     */
    void SetStringValueByPath(scfa::StrArg statPath, const fa::string& value);

  private:

  public:
    SCFA_PACKED_PLACE(ArmyNameIndexTree mNameIndex); // +0x14
    SCFA_PACKED_PLACE(ArmyTriggerList mTriggers);    // +0x20
    CAiBrain* mOwnerArmy;         // +0x10
    SCFA_RETAIL_PLACE(ArmyNameIndexTree mNameIndex); // +0x14
    SCFA_RETAIL_PLACE(ArmyTriggerList mTriggers);    // +0x20
  };
  SCFA_LAYOUT_ASSERT(offsetof(CArmyStats, mOwnerArmy) == 0x10, "CArmyStats::mOwnerArmy offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(CArmyStats, mNameIndex) == 0x14, "CArmyStats::mNameIndex offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(CArmyStats, mTriggers) == 0x20, "CArmyStats::mTriggers offset must be 0x20");
  SCFA_LAYOUT_ASSERT(sizeof(CArmyStats) == 0x2C, "CArmyStats size must be 0x2C");

  /**
   * Resolves one army-stat item by path from the name-index cache and creates
   * and caches the lane when missing.
   */
  [[nodiscard]] CArmyStatItem* ResolveArmyStatItemCachedCreate(CArmyStats* armyStats, const char* statPath);

  /*
   * Per-T named helper binding the engine-instantiated
   * `boost::shared_ptr<moho::STrigger>::shared_ptr(STrigger*)` ctor body.
   * Allocates the `sp_counted_impl_p<STrigger>` reference-count block (size
   * 0x10) with use_count=1 / weak_count=1, sets the
   * `sp_counted_impl_p<STrigger>` vtable, and binds the owned raw pointer.
   *
   * The caller calls `created.reset(new STrigger())`.
   */

  /**
   * Added in our engine implementation (dedicated-server plan WPL.4): the
   * folder prompt CArmyStats::DumpStats shows on its first call, given the
   * default directory and replacing it with the path the user accepts. False
   * when the user cancelled: nothing is written then (issue #411). The client
   * sets it during static initialisation
   * (moho/app/SnapshotDirectoryDialog.cpp); a headless build leaves it null and
   * keeps the default.
   */
  using SnapshotDirectoryPrompt = bool (*)(fa::string& directory);
  extern SnapshotDirectoryPrompt sSnapshotDirectoryPrompt;
} // namespace moho

namespace scfa
{
  /**
   * Builds one typed reflection reference for `moho::CArmyStatItem*`,
   * preserving dynamic-derived ownership and base-offset adjustment.
   */
  scfa::RRef* RRef_CArmyStatItem(scfa::RRef* outRef, moho::CArmyStatItem* value);
} // namespace scfa
