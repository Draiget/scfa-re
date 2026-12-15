#pragma once
// Engine helpers around moho::math::AxisAlignedBox3f: the bounds of an oriented
// box, the empty box (`moho::Empty<T>()`), and the ray slab clip of the spatial
// shards. Defined in AxisAlignedBounds.cpp.
#include "moho/math/AxisAlignedBox3.h"
#include "moho/math/Box3.h"

namespace moho
{
  [[nodiscard]] moho::math::AxisAlignedBox3f AxisAlignedBoundsFromBox(const moho::math::Box3f& box) noexcept;

  template <class T>
  [[nodiscard]] const T& Empty();

  template <>
  [[nodiscard]] const moho::math::AxisAlignedBox3f& Empty<moho::math::AxisAlignedBox3f>();

  /**
   * Ray slab-clip state used by spatial-shard ray queries.
   */
  struct RaySlabState
  {
    float originX{0.0f}; // +0x00
    float originY{0.0f}; // +0x04
    float originZ{0.0f}; // +0x08
    float dirX{0.0f};    // +0x0C
    float dirY{0.0f};    // +0x10
    float dirZ{0.0f};    // +0x14
    float tEnter{0.0f};  // +0x18
    float tExit{0.0f};   // +0x1C
  };

  SCFA_LAYOUT_ASSERT(sizeof(RaySlabState) == 0x20, "RaySlabState size must be 0x20");

  /**
   * Clips the `[tEnter, tExit]` interval in `state` against the AABB along each axis (slab method). For each axis where
   * the direction component is non-degenerate.
   */
  [[nodiscard]] bool RayBoxSlabClip(RaySlabState& state, const moho::math::AxisAlignedBox3f& box) noexcept;
} // namespace moho
