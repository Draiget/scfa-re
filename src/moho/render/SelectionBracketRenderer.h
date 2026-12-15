// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/containers/TDatList.h"
#include "moho/misc/WeakSet.h"

namespace moho
{
  class CD3DPrimBatcher;
  class CWldSession;
  class UserEntity;

  struct GeomCamera3;

  /**
   * One entry of the process-global "blinky box" list - a selection bracket the
   * UI flashes on and off around a unit for a bounded amount of time, published
   * from Lua through `AddBlinkyBox(entityId, onTime, offTime, totalTime)`
   * (`cfunc_AddBlinkyBoxL`) and pushed onto the list by `func_PushBlinkyBox`.
   */
  struct BlinkyBox final : TDatListItem<BlinkyBox, void>
  {
    WeakPtr<UserEntity> mUnit;   // +0x08
    std::uint8_t mIsOn;          // +0x10
    std::uint8_t pad_11_13[3]{}; // +0x11
    float mCurDuration;          // +0x14
    float mCurCycleTime;         // +0x18
    float mOnTime;               // +0x1C
    float mOffTime;              // +0x20
    float mTotalTime;            // +0x24
  };

  SCFA_LAYOUT_ASSERT(sizeof(BlinkyBox) == 0x28, "BlinkyBox size must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(BlinkyBox, mUnit) == 0x08, "BlinkyBox::mUnit offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(BlinkyBox, mIsOn) == 0x10, "BlinkyBox::mIsOn offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(BlinkyBox, mCurDuration) == 0x14, "BlinkyBox::mCurDuration offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(BlinkyBox, mCurCycleTime) == 0x18, "BlinkyBox::mCurCycleTime offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(BlinkyBox, mOnTime) == 0x1C, "BlinkyBox::mOnTime offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(BlinkyBox, mOffTime) == 0x20, "BlinkyBox::mOffTime offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(BlinkyBox, mTotalTime) == 0x24, "BlinkyBox::mTotalTime offset must be 0x24");

  /**
   * Sentinel node of the process-global blinky-box ring. `func_RenUI` walks it
   * from `mNext` and stops when it comes back around to the sentinel. Defined
   * once, in `SelectionBracketRenderer.cpp`.
   */
  extern TDatListItem<BlinkyBox, void> sBlinkyBoxes;

  /**
   * Console toggle gating the whole world-view selection pass. Defined in
   * `SelectionBracketRenderer.cpp` - `func_RenUI`'s read and the convar
   * registration are the only two references in the image.
   */
  extern bool ren_SelectBoxes;

  /**
   * Draws the four corner brackets of one entity's selection box into `batcher`. Sizes come from the entity's mesh
   * bounding box scaled by `ren_SelectionSizeFudge`.
   */
  void DrawSelectionBrackets(
    UserEntity* entity,
    CD3DPrimBatcher* batcher,
    const GeomCamera3* camera,
    float interpolationAlpha
  );

  struct SelectionBracketInstance;

  /**
   * Added in our engine implementation: the geometry half of `DrawSelectionBrackets` - the four ground corners of
   * `entity`'s flattened selection box (in drawing order) and the four rotated tile corner offsets.
   */
  bool BuildSelectionBracketGeometry(
    UserEntity* entity,
    const GeomCamera3* camera,
    float interpolationAlpha,
    SelectionBracketInstance& out
  );

  /**
   * The world-view UI selection pass, gated on `ren_SelectBoxes`. Runs three sub-passes through one prim batcher: the
   * shared player-bracket texture over every live entity in the session selection and in the `sSelectionBrackets` set.
   */
  void RenUI(
    CWldSession* session,
    const GeomCamera3* camera,
    CD3DPrimBatcher* batcher,
    float interpolationAlpha,
    float elapsedSeconds
  );

  /** Empties the process-global `sSelectionBrackets` weak-set in place. */
  void ClearSelectionBrackets();
} // namespace moho
