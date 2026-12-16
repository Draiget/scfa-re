// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <atomic>
#include <cstddef>
#include <cstdint>

#include "legacy/thread/Mutex.h"
#include "legacy/containers/Map.h"
#include "legacy/containers/Set.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Tree.h"
#include "legacy/containers/Vector.h"
#include "moho/containers/TDatList.h"
#include "moho/entity/EntityCategoryReflection.h"
#include "moho/misc/CDiskWatch.h"
#include "moho/misc/InstanceCounter.h"
#include "moho/sim/SRuleFootprintsBlueprint.h"

namespace LuaPlus
{
  class LuaState;
  class LuaObject;
} // namespace LuaPlus

namespace scfa
{
  class RType;
}

namespace moho
{
  struct CBackgroundTaskControl;

  struct RResId;

  struct RBlueprint;
  struct REntityBlueprint;
  struct RUnitBlueprint;
  struct RPropBlueprint;
  struct RMeshBlueprint;
  struct RProjectileBlueprint;
  struct REmitterBlueprint;
  struct RBeamBlueprint;
  struct RTrailBlueprint;
  struct REffectBlueprint;

  // Forward declaration needed here (rather than only at its full definition
  // further below) because `EntityCategoryLookupTable`'s
  // constructor takes a `const RRuleGameRulesImpl*` parameter -- a pointer
  // to an incomplete type is a legal declaration.
  class RRuleGameRules;
  class RRuleGameRulesImpl;

  /**
   * Added in our engine implementation (replay timeline): the viewer starts more sims from one set
   * of rules, and each copies the rules' Lua blueprints, so `rule_ReleaseScriptBlueprints` has to
   * leave them in place.
   */
  extern bool gRuleKeepScriptBlueprints;

  /// Added in our engine implementation (sim_BlueprintLookupCache): bumped whenever a rules object
  /// is made or freed or a blueprint map gains an entry; cached lookups from an older epoch are not
  /// used.
  extern std::atomic<std::uint32_t> gBlueprintMapEpoch;
  struct LuaReloadRequestNode;

  /**
   * The category-lookup map's node does not follow the usual "value starts at
   * `node+0x0C`" shape: the key sits at `node+0x10`, the value at `node+0x30`,
   * and colour/isNil at `node+0x58`/`node+0x59`, with the node allocator
   * handing out `0x60` bytes apiece. That is what an 8-aligned value type
   * produces, and the alignment belongs to `EntityCategorySet` itself:
   *
   * - An earlier pass recorded this pin as missing and kept the dword at
   *   +0x0C as an explicit `mCategoryMapReserved0C` field; it is an alignment
   *   hole, and it is gone.
   *
   * The alignment now lives on `moho::BVSet` itself (BVSet.h), which is what
   * `EntityCategorySet` is. It is not on the `BVIntSet` that record
   * embeds at +0x08: `SoundHandleIdPool` is `{BVIntSet, std::uint32_t}` at
   * 0x24 (CUserSoundManager.h), so the set alone rounds nothing up to eight.
   * `rb_node<V>` and `rb_tree<Traits>` reproduce the whole
   * +0x10/+0x30/+0x58/+0x59/0x60 shape with no template change once `V` is
   * 8-aligned.
   *
   * `CategoryLookupValue` used to be an `alignas(8)` wrapper subclass that
   * carried the alignment on behalf of the map only, because the pin above
   * had not been found yet and the type looked 4-aligned everywhere else. It
   * is a plain alias now; `Sim.cpp` still spells it.
   */
  using CategoryLookupValue = EntityCategorySet;
  SCFA_LAYOUT_ASSERT(sizeof(CategoryLookupValue) == 0x28, "CategoryLookupValue size must be 0x28");
  static_assert(alignof(CategoryLookupValue) == 8, "CategoryLookupValue alignment must be 8");

  /**
   * The category-name -> category-word-range map embedded in
   * `RRuleGameRulesImpl::mEntityCategoryLookup` (+0xC4, see
   * `RRuleGameRulesImpl::GetEntityCategory`).
   *
   * `GetEntityCategory` (EntityCategoryLookupResolver.cpp) reads the same tree
   * through this type -- corroborating evidence from three independently call
   * sites for the same binary object.
   */
  using CategoryLookupMap = fa::map<fa::string, CategoryLookupValue>;
  SCFA_LAYOUT_ASSERT(sizeof(CategoryLookupMap) == 0x0C, "CategoryLookupMap size must be 0x0C");

