// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once
#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/containers/FastVector.h"
#include "CArmyImpl.h"
#include "scfa/core/containers/IntrusiveLink.h"
#include "moho/misc/WeakPtr.h"
#include "moho/mesh/SpatialDb.h"
#include "scfa/core/utils/SharedPtrUtils.h"
#include "legacy/containers/AutoPtr.h"
#include "legacy/containers/List.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "scfa/core/streams/MemBufferStream.h"
#include "lua/LuaObject.h"
#include "moho/vision/VisionDB.h"
#include "moho/resource/blueprints/RUnitBlueprintCapabilityEnums.h"
#include "legacy/containers/Map.h"
#include "moho/sim/CWldMap.h"
#include "moho/sim/ISessionListener.h"
#include "moho/unit/Broadcaster.h"
#include "moho/sim/SSTICommandSource.h"
#include "scfa/core/containers/Rect2.h"
#include "moho/command/CommandManager.h"
#include "moho/misc/WeakSet.h"
#include "moho/sim/WldSessionInfo.h"
#include "moho/task/CTaskThread.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class RType;
} // namespace scfa

namespace moho
{
  using EntId = std::int32_t;

  class UserArmy;
  class UserUnit;
  class CWldSession;
  struct SPauseEvent;
  struct SSelectionEvent;
  struct SSyncData;
  struct SExtraUnitData;
  struct UserCommandIssueHelper;
  // The `moho::UserTarget` command-target payload (UserUnit.h). Only used as an
  // incomplete by-const-ref parameter type here; ISSUE_SetCommandTarget's
  // definition (Sim.cpp) and its callers need the full UserUnit.h include.
  struct UserTarget;
  // Opaque cross-TU handle to the runtime command-graph anchor-history object
  // (see UserUnit.h). Only used as an incomplete pointer by the dock worker bridge.
  enum EMauiEventModifier : std::uint32_t;
  class LaunchInfoBase;
  class RRuleGameRules;
  class RRuleGameRulesImpl;
  class UserEntity;
  class CameraImpl;
  class CD3DPrimBatcher;
  class UICommandGraph;
  class CFormation;
  class CDebugCanvas;
  class CSimResources;
  class ISTIDriver;
  struct SSTICommandIssueData;
  class STIMap;
  class IWldUIProvider;
  struct SBuildTemplateInfo
  {
    SBuildTemplateInfo() = default;

    moho::math::Vector3f mPos; // +0x00
    std::int32_t mBuildOrder; // +0x0C
    fa::string mBlueprintId;  // +0x10

    /**
     * Copy-constructs one build-template entry (position, heading, blueprint
     * id).
     */
    SBuildTemplateInfo(const SBuildTemplateInfo& other);
    SBuildTemplateInfo& operator=(const SBuildTemplateInfo&) = default;
  };
  SCFA_LAYOUT_ASSERT(sizeof(SBuildTemplateInfo) == 0x2C, "SBuildTemplateInfo size must be 0x2C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SBuildTemplateInfo, mBuildOrder) == 0x0C,
    "SBuildTemplateInfo::mBuildOrder offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SBuildTemplateInfo, mBlueprintId) == 0x10,
    "SBuildTemplateInfo::mBlueprintId offset must be 0x10"
  );
  struct GeomCamera3;

  struct MouseInfo
  {
    MouseInfo();

    /**
     * Copy-constructs cursor info and relinks weak hovered-unit ownership to this instance.
     */
    MouseInfo(const MouseInfo& other);

    /**
     * Unlinks this cursor info from the hovered-unit weak-owner chain.
     */
    ~MouseInfo();

    /**
     * Assigns cursor info and updates hovered-unit weak-owner chain links.
     */
    MouseInfo& operator=(const MouseInfo& other);

    std::uint8_t mHitValid; // +0x00
    std::uint8_t pad_01[3];
    moho::math::Vector3f mMouseWorldPos; // +0x04
    // Weak reference to the hovered entity: owner slot at +0x10 (points at
    // `UserEntity::mIUnitChainHead`), next-in-owner at +0x14. The copy ctor,
    // `Copy` and dtor are this member's link/relink/unlink.
    WeakPtr<UserEntity> mUnitHover; // +0x10
    std::int32_t mIsDragger;        // +0x18
    moho::math::Vector2f mMouseScreenPos; // +0x1C

    [[nodiscard]] UserEntity* HoveredEntity() const noexcept;
    void SetHoveredEntity(UserEntity* entity) noexcept;
  };

