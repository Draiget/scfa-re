// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitMoveTask;

  /**
   * Type-info owner for `CUnitMoveTask`.
   */
  class CUnitMoveTaskTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets move-task reflected size/callback lanes, registers reflected base
     * slices, and finalizes type-info initialization.
     */
    void Init() override;

    /**
     * Allocates one `CUnitMoveTask` and returns a typed reflection ref.
     */
    static gpg::RRef NewRef();

    /**
     * Placement-constructs one `CUnitMoveTask` in caller storage and returns
     * a typed reflection ref.
     */
    static gpg::RRef CtrRef(void* objectStorage);

  private:
    /**
     * Assigns all lifecycle callbacks (`NewRef`, `CtrRef`, delete, destruct)
     * onto one move-task type descriptor.
     */
    static void AssignAllLifecycleCallbacks(CUnitMoveTaskTypeInfo& typeInfo);

    /**
     * Assigns constructor-lane callbacks (`NewRef`, `CtrRef`) to one move-task
     * type descriptor.
     */
    static void AssignCtorCallbacks(CUnitMoveTaskTypeInfo& typeInfo);

    /**
     * Assigns destructor-lane callbacks (delete + in-place destruct) to one
     * move-task type descriptor.
     */
    static void AssignDtorCallbacks(CUnitMoveTaskTypeInfo& typeInfo);

    /**
     * Registers the `CCommandTask` primary base at offset 0.
     */
    static void AddBase_CCommandTask(gpg::RType* typeInfo);

    /**
     * Registers the `Listener<EAiNavigatorEvent>` sub-object base at +0x34.
     */
    static void AddBase_Listener_EAiNavigatorEvent(gpg::RType* typeInfo);

    /**
     * Registers the `Listener<EFormationdStatus>` sub-object base at +0x44.
     */
    static void AddBase_Listener_EFormationdStatus(gpg::RType* typeInfo);

    /**
     * Registers the `Listener<ECommandEvent>` sub-object base at +0x54.
     */
    static void AddBase_Listener_ECommandEvent(gpg::RType* typeInfo);
  };

  /**
   * Constructs/preregisters the startup `CUnitMoveTaskTypeInfo` reflection
   * lane.
   */
  [[nodiscard]] gpg::RType* preregister_CUnitMoveTaskTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CUnitMoveTaskTypeInfo) == 0x64, "CUnitMoveTaskTypeInfo size must be 0x64");
} // namespace moho
