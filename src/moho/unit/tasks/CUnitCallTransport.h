// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"
#include "moho/render/camera/VTransform.h"
#include "moho/task/CCommandTask.h"

namespace moho
{
  class Unit;

  class CUnitCallTransport : public CCommandTask
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitCallTransport
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    static scfa::RType* sType;

    /**
     * Initializes detached transport-call task state with identity transforms
     * and cleared weak-pointer/flag lanes.
     */
    CUnitCallTransport();

    /**
     * Initializes one transport-call task bound to `parentTask`, stores the requested transport weak pointer, snapshots
     * source/destination transform lanes from transport position, and sets call-transport state flags.
     */
    CUnitCallTransport(CCommandTask* parentTask, Unit* transportUnit);

    /**
     * Tears down transport-call state, clears owner-unit transport flags,
     * finalizes dispatch result, and unlinks the target transport weak pointer.
     */
    ~CUnitCallTransport() override;

    /**
     * Loads base command-task state, transport weak pointer, beamup flags, and
     * two transform lanes for one `CUnitCallTransport` object.
     */
    void MemberDeserialize(scfa::ReadArchive* archive, int version, const scfa::RRef& ownerRef);

    /**
     * Saves base command-task state, transport weak pointer, beamup flags, and
     * two transform lanes for one `CUnitCallTransport` object.
     */
    void MemberSerialize(scfa::WriteArchive* archive, int version, const scfa::RRef& ownerRef) const;

    /**
     * Runs transport-call state transitions from pickup staging through beamup
     * interpolation and final transport attach handoff.
     */
    int Execute() override;

  public:
    WeakPtr<Unit> mTargetTransportUnit;  // 0x30
    bool mHasBeamupDestination;          // 0x38
    std::uint8_t mPadding39[3];          // 0x39
    float mBeamupTime;                   // 0x3C
    VTransform mSourceTransform;         // 0x40
    VTransform mDestinationTransform;    // 0x5C
    std::int32_t mArrivalTickOrSequence; // 0x78
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitCallTransport) == 0x7C, "CUnitCallTransport size must be 0x7C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCallTransport, mTargetTransportUnit) == 0x30,
    "CUnitCallTransport::mTargetTransportUnit offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCallTransport, mHasBeamupDestination) == 0x38,
    "CUnitCallTransport::mHasBeamupDestination offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCallTransport, mBeamupTime) == 0x3C,
    "CUnitCallTransport::mBeamupTime offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCallTransport, mSourceTransform) == 0x40,
    "CUnitCallTransport::mSourceTransform offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCallTransport, mDestinationTransform) == 0x5C,
    "CUnitCallTransport::mDestinationTransform offset must be 0x5C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitCallTransport, mArrivalTickOrSequence) == 0x78,
    "CUnitCallTransport::mArrivalTickOrSequence offset must be 0x78"
  );

  /**
   * Validates one candidate transport unit and allocates a `CUnitCallTransport` task for `parentTask`; emits a warning
   * when the candidate cannot serve as transport.
   */
  void NewCallTransportCommand(CCommandTask* parentTask, Unit* transportUnit);
} // namespace moho

namespace scfa
{
} // namespace scfa