  SCFA_LAYOUT_ASSERT(sizeof(MouseInfo) == 0x24, "MouseInfo size must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(MouseInfo, mMouseWorldPos) == 0x04, "MouseInfo::mMouseWorldPos offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MouseInfo, mUnitHover) == 0x10, "MouseInfo::mUnitHover offset must be 0x10");
  SCFA_LAYOUT_ASSERT(sizeof(WeakPtr<UserEntity>) == 0x08, "MouseInfo::mUnitHover must be the two-word weak link");
  SCFA_LAYOUT_ASSERT(offsetof(MouseInfo, mIsDragger) == 0x18, "MouseInfo::mIsDragger offset must be 0x18");

  enum ECommandMode : std::int32_t
  {
    COMMOD_None = 0,
    COMMOD_Order = 1,
    COMMOD_Build = 2,
    COMMOD_BuildAnchored = 3,
    COMMOD_Move = 4,
    COMMOD_Reclaim = 5,
    COMMOD_Ping = 6,
    /**
     * The mode `func_GetRightMouseButtonAction` writes whenever a UI command
     * mode is already engaged, so that the right-click that follows cancels the
     * placement instead of issuing an order. The jump table routes it to the
     * same `UI_EndCommandMode` arm as `COMMOD_Ping`.
     */
    COMMOD_CancelCommandMode = 7,
  };

  struct CommandModeData
  {
    /**
     * No out-of-line body: every construction is inline, e.g. twice in `CUIWorldView`'s constructor: mode, caps and
     * blueprint zeroed, both cursor snapshots default-built (`mIsDragger` -1).
     */
    CommandModeData()
      : mMode(COMMOD_None)
      , mCommandCaps(static_cast<ERuleBPUnitCommandCaps>(0))
      , mBlueprint(nullptr)
      , mModifiers(0)
      , mIsDragged(-1)
      , mReserved5C(-1)
    {}

    /**
     * Copy-constructs command mode state, including both cursor snapshots.
     */
    CommandModeData(const CommandModeData& other);

    /**
     * Initializes command mode from one cursor snapshot and one modifier lane: mode/caps/blueprint are reset,
     * drag-start is copied, drag-end is reset, and trailing sentinel fields are set to `-1`.
     */
    CommandModeData(const MouseInfo& mouseInfo, int modifiers);

    /**
     * Destroys command-mode cursor snapshots and unlinks both hovered-unit
     * weak-owner lanes.
     */
    ~CommandModeData();

    /**
     * Assigns command mode state from another value, using `MouseInfo::operator=`
     * for both drag-snapshot lanes.
     */
    CommandModeData& operator=(const CommandModeData& other);

    /**
     * The world-view command-mode dispatcher: turns one committed mouse gesture (the drag snapshot this object carries)
     * into the actual `ISSUE_*` traffic for the session's current selection.
     */
    void HandleEvent(CWldSession& session, bool isDragUpdate);

    ECommandMode mMode;
    ERuleBPUnitCommandCaps mCommandCaps;
    void* mBlueprint;
    MouseInfo mMouseDragStart;
    MouseInfo mMouseDragEnd;
    std::int32_t mModifiers;
    /// The command id of the order this drag is currently editing, or `-1` when
    /// the drag has not re-targeted an existing order yet. Written as a
    /// sentinel `-1` by the `(MouseInfo, modifiers)` constructor and consumed
    /// as a `CmdId` by `HandleEvent`'s attack/move arms.
    std::int32_t mIsDragged;
    std::int32_t mReserved5C;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CommandModeData) == 0x60, "CommandModeData size must be 0x60");
  SCFA_LAYOUT_ASSERT(
    offsetof(CommandModeData, mMouseDragStart) == 0x0C,
    "CommandModeData::mMouseDragStart offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CommandModeData, mMouseDragEnd) == 0x30,
    "CommandModeData::mMouseDragEnd offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CommandModeData, mModifiers) == 0x54, "CommandModeData::mModifiers offset must be 0x54");

  using SSessionSaveNodeMap = fa::multimap<EntId, fa::string, std::less<std::uint32_t>>;
  SCFA_LAYOUT_ASSERT(sizeof(SSessionSaveNodeMap) == 0x0C, "SSessionSaveNodeMap size must be 0x0C");

  struct SSessionSaveData
  {
    static scfa::RType* sType;

    SSessionSaveNodeMap mNodeMap; // +0x00

    /**
     * Loads the save-node map. Inlined into
     * `scfa::SerSaveLoadHelper<SSessionSaveData>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

    /**
     * Saves the save-node map. Inlined into
     * `scfa::SerSaveLoadHelper<SSessionSaveData>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef) const;

    /**
     * Initializes save-data RB-tree header node and resets map size.
     */
    SSessionSaveData();

    /**
     * Releases all map nodes and their string payloads.
     */
    ~SSessionSaveData();
  };

  SCFA_LAYOUT_ASSERT(sizeof(SSessionSaveData) == 0x0C, "SSessionSaveData size must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SSessionSaveData, mNodeMap) == 0x00, "SSessionSaveData::mNodeMap offset must be 0x00");

  class CWldSession
  {
  public:
    /**
     * Bootstraps world-session runtime state from released Lua/rules/map auto_ptr owners
     * and session-info launch data.
     */
    CWldSession(
      fa::auto_ptr<LuaPlus::LuaState>& state,
      fa::auto_ptr<RRuleGameRules>& rules,
      fa::auto_ptr<CWldMap>& wldMap,
      SWldSessionInfo& sessionInfo
    );

    /**
     * Tears down world-session owned runtime objects and releases transferred owners.
     */
    ~CWldSession();

    /**
     * Reads terrain playable-bounds rectangle used by user-entity visibility checks.
     */
    [[nodiscard]] bool TryGetPlayableMapRect(scfa::Rect2i& outRect) const;

    /**
     * Returns a retained shared reference to the tick-scoped debug canvas (`mDebugCanvas`, +0x0414). Despite the
     * field's plain name, `DoBeat` re-seats it from `beat.mTickDebugCanvas` every tick.
     */
    [[nodiscard]] std::shared_ptr<CDebugCanvas> GetTickDebugCanvas() const;

    /**
     * Returns a retained shared reference to the beat-scoped debug canvas
     * (`mBeatDebugCanvas`, +0x041C).
     */
    [[nodiscard]] std::shared_ptr<CDebugCanvas> GetBeatDebugCanvas() const;

    /**
     * Returns the currently focused army pointer, or `nullptr` when focus is
     * disabled (`FocusArmy < 0`).
     */
    [[nodiscard]] UserArmy* GetFocusArmy() const;

    /**
     * Returns true when focus army is disabled (`FocusArmy < 0`) or when the
     * focused army lane has no live `UserArmy*` owner.
     */
    [[nodiscard]] bool IsObserver() const;

    /**
     * Returns the current world-session selection weak-set.
     */
    [[nodiscard]] const WeakSet<UserEntity>& GetSelection() const;

    [[nodiscard]] WeakSet<UserEntity> GetExtraSelectList() const;

    /**
     * Returns the current cursor-info payload stored by this world session.
     */
    [[nodiscard]] const MouseInfo& GetCursorInfo() const;

    /** Not a distinct binary function - every caller inlines the same `mCursorInfo.mUnitHover` weak-link decode. */
    [[nodiscard]] UserEntity* GetHoveredUserEntity() const noexcept;

    /**
     * Exposes focused army accessor for user-session code paths.
     */
    [[nodiscard]] UserArmy* GetFocusUserArmy();
    [[nodiscard]] const UserArmy* GetFocusUserArmy() const;

    /**
     * Validates one zero-based focus-army index (`-1` allowed) and forwards
     * accepted changes to the active sim driver.
     */
    void RequestFocusArmy(int index);

    /**
     * Returns storage root used as SpatialDB_MeshInstance owner for user-entity DB entries.
     */
    [[nodiscard]] SpatialDB<UserEntity>* GetEntitySpatialDbStorage();
    [[nodiscard]] const SpatialDB<UserEntity>* GetEntitySpatialDbStorage() const;

    /**
     * Returns the terrain STI map lane owned by the world-map terrain resource.
     */
    [[nodiscard]] STIMap* GetSTIMap() const;

    /**
     * Typed view over the flattened cursor snapshot at `+0x4B0` (see the member
     * comment there).
     */
    [[nodiscard]] MouseInfo& CursorInfo() noexcept;
    [[nodiscard]] const MouseInfo& CursorInfo() const noexcept;

    /**
     * Inserts one `(entityId, entity*)` mapping into the world-session entity map.
     */
    void AddEntity(UserEntity* entity);

    /**
     * Removes one entity-id mapping from the world-session entity map.
     */
    void RemoveEntity(UserEntity* entity);

    /**
     * Removes one entity-id mapping from the session entity tree, marks the
     * entity for deletion, and enqueues it in the session orphan weak-set lane.
     */
    void OrphanEntity(UserEntity* entity);

    /**
     * Adds an entity into the world-session viz-update RB-tree.
     */
    void AddToVizUpdate(UserEntity* entity);

    /**
     * Removes an entity from the world-session viz-update RB-tree.
     */
    void RemoveFromVizUpdate(UserEntity* entity);

    /**
     * Applies session pause request state and notifies registered pause listeners.
     */
    void RequestPause();

    /**
     * Applies session resume request state and notifies registered pause listeners.
     */
    void Resume();

    /**
     * Rebuilds selection when selected entities request UI refresh or when
     * stale/dead weak links reduce the live selection set.
     */
    void CheckForNecessaryUIRefresh();

    /** Applies one sim beat to the client world. This is the sole consumer of the sync queue: it adopts the packet. */
    void DoBeat(fa::auto_ptr<SSyncData> syncData);

    /**
     * Added in our engine implementation (replay timeline): drops everything the last sim published, just before the
     * opening sync of the sim that replaces it. The map, the rules, the camera and the UI stay.
     */
    void ResetForNewReplaySim();

#if SCFA_SERVER_MODE
    /**
     * Added in our engine implementation, server mode (plan WP4.4): a function `DoBeat` calls
     * once the beat's orphan and visibility walks are done, with the session and the beat; the
     * oracle's golden test (remote/client/OracleGolden.h) reads what the client draws there.
     * Null by default.
     */
    using BeatObserver = void (*)(CWldSession& session, std::int32_t beat, void* context);
    static void SetBeatObserver(BeatObserver observer, void* context) noexcept;
#endif

    /**
     * Runs one world-session frame: Lua rules update, sync beat drain, command-graph
     * mesh build, and task-stage user frame.
     */
    void SessionFrame(float deltaSeconds);

    /**
     * Returns the delay until the next beat in seconds, or `+inf` while replay
     * pause is holding on a tick boundary.
     */
    [[nodiscard]] float GetDelayToNextBeat() const;

    /**
     * Walks world-session selected-entity weak-set and appends typed `UserUnit*`
     * entries for currently live selected units.
     */
    void GetSelectionUnits(fa::vector<UserUnit*>& outUnits) const;

    /**
     * Walks the session selection weak-set with the shared `find`/`Iterator_inc` tombstone-pruning pair and inserts
     * every live selected `UserUnit` into `outUnits` through `WeakSet<UserUnit>::Add`.
     */
    void GetSelectionUnits(WeakSet<UserUnit>& outUnits) const;

    /**
     * Filters current selection down to units that can attack the hovered
     * target entity and writes unique unit entries to `outUnits`.
     */
    void GetValidAttackingUnits(fa::vector<UserUnit*>& outUnits) const;

    /**
     * Performs one ordered entity-id lookup in the world-session entity map
     * and returns the live `UserEntity*` when the key is present.
     */
    [[nodiscard]] UserEntity* LookupEntityId(EntId entityId);

    /**
     * Replaces world-session selection from one supplied weak-set, broadcasts one `{previous,current,added,removed}`
     * selection-event payload, updates max-selection bookkeeping, and refreshes sync-filter mask B when changed.
     */
    void SetSelection(const WeakSet<UserEntity>& selection);

    /**
     * Replaces world-session selection with the supplied user-unit list, updates selection-size bookkeeping, and
     * refreshes sync filter mask B when the selection set changes.
     */
    void SetSelectionUnits(const fa::vector<UserUnit*>& units);

    /**
     * Returns whether one unit is selectable for this session using focus-army
     * ownership rules, with optional cheat override (`UI_SelectAnything`).
     */
    [[nodiscard]] bool CanSelectUnit(UserUnit* unit) const;

    /**
     * Finalizes click-based unit selection for current cursor hover and input
     * modifier mask.
     */
    void ReleaseDrag(EMauiEventModifier modifiers);

    /**
     * Expands selection to matching units in camera frustum after unit
     * double-click.
     */
    void HandleDoubleClickSelection(CameraImpl* camera);

    /**
     * Starts transport order command mode and adds one entity into the
     * world-session extra-selection weak-set.
     */
    void AddToExtraSelectList(UserEntity* entity);

    /**
     * Removes one entity from the world-session extra-selection weak-set and
     * exits command mode when the set becomes empty.
     */
    void RemoveFromExtraSelectList(UserEntity* entity);

    /**
     * Clears world-session extra selection weak-set and exits command mode when
     * any entries were present.
     */
    void ClearExtraSelectList();

    /**
     * Returns true when selection is empty or every live selected entity
     * resolves to the supplied user-unit pointer.
     */
    [[nodiscard]] bool UnitFirstInSelection(const UserUnit* unit) const;

    /**
     * Applies one playable rectangle to terrain and updates user-entity mesh
     * hidden flags to match whether each entity lies inside that rectangle.
     */
    void SyncPlayableRect(const scfa::Rect2i& playableRect);

    /**
     * Builds a save-data snapshot for current world-session entities.
     */
    [[nodiscard]] std::shared_ptr<SSessionSaveData> GetSaveData() const;

    /**
     * Returns one value-copy of the session scenario-info Lua object.
     */
    [[nodiscard]] LuaPlus::LuaObject GetScenarioInfo() const;

    /**
     * Resolves current left-mouse action mode from UI command state + mouse context.
     */
    CommandModeData* GetLeftMouseButtonAction(CommandModeData* outMode, const MouseInfo* mouseInfo, int modifiers);

    /** Debug/dev overlay, collects the distinct army indices of selected units into a `BVIntSet`. */
    void DrawCommandSplats(GeomCamera3* camera, CD3DPrimBatcher* primBatcher);

    /**
     * Rebuilds this frame's formation-placement ghosts: clears last frame's previews, then - while the pending
     * formation is ready, still has a live instance and its placement timer has elapsed.
     */
    void RenderMeshPreviews();

    /**
     * Classifies visible units and renders strategic icons, overlays, and lifebars. The analyst name above types the
     * third slot `CWldMap*`, but the value is the world view's `tickFraction`.
     */
    void RenderStrategicIcons(CameraImpl* camera, CD3DPrimBatcher* primBatcher, float tickFraction, bool isMiniMap);

    /**
     * Renders strategic projectile icons/glow overlays for visible projectile entities. The analyst name carried a
     * world-view pointer and a `CWldMap*` as well; neither is passed.
     */
    void
    RenderProjectileIcons(CameraImpl* camera, CD3DPrimBatcher* primBatcher, float tickFraction, float frameSeconds);

    /**
     * Renders mass/hydro strategic resource splats in strategic view.
     */
    void RenderResources(GeomCamera3* camera, CD3DPrimBatcher* primBatcher);

    /**
     * Draws the net energy/mass rate readout over every army unit in the camera frustum. Per unit: a three-slice
     * textured bar sized to the wider of the two numbers, then each number twice - a one-pixel black drop shadow.
     */
    void DrawEconomyOverlay(CameraImpl* camera, CD3DPrimBatcher* primBatcher, float tickFraction);

  public:
    /**
     * Copies the active build-template buffer into one caller-owned inline
     * fastvector lane and returns the current template X/Z extents.
     */
    scfa::fastvector_n<SBuildTemplateInfo, 16>* GetActiveBuildTemplate(
      float* outTemplateSpanZ,
      float* outTemplateSpanX,
      scfa::fastvector_n<SBuildTemplateInfo, 16>* result
    ) const;

    /**
     * Rebuilds build-template entries from the current selection using non-mobile, non-dead units; computes template
     * extents and normalizes all entry positions relative to the first sorted template lane.
     */
    void GenerateBuildTemplates();

    /**
     * Releases build-template entry strings, resets inline storage pointers,
     * and clears template placement args.
     */
    void ClearBuildTemplates();

    /**
     * Replaces the active build-template fastvector buffer with `templates` and records the placement preview anchor as
     * (`templateSpanX`, `templateSpanZ`) for the build-cursor overlay.
     */
    void SetActiveBuildTemplate(
      const scfa::fastvector_n<SBuildTemplateInfo, 16>& templates,
      float templateSpanX,
      float templateSpanZ
    );

    /**
     * Marks the command graph dirty if one is alive, through a temporary strong
     * hold.
     */
    void DirtyCommandGraph();

    /**
     * Locks the session's weak reference to its command graph and, when none is alive and `allowCreate` is set, builds
     * one (`operator new(0xDDC)`) and points the weak reference at it.
     */
    [[nodiscard]] std::shared_ptr<UICommandGraph> GetCommandGraph(bool allowCreate);

    /**
     * Draws the command graph's mesh if a graph is alive, without creating one (`GetCommandGraph(false)`, the draw, the
     * temporary's release inlined after it).
     */
    void
    RenderCommandGraph(const GeomCamera3& camera, CD3DPrimBatcher* batcher, std::int32_t gameTick, float tickFraction);

    /// Added in our engine implementation (`ui_TransportPreOrders`): draws only the transport
    /// pre-orders of the graph.
    void
    RenderPreOrderGraph(const GeomCamera3& camera, CD3DPrimBatcher* batcher, std::int32_t gameTick, float tickFraction);

    /// Added in our engine implementation (`ui_TransportPreOrders`): drops the pre-order-only graph once
    /// no pre-order is left.
    static void ReleasePreOrderGraph();

  private:
    /**
     * Applies pending save-data selection-set labels to live user units and
     * calls UI selection reset with a table grouped by set name.
     */
    void ApplyPendingSaveData();

    /**
     * Returns whether one focus-army switch is allowed for the current command
     * source/session observation state.
     */
    [[nodiscard]] bool ValidateFocusArmyRequest(int index);

    void ApplyBeatEffects(const SSyncData& beat, CameraImpl* worldCamera, IWldTerrainRes* terrainRes);
    void ApplyBeatArmies(const SSyncData& beat);
    void CreateBeatEntities(const SSyncData& beat);
    void PublishBeatCommandDescriptors(const SSyncData& beat);
    void UpdateBeatEntities(const SSyncData& beat);
    void ApplyBeatCommandPackets(const SSyncData& beat);
    void HandSyncToUi(const SSyncData& beat);
    void ReportBeatDesyncs(const SSyncData& beat);
    void ExitAtTickIfAsked();
    void TickBeatUnits(const SSyncData& beat);
    void UpdateOrphansAndVisibility();

  public:
    Broadcaster<SSelectionEvent> mSelectionBroadcaster; // 0x0000
    Broadcaster<SPauseEvent> mPauseBroadcaster;         // 0x0008

    LuaPlus::LuaState* mState;                     // 0x0010
    CTaskStage* mCurThread;                        // 0x0014
    RRuleGameRulesImpl* mRules;                    // 0x0018
    CWldMap* mWldMap;                              // 0x001C
    std::shared_ptr<LaunchInfoBase> mLaunchInfo;   // 0x0020
    fa::string mMapName;                           // 0x0028
    /**
     * Every live `UserEntity` in the session, by entity id. `AddEntity` /
     * `RemoveEntity` / `OrphanEntity` maintain it and `LookupEntityId` reads
     * it.
     *
     * The constructor buys its head node, sets `_Isnil` at head+0x15 and links
     * the head to itself -- `fa::map`'s own constructor -- and `find` compares
     * the key at node+0x0C with `jae`/`jb`, so the key is unsigned and the node
     * is 0x18 bytes with the mapped `UserEntity*` at +0x10.
     *
     * This was `void* mUnknownOwner44; void* mSaveSourceTreeHead;
     * std::uint32_t mSaveSourceTreeSize;`, reached through five private copies
     * of the node layout in five files, three of which put `_Isnil` at +0x19;
     * CWldSession.cpp carried a complete hand-written red-black tree over
     * 0x1C-byte nodes of its own to maintain it, and the constructor set the
     * head to null instead of buying one.
     */
    fa::map<std::uint32_t, UserEntity*> mEntities; // 0x0044
    /// The session's entity spatial database. The constructor builds it right
    /// after the entity map and the destructor tears it down after the
    /// extra-selection set and before the map -- member order. Every
    /// `UserEntity` registers against it (`SpatialDBEntry::Register`, with
    /// `CWldSession + 0x50`). It was 0xA0 raw bytes holding this and the
    /// extra-selection set, with the database placement-constructed in and the
    /// set reached at a hard-coded +0x90 -- both x86 sizes.
    SpatialDB<UserEntity> mEntitySpatialDb; // 0x0050
    /// The extra-selection set (`GetExtraSelectList` / `ClearExtraSelectList`,
    /// the units picked out of a transport's cargo panel).
    WeakSet<UserEntity> mExtraSelection; // 0x00E0
    std::uint32_t mPad00EC;              // 0x00EC (never written)
    /**
     * The active build templates, a `scfa::fastvector_n<SBuildTemplateInfo, 16>`,
     * `originalVec_` @0x0C, `inlineVec_[16]` @0x10.
     */
    scfa::fastvector_n<SBuildTemplateInfo, 16> mBuildTemplates; // 0x00F0
    float mBuildTemplateArg1;                                  // 0x03C0
    float mBuildTemplateArg2;                                  // 0x03C4
    /// The real type, not the generated skeleton. Declaring the placeholder
    /// here meant `VisionDB::Pool::Pool` never ran, so the pool's
    /// zone/free-node list sentinels were never allocated and every consumer
    /// that reinterpreted this member as `VisionDB` found a null
    /// `mEntriesHead`. Both types model the same 0x24-byte binary object.
    VisionDB mVisionDb;               // 0x03C8
    fa::vector<UserArmy*> userArmies; // 0x03EC
    /// The session-wide command manager. `DoBeat`, the right-click dispatcher
    /// and `UserUnit`'s manager resync all reach its `mCommands` map through
    /// this pointer.
    CommandManager* mCommandManager; // 0x03FC
    CFormation* mCurFormation;       // 0x0400
    /// The session's command graph, observed rather than owned: world views and
    /// command drags hold it while they draw or edit it, and it dies when the
    /// last of them lets go. `GetCommandGraph` locks it and re-points it at a
    /// graph it creates (`weak_count` at +0x08).
    std::weak_ptr<UICommandGraph> mCommandGraph; // 0x0404
    std::shared_ptr<void> mUnknownShared40C;     // 0x040C
    std::shared_ptr<CDebugCanvas> mDebugCanvas;  // 0x0414
    /// The beat-scoped debug canvas; `DoBeat` re-seats it from the packet.
    std::shared_ptr<CDebugCanvas> mBeatDebugCanvas; // 0x041C
    std::shared_ptr<CSimResources> mSimResources;   // 0x0424
    /// Entities the sim has destroyed that are still playing out their death on
    /// the user side. `OrphanEntity` and `DoBeat`'s entity removal both
    /// `WeakSet<UserEntity>::Add` into `this+0x42C`; `DoBeat` drains it through
    /// `OrphanUpdate`. A bare 12-byte `WeakSet<UserEntity>`: the visibility set
    /// starts right after it, and the destructor tears the two down as members,
    /// 0x438 first then 0x42C.
    WeakSet<UserEntity> mOrphans; // 0x042C
    /// Entities whose visibility must be re-evaluated on the next beat:
    /// `AddToVizUpdate` adds (the same `Add` as above), `RemoveFromVizUpdate`
    /// finds and erases, `DoBeat` calls `UpdateVisibility` on every live entry.
    WeakSet<UserEntity> mVizUpdates;          // 0x0438
    LuaPlus::LuaObject mScenarioInfo;         // 0x0444
    std::int32_t mGameTick;                   // 0x0458
    std::int32_t mLastBeatWasTick;            // 0x045C
    float mTimeSinceLastTick;                 // 0x0460
    std::uint8_t mSessionPauseStateA;         // 0x0464
    std::uint8_t mRequestingPauseState;       // 0x0465
    std::uint8_t mRequestingPause;            // 0x0466
    std::uint8_t pad_0467[1];                 // 0x0467
    std::int32_t mPauseRequester;             // 0x0468
    std::uint8_t mReplayIsPaused;             // 0x046C
    char pad_046D[3];                         // 0x046D
    fa::vector<SSTICommandSource> cmdSources; // 0x0470
    int32_t ourCmdSource;                     // 0x0480
    bool IsReplay;                            // 0x0484
    bool IsBeingRecorded;                     // 0x0485
    bool IsMultiplayer;                       // 0x0486
    bool IsObservingAllowed;                  // 0x0487
    int32_t FocusArmy;                        // 0x0488
    uint8_t IsGameOver;                       // 0x048C
    char pad_048D[3];                         // 0x048D
    /// Per-beat copy of `SSyncData::mSyncExtraUnitData`, the client-side mirror
    /// of `Sim::mSyncSerializeGroup2`'s element type (`moho::SExtraUnitData`,
    /// `Unit.h`). `CWldSession::DoBeat` assigns the whole run over via
    /// `fa::vector<SExtraUnitData>::operator=` (`legacy/containers/Vector.h`).
    /// `DrawCommandSplats` is the lane's reader: `unitEntityId` is the source
    /// unit's `EntId`, `pairs` holds `(boneIndex, targetEntId)` records per
    /// weapon/teleport-beacon link (`Unit::GetExtraData`).
    ///
    /// Previously mistyped/misnamed `mSyncInlineVectors` (element type
    /// `moho::SyncInlineVector`) -- that hypothesis assumed the outer
    /// vector-assign's per-element copy lane reached straight into a flat
    /// `FastVectorN<int32_t,4>`. `SyncInlineVector`/ `AssignSyncInlineVectors`
    /// had zero other citations anywhere in `src` and are removed.
    fa::vector<SExtraUnitData> mSyncExtraUnitData; // 0x0490
    WeakSet<UserEntity> mSelection;                // 0x04A0
    /// `mSelection`'s live count as of the last `SetSelection`.
    std::uint32_t mSelectionSize; // 0x04AC
    /// These five members are one flattened `MouseInfo` - the cursor snapshot
    /// the session keeps. Use `CursorInfo()` below rather than these lanes;
    /// folding them into a real member is a separate pass because 31 call sites
    /// still name them individually.
    ///
    /// Until then the lanes spell `MouseInfo`'s members one for one, with the
    /// same types in the same order and `MouseInfo`'s alignment on the first,
    /// so `CursorInfo()`'s view is the same object on every ABI, not just on
    /// x86 (a `char[8]` stood in for the weak link and was half its x64 size).
    /// The destructor unlinks the hovered-unit weak link as a member.
    MouseInfo mCursorInfo; // 0x04B0 (hit flag, world pos, hovered unit, highlighted command, screen pos)
    bool IsCheatsEnabled;                                 // 0x04D4
    bool mShowInvalidBuildPlacementPreview;               // 0x04D5
    char pad_04D6[2];                                     // 0x04D6
    fa::vector<fa::string> mOverlayFilters;               // 0x04D8
    bool DisplayEconomyOverlay;                           // 0x04E8
    bool mTeamColorMode;                                  // 0x04E9
    char pad_04EA[2];                                     // 0x04EA
    scfa::MemBuffer<char> mEdgeFog;                       // 0x04EC
    std::shared_ptr<SSessionSaveData> mPendingSaveData;   // 0x04FC
    char pad_0504[4];                                     // 0x0504
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CWldSession) >= 0x500 && sizeof(CWldSession) <= 0x540,
    "CWldSession size must remain in expected x86 range"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mSelectionBroadcaster) == 0x00,
    "CWldSession::mSelectionBroadcaster offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mPauseBroadcaster) == 0x08,
    "CWldSession::mPauseBroadcaster offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mWldMap) == 0x1C, "CWldSession::mWldMap offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mLaunchInfo) == 0x20, "CWldSession::mLaunchInfo offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mEntities) == 0x44, "CWldSession::mEntities offset must be 0x44");
  SCFA_LAYOUT_ASSERT(sizeof(fa::map<std::uint32_t, UserEntity*>) == 0x0C, "entity map size must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mEntitySpatialDb) == 0x50,
    "CWldSession::mEntitySpatialDb offset must be 0x50"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SpatialDB<UserEntity>) == 0x90, "SpatialDB<UserEntity> size must be 0x90");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mExtraSelection) == 0xE0,
    "CWldSession::mExtraSelection offset must be 0xE0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mBuildTemplates) == 0xF0,
    "CWldSession::mBuildTemplates offset must be 0xF0"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CWldSession::mBuildTemplates) == 0x2D0, "CWldSession::mBuildTemplates size must be 0x2D0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mBuildTemplateArg1) == 0x3C0,
    "CWldSession::mBuildTemplateArg1 offset must be 0x3C0"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mOrphans) == 0x42C, "CWldSession::mOrphans offset must be 0x42C");
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mVizUpdates) == 0x438, "CWldSession::mVizUpdates offset must be 0x438");
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mScenarioInfo) == 0x444, "CWldSession::mScenarioInfo offset must be 0x444");
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mGameTick) == 0x458, "CWldSession::mGameTick offset must be 0x458");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mLastBeatWasTick) == 0x45C,
    "CWldSession::mLastBeatWasTick offset must be 0x45C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mTimeSinceLastTick) == 0x460,
    "CWldSession::mTimeSinceLastTick offset must be 0x460"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mPauseRequester) == 0x468,
    "CWldSession::mPauseRequester offset must be 0x468"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mReplayIsPaused) == 0x46C,
    "CWldSession::mReplayIsPaused offset must be 0x46C"
  );
  // The offset asserts above pin the interior; this pins the end.
  SCFA_LAYOUT_ASSERT(sizeof(CWldSession) == 0x508, "CWldSession size must be 0x508");
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, FocusArmy) == 0x488, "CWldSession::FocusArmy offset must be 0x488");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mSelectionSize) == 0x4AC,
    "CWldSession::mSelectionSize offset must be 0x4AC"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mSelection) == 0x4A0, "CWldSession::mSelection offset must be 0x4A0");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mShowInvalidBuildPlacementPreview) == 0x4D5,
    "CWldSession::mShowInvalidBuildPlacementPreview offset must be 0x4D5"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mOverlayFilters) == 0x4D8,
    "CWldSession::mOverlayFilters offset must be 0x4D8"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWldSession, mEdgeFog) == 0x4EC, "CWldSession::mEdgeFog offset must be 0x4EC");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldSession, mPendingSaveData) == 0x4FC,
    "CWldSession::mPendingSaveData offset must be 0x4FC"
  );

  enum class EWldFrameAction : std::int32_t
  {
    Inactive = 0,
    Preload = 1,
    Loading = 2,
    Initialize = 3,
    PostInitialize = 4,
    Waiting = 5,
    Playing = 6,
    CreateSession = 7,
    Exit = 8,
  };

  SCFA_LAYOUT_ASSERT(sizeof(EWldFrameAction) == 0x4, "EWldFrameAction size must be 0x4");

  /**
   * The world-session loader's callback registry holds **session listeners**,
   * not a teardown-only interface.
   *
   * and every registrant (`SelectionListener`, `PauseListener`,
   * `IdleUnitSelector`) derives from `ISessionListener` as its primary base.
   * The interface this used to declare had a virtual destructor in slot 0, so
   * its single "teardown" method resolved to slot 1 in both dispatchers: the
   * creation-time pass detached listeners that had never been attached, and no
   * listener was ever linked into a session's broadcaster lane.
   */
  using IWldTeardownCallback = ISessionListener;
  SCFA_LAYOUT_ASSERT(sizeof(IWldTeardownCallback) == 0x4, "IWldTeardownCallback size must be 0x4");

  using WldTeardownCallbackVector = fa::vector<IWldTeardownCallback*>;

  /**
   * Builds one Lua command-issue descriptor table (`Units`, `Blueprint`, `Target`, optional `LuaParams`, `CommandType`,
   * `Clear`) used by UI script command callbacks.
   */
  [[nodiscard]] LuaPlus::LuaObject* BuildUserScriptCommandObject(
    LuaPlus::LuaObject* outCommandObject,
    LuaPlus::LuaState* state,
    const scfa::fastvector<UserUnit*>& units,
    const SSTICommandIssueData& commandIssueData,
    bool doClear
  );

  /**
   * Builds one script command descriptor from explicit `UserUnit*` lanes, calls
   * `/lua/user/UserScriptCommand.lua:VerifyScriptCommand`.
   */
  [[nodiscard]] LuaPlus::LuaObject UI_VerifyScriptCommand(
    const scfa::fastvector<UserUnit*>& units,
    const SSTICommandIssueData& commandIssueData,
    bool doClear
  );

  /**
   * Converts one selected weak-set of user entities into live `UserUnit*`
   * lanes and forwards to the explicit-unit `UI_VerifyScriptCommand` overload.
   */
  [[nodiscard]] LuaPlus::LuaObject UI_VerifyScriptCommand(
    const WeakSet<UserEntity>& entities,
    const SSTICommandIssueData& commandIssueData,
    bool doClear
  );

  /**
   * Builds one Lua command descriptor table from explicit `UserUnit*` lanes and
   * invokes `/lua/ui/game/commandmode.lua:OnCommandIssued`.
   */
  void UI_OnCommandIssued(
    const scfa::fastvector<UserUnit*>& units,
    const SSTICommandIssueData& commandIssueData,
    bool doClear
  );

  /**
   * Converts one selected weak-set of user entities into live `UserUnit*`
   * lanes and forwards to the explicit-unit `UI_OnCommandIssued` overload.
   */
  void
  UI_OnCommandIssued(const WeakSet<UserEntity>& entities, const SSTICommandIssueData& commandIssueData, bool doClear);

  /**
   * Client/UI-side command-issue keystone over an explicit `UserUnit*` list:
   * allocates a command id, runs the no-rush gate, dispatches to the sim driver,
   * publishes the command-issue helper, and enqueues it into each unit's command
   * manager. Defined in Sim.cpp.
   */
  /// `notifyUi` (added in our engine implementation): false skips the UI script's OnCommandIssued, for orders the
  /// engine sends again on the player's behalf (queue editing, moho/ui/UserQueueReorder.h).
  void ISSUE_Command(
    const scfa::fastvector<UserUnit*>& units,
    SSTICommandIssueData commandIssueData,
    bool clearQueue,
    bool notifyUi = true
  );

  /**
   * Factory-queue counterpart of `ISSUE_Command`: routes the command into each unit's *factory* command queue instead
   * of its primary one.
   */
  void ISSUE_FactoryCommand(
    const scfa::fastvector<UserUnit*>& units,
    SSTICommandIssueData commandIssueData,
    bool clearQueue
  );

  /**
   * Weak-set overload of the above: resolves the live `UserUnit*` lanes out of
   * the selection and forwards to the `fastvector` overload.
   */
  void ISSUE_FactoryCommand(
    const WeakSet<UserEntity>& entities,
    const SSTICommandIssueData& commandIssueData,
    bool clearQueue
  );

  /**
   * Mirror of `ISSUE_IncreaseCommandCount`: marshals a `DecreaseCommandCount` for `helper`'s command id through the
   * active sim driver and records the matching local decrease-count update event against the driver-returned cookie.
   */
  void ISSUE_DecreaseCommandCount(UserCommandIssueHelper* helper, int count);

  /**
   * Re-issues one factory-build command `count` extra times. Early-outs unless the helper's resolved command type is
   * `UNITCOMMAND_BuildFactory`.
   */
  void ISSUE_IncreaseCommandCount(UserCommandIssueHelper* helper, int count);

  /**
   * Drops one specific queued command from one specific unit: asks the active sim driver to remove `command`'s id from
   * `unit`'s server-side queue, then records the removal locally against the unit's own command queue.
   */
  void ISSUE_RemoveCommandFromUnitQueue(UserCommandIssueHelper* command, UserUnit* unit);

  /**
   * Public entry point for the command-graph participant gate implemented as `IsCandidateExcludedByCachedRelation` in
   * CWldSession.cpp: the newest unconfirmed `SelectUnit`/`DeselectUnit` edit in `command.mLocalQueue` that lists.
   */
  [[nodiscard]] bool
  IsCommandCandidateExcludedByCachedRelation(UserCommandIssueHelper& command, UserUnit* candidateUnit) noexcept;

  /**
   * Public entry point for `CanRestartMoveCommandAsPatrol` (CWldSession.cpp): reports whether the just-issued
   * Move/FormMove drag command `helper` may be restarted in place as Patrol/FormPatrol across `selection` instead of.
   */
  [[nodiscard]] bool
  CanRestartSelectionMoveCommandAsPatrol(WeakSet<UserEntity>& selection, UserCommandIssueHelper* helper);

  /**
   * Converts one selected weak-set of user entities into live `UserUnit*` lanes and forwards to the explicit-unit
   * `ISSUE_Command` overload. Defined in CWldSession.cpp.
   */
  void
  ISSUE_Command(const WeakSet<UserEntity>& entities, const SSTICommandIssueData& commandIssueData, bool clearQueue);

  /**
   * Client/UI-side command-target keystone, the `ISSUE_Command` family's counterpart for redirecting a command already
   * in flight.
   */
  void ISSUE_SetCommandTarget(UserCommandIssueHelper* helper, const UserTarget& target);

  /** Builds one local "set-type" command-issue update event (command id `newCmdId`). */
  void ReissueCommandIssueEntryAsType(
    UserCommandIssueHelper& helper,
    CmdId newCmdId,
    EUnitCommandType newCommandType
  ) noexcept;

  /**
   * The click-and-drag command redirect keystone both `moho::UICommandDragger::DragMove` and `DragRelease`
   * (moho/ui/CommandDragger.h/.cpp) funnel into.
   */
  void ProcessCommandDrag(const moho::math::Vector3f& mouse, UICommandGraph& graph, CmdId cmdId, bool released);

  /**
   * Worker for `moho::UICommandDragger::OnCurrentDraggerReplaced` (UiRuntimeTypes.h/.cpp): looks the dragged command's
   * live helper up by id; if it has none.
   */
  void ReanchorCommandGraphDrawNode(UICommandGraph& graph, CmdId cmdId);

  /**
   * Bridge for the `cfunc_IssueDockCommandL` worker: resolves the world position seeded from one unit's last-queued
   * command-graph anchor history. Wraps the CWldSession.cpp-local `ResolveCommandIssueTargetPosition`.
   */
  [[nodiscard]] moho::math::Vector3f ResolveLastQueuedCommandAnchorPosition(const UserCommandIssueHelper* record);

  /**
   * Bridge for `moho::DrawAllUnitSkirts`: resolves the world position a pending command-issue helper is anchored at.
   */
  [[nodiscard]] moho::math::Vector3f ResolveCommandIssueHelperAnchorPosition(UserCommandIssueHelper& helper);

  /**
   * Evaluates build placement for one build-template stamp, snaps the preview
   * transform to the occupation result and returns the preview tint.
   */
  [[nodiscard]] std::uint32_t EvaluateBuildTemplatePlacementPreview(
    const moho::math::Vector3f& worldPosition,
    const RUnitBlueprint* buildBlueprint,
    CWldSession& session,
    VTransform& previewTransform
  );

  /**
   * Same evaluation for the single-blueprint drag, including the
   * `COMMOD_BuildAnchored` build-distance test.
   */
  [[nodiscard]] std::uint32_t EvaluateCommandModeBuildPlacementPreview(
    const CommandModeData& commandMode,
    const moho::math::Vector3f& worldPosition,
    CWldSession& session,
    VTransform& previewTransform
  );

  /**
   * Bridge for the `cfunc_IssueDockCommandL` worker: walks the whole session entity map in id order and appends every
   * live `UserUnit*` into `outUnits`. Wraps the CWldSession.cpp-local `CollectSessionUserUnits`.
   */
  void GetSessionUserUnits(CWldSession* session, fa::vector<UserUnit*>& outUnits);

  [[nodiscard]] EWldFrameAction WLD_GetFrameAction();

  void WLD_SetFrameAction(EWldFrameAction action);

  /**
   * Dispatches world-frame state transitions and per-state frame handlers.
   */
  [[nodiscard]] bool WLD_Frame(float deltaSeconds);

  /**
   * Console-command callback for `wld_ClientDebugDump`: when a sim driver is active (`sSimDriver`), asks it for its
   * client manager (`ISTIDriver` slot 3) and runs that manager's `Debug` dump (slot 25, tail call, no null test).
   */
  void CON_WLD_ClientDebugDump(const fa::vector<fa::string>& args);

  /**
   * Console-command callback that requests world-session exit when frame
   * dispatch is currently active.
   */
  void CON_WLD_RequestEndSession(const fa::vector<fa::string>& args);

  /**
   * Lazily initializes and returns the process-global world-teardown callback
   * vector used by session-loader teardown paths.
   */
  [[nodiscard]] WldTeardownCallbackVector* WLD_GetOnTeardownCallbacks();

  /**
   * Resolves the process-global teardown-callback vector and dispatches each registered callback against the active
   * world session. Called during the loading-to-playing handover in `WLD_DoInitializing`.
   */
  [[nodiscard]] std::int32_t WLD_DispatchOnTeardownCallbacksCoreFromGlobalList();

  /**
   * Appends one teardown-callback pointer to the process-global teardown
   * callback vector, growing vector storage when needed.
   */
  [[nodiscard]] WldTeardownCallbackVector* WLD_AddOnTeardownCallback(IWldTeardownCallback* callback);

  /**
   * Tears down world-session runtime ownership and returns frame action to
   * `Inactive`.
   */
  void WLD_Teardown();

  /**
   * Executes `dataInit.lua` plus scenario script into one environment table and returns `ScenarioInfo`.
   */
  [[nodiscard]] LuaPlus::LuaObject WLD_LoadScenarioInfo(const fa::string& scenarioFile, LuaPlus::LuaState* state);

  /**
   * Allocates one world-session object, constructs it from transferred
   * auto_ptr lanes, and updates the global active-session pointer.
   */
  [[nodiscard]] CWldSession* WLD_CreateSession(
    fa::auto_ptr<LuaPlus::LuaState>& state,
    fa::auto_ptr<RRuleGameRules>& gameRules,
    fa::auto_ptr<CWldMap>& wldMap,
    SWldSessionInfo& sessionInfo
  );

  /**
   * Returns the process-global active world-session pointer.
   */
  [[nodiscard]] CWldSession* WLD_GetSession();

  /**
   * Replaces pending world-session bootstrap info and schedules preload.
   */
  void WLD_BeginSession(fa::auto_ptr<SWldSessionInfo> sessionInfo);

  /**
   * Added in our engine implementation (`wld_EarlyCommandLineSession`): asks the session loader for the pending
   * session's map and mods - the request `WLD_DoPreload` makes, which then finds this one.
   */
  void WLD_StartPendingSessionLoad();

  /**
   * Returns current world sim-rate scale based on client-requested rate and
   * skew-rate adjustment limits.
   */
  [[nodiscard]] float WLD_GetSimRate();

  /**
   * Returns whether the active session context may issue local sim-rate
   * changes (`replay`, focused local army, or non-multiplayer).
   */
  [[nodiscard]] bool WLD_CanAdjustSimRate();

  /**
   * Added in our engine implementation (wld_FrameClock): true once, on the first call after the current session showed
   * its first tick.
   */
  [[nodiscard]] bool WLD_TakeFrameClockReset() noexcept;

  /**
   * Raises requested sim rate by one step (up to +50) for authorized local
   * session contexts.
   */
  void WLD_IncreaseSimRate();

  /**
   * Resets requested sim rate back to neutral (`0`) for authorized local
   * session contexts.
   */
  void WLD_ResetSimRate();

  /**
   * Lowers requested sim rate by one step (down to `-10`) for authorized
   * local session contexts.
   */
  void WLD_DecreaseSimRate();

  /**
   * Returns the process-global active sim-driver pointer.
   */
  [[nodiscard]] ISTIDriver* WLD_GetDriver();

  /**
   * Process-global selection cheat toggle. When set (with cheats enabled) unit
   * selection ignores focus-army ownership.
   */
  extern bool UI_SelectAnything;

  extern float UI_StrategicProjectileLOD; // 0x00F57B20
  // Gates the mass/hydro resource splats CUIWorldView::Render draws through
  // CWldSession::RenderResources. Ships enabled.
  extern bool UI_RenResources;             // 0x00F57A8E
  extern bool UI_RenProjectileIcons;       // 0x00F57A8F
  extern bool UI_RenProjectileGlow;        // 0x00F57B24
  extern bool UI_forceWeaponsToYellow;     // 0x00F57B25
  extern float UI_RenProjectileGlowMin;    // 0x00F57B28
  extern float UI_RenProjectileGlowMax;    // 0x00F57B2C
  extern float UI_RenProjectileGlowPeriod; // 0x00F57B30
  extern float UI_CurGlowTime;

  /**
   * FAF FA-Binary-Patches (section/TeamColorMode.cpp `Colors`, 0x012931E0): the
   * per-army team-colour palette the strategic icons use in team-colour mode,
   * filled by `TeamColorMode("ffrrggbb,ffrrggbb,...")` in army order.
   */
  inline constexpr std::size_t kTeamColorPaletteSize = 32;
  extern std::uint32_t teamcolors[kTeamColorPaletteSize];

  /**
   * Strategic-view LOD cutoff for the mass/hydrocarbon resource splats,
   * compared against the camera viewport matrix's row-1 depth of each deposit
   * centre by `CWldSession::RenderResources`. Bound to the console by
   * `func_UI_ResourceLODCutoff_ConVarDef`; ships at 75.
   */
  extern float UI_ResourceLODCutoff; // 0x00F57B08

  /**
   * Strategic-icon and unit-bar console variables, read by the strategic-icon
   * pass.
   *
   * Every address is the absolute operand of the instruction that reads the
   * variable; the reading instruction's address is in the matching definition
   * comment in CWldSession.cpp.
   */
  extern bool ui_RenderUnitBars;                  // 0x00F57B26
  extern bool ui_RenderIcons;                     // 0x00F57B27
  extern float ui_lifebarHeight;                  // 0x00F57B6C
  extern float ui_LifebarWidth;                   // 0x00F57B70
  extern float ui_LifebarLOD;                     // 0x00F57B74
  extern float ui_LifebarOffset;                  // 0x00F57B78
  extern bool ui_NisRenderIcons;                  // 0x00F57B7C
  extern bool ui_RenderCustomNames;               // 0x00F57B7D
  extern bool ui_RenderSelectionSetNames;         // 0x00F57B7E
  extern std::uint32_t ui_CustomNameColor;        // 0x00F57B80
  extern std::int32_t ui_CustomNameFontSize;      // 0x00F57B84
  extern std::uint32_t ui_SelectionSetNamesColor; // 0x00F57B88
  extern float ui_StrategicIconBlinkRate;         // 0x00F57B8C
  extern float ui_FuelEmptyBlinkRate;             // 0x00F57B90
  extern float ui_StrategicIconBlinkDuration;     // 0x00F57B94
  extern std::uint32_t ui_LifeBarGoodColor;       // 0x00F57B98
  extern std::uint32_t ui_LifeBarMedColor;        // 0x00F57B9C
  extern std::uint32_t ui_LifeBarBadColor;        // 0x00F57BA0
  extern float ui_LifeBarGoodCutoff;              // 0x00F57BA4
  extern float ui_LifeBarBadCutoff;               // 0x00F57BA8
  extern std::uint32_t ui_FuelBarColor;           // 0x00F57BAC
  extern std::uint32_t ui_FuelWarningColor;       // 0x00F57BB0
  extern std::uint32_t ui_ShieldBarColor;         // 0x00F57BB4
  extern std::uint32_t ui_ProgressBarColor;       // 0x00F57BB8
  extern fa::string ui_CustomNameFont;            // 0x00F5B300
  extern bool ui_ForceLifbarsOnEnemy;
  extern bool ui_AlwaysRenderStrategicIcons;

  /**
   * Debug toggle gating `UICommandGraph::DrawCommandGraphMesh`'s path-preview
   * pass. Lies in the same zero-filled `.data` tail as
   * `UI_SelectAnything`/`UI_CurGlowTime` with no file-backed initializer, so it
   * ships off.
   */
  extern bool ui_DrawPathPreview;

  /**
   * Switches `DrawPathPreview` between its two source paths: the RDP-simplified
   * world path sampled from the previewed army's runtime cell-position scratch
   * buffer (on) versus a straight two-point line from the cursor to the deepest
   * selected unit (off). A distinct global from `ui_DrawPathPreview` above -
   * same zero-filled `.data` tail, same ships-off default.
   */
  extern bool ui_PathPreview;

  /**
   * Command-waypoint drawing parameters, imported from
   * `/lua/ui/game/commandwaypoint.lua` by `UICommandGraph::LoadWaypointParams`
   * and read by the command-graph draw pass.
   */
  extern std::int32_t ui_CurveSegments;
  extern float ui_CurveSmoothness;
  extern float ui_PathSmoothness;
  extern float ui_MaxTextLOD;
  extern std::int32_t ui_CommandGraphMaxNodeUnits;
  extern float ui_MinWaypointSize;
  extern float ui_MaxWaypointSize;
  extern float ui_WaypointLineScale;

  /**
   * Not a distinct binary function - promotes the file-private `ResolveCommandIssueTargetPosition` for cross-TU callers
   * (the command-graph render pass in `CUIWorldView.cpp`).
   */
  [[nodiscard]] moho::math::Vector3f ResolveCommandGraphAnchorWorldPosition(UserCommandIssueHelper& helper) noexcept;

  /**
   * Defined in CUIWorldView.cpp (a free function, not a UICommandGraph member - it has two independent callers,
   * `UICommandGraph:: DrawCommandOrderline` and `moho::DrawPathPreview`). See that definition for the full doc comment.
   */
  void EmitHermiteRibbonSegments(
    CD3DPrimBatcher& batcher,
    const moho::math::Vector3f& p0,
    const moho::math::Vector3f& p1,
    const moho::math::Vector3f& t0,
    const moho::math::Vector3f& t1,
    float width,
    std::uint32_t color,
    float uStart,
    float aspectRatio
  );

  /**
   * Sole caller is `UICommandGraph::DrawCommandGraphMesh`, gated by `ui_DrawPathPreview`. Draws the active
   * move-command's path-preview ribbon overlay.
   */
  void DrawPathPreview(
    UICommandGraph& graph,
    const GeomCamera3& camera,
    CD3DPrimBatcher& batcher,
    std::int32_t tick,
    float tickFraction
  );

  /**
   * Callers are `moho::UICommandDragger:: DragMove`/`DragRelease` (UiRuntimeTypes.h/.cpp), which only ever see
   * `UICommandGraph` as an opaque pointer they forward through.
   */
  void ProcessCommandDrag(const moho::math::Vector3f& mouse, UICommandGraph& graph, CmdId cmdId, bool released);

  /**
   * Defined in CUIWorldView.cpp (a free function, not a UICommandGraph member). Sole caller is `DrawPathPreview` above.
   * See that definition for the full doc comment.
   */
  void SimplifyPathSpan(
    const fa::vector<moho::math::Vector3f>& points,
    std::int32_t first,
    std::int32_t last,
    fa::list<moho::math::Vector3f>& simplified,
    fa::list<moho::math::Vector3f>::iterator insertBefore,
    float tolerance
  );

  /**
   * Defined in CUIWorldView.cpp (a free function, not a UICommandGraph member). Sole caller is `DrawPathPreview` above.
   * See that definition for the full doc comment.
   */
  [[nodiscard]] UserUnit* PickPathPreviewSubject(WeakSet<UserEntity>& selection);

  /**
   * Not a distinct binary function - `UICommandGraph` is only a complete type in CWldSession.cpp (see
   * `ResolveCommandGraphAnchorWorldPosition` above).
   */
  [[nodiscard]] CmdId ResolveCommandGraphCursorHighlightIfPresent(
    UICommandGraph* graph,
    const GeomCamera3& camera,
    const moho::math::Vector2f& cursorScreenPos
  );

  /**
   * Returns the current active world-session pointer, or nullptr.
   */
  [[nodiscard]] CWldSession* WLD_GetActiveSession();
} // namespace moho
