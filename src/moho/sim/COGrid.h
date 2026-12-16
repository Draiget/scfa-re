// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

#include "scfa/core/containers/FastVector.h"
#include "scfa/core/containers/BitArray2D.h"
#include "scfa/core/containers/Rect2.h"
#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/collision/CColPrimitiveBase.h"
#include "moho/sim/CollisionShape.h"
#include "moho/sim/SFootprint.h"
#include "platform/PlatformDefines.h"
#include "moho/math/Sphere3.h"
#include "moho/math/Vector3.h"
#include "moho/math/AxisAlignedBox3.h"

namespace moho
{
  class Entity;
  class Unit;
  struct SOCellPos;
  class Sim;

  enum EEntityType : std::uint32_t
  {
    ENTITYTYPE_Unit = 0x0100,
    ENTITYTYPE_Prop = 0x0200,
    // `Projectile::Projectile` passes 0x400 to the Entity ctor and
    // `CAiAttackerImpl::TrackToTarget` gathers projectiles with 0x400; the
    // script-created `Entity(LuaObject, ...)` ctor registers 0x800.
    ENTITYTYPE_Projectile = 0x0400,
    ENTITYTYPE_Entity = 0x0800,
  };

  struct EntityLineCollision
  {
    Entity* entity;              // +0x00
    moho::math::Vector3f direction; // +0x04
    moho::math::Vector3f position;  // +0x10
    float distanceFromLineStart; // +0x1C
  };
  SCFA_LAYOUT_ASSERT(sizeof(EntityLineCollision) == 0x20, "EntityLineCollision size must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(EntityLineCollision, entity) == 0x00, "EntityLineCollision::entity offset must be 0x00");
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityLineCollision, direction) == 0x04,
    "EntityLineCollision::direction offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityLineCollision, position) == 0x10,
    "EntityLineCollision::position offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityLineCollision, distanceFromLineStart) == 0x1C,
    "EntityLineCollision::distanceFromLineStart offset must be 0x1C"
  );

  /**
   * The 4x4-cell collision bucket grid every entity's `CollisionShape<Entity>`
   * links into.
   */
  /// Added in our engine implementation (`sim_ParallelTargetGather`): counts what could change which units a gather
  /// finds: a unit entering or leaving a grid cell, and an entity's position advancing. Sim thread only.
  extern std::uint64_t gUnitPlacesVersion;

  /// Added in our engine implementation (64-bit builds): a target search skips grid cells whose units all belong
  /// to its army's allies.
  extern bool sim_TargetSkipAllyCells;
  /// With sim_TargetSkipAllyCells, also gather in full and log a TARGETSKIP mismatch when the non-ally units differ.
  extern bool sim_TargetSkipAllyCellsCheck;

  struct BVIntSet;
  /// Added in our engine implementation (sim_TargetSkipAllyCells): the armies of `allies` below index 63 as one bit
  /// each, the mask a target gather skips with (bit 63, armies past 62 and units without an army, never skipped).
  [[nodiscard]] std::uint64_t COGRID_AllyArmyBits(const BVIntSet& allies) noexcept;

#if SCFA_ARCH_64BIT
  /// Added in our engine implementation (`sim_PatrolCandidates`): counts the prop changes stamped into
  /// `mPropBlockStamps`.
  extern std::uint32_t gPropPlaceSerial;
  /// Added in our engine implementation (`sim_PatrolCandidates`): moves when the buckets are relinked at once
  /// or a grid goes away.
  extern std::uint32_t gPropPlaceGeneration;
  extern bool sim_PatrolCandidates;

  /**
   * Added in our engine implementation (`sim_PatrolCandidates`): where a row-by-row gather of `query` (with
   * `GatherUnmarkedInRect`'s clamps) takes `shape`: the walk position of the shape's first cell inside the walked rect.
   */
  [[nodiscard]] bool COGRID_FirstCellWalkIndex(
    const EntityOccupationManager& manager,
    const CollisionDBRect& query,
    const CollisionShapeBase& shape,
    std::uint32_t& walkIndex
  ) noexcept;
