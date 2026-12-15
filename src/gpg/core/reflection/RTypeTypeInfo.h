// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include "gpg/core/reflection/Reflection.h"

namespace gpg
{
  class RTypeTypeInfo final : public gpg::RType
  {
  public:
    RTypeTypeInfo();
    ~RTypeTypeInfo() override;
    [[nodiscard]] const char* GetName() const override;
    void Init() override;

    /**
     * Registers `RObject` as `RType`'s reflected base at offset 0.
     */
    static void AddBase_RObject(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(RTypeTypeInfo) == 0x64, "RTypeTypeInfo size must be 0x64");

  void register_RTypeTypeInfoStartup();
} // namespace gpg
