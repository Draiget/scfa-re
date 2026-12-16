// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"
#include "moho/ai/ECompareType.h"

namespace moho
{
  class ECompareTypeTypeInfo final : public scfa::REnumType
  {
  public:
    ~ECompareTypeTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    void AddEnums();
  };

  SCFA_LAYOUT_ASSERT(sizeof(ECompareTypeTypeInfo) == 0x78, "ECompareTypeTypeInfo size must be 0x78");

  /**
   * Constructs startup-owned `ECompareTypeTypeInfo` storage and preregisters RTTI.
   */
  [[nodiscard]] scfa::REnumType* preregister_ECompareTypeTypeInfo();

  /**
   * Runs preregistration for `ECompareTypeTypeInfo`.
   */
  void register_ECompareTypeTypeInfoStartup();
} // namespace moho
