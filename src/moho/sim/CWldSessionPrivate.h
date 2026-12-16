// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

// Private to moho/sim: helpers the pieces of the former CWldSession.cpp share.

#include "moho/sim/WldSessionState.h"
#include "CWldSession.h"

#include "platform/shell/Shell.h"
#include "platform/shell/app.h"

#include "legacy/algorithms/Sort.h"
#include "legacy/containers/HashMap.h"
#include "legacy/math/X87Math.h"

#include <algorithm>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <limits>
#include <map>
#include <new>
#include <optional>
#include <span>
#include <stdexcept>
#include <string>
#include <typeinfo>

#include "scfa/core/containers/String.h"
#include "scfa/core/reflection/Reflection.h"
#include "scfa/core/utils/Logging.h"
#include "scfa/gal/RenderProfiler.h"
#include "moho/render/ProjectileIconRenderer.h"
#include "moho/render/StrategicIconClassifyShader.h"
#include "moho/render/StrategicIconRenderer.h"
#include "moho/audio/IUserSoundManager.h"
#include "moho/containers/BVIntSet.h"
#include "moho/containers/BVSet.h"
#include "moho/containers/SCoordsVec2.h"
#include "moho/entity/Entity.h"
#include "moho/entity/REntityBlueprintTypeInfo.h"
#include "moho/entity/UserEntity.h"
#include "moho/entity/EntityCategoryLookupResolver.h"
#include "moho/entity/EntityCategoryReflection.h"
#include "moho/animation/CAniPose.h"
#include "moho/mesh/Mesh.h"
#include "moho/lua/SCR_Color.h"
#include "moho/lua/SCR_String.h"
#include "moho/lua/SCR_ToLua.h"
#include "moho/misc/FileWaitHandleSet.h"
#include "moho/misc/ID3DDeviceResources.h"
#include "moho/misc/LaunchInfoBase.h"
#include "moho/misc/StartupHelpers.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/command/CommandManager.h"
#include "moho/command/SSTICommandConstantData.h"
#include "moho/command/SSTICommandIssueData.h"
#include "moho/net/CClientManagerImpl.h"
#include "moho/net/IClientManager.h"
#include "moho/net/IClientMgrUIInterface.h"
#include "moho/resource/RResId.h"
#include "moho/render/camera/CameraImpl.h"
#include "moho/render/camera/GeomCamera3.h"
#include "moho/render/camera/VTransform.h"
#include "moho/render/d3d/CD3DDevice.h"
#include "moho/render/d3d/CD3DPrimBatcher.h"
#include "moho/render/d3d/RD3DTextureResource.h"
#include "moho/render/d3d/ShaderVar.h"
#include "moho/resource/CSimResources.h"
#include "moho/resource/IResources.h"
#include "moho/resource/ResourceDeposit.h"
#include "moho/resource/blueprints/RMeshBlueprint.h"
#include "moho/resource/blueprints/RProjectileBlueprint.h"
#include "moho/script/CScriptEvent.h"
#include "scfa/core/streams/BinaryReader.h"
#include "moho/console/CConCommand.h"
#include "moho/console/CConFunc.h"
#include "moho/app/UserWorkerPool.h"
#include "lua/LuaTableIterator.h"
#include "moho/sim/CArmyLuaFunctionRegistrations.h"
#include "moho/sim/COGrid.h"
#include "moho/sim/EGenericIconTypeTypeInfo.h"
#include "moho/sim/FafGameVersion.h"
#include "moho/misc/StatItem.h"
#include "moho/misc/Stats.h"
#include "moho/net/LauncherLink.h"
#include "moho/sim/DesyncRecorder.h"
#include "moho/sim/SDesyncInfo.h"
#include "moho/misc/TimeBar.h"
#include "moho/particles/CWorldParticles.h"
#include "moho/render/RCamManager.h"
#include "moho/render/WRenViewport.h"
#include "moho/terrain/splat/CWldSplat.h"
#include "moho/render/d3d/CD3DFont.h"
#include "moho/render/textures/CD3DBatchTexture.h"
#include "moho/sim/RRuleGameRules.h"
#include "moho/sim/CFormation.h"
#include "moho/sim/CWldSessionLoaderImpl.h"
#include "moho/client/Localization.h"
#include "moho/misc/SessionStartup.h"
#include "moho/sim/ReplayTimeline.h"
#include "moho/sim/SimDriver.h"
#include "moho/sim/SimKeyframe.h"
#include "moho/sim/SFootprint.h"
#include "moho/sim/PauseListener.h"
#include "moho/sim/SOCellPos.h"
#include "moho/sim/SSelectionEvent.h"
#include "moho/ui/EMauiKeyCodeTypeInfo.h"
#include "moho/sim/SSTICommandSource.h"
#include "moho/sim/STIMap.h"
#include "moho/sim/ESTITargetTypeTypeInfo.h"
#include "moho/sim/UserArmy.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/ui/UiRuntimeTypes.h"
#include "moho/ui/CUIManager.h"
#include "moho/unit/core/EFireStateTypeInfo.h"
#include "moho/ai/CAiFormationInstance.h"
#include "moho/math/MathReflection.h"
#include "moho/unit/core/IUnit.h"
#include "moho/ui/IUIManager.h"
#include "moho/unit/core/Unit.h"
#include "moho/unit/core/UserUnit.h"
#include "moho/unit/core/UnitAttributes.h"
#include "moho/resource/blueprints/RUnitBlueprintCapabilityEnums.h"
#include "moho/command/CommandIssueHelper.h"
#include "moho/task/CTask.h"
#include "moho/task/CTaskThread.h"
#include "moho/task/ScrDiskWatcherTask.h"
#include "scfa/core/reflection/StaticInitPhase.h"
#include "scfa/core/diagnostics/CrashReport.h"
#include "moho/sim/Sim.h"
#if SCFA_SERVER_MODE
#include "remote/client/NetworkSimDriver.h"
#include "remote/client/RemoteSimDriver.h"
#include "remote/client/SessionSummary.h"
#endif