  /**
   * Real binary object constructed at `RRuleGameRulesImpl::mEntityCategoryLookup`
   * (+0xC4). Ctor lives in RRuleGameRules.cpp; the layout is complete here
   * (rather than forward-declared) so `Sim.cpp`'s
   * `RegisterBlueprintCategoryMembership`/`AddCategoryMemberBit` can operate
   * on the same real object through this typed pointer instead of a second,
   * `reinterpret_cast`-punned struct duplicating this layout (the previous
   * shape of that duplication -- `Sim.cpp`'s now-removed
   * `EntityCategoryLookupTableView` -- is why this type carries a `Runtime`
   * in its name here but that one didn't; both named the identical binary
   * object).
   */
  struct EntityCategoryLookupTable
  {
    CategoryLookupMap mCategoryMap; // +0x00 (0x0C: {proxy, head, size})
    // +0x0C is the alignment hole the 8-aligned fallback opens, not a field -
    // see the evidence block above. The tail beyond +0x3C is the same.
    EntityCategorySet mCategoryFallback; // +0x10
    RRuleGameRules* mRules;              // +0x38

    /**
     * The word range recorded for `categoryName`, or null when the name is
     * not in the table.
     */
    [[nodiscard]] const EntityCategorySet* TryFind(const fa::string& categoryName) const;

    /**
     * The word range recorded for `categoryName`, or the table's fallback range when the name is not in the table. This
     * is the whole body of `RRuleGameRulesImpl::GetEntityCategory`.
     */
    [[nodiscard]] const EntityCategorySet* FindOrFallback(const fa::string& categoryName) const;

    /** In-place constructs the (empty, sentinel-headed) category-name map and the fallback `EntityCategorySet`. */
    explicit EntityCategoryLookupTable(const RRuleGameRulesImpl* owner) noexcept;

