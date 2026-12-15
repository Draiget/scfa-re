// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class LAiAttackerImpl;

  class LAiAttackerImplTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Preregisters `LAiAttackerImpl` RTTI into the reflection lookup table.
     */
    LAiAttackerImplTypeInfo();

    ~LAiAttackerImplTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    static void __stdcall AddBase_CTask(gpg::RType* typeInfo);

    /**
     * Allocates one `LAiAttackerImpl` and returns a reflection reference to
     * the constructed object.
     */
    static gpg::RRef NewRef();

    /**
     * Constructs one `LAiAttackerImpl` in caller-provided storage and returns
     * a reflection reference to it.
     */
    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  SCFA_LAYOUT_ASSERT(sizeof(LAiAttackerImplTypeInfo) == 0x64, "LAiAttackerImplTypeInfo size must be 0x64");

  /**
   * Constructs the `LAiAttackerImpl` type-info helper and installs process-exit
   * cleanup.
   */
  void register_LAiAttackerImplTypeInfo();
} // namespace moho
