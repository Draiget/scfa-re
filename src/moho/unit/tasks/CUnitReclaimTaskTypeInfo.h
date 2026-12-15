// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitReclaimTaskTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Returns the reflected type name literal for `CUnitReclaimTask`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reclaim-task reflected size/callback lanes, registers reflected base
     * slices, and finalizes type-info initialization.
     */
    void Init() override;

    /**
     * Assigns all lifecycle callbacks (`NewRef`, `CtrRef`, delete, destruct)
     * to one reclaim-task type descriptor.
     */
    static gpg::RType* AssignAllLifecycleCallbacks(gpg::RType* typeInfo);

    /**
     * Assigns constructor-lane callbacks (`NewRef`, `CtrRef`) to one reclaim-task
     * type descriptor.
     */
    static gpg::RType* AssignCtorCallbacks(gpg::RType* typeInfo);

    /**
     * Assigns destructor-lane callbacks (delete + in-place destruct) to one
     * reclaim-task type descriptor.
     */
    static gpg::RType* AssignDtorCallbacks(gpg::RType* typeInfo);

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static void __stdcall AddBase_Listener_ECommandEvent(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitReclaimTaskTypeInfo) == 0x64, "CUnitReclaimTaskTypeInfo size must be 0x64");
} // namespace moho
