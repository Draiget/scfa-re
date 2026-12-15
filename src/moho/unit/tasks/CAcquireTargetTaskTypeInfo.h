// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CAcquireTargetTask;

  class CAcquireTargetTaskTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Preregisters RTTI metadata for `CAcquireTargetTask`.
     */
    CAcquireTargetTaskTypeInfo();

    ~CAcquireTargetTaskTypeInfo() override;

    /**
     * Returns the reflected type name literal for `CAcquireTargetTask`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets the reflected size and wires base / allocator callbacks.
     */
    void Init() override;

    static void AddBase_CTask(gpg::RType* typeInfo);

    static void AddBase_ManyToOneListener_EProjectileImpactEvent(gpg::RType* typeInfo);

    static void AddBase_ManyToOneListener_ECollisionBeamEvent(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  /**
   * Constructs the global type-info owner and schedules process-exit cleanup.
   */
  void register_CAcquireTargetTaskTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CAcquireTargetTaskTypeInfo) == 0x64, "CAcquireTargetTaskTypeInfo size must be 0x64");
} // namespace moho
