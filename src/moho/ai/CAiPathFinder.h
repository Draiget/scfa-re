// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"

#include "platform/FieldOrder.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <utility>

#include "scfa/core/containers/Rect2.h"
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/List.h"
#include "moho/ai/IAiNavigator.h"
#include "moho/path/IPathTraveler.h"
#include "moho/sim/SFootprint.h"
#include "moho/unit/Broadcaster.h"

namespace moho
{
  class COGrid;
  class Sim;
  class Unit;

  using SRectList = fa::list<scfa::Rect2i>;

  SCFA_LAYOUT_ASSERT(sizeof(SRectList) == 0x0C, "SRectList size must be 0x0C");

  /**
   * Runtime path-grid cell payload used by land path callbacks.
   */
  struct HPathCell
  {
    /**
     * Saves this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<HPathCell>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<HPathCell>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    std::uint16_t x;
    std::uint16_t z;

    /**
     * Reflection descriptor cache for `moho::HPathCell` (the vector element
     * type). Populated lazily via `scfa::LookupRType(typeid(HPathCell))` by the
     * `RVectorType<HPathCell>` reflection lane (name/serialize helpers).
     */
    static scfa::RType* sType;
  };

  /**
   * One A* neighbour: a cell and the cost of stepping to it. Reflected as
   * `SPathNeighbor` -- `SPathNeighborTypeInfo` preregisters it for
   * `typeid(std::pair<HPathCell, float>)`, and RTTI has
   * `SPathNeighborSerializer` deriving
   * `SerSaveLoadHelper<std::pair<moho::HPathCell, float>>`.
   */
  using SPathNeighbor = std::pair<HPathCell, float>;

  /**
   * `SerSaveLoadHelper<SPathNeighbor>`'s load: the cell through its reflected
   * type, then the weight as a float.
   */
  void SerLoadMembers(scfa::ReadArchive* archive, SPathNeighbor& neighbor);

  /**
   * `SerSaveLoadHelper<SPathNeighbor>`'s save, in the same order.
   */
  void SerSaveMembers(scfa::WriteArchive* archive, const SPathNeighbor& neighbor);

  /**
   * `SPathNeighbor`'s serializer: the save/load helper for the pair, nothing
   * added.
   */
  struct SPathNeighborSerializer : scfa::SerSaveLoadHelper<SPathNeighbor>
  {};

  /**
   * Computes the octile-distance core term `max(|a|,|b|) + min(|a|,|b|) * 0.41421354f` used by AI pathfinder heuristic
   * lanes (`CAiPathFinder::GetHeuristicCost`).
   */
  [[nodiscard]] inline float ComputeOctileDistanceCore(
    const float a,
    const float b
  ) noexcept
  {
    float major = std::fabs(a);
    float minor = std::fabs(b);
    if (minor > major) {
      std::swap(major, minor);
    }

    return major + minor * 0.41421354f;
  }

  /**
   * request mode latch used by CAiPathFinder.
   */
  enum EAiPathSearchType : std::int32_t
  {
    AIPATHSEARCH_None = 0,
    AIPATHSEARCH_Initial = 1,
    AIPATHSEARCH_Repath = 2,
    AIPATHSEARCH_Leader = 3,
  };

  /**
   * complete-object layout size: 0x7C.
   */
  class CAiPathFinder : public IPathTraveler, public Broadcaster<const SNavPath&>
  {
  public:
    // Added in our engine implementation (sim_TypePools): its own dense pool; always deleted as a CAiPathFinder (no
    // virtual destructor)
    SCFA_TYPE_POOLED(
      CAiPathFinder
    )

    /**
     * Initializes pathfinder runtime state, broadcaster links, and search-history list sentinel.
     */
    CAiPathFinder();

    /**
     * Clears runtime search state and releases search-history list nodes/sentinel.
     */
    ~CAiPathFinder();

    /**
     * Binds owning unit/sim/army pathing sidecars and refreshes footprint + pathcap layer metadata.
     */
    void SetUnit(Unit* unit);

