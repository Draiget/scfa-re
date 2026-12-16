// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class PrefetchHandleBaseTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Constructs runtime type info and preregisters `PrefetchHandleBase`.
     */
    PrefetchHandleBaseTypeInfo();

    ~PrefetchHandleBaseTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(PrefetchHandleBaseTypeInfo) == 0x64, "PrefetchHandleBaseTypeInfo size must be 0x64");
} // namespace moho
