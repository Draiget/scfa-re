// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/task/CTask.h"

namespace moho
{
  class CAiAttackerImpl;

  /**
   * RTTI hierarchy evidence:
   * - Base `CTask` at +0x00.
   * - Size: 0x20 bytes.
   * - `CAiAttackerImpl*` lane at +0x1C (serializer/runtime evidence).
   */
  class MOHO_CLANG_EMPTY_BASE_LAYOUT LAiAttackerImpl : public CTask, public InstanceCounter<LAiAttackerImpl>
  {
  public:
    SCFA_TYPE_POOLED(
      LAiAttackerImpl
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Saves this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<LAiAttackerImpl>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members. Inlined into
     * `scfa::SerSaveLoadHelper<LAiAttackerImpl>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Initializes one detached AI attacker task shell and binds the owning
     * `CAiAttackerImpl` lane.
     */
    explicit LAiAttackerImpl(CAiAttackerImpl* owner);

    /**
     * Base teardown only: `InstanceCounter<LAiAttackerImpl>`'s -1, then the
     * base `CTask`.
     */
    ~LAiAttackerImpl() override;

    /**
     * Advances one frame on the owning attacker task-stage and returns
     * completion code `1`.
     */
    int Execute() override;

  public:
    SCFA_PACKED_PLACE(CAiAttackerImpl* cImpl); // +0x1C
    std::uint32_t mReserved18; // +0x18
    SCFA_RETAIL_PLACE(CAiAttackerImpl* cImpl); // +0x1C
  };

  SCFA_LAYOUT_ASSERT(offsetof(LAiAttackerImpl, cImpl) == 0x1C, "LAiAttackerImpl::cImpl offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(sizeof(LAiAttackerImpl) == 0x20, "LAiAttackerImpl size must be 0x20");
} // namespace moho