    /**
     * Replaces the active goal rectangle and recomputes border-probe gate flags.
     */
    void SetGoal(const SAiNavigatorGoal& goal);

    /**
     * Executes one direct probe step and updates goal/footprint in-bounds flags.
     */
    [[nodiscard]]
    bool RunDirectProbe();

    /**
     * Queues one path search request and updates short rolling search-rect history.
     */
    void QueueSearch();

    /**
     * Returns active footprint (alternate footprint while unit uses alternate footprint mode).
     */
    [[nodiscard]]
    const SFootprint* GetFootprint() const override;

    /**
     * Tests whether one candidate cell can be traversed for current search constraints.
     */
    [[nodiscard]]
    bool CanTraverseCell(const SOCellPos& cellPos) const override;

    /**
     * Applies playable-rect bounds checks for a candidate cell using active footprint radius.
     */
    [[nodiscard]]
    bool IsInBounds(const SOCellPos& fromCell, const SOCellPos& toCell, float* edgeCost) const override;

    /**
     * Returns weighted distance from a cell to the current outer goal rectangle.
     */
    [[nodiscard]]
    float GetHeuristicCost(const SOCellPos& cellPos) const override;

    /**
     * Returns the current anchor cell used by path search.
     */
    void GetAnchorCell(HPathCell* outCell) const override;

    /**
     * Checks whether a cell lies in the outer goal but outside the inner completion rect.
     */
    [[nodiscard]]
    bool IsGoalCandidateCell(const SOCellPos& cellPos) const override;

    /**
     * Accepts an incoming path payload and updates latest result cell + listener broadcast state.
     */
    void OnPathAccepted(const SNavPath& path) override;

    /**
     * Tests whether a rectangle candidate intersects current goal/search constraints.
     */
    [[nodiscard]]
    bool ShouldSearchRect(const scfa::Rect2i& rect) const override;

    /**
     * Clears path-result and queue flags after a cancelled search step.
     */
    void OnPathSearchCancelled() override;

    /**
     * Stores latest result cell from a rejected path payload and clears result-ready flag.
     */
    void OnPathRejected(const SNavPath& path) override;

    /**
     * Resolves pathcap mask for current search context.
     */
    [[nodiscard]]
    std::int32_t GetPathcap() const override;

    /**
     * Returns latest result cell payload.
     */
    void GetResultCell(HPathCell* outCell) const override;

    /// Added in our engine implementation (flow-field pathing): the goal, footprint and bounds this
    /// search's field depends on.
    [[nodiscard]] bool GetFlowFieldKey(SFlowFieldKey& outKey) const override;

    /// Added in our engine implementation (flow-field pathing): the footprint fit of `CanTraverseCell`,
    /// without other units.
    [[nodiscard]] bool CanTraverseCellStatic(const SOCellPos& cellPos) const override;

    /// Added in our engine implementation (flow-field pathing): the goal arm of
    /// `ShouldSearchRect` alone.
    [[nodiscard]] bool ShouldSearchGoalRect(const scfa::Rect2i& rect) const override;

    /**
     * Reads serialized CAiPathFinder state lanes from archive storage.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version);

    /**
     * Writes serialized CAiPathFinder state lanes to archive storage.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version);

    /**
     * Clears the recently-searched rect history (`mRecentSearchRects`, +0x68). Inlined into QueueSearch; called out of
     * line on `this+68h` by CAiPathNavigator::ResetPathState.
     */
    void ClearRectHistory();

    /**
     * Added in our engine implementation: the bodies of `IsInBounds`, `GetHeuristicCost`, `IsGoalCandidateCell` and
     * `ShouldSearchRect`, defined inline in CAiPathFinderSearch.h.
     */
    [[nodiscard]] inline bool SearchInBounds(const SOCellPos& toCell) const;

    /**
     * `SearchInBounds`' inputs read once: whether every cell passes, else the playable rect and the margin as the
     * test compares them. The path queue reads this once per expanded cell instead of once per edge.
     */
    struct SSearchBounds
    {
      bool admitsAll;
      float margin;
      float x0;
      float z0;
      float x1;
      float z1;