#endif

  struct EntityOccupationManager
  {
    std::int32_t mWidth;                             // +0x00
    std::int32_t mHeight;                            // +0x04
    std::int32_t mLastIndex;                         // +0x08
    std::int32_t mGridWidthShift;                    // +0x0C
    EntityCollisionCellNode** mUnitBuckets;          // +0x10
    EntityCollisionCellNode** mPropBuckets;          // +0x14
    EntityCollisionCellNode** mEntityBuckets;        // +0x18
    EntityCollisionCellNode* mFreeNodeHead;          // +0x1C
    std::int32_t mFreeNodeCount;                     // +0x20
    fa::vector<EntityCollisionCellNode*> mAllBlocks; // +0x24
#if SCFA_ARCH_64BIT
    /**
     * Added in our engine implementation, 64-bit builds only (x64 and Apple silicon): one bit per bucket for each
     * family (units, props, entities and projectiles, in `SelectBucketArray`'s order), set while the bucket holds a
     * node. Kept by every write of a bucket head, whatever `sim_GatherOccupiedCells` says, so the switch can change
     * at any tick. `GatherUnmarkedInRect` skips the cells whose bits are clear and visits the rest in the same order.
     */
    std::vector<std::uint64_t> mOccupiedBits[3];

    /** The family slot of `mOccupiedBits` for `bucketHeads`, one of the three bucket arrays. */
    [[nodiscard]] int OccupiedFamily(const EntityCollisionCellNode* const* bucketHeads) const noexcept;

    /** Sets every bit from the bucket heads as they are now (a keyframe load relinks every bucket at once). */
    void RebuildOccupiedBits();

    /**
     * Added in our engine implementation, 64-bit builds only (`sim_TargetSkipAllyCells`): for each cell, one bit per
     * army with a node in the cell's unit bucket (bit `army index`, or bit 63 for an index past 62 and for a unit
     * without an army). Kept by every link and unlink of a unit node, whatever the switch says. A gather for units that
     * leaves out some armies' units skips the cells holding nothing else.
     */
    std::vector<std::uint64_t> mUnitArmyBits;

    /** The army bit of the unit that owns `shape` (see `mUnitArmyBits`). */
    [[nodiscard]] static std::uint64_t UnitArmyBit(const CollisionShapeBase* shape) noexcept;

    /** `mUnitArmyBits` from the unit buckets as they are now. */
    void RebuildUnitArmyBits();

    /**
     * Added in our engine implementation, 64-bit (`sim_PatrolCandidates`): for each block of 8 x 8 cells, the
     * `gPropPlaceSerial` value of the last prop node linked or unlinked there, or of a prop whose collision shape
     * changed while it kept its cells. Empty (and not kept) until a patrol search keeps candidates.
     */
    std::vector<std::uint32_t> mPropBlockStamps;
    void EnsurePropBlockStamps();
    void StampPropCell(int bucketIndex) noexcept;
#endif

    /**
     * Quantizes world dimensions to 4x4 collision buckets and allocates/zeros
     * unit/prop/entity bucket arrays.
     */
    EntityOccupationManager(std::uint32_t width, std::uint32_t height);

    /**
     * Releases bucket arrays/chunk blocks and resets manager-owned vector lanes.
     */
    ~EntityOccupationManager();

    /**
     * Adds 0x2000-node chunks (0x10000 bytes) to the free list until at least
     * `requiredFreeNodes` are free, recording each chunk in the block vector.
     */
    void EnsureSize(int requiredFreeNodes);

    /**
     * Pops a free node, owns it to `shape` and pushes it onto bucket `bucketIndex` of the shape's family; shapes with
     * no family bits are skipped.
     */
    void AddColShapeAt(CollisionShapeBase* shape, int bucketIndex);

    /**
     * Added in our engine implementation (replay keyframes): every entity's rect and each bucket's list, as entity ids.
     * A bucket is a list in the order its entities last entered it, and area queries report them in that order.
     */
    void SaveBucketOrder(scfa::WriteArchive* archive, const class EntityDB& entities) const;
    void LoadBucketOrder(scfa::ReadArchive* archive, const class EntityDB& entities);

    /**
     * Finds `shape`'s node in bucket `bucketIndex`, unlinks it and returns it
     * to the free list.
     */
    void RemoveColShapeAt(int bucketIndex, CollisionShapeBase* shape);

    /**
     * Gathers unmarked collision-span owners from selected bucket classes in `rect`, marks while collecting, then
     * clears marks before returning. Takes the inline-backed head so callers may size the inline window.
     */
    int GatherUnmarkedUnitsInRect(
      scfa::core::FastVectorInline<CollisionShapeBase*>& outSpans,
      const CollisionDBRect& rect,
      EEntityType flags,
      std::uint64_t skipArmies = 0u
    );

    /**
     * Calls `GatherUnmarkedUnitsInRect`, then maps each shape to its owning
     * `Entity` (`CollisionShape<Entity>::OwnerOf`).
     */
    int GatherUnmarkedEntities(
      scfa::core::FastVectorInline<Entity*>& outEntities,
      const CollisionDBRect& rect,
      EEntityType flags,
      std::uint64_t skipArmies = 0u
    );
  };

  SCFA_LAYOUT_ASSERT(sizeof(EntityOccupationManager) == 0x34, "EntityOccupationManager size must be 0x34");
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityOccupationManager, mLastIndex) == 0x08,
    "EntityOccupationManager::mLastIndex offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityOccupationManager, mGridWidthShift) == 0x0C,
    "EntityOccupationManager::mGridWidthShift offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityOccupationManager, mFreeNodeHead) == 0x1C,
    "EntityOccupationManager::mFreeNodeHead offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityOccupationManager, mFreeNodeCount) == 0x20,
    "EntityOccupationManager::mFreeNodeCount offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EntityOccupationManager, mAllBlocks) == 0x24,
    "EntityOccupationManager::mAllBlocks offset must be 0x24"
  );

  class COGrid
  {
  public:
    /**
     * Saves this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<COGrid>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive);

    /**
     * Loads this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<COGrid>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    inline static scfa::RType* sType = nullptr;

    /**
     * Binds owner sim and initializes occupation managers/bitmaps from map
     * heightfield dimensions.
     */
    explicit COGrid(Sim* sim);

    Sim* sim;
    EntityOccupationManager mEntityOccupationManager;
    scfa::BitArray2D terrainOccupation;
    scfa::BitArray2D waterOccupation;
    scfa::BitArray2D mOccupation;

    /**
     * Releases the three occupancy bit-arrays and the embedded occupation
     * manager in reverse construction order.
     */
    ~COGrid();

    /**
     * Marks `mOccupation` bits set for the provided grid-space rectangle.
     */
    void OccupyRect(const scfa::Rect2i& rect);

    /**
     * Clears `mOccupation` bits over `rect`; `OccupyRect`'s counterpart.
     */
    void VacateRect(const scfa::Rect2i& rect);

    /**
     * True when any `mOccupation` bit inside `rect` is set (`GetRectOr` with out-of-range cells counted as occupied).
     * Inlined into `Unit::CanReserveOgridRect`.
     */
    [[nodiscard]] bool IsRectOccupied(const scfa::Rect2i& rect) const;

    /**
     * Marks the requested bits set in the terrain and/or water occupancy bitmaps over `rect`, then dirties the owning
     * sim's path cluster cache.
     */
    void ExecuteOccupy(EOccupancyCaps caps, const scfa::Rect2i& rect);

    /**
     * Mirror of `ExecuteOccupy`: clears the same occupancy bits and dirties the sim path cluster cache so the
     * newly-freed cells re-enter pathing consideration.
     */
    void ReleaseOccupy(EOccupancyCaps caps, const scfa::Rect2i& rect);

    /**
     * `ExecuteOccupy` over the footprint's cells at `origin`, with the footprint's own occupancy caps: rect (origin.x,
     * origin.z, origin.x + mSizeX, origin.z + mSizeZ).
     */
    void ExecuteOccupy(const SOCellPos& origin, const SFootprint& footprint);

    /**
     * `ReleaseOccupy` over the same footprint rectangle. Inlined into `~Prop`
     * and `Unit::ReleaseOccupyGround`; no out-of-line callers.
     */
    void ReleaseOccupy(const SOCellPos& origin, const SFootprint& footprint);

    /**
     * Walks occupation buckets along one world-space segment, gathers unique entity owners for visited collision spans,
     * and appends per-entity line-hit payloads for primitives whose `CollideLine` test succeeds.
     */
    void GetEntityCollisionsInLine(
      scfa::core::FastVectorN<EntityLineCollision, 10>& outCollisions,
      const moho::math::Vector3f& lineStart,
      const moho::math::Vector3f& lineEnd
    );

    /** Quantizes `bounds` to collision cells and gathers the unmarked entities of `flags` in them. */
    int GatherUnmarkedEntities(
      const moho::math::AxisAlignedBox3f& bounds,
      EEntityType flags,
      scfa::core::FastVectorInline<Entity*>& outEntities
    );

    /**
     * Gathers unmarked entities matching `flags` within the query box's axis-aligned cell span, then appends
     * box-collision hits into `outCollisions`.
     */
    void CollectEntitiesInBox(
      scfa::core::FastVectorN<CollisionResult, 10>& outCollisions,
      EEntityType flags,
      const moho::math::Box3f& box
    );

#if SCFA_ARCH_64BIT
    /** Added in our engine implementation. */
    void CollectPatrolCandidates(
      scfa::core::FastVectorN<CollisionResult, 10>& outCollisions,
      const moho::math::Box3f& box,
      const void* owner
    );
    static void ReleasePatrolCandidates(const void* owner) noexcept;
#endif

    /**
     * Gathers unmarked entities in one sphere AABB lane, then appends per-entity sphere collision results. For larger
     * spheres, first applies a cheap containment pre-check against each entity cached collision bounds.
     */
    void ForAllEntitiesIterator(
      scfa::core::FastVectorInline<CollisionResult>& outCollisions,
      EEntityType flags,
      const moho::math::Sphere3f& sphere
    );

    /**
     * Tests whether `unit`'s footprint placed at `cellPos` on this occupation grid collides with a nearby mobile unit
     * that is not an ignorable "source" unit (per `func_IsSourceUnit(mode, ...)`).
     */
    [[nodiscard]] static bool UnitIsBlocked(const SOCellPos& cellPos, COGrid& grid, Unit* unit, int mode);
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(COGrid, mEntityOccupationManager) == 0x04,
    "COGrid::mEntityOccupationManager offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(offsetof(COGrid, terrainOccupation) == 0x38, "COGrid::terrainOccupation offset must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(COGrid, waterOccupation) == 0x48, "COGrid::waterOccupation offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(COGrid, mOccupation) == 0x58, "COGrid::mOccupation offset must be 0x58");
  SCFA_LAYOUT_ASSERT(sizeof(COGrid) == 0x68, "COGrid size must be 0x68");

  /**
   * Quantizes a world-space `scfa::Rect2f` into a 16-bit-per-axis `CollisionDBRect` (one collision cell = 4 world
   * units), clamping the start corner into `[0, 0xFFFF]` and clamping width/height to at least 1.
   */
  CollisionDBRect* func_Rect2fToInt16(CollisionDBRect* out, const scfa::Rect2f& rect);

  /**
   * Quantizes a world-space axis-aligned box's X/Z footprint into a 16-bit cell-space `CollisionDBRect` (one collision
   * cell = 4 world units).
   */
  CollisionDBRect* func_AABoxToRect(CollisionDBRect* out, const moho::math::AxisAlignedBox3f& box);

  /**
   * Returns `true` when `rect` overlaps any live non-mobile unit's skirt
   * rectangle.
   */
  [[nodiscard]] bool COGrid_RectHasBlockingUnit(const scfa::Rect2f& rect, COGrid& grid);

  /**
   * Gathers every entity of the requested `type` whose horizontal (XZ) distance from `center` is within `radius`,
   * appending one `CollisionResult` (`sourceEntity` set) per hit into `outResults`.
   */
  void EntitiesAroundPoint(
    scfa::core::FastVectorN<CollisionResult, 10>& outResults,
    float radius,
    COGrid& grid,
    EEntityType type,
    const moho::math::Vector3f& center,
    std::uint64_t skipArmies =
      0u // Added in our engine implementation (sim_TargetSkipAllyCells): armies whose units the caller drops
  );

  /**
   * Coarse AABB spatial query: gathers unmarked unit entities whose cached collision AABB overlaps `box` and appends
   * one CollisionResult (sourceEntity = entity) per hit into `into`.
   */
  void GatherUnmarkedUnitsInBox(
    COGrid& grid,
    const moho::math::AxisAlignedBox3f& box,
    scfa::core::FastVectorInline<CollisionResult>& into
  );

  /**
   * Sweeps `unit`'s footprint along the segment `fromCenter`..`toCenter` as an oriented box and reports whether any
   * nearby mobile unit of a different formation layer, that is not an ignorable source unit, lies inside it.
   */
  [[nodiscard]] bool SweptPathBlockedByUnit(
    COGrid& grid,
    Unit* unit,
    const moho::math::Vector3f& fromCenter,
    const moho::math::Vector3f& toCenter,
    int mode
  );

  /**
   * Tests whether `unit` can occupy the cell transition `fromCell`->`toCell`: same-cell defers to
   * COGrid::UnitIsBlocked, otherwise sweeps the footprint between the two cell centres.
   */
  [[nodiscard]] bool
  PathTransitionBlocked(const SOCellPos& toCell, const SOCellPos& fromCell, COGrid& grid, Unit* unit, int mode);

  class COGridTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Constructs and preregisters reflected RTTI ownership for `COGrid`.
     */
    COGridTypeInfo();

    ~COGridTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  /**
   * Materializes startup `COGridTypeInfo` storage and installs process-exit cleanup.
   */
  void register_COGridTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(COGridTypeInfo) == 0x64, "COGridTypeInfo size must be 0x64");
} // namespace moho
