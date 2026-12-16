// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/math/Vector3.h"
#include "scfa/core/containers/FastVector.h"
#include "legacy/containers/Map.h"

namespace moho
{
  class CD3DPrimBatcher;
  class CWldSession;

  /**
   * Gates the whole arc pass from `CUIWorldView::Render`. Typed `bool`, not
   * `int32_t`: `register_SimConVar_UI_RenProjectileArcs` constructs a
   * `TConVar<bool>` over this storage, not `TConVar<int>`.
   */
  extern bool UI_RenProjectileArcs;
  struct GeomCamera3;

  /**
   * How many trail samples one projectile keeps inline before the vector spills
   * to the heap.
   */
  inline constexpr std::size_t kProjectileArcInlineSamples = 256;

  /**
   * One projectile's screen trail, the mapped value of the arc table.
   *
   * Layout is pinned by three independent readings:
   * - That fixes `sizeof(ProjectileArcTrack)` at `0xC48 - 0x18` and forces
   *   its alignment to 8 - which is also why `mSamples` starts at `+0x08`
   *   here rather than `+0x04`.
   */
  struct ProjectileArcTrack
  {
    /**
     * Set when the owning projectile was seen this frame. The draw pass clears
     * it after emitting the trail, and any track still clear at the end of the
     * pass has its key queued for erase.
     */
    bool mActive = false; // +0x0000

    /**
     * Screen-trail sample positions, oldest first. The vector is 8-aligned,
     * so it begins at `+0x08` behind the single byte above, and the track's
     * tail pads from `0xC29` out to `0xC30`.
     */
    scfa::fastvector_n<moho::math::Vector3f, kProjectileArcInlineSamples> mSamples{}; // +0x0008

    /** Frames since the last sample was appended. */
    std::int32_t mTicksSinceSample = 0; // +0x0C18

    /** The projectile's position this frame, drawn as the trail's leading end. */
    moho::math::Vector3f mLatestPosition{}; // +0x0C1C

    /** Whether the projectile is near enough to draw its trail at all. */
    bool mVisible = false; // +0x0C28

    ProjectileArcTrack() = default;

    /**
     * Copies one track field by field, rebinding the destination's sample vector onto its own inline buffer before
     * copying the elements across.
     */
    ProjectileArcTrack(
      const ProjectileArcTrack& other
    )
    {
      *this = other;
    }

    ProjectileArcTrack& operator=(
      const ProjectileArcTrack& other
    )
    {
      if (this != &other) {
        mActive = other.mActive;
        mSamples.InitInlineAndCopyFrom(other.mSamples);
        mTicksSinceSample = other.mTicksSinceSample;
        mLatestPosition = other.mLatestPosition;
        mVisible = other.mVisible;
      }
      return *this;
    }
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(ProjectileArcTrack, mActive) == 0x0000,
    "ProjectileArcTrack::mActive offset must be 0x0000"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ProjectileArcTrack, mSamples) == 0x0008,
    "ProjectileArcTrack::mSamples offset must be 0x0008"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ProjectileArcTrack, mTicksSinceSample) == 0x0C18,
    "ProjectileArcTrack::mTicksSinceSample offset must be 0x0C18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ProjectileArcTrack, mLatestPosition) == 0x0C1C,
    "ProjectileArcTrack::mLatestPosition offset must be 0x0C1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ProjectileArcTrack, mVisible) == 0x0C28,
    "ProjectileArcTrack::mVisible offset must be 0x0C28"
  );
  SCFA_LAYOUT_ASSERT(sizeof(ProjectileArcTrack) == 0x0C30, "ProjectileArcTrack size must be 0x0C30");
  static_assert(alignof(ProjectileArcTrack) == 8, "ProjectileArcTrack must be 8-aligned");

  /** Arc tracks keyed by entity id. Head node, so the map object starts. */
  using ProjectileArcTable = fa::map<std::int32_t, ProjectileArcTrack>;

  /**
   * Draws the screen-space trail behind every in-flight projectile, gated on the `UI_RenProjectileArcs` CVar by the
   * caller. Two passes.
   */
  void
  RenderProjectileArcs(CWldSession* session, GeomCamera3* camera, CD3DPrimBatcher* primBatcher, float tickFraction);
} // namespace moho