      [[nodiscard]] inline bool Admits(const SOCellPos& toCell) const;
    };
    [[nodiscard]] inline SSearchBounds SearchBounds() const;
    [[nodiscard]] inline float SearchHeuristic(const SOCellPos& cellPos) const;
    [[nodiscard]] inline bool SearchIsGoalCell(const SOCellPos& cellPos) const;
    [[nodiscard]] inline bool SearchWantsRect(const scfa::Rect2i& rect) const;

  private:
    void PushRectHistory(const scfa::Rect2i& rect);
    void UpdatePlayableRectGate();
    [[nodiscard]] inline bool RectHistoryIntersects(const scfa::Rect2i& rect) const;
    [[nodiscard]] inline static bool IsStrictRect(const scfa::Rect2i& rect);
    [[nodiscard]] inline static bool CellInRectInclusiveExclusive(const SOCellPos& cellPos, const scfa::Rect2i& rect);
    [[nodiscard]] inline static bool RectsOverlapStrict(const scfa::Rect2i& lhs, const scfa::Rect2i& rhs);
    [[nodiscard]] inline static bool RectInsideRect(const scfa::Rect2i& inner, const scfa::Rect2i& outer);
    [[nodiscard]] inline static scfa::Rect2i GoalOuterRect(const SAiNavigatorGoal& goal);
    [[nodiscard]] inline static scfa::Rect2i GoalInnerRect(const SAiNavigatorGoal& goal);
    [[nodiscard]] static HPathCell LastPathCell(const SNavPath& path);

  public:
    static scfa::RType* sType;

    SCFA_PACKED_PLACE(std::uint8_t mGoalBoundaryFits);     // +0x14
    SCFA_PACKED_PLACE(std::uint8_t mIsQueuedOnPathQueue);  // +0x15
    SCFA_PACKED_PLACE(std::uint8_t mUseGoalBoundaryProbe); // +0x16
    SCFA_PACKED_PLACE(std::uint8_t mPad17);                // +0x17
    SCFA_PACKED_PLACE(Unit* mUnit);                        // +0x18
    SCFA_PACKED_PLACE(const SFootprint* mFootprint);       // +0x1C
    SCFA_PACKED_PLACE(Sim* mSim);                          // +0x28
    SCFA_PACKED_PLACE(COGrid* mOGrid);                     // +0x30
    SCFA_PACKED_PLACE(HPathCell mAnchorCell);              // +0x34
    SCFA_PACKED_PLACE(HPathCell mResultCell);              // +0x38
    SCFA_PACKED_PLACE(SAiNavigatorGoal mGoal);             // +0x3C
    SCFA_PACKED_PLACE(EAiPathSearchType mSearchType);      // +0x60
    SCFA_PACKED_PLACE(std::uint8_t mHasOccupancyMask);     // +0x64
    SCFA_PACKED_PLACE(std::uint8_t mHasPathResult);        // +0x65
    SCFA_PACKED_PLACE(std::uint8_t mPad66);                // +0x66
    SCFA_PACKED_PLACE(std::uint8_t mPad67);                // +0x67
    SCFA_PACKED_PLACE(SRectList mRecentSearchRects);       // +0x68
    SCFA_PACKED_PLACE(std::uint8_t mUseWholeMap);          // +0x74
    SCFA_PACKED_PLACE(std::uint8_t mInsidePlayableRect);   // +0x75
    SCFA_PACKED_PLACE(std::uint8_t mPad76);                // +0x76
    SCFA_PACKED_PLACE(std::uint8_t mPad77);                // +0x77
    SCFA_PACKED_PLACE(std::uint32_t mMaxFootprintSpan);    // +0x78
    SCFA_RETAIL_PLACE(std::uint8_t mGoalBoundaryFits);     // +0x14
    SCFA_RETAIL_PLACE(std::uint8_t mIsQueuedOnPathQueue);  // +0x15
    SCFA_RETAIL_PLACE(std::uint8_t mUseGoalBoundaryProbe); // +0x16
    SCFA_RETAIL_PLACE(std::uint8_t mPad17);                // +0x17
    SCFA_RETAIL_PLACE(Unit* mUnit);                        // +0x18
    SCFA_RETAIL_PLACE(const SFootprint* mFootprint);       // +0x1C
    const SFootprint* mAltFootprint;    // +0x20
    std::int32_t mPathLayerSelector;    // +0x24 (RUnitBlueprintPhysics::MotionType)
    SCFA_RETAIL_PLACE(Sim* mSim);       // +0x28
    void* mPathQueueProxy;              // +0x2C (army path queue/pathfinder object)
    SCFA_RETAIL_PLACE(COGrid* mOGrid);  // +0x30
    SCFA_RETAIL_PLACE(HPathCell mAnchorCell);            // +0x34
    SCFA_RETAIL_PLACE(HPathCell mResultCell);            // +0x38
    SCFA_RETAIL_PLACE(SAiNavigatorGoal mGoal);           // +0x3C
    SCFA_RETAIL_PLACE(EAiPathSearchType mSearchType);    // +0x60
    SCFA_RETAIL_PLACE(std::uint8_t mHasOccupancyMask);   // +0x64
    SCFA_RETAIL_PLACE(std::uint8_t mHasPathResult);      // +0x65
    SCFA_RETAIL_PLACE(std::uint8_t mPad66);              // +0x66
    SCFA_RETAIL_PLACE(std::uint8_t mPad67);              // +0x67
    SCFA_RETAIL_PLACE(SRectList mRecentSearchRects);     // +0x68
    SCFA_RETAIL_PLACE(std::uint8_t mUseWholeMap);        // +0x74
    SCFA_RETAIL_PLACE(std::uint8_t mInsidePlayableRect); // +0x75
    SCFA_RETAIL_PLACE(std::uint8_t mPad76);              // +0x76
    SCFA_RETAIL_PLACE(std::uint8_t mPad77);              // +0x77
    SCFA_RETAIL_PLACE(std::uint32_t mMaxFootprintSpan);  // +0x78
  };

