// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitPatrolTask;

  /**
   * Type-info owner for `CUnitPatrolTask`.
   */
  class CUnitPatrolTaskTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override;
    void Init() override;

    /**
     * Registers `CCommandTask` as a reflected base at offset 0x00.
     */
    static void AddBase_CCommandTask(gpg::RType* typeInfo);

    /**
     * Registers `Listener<ECommandEvent>` as a reflected base at offset 0x34.
     */
    static void AddBase_Listener_ECommandEvent(gpg::RType* typeInfo);

    /**
     * Registers `Listener<EFormationdStatus>` as a reflected base at offset 0x44.
     */
    static void AddBase_Listener_EFormationdStatus(gpg::RType* typeInfo);
  };

  /**
   * Constructs/preregisters the startup `CUnitPatrolTaskTypeInfo` reflection
   * lane.
   */
  [[nodiscard]] gpg::RType* preregister_CUnitPatrolTaskTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CUnitPatrolTaskTypeInfo) == 0x64, "CUnitPatrolTaskTypeInfo size must be 0x64");
} // namespace moho
