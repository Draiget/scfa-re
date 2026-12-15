// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include <cstddef>

#include "moho/task/CCommandTask.h"

namespace moho
{
  /**
   * Source hint: c:\work\rts\main\code\src\sim\AiUnitCommands.cpp
   *
   * Task representing a unit being built by a constructor.
   * Derives from CCommandTask; binary size is 0x30 (no extra fields).
   */
  class CUnitGetBuiltTask : public CCommandTask
  {
  public:
    SCFA_TYPE_POOLED(
      CUnitGetBuiltTask
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    /**
     * Loads the `CCommandTask` base. Inlined into
     * `gpg::SerSaveLoadHelper<CUnitGetBuiltTask>::Deserialize`.
     */
    void MemberDeserialize(gpg::ReadArchive* archive, int version, const gpg::RRef& ownerRef);

    /**
     * Saves the `CCommandTask` base. Inlined into
     * `gpg::SerSaveLoadHelper<CUnitGetBuiltTask>::Serialize`.
     */
    void MemberSerialize(gpg::WriteArchive* archive, int version, const gpg::RRef& ownerRef) const;

    /**
     * Tracks build completion for the owner unit and completes when the unit is
     * mobile and attached to a parent transporter/entity.
     */
    int Execute() override;

    CUnitGetBuiltTask();

    /**
     * Allocates one child built-task lane bound to the parent dispatch task
     * context by forwarding into `CCommandTask(parent)`.
     */
    explicit CUnitGetBuiltTask(CCommandTask* parent);

    /**
     * Runs `CCommandTask` teardown for the built-task lane; no extra fields
     * are owned here.
     */
    ~CUnitGetBuiltTask() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitGetBuiltTask) == 0x30, "CUnitGetBuiltTask size must be 0x30");
} // namespace moho