  SCFA_LAYOUT_ASSERT(sizeof(HPathCell) == 0x04, "HPathCell size must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(CAiPathFinder) == 0x7C, "CAiPathFinder size must be 0x7C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mGoalBoundaryFits) == 0x14,
    "CAiPathFinder::mGoalBoundaryFits offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mUnit) == 0x18, "CAiPathFinder::mUnit offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mFootprint) == 0x1C, "CAiPathFinder::mFootprint offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mAltFootprint) == 0x20,
    "CAiPathFinder::mAltFootprint offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mPathLayerSelector) == 0x24,
    "CAiPathFinder::mPathLayerSelector offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mSim) == 0x28, "CAiPathFinder::mSim offset must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mPathQueueProxy) == 0x2C,
    "CAiPathFinder::mPathQueueProxy offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mOGrid) == 0x30, "CAiPathFinder::mOGrid offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mAnchorCell) == 0x34, "CAiPathFinder::mAnchorCell offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mResultCell) == 0x38, "CAiPathFinder::mResultCell offset must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mGoal) == 0x3C, "CAiPathFinder::mGoal offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mSearchType) == 0x60, "CAiPathFinder::mSearchType offset must be 0x60");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mHasOccupancyMask) == 0x64,
    "CAiPathFinder::mHasOccupancyMask offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mHasPathResult) == 0x65,
    "CAiPathFinder::mHasPathResult offset must be 0x65"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mRecentSearchRects) == 0x68,
    "CAiPathFinder::mRecentSearchRects offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CAiPathFinder, mUseWholeMap) == 0x74, "CAiPathFinder::mUseWholeMap offset must be 0x74");
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mInsidePlayableRect) == 0x75,
    "CAiPathFinder::mInsidePlayableRect offset must be 0x75"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CAiPathFinder, mMaxFootprintSpan) == 0x78,
    "CAiPathFinder::mMaxFootprintSpan offset must be 0x78"
  );
} // namespace moho
