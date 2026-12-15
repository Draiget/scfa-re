// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CUnitPodAssist;

  class CUnitPodAssistTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Preregisters `CUnitPodAssist` RTTI into the reflection lookup table.
     */
    CUnitPodAssistTypeInfo();

    ~CUnitPodAssistTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    static void __stdcall AddBase_CCommandTask(gpg::RType* typeInfo);

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  /**
   * Constructs startup-owned `CUnitPodAssistTypeInfo`.
   */
  void register_CUnitPodAssistTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CUnitPodAssistTypeInfo) == 0x64, "CUnitPodAssistTypeInfo size must be 0x64");
} // namespace moho
