// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/ai/IAiSiloBuild.h"

namespace moho
{
  class ESiloTypeTypeInfo final : public scfa::REnumType
  {
  public:
    ~ESiloTypeTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(ESiloTypeTypeInfo) == 0x78, "ESiloTypeTypeInfo size must be 0x78");

  /**
   * Constructs/preregisters startup-owned RTTI descriptor storage for
   * `ESiloType`.
   */
  [[nodiscard]] scfa::REnumType* preregister_ESiloTypeTypeInfo();

  /**
   * Runs `ESiloType` typeinfo preregistration.
   */
  void register_ESiloTypeTypeInfo();
} // namespace moho
