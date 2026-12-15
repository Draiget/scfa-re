// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitTeleportTask;

  class CUnitTeleportTaskTypeInfo final : public gpg::RType
  {
  public:
    CUnitTeleportTaskTypeInfo();

    ~CUnitTeleportTaskTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    /**
     * Placement-constructs one teleport-task runtime lane in caller storage
     * and returns typed reflection reference.
     */
    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  void register_CUnitTeleportTaskTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CUnitTeleportTaskTypeInfo) == 0x64, "CUnitTeleportTaskTypeInfo size must be 0x64");
} // namespace moho
