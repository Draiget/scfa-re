// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/Map.h"
#include "legacy/containers/RbTree.h"
#include "legacy/containers/Vector.h"

namespace moho
{
  class MeshInstance;
  class MeshLOD;

  class MeshBatchKey
  {
  public:
    /**
     * Publishes the RTTI/vtable identity for one mesh-batch key object and
     * leaves the three payload lanes uninitialised.
     */
    MeshBatchKey();

    MeshBatchKey(const MeshBatchKey&) = default;
    MeshBatchKey& operator=(const MeshBatchKey&) = default;

    /**
     * Releases one mesh-batch key object when called as deleting destructor.
     */
    virtual ~MeshBatchKey();

  public:
    std::uint8_t mIsStaticPose; // +0x04
    std::uint8_t pad_05_07[0x03];

    /**
     * The LOD this bucket batches (`MeshBatchKey` +0x08).
     *
     * `MeshRenderer::Batch` writes the `Mesh::ComputeLOD` result here, and
     * every render pass dereferences it for the bucket's material and hardware
     * batch. The loop is esp-balanced.
     */
    MeshLOD* mLod;  // +0x08
    float mSortKey; // +0x0C
  };

  /**
   * `std::less<MeshBatchKey>` - the key comparator the batch-bucket map is
   * instantiated with. Orders by `mSortKey`, then by the static-pose flag
   * (unset before set), then by the LOD-key lane.
   *
   * - the LOD-key lane is compared **unsigned**. That lane carries a pointer
   *   value, so the unsigned form is the correct one.
   *
   * The comparator is stateless, which is what keeps the owning map at the
   * shipped 12-byte `{proxy, _Myhead, _Mysize}` footprint through the
   * empty-base optimisation in `fa::detail::rb_compare_carrier`.
   */
  struct MeshBatchKeyLess
  {
    [[nodiscard]] static bool operator()(const MeshBatchKey& lhs, const MeshBatchKey& rhs) noexcept;
  };

  /**
   * `std::vector<moho::MeshInstance*>` - the batch map's mapped type.
   *
   * `MeshBatch::Render` consumes exactly this type, so the render loops hand a
   * bucket's mapped value straight to it with no cast.
   */
  using MeshBatchInstanceVector = fa::vector<MeshInstance*>;

  /**
   * `std::map<moho::MeshBatchKey, std::vector<moho::MeshInstance*>>`.
   *
   * All red-black mechanics - `_Lbound`, `_Buynode`, `_Insert`, `_Lrotate`,
   * `_Rrotate`, `_Inc`, `_Dec`, `insert`, hinted `insert` and `operator[]` -
   * live in `fa::detail::rb_tree` / `fa::map`, which is the single owner of
   * those addresses. This header no longer re-implements any of them.
   */
  using MeshBatchBucketTree = fa::map<MeshBatchKey, MeshBatchInstanceVector, MeshBatchKeyLess>;

  /**
   * One stored element: `std::pair<const MeshBatchKey, std::vector<MeshInstance*>>`.
   *
   * Both are compiler-generated `std::pair` constructors, so they have no
   * hand-written body; they are emitted from the two call sites that build a
   * `value_type`:
   * Both copy the key inline (vptr + the three lanes) and then call the
   * `std::vector<MeshInstance*>` copy constructor on the payload at +0x10, which is
   * what pins `first` at +0x00 and `second` at +0x10 in the 0x20-byte value type.
   */
  using MeshBatchBucket = MeshBatchBucketTree::value_type;

  /**
   * One MSVC8 `_Tree::_Node` for the batch-bucket map.
   *
   * Retained as a named alias so those size/offset guarantees stay asserted
   * here; behaviour code reaches elements through the container's iterators,
   * never through this type.
   */
  using MeshBatchBucketNode = fa::detail::rb_node<MeshBatchBucket>;

  /**
   * Returns the instance vector bucketed under `key`, default-constructing an empty one at the located gap when the key
   * is absent.
   */
  [[nodiscard]] MeshBatchInstanceVector*
  MeshBatchBucketTreeFindOrCreateInstances(const MeshBatchKey& key, MeshBatchBucketTree& tree);

  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchKey, mIsStaticPose) == 0x04, "MeshBatchKey::mIsStaticPose offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchKey, mLod) == 0x08, "MeshBatchKey::mLod offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchKey, mSortKey) == 0x0C, "MeshBatchKey::mSortKey offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(sizeof(MeshBatchKey) == 0x10, "MeshBatchKey size must be 0x10");

  SCFA_LAYOUT_ASSERT(sizeof(MeshBatchInstanceVector) == 0x10, "MeshBatchInstanceVector size must be 0x10");

  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucket, first) == 0x00, "MeshBatchBucket::first offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucket, second) == 0x10, "MeshBatchBucket::second offset must be 0x10");
  SCFA_LAYOUT_ASSERT(sizeof(MeshBatchBucket) == 0x20, "MeshBatchBucket size must be 0x20");

  // Node lanes, all read directly off _Buynode and _Lbound.
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucketNode, left) == 0x00, "MeshBatchBucketNode::left offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucketNode, parent) == 0x04, "MeshBatchBucketNode::parent offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucketNode, right) == 0x08, "MeshBatchBucketNode::right offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucketNode, value) == 0x0C, "MeshBatchBucketNode::value offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucketNode, color) == 0x2C, "MeshBatchBucketNode::color offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatchBucketNode, isNil) == 0x2D, "MeshBatchBucketNode::isNil offset must be 0x2D");
  SCFA_LAYOUT_ASSERT(sizeof(MeshBatchBucketNode) == 0x30, "MeshBatchBucketNode size must be 0x30");

  SCFA_LAYOUT_ASSERT(sizeof(MeshBatchBucketTree) == 0x0C, "MeshBatchBucketTree size must be 0x0C");
} // namespace moho