/**
 * One formation-placement ghost: the preview mesh `MeshRenderer` handed back
 * and the "UnitFormationPreview" material it was shaded with.
 *
 * No source line spells it out.
 */
struct SFormationPreviewGhost
{
  std::shared_ptr<moho::MeshInstance> mMesh;     // +0x00
  std::shared_ptr<moho::MeshMaterial> mMaterial; // +0x08
};
SCFA_LAYOUT_ASSERT(sizeof(SFormationPreviewGhost) == 0x10, "SFormationPreviewGhost size must be 0x10");
extern fa::vector<SFormationPreviewGhost> gFormationPreviews;
namespace moho
{
  /**
   * Added in our engine implementation (replay timeline): a new sim is on its way behind the session, which takes
   * no beats until then.
   */
  [[nodiscard]] bool WLD_IsReplaySimSwapping();

  extern std::uint64_t gUserSyncBeats;

  struct UICommandGraphNode
  {
    std::shared_ptr<ID3DTextureSheet> mOrderlineTexture{}; // +0x00
    float mOrderlineAspectRatio = 0.0f;            // +0x08
    float mOrderlineAnimRate = 0.0f;               // +0x0C
    std::uint32_t mOrderlineColor = 0;             // +0x10
    std::uint32_t mOrderlineSelectedColor = 0;     // +0x14
    std::uint32_t mOrderlineHighlightColor = 0;    // +0x18
    float mOrderlineGlow = 0.0f;                   // +0x1C
    float mOrderlineSelectedGlow = 0.0f;           // +0x20
    float mOrderlineHighlightGlow = 0.0f;          // +0x24
    std::uint32_t mWaypointColor = 0;              // +0x28
    std::uint32_t mWaypointSelectedColor = 0;      // +0x2C
    std::uint32_t mWaypointHighlightColor = 0;     // +0x30
    float mWaypointScale = 0.0f;                   // +0x34
    float mWaypointSelectedScale = 0.0f;           // +0x38
    float mWaypointHighlightScale = 0.0f;          // +0x3C
    float mArrowheadCapOffset = 0.0f;              // +0x40
    std::shared_ptr<CD3DBatchTexture> mWaypointTexture{};  // +0x44
    std::shared_ptr<CD3DBatchTexture> mArrowheadTexture{}; // +0x4C

    /**
     * Initializes one command-graph node style payload with default
     * orderline/waypoint scales and cleared texture shared pointers.
     */
    UICommandGraphNode();

    /**
     * Releases command-graph texture shared-control lanes in arrowhead,
     * waypoint, then orderline teardown order.
     */
    ~UICommandGraphNode();

    /**
     * Copies one command-graph style node payload, including shared-texture
     * control lanes for orderline/waypoint/arrowhead textures.
     */
    UICommandGraphNode* CopyFrom(const UICommandGraphNode& other);

    /**
     * Loads command-graph texture/style lanes from one Lua table entry, honoring `inherit_from` recursion before
     * overriding local orderline/waypoint/ arrowhead keys.
     */
    void LoadTextures(LuaPlus::LuaObject rootTable, const char* key, LuaPlus::LuaState* state);
  };

