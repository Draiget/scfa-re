// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  enum EEconResource : std::int32_t
  {
    ECON_ENERGY = 0,
    ECON_MASS = 1,
  };

  SCFA_LAYOUT_ASSERT(sizeof(EEconResource) == 0x4, "EEconResource size must be 0x4");

  class EEconResourceTypeInfo final : public scfa::REnumType
  {
  public:
    /**
     * Preregisters the enum type descriptor for `EEconResource` with the reflection registry.
     */
    EEconResourceTypeInfo();

    ~EEconResourceTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    void AddEnums();
  };

  SCFA_LAYOUT_ASSERT(sizeof(EEconResourceTypeInfo) == 0x78, "EEconResourceTypeInfo size must be 0x78");

  /**
   * Constructs the static `EEconResourceTypeInfo` descriptor in place and returns it; construction preregisters
   * `EEconResource` with the reflection registry.
   */
  [[nodiscard]] scfa::REnumType* preregister_EEconResourceTypeInfo();
} // namespace moho