    /**
     * No explicit destructor: `mCategoryMap` (`fa::map<fa::string, CategoryLookupValue>`) and `mCategoryFallback`
     * (`EntityCategorySet`) are both real typed members now.
     */
    EntityCategoryLookupTable(const EntityCategoryLookupTable&) = delete;
    EntityCategoryLookupTable& operator=(const EntityCategoryLookupTable&) = delete;
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityCategoryLookupTable, mCategoryMap) == 0x00,
    "EntityCategoryLookupTable::mCategoryMap offset"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityCategoryLookupTable, mCategoryFallback) == 0x10,
    "EntityCategoryLookupTable::mCategoryFallback offset"
  );
  SCFA_LAYOUT_ASSERT(offsetof(EntityCategoryLookupTable, mRules) == 0x38, "EntityCategoryLookupTable::mRules offset");
  SCFA_LAYOUT_ASSERT(sizeof(EntityCategoryLookupTable) == 0x40, "EntityCategoryLookupTable size must be 0x40");

  struct RRuleGameRulesBlueprintNode : fa::Tree<RRuleGameRulesBlueprintNode>
  {
    fa::string mBlueprintId;  // +0x0C
    void* mBlueprint;         // +0x28
    std::uint8_t mColor;      // +0x2C
    std::uint8_t mIsSentinel; // +0x2D
    std::uint8_t pad_2E[2];
  };

  SCFA_LAYOUT_ASSERT(sizeof(RRuleGameRulesBlueprintNode) == 0x30, "RRuleGameRulesBlueprintNode size must be 0x30");
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesBlueprintNode, mBlueprintId) == 0x0C,
    "RRuleGameRulesBlueprintNode::mBlueprintId offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesBlueprintNode, mBlueprint) == 0x28,
    "RRuleGameRulesBlueprintNode::mBlueprint offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesBlueprintNode, mIsSentinel) == 0x2D,
    "RRuleGameRulesBlueprintNode::mIsSentinel offset must be 0x2D"
  );

  /**
   * Each blueprint table is `std::map<std::string, TBlueprint*>`. The mapped
   * lane is stored untyped and cast at each use -- one node shape serves all
   * seven tables -- so a `void*` mapped type is the faithful model.
   *
   * Node arithmetic closes: links 0x0C plus a `pair<const fa::string, void*>`
   * of 0x20 puts colour/nil at +0x2C/+0x2D and the node at 0x30. The key order
   * is the default `std::less`, which is `char_traits::compare` over the common
   * prefix then length, and `fa::string::operator<` is
   * `compare(rhs.view()) < 0`.
   */
  using RRuleGameRulesBlueprintMap = fa::map<fa::string, void*>;

  SCFA_LAYOUT_ASSERT(sizeof(RRuleGameRulesBlueprintMap) == 0x0C, "RRuleGameRulesBlueprintMap size must be 0x0C");

  /**
   * One per-target-LuaState export binding tracked by
   * `RRuleGameRulesImpl:: mMaps` (see `ExportToLuaState`, which reads/writes
   * `this->mMaps` directly).
   *
   * Layout is confirmed independently from three call sites:
   * - `ExportToLuaState` constructs a fresh binding: `mRootState` = the
   *   target root state -- byte-for-byte
   *   `fa::detail::rb_tree<...>::buy_head()` (RbTree.h).
   *
   * The embedded node is 0x14 bytes with `_Isnil` at +0x11 (0x0D +
   * sizeof(uint32_t)), the same shape already precedented by
   * `moho::SPeer::establishedUids` (`fa::set<int32_t>`, RbTree.h `buy_head`
   * citation block).
   *
   * A previous pass modeled this same memory as an intrusive doubly-linked "Lua
   * task list" (`mReserved04` / `mTaskListSentinel` / `mTaskListSize`, with a
   * `LuaTaskListNode` of the same 0x14-byte shape). That model happened to
   * match the byte layout -- a self-linked 3-pointer header looks identical
   * whether it anchors a list or an empty tree. Corrected here; see
   * RRuleGameRules.cpp for the replacement wiring.
   *
   * No explicit destructor or copy-assignment operator declared
   * - `fa::detail::rb_tree<uint32_t>::~rb_tree()` (RbTree.h) supplies
   *   `mPendingBlueprintOrdinals`'s half; `mRootState` is trivially
   *   destructible.
   * - Per slot: raw-copies `mRootState`, then runs
   *   `mPendingBlueprintOrdinals`'s own `rb_tree::operator=` (erase the
   *   destination's live tree via `erase_range`, deep-clone the source tree
   *   via `copy_from`), guarded by the compiler-inserted `this != &other`
   *   self-assignment check.
   * Both are reached automatically once real code invokes
   * `fa::vector<RRuleGameRulesLuaExportBinding>`'s own erase/insert/
   * destructor -- no bespoke per-element free function is needed or
   * written for either.
   */
  struct RRuleGameRulesLuaExportBinding
  {
    LuaPlus::LuaState* mRootState;                    // +0x00
    fa::set<std::uint32_t> mPendingBlueprintOrdinals; // +0x04 (proxy_@+04, head_@+08, size_@+0C)
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RRuleGameRulesLuaExportBinding) == 0x10,
    "RRuleGameRulesLuaExportBinding size must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesLuaExportBinding, mPendingBlueprintOrdinals) == 0x04,
    "RRuleGameRulesLuaExportBinding::mPendingBlueprintOrdinals offset must be 0x04"
  );

  // `RRuleGameRulesLuaExportBindingArray` used to duplicate `fa::vector<T>`'s
  // own private layout here ({proxy, begin, end, capacityEnd}, byte-for-byte
  // identical to Vector.h's `myProxy_@0/first_@4/last_@8/end_@0xC`) as a
  // hand-rolled struct with hand-rolled pointer-triplet accessors in
  // RRuleGameRules.cpp -- exactly the CLAUDE.md "Duplicate layout contract"
  // violation ("Do not keep duplicated class/struct layouts that model the same
  // binary object in multiple headers"). `RRuleGameRulesImpl::mMaps` below is
  // now a real `fa::vector<RRuleGameRulesLuaExportBinding>`; see that field's
  // own doc comment for the growth/allocation divergence this migration fixed
  // (the hand-rolled model over-constructed its spare capacity and paired it
  // with `delete[]` -- never did).

  class RRuleGameRules : public InstanceCounter<RRuleGameRules>
  {
  public:
    static scfa::RType* sType;
    static scfa::RType* sType2;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * `InstanceCounter<RRuleGameRules>`'s +1 (an integer `lock xadd` into the
     * stat, +0x24), then the vtable store.
     */
    RRuleGameRules() = default;

    virtual ~RRuleGameRules() = default;

    /**
     * Allocates one `RRuleGameRulesImpl` object and runs the concrete constructor with active-mod payload plus the
     * background-task control that blueprint loading reports progress to (null when nothing is watching).
     */
    [[nodiscard]] static RRuleGameRules* Create(const fa::string& activeMods, CBackgroundTaskControl* initHandler);

    virtual void ExportToLuaState(LuaPlus::LuaState*) = 0;

    virtual void UpdateLuaState(LuaPlus::LuaState*) = 0;

    virtual void CancelExport(LuaPlus::LuaState*) = 0;

    virtual int AssignNextOrdinal() = 0;

    virtual RBlueprint* GetBlueprintFromOrdinal(int ordinal) const = 0;

    virtual const SRuleFootprintsBlueprint* GetFootprints() const = 0;

    virtual const SNamedFootprint* FindFootprint(const SFootprint& footprint, const char* name) const = 0;

    virtual const RRuleGameRulesBlueprintMap& GetUnitBlueprints() = 0;

    virtual const RRuleGameRulesBlueprintMap& GetPropBlueprints() = 0;

    virtual const RRuleGameRulesBlueprintMap& GetProjectileBlueprints() = 0;

    virtual const RRuleGameRulesBlueprintMap& GetMeshBlueprints() = 0;

    virtual REntityBlueprint* GetEntityBlueprint(const RResId&) = 0;

    virtual RUnitBlueprint* GetUnitBlueprint(const RResId&) = 0;

    virtual RPropBlueprint* GetPropBlueprint(const RResId&) = 0;

    virtual RMeshBlueprint* GetMeshBlueprint(const RResId&) = 0;

    virtual RProjectileBlueprint* GetProjectileBlueprint(const RResId&) = 0;

    virtual REmitterBlueprint* GetEmitterBlueprint(const RResId&) = 0;

    virtual RBeamBlueprint* GetBeamBlueprint(const RResId&) = 0;

    virtual RTrailBlueprint* GetTrailBlueprint(const RResId&) = 0;

    virtual REffectBlueprint* GetEffectBlueprint(const RResId&) = 0;

    virtual unsigned int GetUnitCount() const = 0;

    virtual const EntityCategorySet* GetEntityCategory(const char*) const = 0;

    virtual EntityCategorySet ParseEntityCategory(const char*) const = 0;

    virtual void UpdateChecksum(void* md5Context, void* fileHandle) = 0;

    /**
     * Adapter overload for callsites that still pass a normalized string id.
     */
    RPropBlueprint* GetPropBlueprint(const fa::string& blueprintId);
  };

  /**
   * concrete runtime rules object used by session/sim pointers.
   */
  class RRuleGameRulesImpl : public RRuleGameRules
  {
  public:
    static scfa::RType* sType;
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Initializes rule Lua/runtime storage, runs core Lua init forms, loads
     * `/lua/RuleInit.lua`, and rebuilds category caches.
     */
    RRuleGameRulesImpl(const fa::string& activeMods, CBackgroundTaskControl* initHandler);

    /**
     * Releases runtime blueprint/category/Lua storage owned by this concrete rule object; the `RRuleGameRules` base's
     * `InstanceCounter` then takes the instance count back.
     */
    ~RRuleGameRulesImpl() override;

    void ExportToLuaState(LuaPlus::LuaState* luaState) override;

    /**
     * Added in our engine implementation (plan WPR.35): lets go of the rules' `__blueprints` table once the sim has its
     * copy. For a program that reloads no blueprints and exports to no other state.
     */
    void ReleaseScriptBlueprints();

    /**
     * Added in our engine implementation: the sim has exported, after the session did when it wants a copy, and only
     * those two states ever export. `rule_ReleaseScriptBlueprints` frees the rules' copy here.
     */
    void OnSimHasBlueprints();

    void UpdateLuaState(LuaPlus::LuaState* luaState) override;

    void CancelExport(LuaPlus::LuaState* luaState) override;

    int AssignNextOrdinal() override;

    RBlueprint* GetBlueprintFromOrdinal(int ordinal) const override;

    const SRuleFootprintsBlueprint* GetFootprints() const override;

    const SNamedFootprint* FindFootprint(const SFootprint& footprint, const char* name) const override;

    const RRuleGameRulesBlueprintMap& GetUnitBlueprints() override;

    const RRuleGameRulesBlueprintMap& GetPropBlueprints() override;

    const RRuleGameRulesBlueprintMap& GetProjectileBlueprints() override;

    const RRuleGameRulesBlueprintMap& GetMeshBlueprints() override;

    REntityBlueprint* GetEntityBlueprint(const RResId& resId) override;

    RUnitBlueprint* GetUnitBlueprint(const RResId& resId) override;

    RPropBlueprint* GetPropBlueprint(const RResId& resId) override;

    RMeshBlueprint* GetMeshBlueprint(const RResId& resId) override;

    RProjectileBlueprint* GetProjectileBlueprint(const RResId& resId) override;

    REmitterBlueprint* GetEmitterBlueprint(const RResId& resId) override;

    RBeamBlueprint* GetBeamBlueprint(const RResId& resId) override;

    RTrailBlueprint* GetTrailBlueprint(const RResId& resId) override;

    REffectBlueprint* GetEffectBlueprint(const RResId& resId) override;

    unsigned int GetUnitCount() const override;

    const EntityCategorySet* GetEntityCategory(const char* categoryName) const override;

    EntityCategorySet ParseEntityCategory(const char* categoryExpression) const override;

    void UpdateChecksum(void* md5Context, void* fileHandle) override;

    /**
     * Rebuilds global Lua `categories` userdata table from runtime category
     * lookup storage and refreshes per-unit economy restriction caches.
     */
    void SetupCategories();

  public:
    SCFA_PACKED_PLACE(LuaPlus::LuaState* mLuaState);                     // +0x40
    SCFA_PACKED_PLACE(fa::vector<RRuleGameRulesLuaExportBinding> mMaps); // +0x44
    SCFA_PACKED_PLACE(RRuleGameRulesBlueprintMap mUnitBlueprints);       // +0x60
    SCFA_PACKED_PLACE(RRuleGameRulesBlueprintMap mProjectileBlueprints); // +0x6C
    SCFA_PACKED_PLACE(RRuleGameRulesBlueprintMap mPropBlueprints);       // +0x78
    SCFA_PACKED_PLACE(RRuleGameRulesBlueprintMap mMeshBlueprints);       // +0x84
    SCFA_PACKED_PLACE(RRuleGameRulesBlueprintMap mBeamBlueprints);       // +0x9C
    SCFA_PACKED_PLACE(fa::vector<RBlueprint*> mBlueprintsByOrdinal);     // +0xB4
    SCFA_PACKED_PLACE(EntityCategoryLookupTable* mEntityCategoryLookup); // +0xC4
    std::uint32_t mUnknown04; // +0x04
    CDiskWatchListener mDiskWatchListener;                                 // +0x08, watches "*.bp"
    fa::mutex mLock;                                                       // +0x38 (8 bytes on x86, larger on x64)
    SCFA_RETAIL_PLACE(LuaPlus::LuaState* mLuaState);                       // +0x40
    /**
     * Vector of per-target-LuaState export bindings. Previously modeled under
     * the name `mLuaExports`.
     *
     * Real `fa::vector<RRuleGameRulesLuaExportBinding>`, not a
     * hand-rolled pointer-triplet struct (see the removed
     * `RRuleGameRulesLuaExportBindingArray` note above). Migrating this
     * field surfaced a genuine behavioral divergence in the growth path
     * that was hand-rolled around it (`ReserveExportBindingCapacity`,
     * RRuleGameRules.cpp, now fixed to call `reserve()`):
     *   - The old code allocated with `new RRuleGameRulesLuaExportBinding[
     *     requestedCapacity]{}`, which default-*constructs* every slot up
     *     to the full new capacity (not just the live prefix), then
     *     *assigned* (`newBegin[i] = oldBegin[i]`) the live elements into
     *     those already-live slots, and freed the old buffer with
     *     `delete[]`.
     * - The real binary never does this. `[size(), capacity())` is genuinely
     *   raw memory in the real object, never a run of live default-
     *   constructed elements. The hand-rolled growth policy
     *   (`capacity>0 ? capacity*2 : 4`, in the removed
     *   `AddOrGetExportBinding`) was also wrong on its own terms --
     *   `fa::vector<T>::recommended_capacity()` grows 1.5x (`cur + cur/2`),
     *   not 2x. Both divergences are fixed by routing growth through the real
     *   `reserve()`/`insert()` API instead of hand-rolling it.
     */
    SCFA_RETAIL_PLACE(fa::vector<RRuleGameRulesLuaExportBinding> mMaps); // +0x44
    SRuleFootprintsBlueprint mFootprints;             // +0x54
    SCFA_RETAIL_PLACE(RRuleGameRulesBlueprintMap mUnitBlueprints);       // +0x60
    SCFA_RETAIL_PLACE(RRuleGameRulesBlueprintMap mProjectileBlueprints); // +0x6C
    SCFA_RETAIL_PLACE(RRuleGameRulesBlueprintMap mPropBlueprints);       // +0x78
    SCFA_RETAIL_PLACE(RRuleGameRulesBlueprintMap mMeshBlueprints);       // +0x84
    RRuleGameRulesBlueprintMap mEmitterBlueprints;    // +0x90
    SCFA_RETAIL_PLACE(RRuleGameRulesBlueprintMap mBeamBlueprints); // +0x9C
    RRuleGameRulesBlueprintMap mTrailBlueprints;      // +0xA8
    /**
     * Blueprint registry indexed by ordinal (the order `RegisterUnitBlueprint`
     * and friends first saw each blueprint).
     */
    SCFA_RETAIL_PLACE(fa::vector<RBlueprint*> mBlueprintsByOrdinal); // +0xB4
    /**
     * Real ground-truth object is `moho::EntityCategorySet`/`EntityCategory`
     * (see the address block on `EntityCategoryLookupTable` in
     * RRuleGameRules.cpp for why). Field keeps its established source-level
     * name: `EntityCategorySet` and `EntityCategory` are both already taken in
     * this codebase by unrelated types, and this exact field name is referenced
     * by name from RUnitBlueprint.cpp and Sim.cpp, so only the type changes
     * here - `void*` to the real pointee - not the identifier.
     */
    SCFA_RETAIL_PLACE(EntityCategoryLookupTable* mEntityCategoryLookup); // +0xC4
    /// Blueprint files that changed on disk, each reloaded once its deadline
    /// passes (`UpdateLuaState`).
    TDatList<LuaReloadRequestNode, void> mPendingBlueprintReloads; // +0xC8
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mLuaState) == 0x40,
    "RRuleGameRulesImpl::mLuaState offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(offsetof(RRuleGameRulesImpl, mMaps) == 0x44, "RRuleGameRulesImpl::mMaps offset must be 0x44");
  SCFA_LAYOUT_ASSERT(
    sizeof(fa::vector<RRuleGameRulesLuaExportBinding>) == 0x10,
    "fa::vector<RRuleGameRulesLuaExportBinding> size must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mFootprints) == 0x54,
    "RRuleGameRulesImpl::mFootprints offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mUnitBlueprints) == 0x60,
    "RRuleGameRulesImpl::mUnitBlueprints offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mProjectileBlueprints) == 0x6C,
    "RRuleGameRulesImpl::mProjectileBlueprints offset must be 0x6C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mPropBlueprints) == 0x78,
    "RRuleGameRulesImpl::mPropBlueprints offset must be 0x78"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mMeshBlueprints) == 0x84,
    "RRuleGameRulesImpl::mMeshBlueprints offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mEmitterBlueprints) == 0x90,
    "RRuleGameRulesImpl::mEmitterBlueprints offset must be 0x90"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mBeamBlueprints) == 0x9C,
    "RRuleGameRulesImpl::mBeamBlueprints offset must be 0x9C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mTrailBlueprints) == 0xA8,
    "RRuleGameRulesImpl::mTrailBlueprints offset must be 0xA8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mBlueprintsByOrdinal) == 0xB4,
    "RRuleGameRulesImpl::mBlueprintsByOrdinal offset must be 0xB4"
  );
  SCFA_LAYOUT_ASSERT(sizeof(fa::vector<RBlueprint*>) == 0x10, "fa::vector<RBlueprint*> size must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mEntityCategoryLookup) == 0xC4,
    "RRuleGameRulesImpl::mEntityCategoryLookup offset must be 0xC4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RRuleGameRulesImpl, mPendingBlueprintReloads) == 0xC8,
    "RRuleGameRulesImpl::mPendingBlueprintReloads offset must be 0xC8"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RRuleGameRulesImpl) == 0xD0, "RRuleGameRulesImpl size must be 0xD0");

  /**
   * Imports `/lua/ui/lobby/lobbyComm.lua` and returns `GetDefaultPlayerOptions()` result.
   */
  [[nodiscard]] LuaPlus::LuaObject RULE_GetDefaultPlayerOptions(LuaPlus::LuaState* state);

  /**
   * Added in our engine implementation (`sim_BlueprintNameCache`): the blueprint a script names, as every caller looks
   * it up (`STR_InitFilename` of the name, then `GetXBlueprint`).
   */
  [[nodiscard]] REmitterBlueprint* RULE_FindEmitterBlueprintByName(RRuleGameRules* rules, const char* name);
  [[nodiscard]] RTrailBlueprint* RULE_FindTrailBlueprintByName(RRuleGameRules* rules, const char* name);
  [[nodiscard]] RProjectileBlueprint* RULE_FindProjectileBlueprintByName(RRuleGameRules* rules, const char* name);

  /**
   * Added in our engine implementation (`wld_StartSimEarly`): the rules' Lua copy of the blueprints is freed once both
   * the session (`RULE_ReleaseDeferredScriptBlueprints`, after its export) and the sim (`OnSimHasBlueprints`) have.
   */
  void RULE_DeferScriptBlueprintRelease(RRuleGameRules* rules) noexcept;
  void RULE_ReleaseDeferredScriptBlueprints(RRuleGameRules* rules);

  /**
   * Added in our engine implementation (the map editor, src/editor): the rules a session ends with are kept for the
   * next session with the same mods instead of being deleted.
   */
  void RULE_SetKeepBetweenSessions(bool keep);

  /**
   * The session loader's rules for `gameMods`: the kept ones when their mods match (taken out of the
   * keep), else newly built. Either way they are marked as lent to the session being loaded.
   */
  [[nodiscard]] RRuleGameRules* RULE_TakeOrCreate(const fa::string& gameMods, CBackgroundTaskControl* loadControl);

  /**
   * `~CWldSession`: keeps the session's rules when keeping is on and they are the ones lent to it, after
   * dropping the session state's export binding (the state is deleted next). False: the caller deletes them.
   */
  [[nodiscard]] bool RULE_KeepAfterSession(RRuleGameRules* rules, LuaPlus::LuaState* sessionState);

  /**
   * The kept rules, left kept, or null while none are (or they are still being built). For reading blueprints between
   * sessions on the main thread (the editor's opened map): a session load takes them with `RULE_TakeOrCreate`.
   */
  [[nodiscard]] RRuleGameRules* RULE_PeekKept();

  /**
   * Added in our engine implementation: the rules lent to the running session that will be kept after it
   * (`RULE_TakeOrCreate` with keeping on), or null.
   */
  [[nodiscard]] RRuleGameRules* RULE_PeekLent();

  /** Deletes the kept rules, if any (the editor, before the engine shuts down). */
  void RULE_DeleteKept();

  /**
   * Builds the rules for `gameMods` on a thread of its own and keeps them, so that even the first session takes them
   * (the editor, at startup, with the mods its plays use).
   */
  void RULE_PrepareKept(const fa::string& gameMods);

  /** Waits for a RULE_PrepareKept thread, if one runs (it reads the file system's mounts). */
  void RULE_FinishPreparingKept();
} // namespace moho
