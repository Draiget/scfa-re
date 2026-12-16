// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/Rect2.h"
#include "legacy/containers/String.h"
#include "moho/misc/WeakPtr.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  struct RUnitBlueprint;
  class CBuildTaskHelper;
  class Sim;
  class Unit;

  /**
   * Applies blueprint build-restriction gating for one target area using the
   * owning sim-resource deposit map.
   */
  [[nodiscard]] bool
  CheckBuildRestriction(const RUnitBlueprint* blueprint, scfa::Rect2i* buildArea, CBuildTaskHelper* buildTaskHelper);

  /**
   * Shared build/assist progress helper used by multiple unit command tasks.
   */
  class CBuildTaskHelper
  {
  public:
    CBuildTaskHelper();

    /**
     * Initializes helper state for one owning builder/unit pair and stores
     * the build-action label used by script callbacks.
     */
    CBuildTaskHelper(const char* actionName, Unit* unit);

    /**
     * Stops active build focus lanes, resets owner work-progress, and unlinks
     * helper weak pointers.
     */
    ~CBuildTaskHelper();

    /**
     * Stops current build focus/script state and clears linked focus weak lanes.
     */
    void OnStopBuild(bool failed);

    /**
     * Switches helper focus to `focusUnit`, updates owner focus-link state,
     * and dispatches start-build script callbacks.
     */
    void SetFocus(Unit* focusUnit);

    /**
     * Advances build/repair/enhance work-progress lanes and returns true when
     * this helper's current work item has finished.
     */
    [[nodiscard]] bool UpdateWorkProgress();

    /**
     * Reports whether the build focus still resolves to a live (non-null,
     * non-dead) unit.
     */
    [[nodiscard]] bool IsGood() const;

    /**
     * Restores helper owner links, focus weak pointer, and runtime progress
     * lanes from one archive payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Stores helper owner links, focus weak pointer, and runtime progress
     * lanes into one archive payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

  public:
    SCFA_PACKED_PLACE(Unit* mUnit);
    SCFA_PACKED_PLACE(WeakPtr<Unit> mFocus);
    SCFA_PACKED_PLACE(fa::string mActionName);
    SCFA_PACKED_PLACE(float mFractionComplete);
    SCFA_PACKED_PLACE(bool mIsSilo);
    SCFA_PACKED_PLACE(std::uint8_t mPad41_43[3]);
    SCFA_RETAIL_PLACE(Unit* mUnit);
    Sim* mSim;
    SCFA_RETAIL_PLACE(WeakPtr<Unit> mFocus);
    bool mBeingBuilt;
    std::uint8_t mPad11_13[3];
    float mUnknown14;
    float mUnknown18;
    float mDelta;
    SCFA_RETAIL_PLACE(fa::string mActionName);
    SCFA_RETAIL_PLACE(float mFractionComplete);
    SCFA_RETAIL_PLACE(bool mIsSilo);
    SCFA_RETAIL_PLACE(std::uint8_t mPad41_43[3]);
  };
} // namespace moho