  SCFA_LAYOUT_ASSERT(sizeof(UICommandGraphNode) == 0x54, "UICommandGraphNode size must be 0x54");
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraphNode, mWaypointTexture) == 0x44,
    "UICommandGraphNode::mWaypointTexture offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraphNode, mArrowheadTexture) == 0x4C,
    "UICommandGraphNode::mArrowheadTexture offset must be 0x4C"
  );

  class UICommandGraph
  {
  public:
    friend class CWldSession;

    friend void DrawPathPreview(
      UICommandGraph& graph,
      const GeomCamera3& camera,
      CD3DPrimBatcher& batcher,
      std::int32_t tick,
      float tickFraction
    );

    /**
     * `func_ProcessCommandDrag` (`UICommandDragger::DragMove`/ `DragRelease`'s worker in UiRuntimeTypes.cpp) needs
     * `mSession` and `mMapAB0` plus the hash primitives below.
     */
    friend void
    ProcessCommandDrag(const moho::math::Vector3f& mouse, UICommandGraph& graph, CmdId cmdId, bool released);

    friend void ReanchorCommandGraphDrawNode(UICommandGraph& graph, CmdId cmdId);

    /**
     * Builds command-graph caches, map/index containers, debug font handle,
     * and synchronizes command-graph UI visibility in Lua.
     */
    explicit UICommandGraph(CWldSession* session);

    /// Added in our engine implementation (`ui_TransportPreOrders`): tag for the graph that draws
    /// transport pre-orders alone (`RenderPreOrdersAlone`). It loads the waypoint styles only: it
    /// builds no command nodes, no build ghosts, and never tells UI script that a command graph is
    /// shown.
    struct PreOrdersOnlyTag
    {};
    UICommandGraph(CWldSession* session, PreOrdersOnlyTag);

    ~UICommandGraph();

  public:
    using CommandGraphNode = UICommandGraphNode;

    struct CommandGraphEdge;

    /**
     * Payload of one command-graph hash node — the drawable record for a single
     * command. `mMapAB0` keys these by the issuing command, `mMapAB1` by the
     * head command of a queue, in which case `mPositionSum`/`mWeight` accumulate
     * across every unit sharing that queue so the graph can draw one node at
     * their centroid.
     *
     * This payload is *not* trivially destructible: it owns two heap-capable
     * dword lanes and one weak reference.
     */
    struct UICommandGraphDrawNode
    {
      CmdId mCommandId; // +0x00
      /// The command's issue helper; its chain holds every draw node for it.
      WeakPtr<UserCommandIssueHelper> mHelperLink; // +0x04
      moho::math::Vector3f mPositionSum;           // +0x0C
      float mWeight;                               // +0x18
      std::uint8_t mHasResolvedPosition;           // +0x1C
      std::uint8_t mIsChainBoundary;               // +0x1D
      std::uint8_t mIsVisible;                     // +0x1E
      /**
       * The node's drawable mesh, owned strongly. Normal shared_ptr copy,
       * assignment and destruction preserve that ownership, including
       * constructor failure while copying the edge lists.
       */
      std::shared_ptr<MeshInstance> mMeshInstance; // +0x20
      moho::math::Vector3f mOrientationHint;  // +0x28
      moho::math::Vector3f mPreviousCentroid; // +0x34
      /**
       * Render scale driven by how busy the node is: `RecomputeDrawNodeOrientation`
       * sets it to `sqrt(units on the busier edge lane)`, and the waypoint and
       * ETA-label passes multiply their style scale by it.
       */
      float mUnitCountScale; // +0x40
      /**
       * The game tick this order is estimated to finish on, propagated through
       * the edge graph by `ResolveDrawNodeCompletionTick`. `DisplayCommandNode`
       * subtracts the current tick from it to render "ETA: mm:ss".
       */
      std::uint32_t mCompletionTick; // +0x44
      /**
       * The two edge lists: `mLaneA` holds the edges arriving here, `mLaneB`
       * the edges leaving. Each holds one inline edge, with 8-byte alignment;
       * growth, copy and release go through the template (`push_back`, the
       * copy constructor, `ResetStorageToInline`).
       */
      scfa::fastvector_n<CommandGraphEdge*, 1> mLaneA; // +0x48
      scfa::fastvector_n<CommandGraphEdge*, 1> mLaneB; // +0x60

      /**
       * A fresh node: no command (`-1`), not linked to any helper, zero position
       * sum/weight/orientation/centroid/scale/ETA, no mesh, visible, both edge lanes empty on their inline storage.
       */
      UICommandGraphDrawNode();

      /**
       * Releases both dword lanes back to inline storage (freeing any spilled heap block), drops the weak owner
       * reference, and unlinks the node from its command's intrusive chain.
       */
      ~UICommandGraphDrawNode();
    };

    /**
     * `mCommandGraphTree`'s value: a texture-keyed bucket of orderline edges.
     * The tree is a real msvc8-shaped red-black tree (`mColorOrAllocated` /
     * `mIsSentinel` at the offsets a real `_Tree` node uses) whose nodes carry
     * this pair by value at +0x0C.
     */
    struct CommandGraphTreeBucket
    {
      /// An `ID3DTextureSheet`, not a `CD3DBatchTexture`. `orderline_texture`
      /// is loaded through `ID3DDeviceResources::GetTexture`, which hands back
      /// an `RD3DTextureResource` -- and that derives from `ID3DTextureSheet`.
      std::shared_ptr<ID3DTextureSheet> mTexture;     // +0x00
      fa::vector<CommandGraphEdge*> mEdges;           // +0x08
    };
    SCFA_LAYOUT_ASSERT(sizeof(CommandGraphTreeBucket) == 0x18, "CommandGraphTreeBucket size must be 0x18");

    /**
     * One `mCommandGraphTree` node. The bucket used to sit in a 0x18-byte raw
     * payload array and was reinterpreted in place, which only fits on x86. Nodes
     * are still bought raw (`operator new` + `InitCommandGraphTreeBucketValue` for
     * the bucket) and released raw.
     */
    struct CommandGraphTreeNode
    {
      CommandGraphTreeNode* mLeft;    // +0x00
      CommandGraphTreeNode* mParent;  // +0x04
      CommandGraphTreeNode* mRight;   // +0x08
      CommandGraphTreeBucket mBucket; // +0x0C
      std::uint8_t mColorOrAllocated; // +0x24
      std::uint8_t mIsSentinel;       // +0x25
      std::uint8_t pad_26[2];
    };
    SCFA_LAYOUT_ASSERT(
      offsetof(CommandGraphTreeNode, mBucket) == 0x0C,
      "CommandGraphTreeNode::mBucket offset must be 0x0C"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CommandGraphTreeNode, mColorOrAllocated) == 0x24,
      "CommandGraphTreeNode::mColorOrAllocated offset must be 0x24"
    );

    struct CommandGraphTree
    {
      void* mAllocProxy;           // +0x00
      CommandGraphTreeNode* mHead; // +0x04
      std::uint32_t mSize;         // +0x08
    };

    /**
     * One drawn segment of a queued-order "orderline" - the ribbon connecting
     * two command-graph draw nodes. `mCommandGraphTree` buckets these by
     * texture: each tree node's `mBucket` holds a
     * `{boost::shared_ptr<ID3DTextureSheet>, fa::vector<CommandGraphEdge*>}`
     * pair, and the render pass walks the bucket's vector once per texture.
     *
     * In the original EdgeMap list node, the two pointer keys occupy +8/+12
     * and this payload begins at +16, giving it a proven x86 size of 0x1C.
     */
    struct CommandGraphEdge
    {
      std::uint32_t mTouchCount{};
      float mBaseWidth{};
      UICommandGraphDrawNode* mFromNode{}; // +0x08
      UICommandGraphDrawNode* mToNode{};   // +0x0C
      /**
       * Per-lane bundle-spacing index, `mLaneADistribution` while walking
       * `mToNode->mLaneA` (this edge seen from its "to" endpoint).
       */
      float mLaneBDistribution{};
      float mLaneADistribution{};
      /**
       * When set - i.e. this forces the "highlighted" style, it does not carry
       * a per-edge custom color (an earlier read of this struct assumed
       * `+0x1C`/`+0x28` held a per-edge override color/alpha, so that guess has
       * been dropped).
       */
      bool mForceHighlightStyle{};        // +0x18
      std::uint8_t mUnknown19_1B[0x03]{};
    };

    SCFA_LAYOUT_ASSERT(sizeof(CommandGraphEdge) == 0x1C, "CommandGraphEdge size must be 0x1C");
    SCFA_LAYOUT_ASSERT(
      offsetof(CommandGraphEdge, mBaseWidth) == 0x04,
      "CommandGraphEdge::mBaseWidth offset must be 0x04"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CommandGraphEdge, mFromNode) == 0x08,
      "CommandGraphEdge::mFromNode offset must be 0x08"
    );
    SCFA_LAYOUT_ASSERT(offsetof(CommandGraphEdge, mToNode) == 0x0C, "CommandGraphEdge::mToNode offset must be 0x0C");
    SCFA_LAYOUT_ASSERT(
      offsetof(CommandGraphEdge, mLaneBDistribution) == 0x10,
      "CommandGraphEdge::mLaneBDistribution offset must be 0x10"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CommandGraphEdge, mLaneADistribution) == 0x14,
      "CommandGraphEdge::mLaneADistribution offset must be 0x14"
    );
    SCFA_LAYOUT_ASSERT(
      offsetof(CommandGraphEdge, mForceHighlightStyle) == 0x18,
      "CommandGraphEdge::mForceHighlightStyle offset must be 0x18"
    );

    using DrawNodeMap = fa::hash_map<UserCommandIssueHelper*, UICommandGraphDrawNode>;
    using DrawNodePair = std::pair<UICommandGraphDrawNode*, UICommandGraphDrawNode*>;

    // The original pair hash combines both pointer words before the VC8
    // Park-Miller step. Ordering always compares the complete pointers.
    struct EdgeKeyHashCompare
    {
      static constexpr std::size_t bucket_size = 4;
      static constexpr std::size_t min_buckets = 8;
      static std::size_t operator()(const DrawNodePair& key) noexcept;
      static bool operator()(const DrawNodePair& lhs, const DrawNodePair& rhs) noexcept;
    };

    using EdgeMap = fa::hash_map<DrawNodePair, CommandGraphEdge, EdgeKeyHashCompare>;
    using WidthMap = fa::hash_map<std::uint32_t, float>;

    SCFA_LAYOUT_ASSERT(sizeof(CountedPtr<CD3DFont>) == 0x04, "Debug font handle size must be 0x04");
    SCFA_LAYOUT_ASSERT(sizeof(DrawNodeMap) == 0x28, "DrawNodeMap size must be 0x28");
    SCFA_LAYOUT_ASSERT(sizeof(DrawNodeMap::value_type) == 0x80, "DrawNodeMap value size must be 0x80");
    SCFA_LAYOUT_ASSERT(offsetof(DrawNodeMap::value_type, second) == 0x08, "DrawNodeMap payload offset must be 0x08");
    SCFA_LAYOUT_ASSERT(sizeof(DrawNodePair) == 0x08, "DrawNodePair size must be 0x08");
    SCFA_LAYOUT_ASSERT(sizeof(EdgeKeyHashCompare) == 0x01, "EdgeKeyHashCompare size must be 0x01");
    SCFA_LAYOUT_ASSERT(sizeof(EdgeMap) == 0x28, "EdgeMap size must be 0x28");
    SCFA_LAYOUT_ASSERT(sizeof(EdgeMap::value_type) == 0x24, "EdgeMap value size must be 0x24");
    SCFA_LAYOUT_ASSERT(offsetof(EdgeMap::value_type, second) == 0x08, "EdgeMap payload offset must be 0x08");
    SCFA_LAYOUT_ASSERT(sizeof(WidthMap) == 0x28, "WidthMap size must be 0x28");
    SCFA_LAYOUT_ASSERT(sizeof(WidthMap::value_type) == 0x08, "WidthMap value size must be 0x08");

    /**
     * Declared here rather than beside the other friends above because it names
     * `UICommandGraphDrawNode`, which is only complete from this point on.
     */
    friend std::int32_t EstimateDrawNodeWorkTicks(UICommandGraph& graph, UICommandGraphDrawNode& drawNode);

    /**
     * `LinkCommandGraphEdge` needs `mMapC`/`mMapD`/`mNodes` and the private find-or-insert primitives built on them.
     */
    friend void LinkCommandGraphEdge(
      UICommandGraphDrawNode& toNode,
      UICommandGraphDrawNode& fromNode,
      UICommandGraph& graph,
      bool forceHighlight
    );

    /**
     * `AddCommandQueueToCommandGraph` needs `mMapAB0`/`mMapAB1`/ `mSession` and the pointer-keyed draw maps - declared
     * here for the same reason `LinkCommandGraphEdge` is.
     */
    friend void AddCommandQueueToCommandGraph(UserEntity& entity, UICommandGraph& graph, UserCommandQueue* queue);

    /**
     * Tri-state highlight the render pass picks a waypoint/orderline style
     * color and scale from - see `ResolveDrawNodeHighlightState`.
     */
    enum class ECommandNodeHighlightState : std::int32_t
    {
      Normal = 0,
      Highlighted = 1,
      Selected = 2,
    };

    /**
     * The "selected" test `ResolveDrawNodeHighlightState` ends on: resolves the draw node's owning command-issue
     * helper, asks that helper for the entity set the command is aimed at.
     */
    [[nodiscard]] bool DrawNodeSharesLiveEntityWithSelection(const UICommandGraphDrawNode& drawNode) const;

    /**
     * `WeakSet<UserEntity>::HasCommonLiveEntityWith` Picks the style state a command-graph draw node renders with this
     * frame: `Highlighted` when the cursor is hovering a unit the node's command affects.
     */
    [[nodiscard]] ECommandNodeHighlightState
    ResolveDrawNodeHighlightState(const UICommandGraphDrawNode& drawNode) const;

  private:
    static CommandGraphTreeNode* AllocateTreeSentinelNode();

    static void InitTree(CommandGraphTree& tree);

    /**
     * Frees one command-graph tree bucket's edge-pointer vector storage (if spilled off the vector's inline/proxy state
     * to a heap buffer) and releases its owned batch-texture control block.
     */
    static void ReleaseCommandGraphTreeBucket(CommandGraphTreeBucket& bucket) noexcept;

    /**
     * Not a distinct binary function. A second binary copy (`PrepareForRebuild`, see below) inlines the identical walk
     * for its rebuild-reset path - both are now against this one shared helper.
     */
    static void DestroyCommandGraphTreeSubtree(CommandGraphTreeNode* sentinelHead, CommandGraphTreeNode* node);

    /** Destroys one command-graph runtime tree (nodes + head sentinel) and clears head/size lanes. */
    static void DestroyTree(CommandGraphTree& tree);

    /**
     * Constructs one `CommandGraphTreeBucket` in place: retains a new strong reference on `texture`'s shared control
     * block (matching `boost::shared_ptr`'s copy constructor) and default-constructs the edge vector.
     */
    static CommandGraphTreeBucket* InitCommandGraphTreeBucketValue(
      CommandGraphTreeBucket* destination,
      const std::shared_ptr<ID3DTextureSheet>& texture
    );

    /**
     * Standard red-black left rotation, transcribed against `CommandGraphTreeNode`'s own field names - same shape as
     * `legacy/containers/RbTree.h`'s `rotate_left` (already cited there for this exact tree instantiation).
     */
    static void PivotCommandGraphTreeLeft(CommandGraphTree& tree, CommandGraphTreeNode* n) noexcept;

    /**
     * Mirror of `PivotCommandGraphTreeLeft` - same shape as `legacy/containers/RbTree.h`'s `rotate_right` (already
     * cited there for this exact tree instantiation).
     */
    static void PivotCommandGraphTreeRight(CommandGraphTree& tree, CommandGraphTreeNode* n) noexcept;

    /**
     * Allocates one fresh tree node, retains `texture` into its bucket payload, links it under `where`/`addLeft`, then
     * repairs the red-red violation.
     */
    static CommandGraphTreeNode* AttachCommandGraphNodeAt(
      CommandGraphTree& tree,
      bool addLeft,
      CommandGraphTreeNode* where,
      const std::shared_ptr<ID3DTextureSheet>& texture
    );

    /**
     * Plain unique insert: descends comparing the owner-based key (the texture's control-block pointer), confirms
     * uniqueness against the in-order predecessor when the descent bottomed out on a left branch.
     */
    static CommandGraphTreeNode*
    AttachCommandGraphNodeUnique(CommandGraphTree& tree, const std::shared_ptr<ID3DTextureSheet>& texture);

    /**
     * Hinted unique insert: the empty-tree fast path, `hint == leftmost()` check, `hint == end()` check against
     * `rightmost()`, then the decrement/increment straddle checks.
     */
    static CommandGraphTreeNode* AttachCommandGraphNodeHinted(
      CommandGraphTree& tree,
      CommandGraphTreeNode* hint,
      const std::shared_ptr<ID3DTextureSheet>& texture
    );

    /**
     * `mCommandGraphTree[texture]` (VC8 `map::operator[]`): descends comparing the owner-based key (the texture's
     * control-block pointer, `pi`) against each candidate bucket's own `pi` lane.
     */
    static fa::vector<CommandGraphEdge*>&
    FindOrInsertCommandGraphBucket(CommandGraphTree& tree, const std::shared_ptr<ID3DTextureSheet>& texture);

    static void OnCommandGraphShow(LuaPlus::LuaState* state, bool visible);

    void LoadPathParams();

    static void LoadWaypointParams();

    /**
     * The command graph's once-per-frame build pass. When the graph is dirty it rebuilds every queued-order node and
     * edge from the live command queues and recomputes each node's orderline orientation.
     */
    void CreateMeshes();

    /**
     * Rebuilds the whole command-graph node/edge set from scratch. Resets the per-frame containers, collects every
     * mesh-bearing entity in the session's spatial database.
     */
    void RebuildCommandQueueNodes();

    /**
     * Clears everything a rebuild pass regenerates: the edge hash table and its buckets, the texture-keyed orderline
     * tree, and both draw-node tables' edge lanes.
     */
    void PrepareForRebuild();

    /**
     * Recomputes the orderline orientation hint of every draw node, queue-head
     * table first and per-command table second.
     */
    void RecomputeAllDrawNodeOrientations();

    /**
     * Derives one draw node's orderline tangent from the edges on both of its lanes: each edge contributes the unit
     * vector towards its far endpoint's centroid.
     */
    static void RecomputeDrawNodeOrientation(UICommandGraphDrawNode& drawNode);

    /**
     * Resolves the game tick one queued order is estimated to complete on, by depth-first walking the edges it depends
     * on.
     */
    void ResolveDrawNodeCompletionTick(UICommandGraphDrawNode& drawNode);

    /**
     * Gives a pending mobile-build order its translucent green placement mesh - the ghost of the unit that order will
     * produce, stanced at the order's position.
     */
    static void CreateBuildPreviewMesh(UICommandGraphDrawNode& drawNode, UICommandGraph& graph);

    void MarkDirty() noexcept
    {
      mNeedsRebuild = 1u;
    }

    /**
     * Draws one command node's waypoint marker quad: a flat square centered on the node's averaged position, sized to a
     * roughly-constant apparent screen size via the camera's viewport perspective-width row.
     */
    void
    DrawWaypointMarker(const GeomCamera3& camera, CD3DPrimBatcher& batcher, UICommandGraphDrawNode& drawNode) const;

    /**
     * Poses the node's owned mesh instance at its resolved (or history- resolved fallback) anchor and, when that anchor
     * came from a real unit blueprint, draws the unit's footprint skirt there too.
     */
    void DrawPositionNodeMesh(UICommandGraphDrawNode& drawNode, CD3DPrimBatcher& batcher) const;

    /**
     * Draws the "ETA: mm:ss" text label above one command-graph draw node.
     */
    void DisplayCommandNode(
      const GeomCamera3& camera,
      const UICommandGraphDrawNode& drawNode,
      CD3DPrimBatcher& batcher
    ) const;

    /**
     * Draws one command-graph "orderline" ribbon segment between two draw
     * nodes' averaged positions.
     */
    void DrawCommandOrderline(
      const GeomCamera3& camera,
      CD3DPrimBatcher& batcher,
      std::int32_t tick,
      float tickFraction,
      const CommandGraphEdge& edge,
      bool isGlow
    ) const;

  public:
    /**
     * The per-frame command-graph render pass: draws every queued-order orderline (opaque then glow, grouped by
     * texture), every waypoint marker, positions each node's anchored mesh/skirt, the path-preview overlay.
     */
    void
    DrawCommandGraphMesh(const GeomCamera3& camera, CD3DPrimBatcher& batcher, std::int32_t tick, float tickFraction);
    void DrawPreOrderLines(
      const GeomCamera3& camera,
      CD3DPrimBatcher& batcher,
      std::int32_t tick,
      float tickFraction,
      bool isGlow
    );
    void DrawPreOrderWaypointMarkers(const GeomCamera3& camera, CD3DPrimBatcher& batcher) const;
    void UpdatePreOrderBuildMeshes();
    void
    DrawPreOrderGraphOnly(const GeomCamera3& camera, CD3DPrimBatcher& batcher, std::int32_t tick, float tickFraction);
    void DrawPreOrderSkirts(const GeomCamera3& camera, CD3DPrimBatcher& batcher);
    static void ClearPreOrderGhostMeshes();

    /**
     * Added in our engine implementation (`ui_TransportPreOrders`): with Shift up, the world view draws pending
     * transport pre-orders through a graph of their own that the session doesn't hold, so the session's command graph.
     */
    static void RenderPreOrdersAlone(
      CWldSession& session,
      const GeomCamera3& camera,
      CD3DPrimBatcher& batcher,
      std::int32_t tick,
      float tickFraction
    );
    static void ReleasePreOrderGraph();

    /**
     * Per-frame cursor/waypoint hit test for the command graph: walks every draw node in `mMapAB0`'s hash list,
     * frustum-culls its averaged anchor (`mPositionSum / mWeight`) against the camera's view solid.
     */
    [[nodiscard]] CmdId
    ResolveCursorHighlightCommandId(const GeomCamera3& camera, const moho::math::Vector2f& cursorScreenPos) const;

    /**
     * Added in our engine implementation (`ui_QueueReorder`): the order node a dragged order is dropped on - the
     * nearest node within the same pick tolerance `ResolveCursorHighlightCommandId` uses.
     */
    [[nodiscard]] CmdId ResolveDropTargetCommandId(
      const GeomCamera3& camera,
      const moho::math::Vector2f& cursorScreenPos,
      CmdId draggedCommandId
    ) const;

  private:
    /// Added in our engine implementation (`ui_QueueReorder`): the per-node pick test
    /// both picks above share.
    [[nodiscard]] static bool HitTestOrderNode(
      const GeomCamera3& camera,
      const UICommandGraphDrawNode& drawNode,
      const moho::math::Vector2f& cursorScreenPos,
      float& outScaledDistance
    );

    std::uint8_t mNeedsRebuild; // +0x0000
    /// Added in our engine implementation (`ui_TransportPreOrders`).
    std::uint8_t mPreOrdersOnly; // +0x0001
    std::uint8_t pad_0002[2];
    CommandGraphNode mNodes[40];        // +0x0004
    CWldSession* mSession;              // +0x0D24
    void* mSessionRes1;                 // +0x0D28
    CountedPtr<CD3DFont> mDebugFont;    // +0x0D2C
    DrawNodeMap mMapAB0;                // +0x0D30
    DrawNodeMap mMapAB1;                // +0x0D58
    EdgeMap mMapC;                      // +0x0D80
    WidthMap mMapD;                     // +0x0DA8
    CommandGraphTree mCommandGraphTree; // +0x0DD0
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(UICommandGraph::CommandGraphNode) == 0x54,
    "UICommandGraph::CommandGraphNode size must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(UICommandGraph::UICommandGraphDrawNode::mLaneA) == 0x18,
    "UICommandGraph::UICommandGraphDrawNode::mLaneA size must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(UICommandGraph::UICommandGraphDrawNode) == 0x78,
    "UICommandGraph::UICommandGraphDrawNode size must be 0x78"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mHelperLink) == 0x04,
    "UICommandGraphDrawNode::mHelperLink offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mPositionSum) == 0x0C,
    "UICommandGraphDrawNode::mPositionSum offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mWeight) == 0x18,
    "UICommandGraphDrawNode::mWeight offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mMeshInstance) == 0x20,
    "UICommandGraphDrawNode::mMeshInstance offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mOrientationHint) == 0x28,
    "UICommandGraphDrawNode::mOrientationHint offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mPreviousCentroid) == 0x34,
    "UICommandGraphDrawNode::mPreviousCentroid offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mLaneA) == 0x48,
    "UICommandGraphDrawNode::mLaneA offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UICommandGraph::UICommandGraphDrawNode, mLaneB) == 0x60,
    "UICommandGraphDrawNode::mLaneB offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(UICommandGraph::CommandGraphTreeNode) == 0x28,
    "UICommandGraph::CommandGraphTreeNode size must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(UICommandGraph::CommandGraphTree) == 0x0C,
    "UICommandGraph::CommandGraphTree size must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(UICommandGraph) == 0xDDC, "UICommandGraph size must be 0xDDC");
  extern std::unique_ptr<ISTIDriver> sSimDriver;

  /**
   * Build time in game ticks for one order: asks `/lua/game.lua`'s `GetConstructEconomyModel` for each assisting
   * engineer/factory's build rate, sums their reciprocals.
   */
  [[nodiscard]] std::int32_t
  EstimateDrawNodeWorkTicks(UICommandGraph& graph, UICommandGraph::UICommandGraphDrawNode& drawNode);

  /**
   * Defined in Sim.cpp; declared here rather than pulling in Sim.h for one
   * symbol.
   */
  [[nodiscard]] EUnitCommandType UnitCommandCapToCommandType(ERuleBPUnitCommandCaps commandCap);
  namespace
  {

    // GetHoveredUserEntity is now CWldSession::GetHoveredUserEntity, a public
    // member (declared near GetCursorInfo() in the header) - promoted so the
    // command-graph render pass in CUIWorldView.cpp can call it too.

    // ResolveIUnitBridge was a duplicate of UserUnit.h's GetIUnitBridge -
    // callers below now use that instead.

    [[nodiscard]] bool ContainsUnitPtr(
      const fa::vector<UserUnit*>& units,
      const UserUnit* const unit
    )
    {
      return std::find(units.begin(), units.end(), unit) != units.end();
    }

    void AppendUnitUnique(
      fa::vector<UserUnit*>& units,
      UserUnit* const unit
    )
    {
      if (unit == nullptr || ContainsUnitPtr(units, unit)) {
        return;
      }
      units.push_back(unit);
    }

    // `UserTarget` (UserTarget.h) is what the three padded "anchor" views that
    // used to live here described: `{kind, weak entity link, position}` at
    // +0x00/+0x04/+0x0C is `UserTarget` member for member, the "history" was
    // the whole `UserCommandIssueHelper` (its local event queue at +0xB8, the
    // replicated entity ids at +0x40 and target at +0x5C), and a "history
    // entry" was one `UserCommandIssueLocalEvent`.

    /**
     * Converts one replicated command target (`SSTITarget`: kind, entity id, ground position) into the UI-side
     * `UserTarget`.
     */
    [[nodiscard]] UserTarget MakeUserTargetFromSSTITarget(
      const SSTITarget& source
    )
    {
      UserTarget target{};
      target.targetType = static_cast<UserTargetType>(source.mType);

      if (target.targetType == UserTargetType::Entity) {
        UserEntity* entity = nullptr;
        if (CWldSession* const activeSession = moho::WLD_GetActiveSession(); activeSession != nullptr) {
          entity = activeSession->LookupEntityId(static_cast<moho::EntId>(source.mEnt));
        }
        target.targetEntity.ResetFromObject(entity);
      } else if (target.targetType == UserTargetType::Position) {
        target.position = source.mPos;
      }

      return target;
    }

    /**
     * The helper's current target: the newest unconfirmed `SetTarget` edit in `mLocalQueue`, walked from the back
     * (block size 1, so the map slot is `off + i`, less `_Mapsize` once it wraps).
     */
    [[nodiscard]] UserTarget ResolveCommandIssueTarget(
      const UserCommandIssueHelper& helper
    )
    {
      for (std::size_t index = helper.mLocalQueue.size(); index != 0u; --index) {
        const UserCommandIssueLocalEvent& event = helper.mLocalQueue[index - 1u];
        if (event.mType == ECommandIssueEvent::SetTarget) {
          return event.mTarget;
        }
      }

      return MakeUserTargetFromSSTITarget(helper.mVariableData.mTarget1);
    }

    /**
     * Misclassified `external_dependency` by an earlier automated pass (not external runtime state). The live entity
     * the helper's current target names, or null for a ground target or an entity that has gone away.
     */
    [[maybe_unused]] [[nodiscard]] UserEntity* ResolveCommandTargetEntity(
      const UserCommandIssueHelper& helper
    )
    {
      const UserTarget target = ResolveCommandIssueTarget(helper);
      return target.targetType == UserTargetType::Entity ? target.targetEntity.GetObjectPtr() : nullptr;
    }
    /**
     * The world position of the helper's current target (`ResolveCommandIssueTarget`, then
     * `ResolvePositionFromTarget`): the named entity's position, the ground position, or the invalid vector.
     */
    [[maybe_unused]] [[nodiscard]] moho::math::Vector3f* ResolveCommandIssueTargetPosition(
      moho::math::Vector3f* const outPosition,
      const UserCommandIssueHelper& helper
    )
    {
      if (outPosition == nullptr) {
        return nullptr;
      }

      *outPosition = ResolvePositionFromTarget(ResolveCommandIssueTarget(helper));
      return outPosition;
    }

    [[maybe_unused]] void CollectSessionUserUnits(
      CWldSession* const session,
      fa::vector<UserUnit*>& outUnits
    )
    {
      outUnits.clear();
      if (session == nullptr) {
        return;
      }

      for (const auto& [entityId, entity] : session->mEntities) {
        if (entity == nullptr) {
          continue;
        }

        UserUnit* const unit = entity->IsUserUnit();
        if (unit == nullptr) {
          continue;
        }

        AppendUnitUnique(outUnits, unit);
      }
    }

    /**
     * Looks one live command-issue helper up by id, returning null when the
     * manager's map has no entry (the walk lands on the sentinel head).
     */
    [[maybe_unused]] [[nodiscard]] UserCommandIssueHelper* FindCommandIssueHelper(
      CommandManager& manager,
      const CmdId commandId
    )
    {
      const auto found = manager.mCommands.find(commandId);
      return found == manager.mCommands.end() ? nullptr : found->second;
    }
  } // namespace

} // namespace moho

namespace moho
{
  extern bool gSessionShowedTick;
  extern bool gFrameClockResetPending;
  extern bool gReadyAfterFirstFrame;
} // namespace moho
