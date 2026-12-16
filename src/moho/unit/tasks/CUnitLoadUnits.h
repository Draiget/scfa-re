// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "legacy/containers/Vector.h"
#include "moho/ai/SPickUpInfo.h"
#include "moho/entity/Entity.h"
#include "moho/task/CCommandTask.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class RType;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class CUnitLoadUnits : public CCommandTask
  {
  public:
    static scfa::RType* sType;

    /**
     * Initializes one detached load-units task lane with empty pickup queue,
     * empty requested-unit set, and cleared runtime flags.
     */
    CUnitLoadUnits();

    /**
     * Initializes one parent-linked load-units task, copies requested units, binds transport mode flags, links unit-set
     * ownership in EntityDB, and starts transport-loading script/state.
     */
    CUnitLoadUnits(CCommandTask* parentTask, const EntitySetTemplate<Unit>& requestedUnits);

    /**
     * Stops transport-loading task state, clears waiting-formation lanes, aborts pending pickup units on failure paths,
     * and finalizes dispatch result/status.
     */
    ~CUnitLoadUnits() override;

    /**
     * Allocates one load-units task and forwards constructor arguments into
     * in-place construction.
     */
    [[nodiscard]] static CUnitLoadUnits*
    Create(CCommandTask* parentTask, const EntitySetTemplate<Unit>* requestedUnits);

    /**
     * Rebuilds pickup candidates, selects loadable units by transport slot availability, computes pickup center, and
     * submits pickup orders into transport AI.
     */
    void DoTask();

    /**
     * Executes the transport-loading task state machine across prepare/wait/ start/process/complete phases, including
     * teleporter checks and retry transitions.
     */
    int Execute() override;

    /**
     * Loads base task state, pickup queue lanes, requested-unit set, pickup
     * center, counters, and transport mode flags from archive storage.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves base task state, pickup queue lanes, requested-unit set, pickup
     * center, counters, and transport mode flags into archive storage.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

  public:
    SCFA_PACKED_PLACE(EntitySetTemplate<Unit> mRequestedUnits); // 0x40
    fa::vector<SPickUpInfo> mPickupQueue;    // 0x30
    SCFA_RETAIL_PLACE(EntitySetTemplate<Unit> mRequestedUnits); // 0x40
    moho::math::Vector3f mPickupCenter;                         // 0x68
    std::int32_t mReadyUnitCount;            // 0x74
    std::int32_t mLoadedUnitCount;           // 0x78
    std::int32_t mProcessingTicks;           // 0x7C
    bool mIsStagingPlatform;                 // 0x80
    bool mIsTeleporter;                      // 0x81
    bool mCompletedSuccessfully;             // 0x82
    std::uint8_t mPadding83_87[5];           // 0x83
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitLoadUnits) == 0x88, "CUnitLoadUnits size must be 0x88");
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mPickupQueue) == 0x30,
    "CUnitLoadUnits::mPickupQueue offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mRequestedUnits) == 0x40,
    "CUnitLoadUnits::mRequestedUnits offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mPickupCenter) == 0x68,
    "CUnitLoadUnits::mPickupCenter offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mReadyUnitCount) == 0x74,
    "CUnitLoadUnits::mReadyUnitCount offset must be 0x74"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mLoadedUnitCount) == 0x78,
    "CUnitLoadUnits::mLoadedUnitCount offset must be 0x78"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mProcessingTicks) == 0x7C,
    "CUnitLoadUnits::mProcessingTicks offset must be 0x7C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mIsStagingPlatform) == 0x80,
    "CUnitLoadUnits::mIsStagingPlatform offset must be 0x80"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mIsTeleporter) == 0x81,
    "CUnitLoadUnits::mIsTeleporter offset must be 0x81"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CUnitLoadUnits, mCompletedSuccessfully) == 0x82,
    "CUnitLoadUnits::mCompletedSuccessfully offset must be 0x82"
  );
} // namespace moho
