// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/particles/BeamRenderHelpers.h"

namespace moho
{
  /**
   * One time-interval lane consumed by the particle render work-item cursor.
   */
  struct SParticleRenderInterval
  {
    float beginFrame = 0.0F; // +0x00
    float lifeFrames = 0.0F; // +0x04
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleRenderInterval, beginFrame) == 0x00,
    "SParticleRenderInterval::beginFrame offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleRenderInterval, lifeFrames) == 0x04,
    "SParticleRenderInterval::lifeFrames offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SParticleRenderInterval) == 0x08, "SParticleRenderInterval size must be 0x08");

  /**
   * One in-flight particle/trail render work item, used by the queue helpers around
   * `func_RenderParticle2`.
   */
  struct SParticleRenderWorkItem
  {
    void* mParticleBuffer = nullptr;                // +0x00
    fa::vector<SParticleRenderInterval> mIntervals; // +0x04
    std::uint32_t mIntervalCursor = 0U;             // +0x14
    std::uint32_t mRenderStartIndex = 0U;           // +0x18
    std::uint32_t mIntervalCapacityHint = 0U;       // +0x1C
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleRenderWorkItem, mParticleBuffer) == 0x00,
    "SParticleRenderWorkItem::mParticleBuffer offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleRenderWorkItem, mIntervals) == 0x04,
    "SParticleRenderWorkItem::mIntervals offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleRenderWorkItem, mIntervalCursor) == 0x14,
    "SParticleRenderWorkItem::mIntervalCursor offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleRenderWorkItem, mRenderStartIndex) == 0x18,
    "SParticleRenderWorkItem::mRenderStartIndex offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SParticleRenderWorkItem, mIntervalCapacityHint) == 0x1C,
    "SParticleRenderWorkItem::mIntervalCapacityHint offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SParticleRenderWorkItem) == 0x20, "SParticleRenderWorkItem size must be 0x20");

  /**
   * Temporary trail bucket entry lane with a `STrailBucketKey`-sized
   * key prefix and trailing trail vector.
   */
  struct STrailBucketEntry
  {
    std::uint8_t mKeyLane[0x34]{};   // +0x00
    fa::vector<SWorldTrail> mTrails; // +0x34
  };

  SCFA_LAYOUT_ASSERT(offsetof(STrailBucketEntry, mTrails) == 0x34, "STrailBucketEntry::mTrails offset must be 0x34");
  SCFA_LAYOUT_ASSERT(sizeof(STrailBucketEntry) == 0x44, "STrailBucketEntry size must be 0x44");

  /**
   * Releases interval storage owned by one work-item, then frees the work-item.
   */
  SParticleRenderWorkItem* DestroyParticleRenderWorkItem(SParticleRenderWorkItem* workItem);

  /**
   * Releases interval storage owned by one work-item and resets interval lanes.
   */
  void ResetParticleRenderWorkItemIntervals(SParticleRenderWorkItem& workItem);

  /**
   * Initializes one render work-item with particle-buffer owner and interval cap.
   */
  SParticleRenderWorkItem* InitializeParticleRenderWorkItem(
    SParticleRenderWorkItem& workItem,
    std::uint32_t intervalCapacityHint,
    void* particleBuffer
  );

  /**
   * Advances interval cursor while intervals are expired for the current frame.
   * Returns true when no active interval remains.
   */
  bool AdvanceParticleRenderWorkItemCursorToFrame(SParticleRenderWorkItem& workItem, float frameValue);

} // namespace moho
