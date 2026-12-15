// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/misc/WeakSet.h"
#include "moho/math/Quaternion.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class IFormationInstance;
  class UserUnit;

  class CFormation
  {
  public:
    /**
     * Allocates one formation-node tree head, initializes formation runtime
     * lanes, and resets per-command formation state.
     */
    CFormation();

    /**
     * Releases current formation-instance ownership, tears down the intrusive
     * formation-node tree head/lane, and clears node-count state.
     */
    ~CFormation();

    /**
     * Clears formation-node entries, drops the current formation-instance lane,
     * and restores default orientation/timer state for command processing.
     */
    void Reset();

    /**
     * Per-frame command-formation orientation update. Once the formation timer expires and the mouse has moved far
     * enough.
     */
    static void UpdateOrientation(const moho::math::Vector3f& mouseWorldPos, CFormation* formation);

    /** Rebuilds this formation's own participant-tracking set from `selection`. */
    void ChooseFormation(
      const moho::math::Vector3f& mouseWorldPos,
      WeakSet<UserUnit>& selection,
      bool useLastQueuedDestination
    );

    /**
     * Releases whatever formation instance is currently installed, then -- only once a best-formation script has
     * actually been chosen (`mBestFormation >= 0`) -- collects every live participant unit that is not dead.
     */
    void Finalize();

    /**
     * `a1` is the caller's `WeakSet<UserUnit>` (built by `CWldSession::GetSelectionUnits`). When the trigger flag is
     * clear, or the selection prunes down to no live entity, this drops the formation (`mReady = false`, `Reset()`).
     */
    void ProcessMouse(
      WeakSet<UserUnit>* selection,
      bool triggerActive,
      const moho::math::Vector3f& mousePos,
      bool useLastQueuedDestination
    );

    /** Lua-facing re-finalize: only fires once more than one formation script is available. */
    void LuaFinalize();

  public:
    /// The units taking part in the drag formation: `ChooseFormation` adds each
    /// unit it visits (`this` pushed as the set), and `Finalize` walks them to
    /// build the `CFormationInstance`'s unit list. `Reset()` clears it and
    /// `~CFormation()` destroys it as a member.
    WeakSet<UserUnit> mParticipants;   // +0x00
    IFormationInstance* mCurInstance;  // +0x0C
    bool mReady;                       // +0x10
    std::uint8_t mPad11[0x03];         // +0x11
    std::int32_t mType;                // +0x14
    moho::math::Vector3f mStart;       // +0x18
    moho::math::Vector3f mFinish;      // +0x24
    moho::math::Vector3f mMousePos;    // +0x30
    std::int32_t mBestFormation;       // +0x3C
    std::int32_t mTravelFormation;     // +0x40
    std::int32_t mNumFormationScripts; // +0x44
    moho::math::Quaternionf mDirection; // +0x48 (moho::math::Quaternionf layout: w@+0x48, x@+0x4C, y@+0x50, z@+0x54)
    float mDirectionScale;             // +0x58
    float mTimeLeft;                   // +0x5C
    float mLastUpdate;                 // +0x60
  };

  SCFA_LAYOUT_ASSERT(sizeof(CFormation) == 0x64, "CFormation size must be 0x64");
  SCFA_LAYOUT_ASSERT(offsetof(CFormation, mParticipants) == 0x00, "CFormation::mParticipants offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CFormation, mCurInstance) == 0x0C, "CFormation::mCurInstance offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CFormation, mType) == 0x14, "CFormation::mType offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(CFormation, mBestFormation) == 0x3C, "CFormation::mBestFormation offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CFormation, mTravelFormation) == 0x40,
    "CFormation::mTravelFormation offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CFormation, mNumFormationScripts) == 0x44,
    "CFormation::mNumFormationScripts offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CFormation, mDirection) == 0x48, "CFormation::mDirection offset must be 0x48");
  SCFA_LAYOUT_ASSERT(sizeof(moho::math::Quaternionf) == 0x10, "moho::math::Quaternionf size must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(CFormation, mTimeLeft) == 0x5C, "CFormation::mTimeLeft offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(offsetof(CFormation, mLastUpdate) == 0x60, "CFormation::mLastUpdate offset must be 0x60");
} // namespace moho
