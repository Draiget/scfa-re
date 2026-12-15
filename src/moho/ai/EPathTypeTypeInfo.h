// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace gpg
{
  class ReadArchive;
  struct SerHelperBase;
  class WriteArchive;
} // namespace gpg

namespace moho
{
  class EPathTypeTypeInfo : public gpg::REnumType
  {
  public:
    /**
     * Runs the `gpg::REnumType` base constructor. Byte-identical shape to
     * `EAiNavigatorStatusTypeInfo::EAiNavigatorStatusTypeInfo`: the class declared no constructor.
     */
    EPathTypeTypeInfo();

    ~EPathTypeTypeInfo() override;

    /**
     * Returns the reflection type name literal for `EPathType`.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Writes enum width and finalizes metadata.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(EPathTypeTypeInfo) == 0x78, "EPathTypeTypeInfo size must be 0x78");

  /**
   * Constructs/preregisters startup RTTI descriptor for `EPathType`.
   */
  void register_EPathTypeTypeInfo();
} // namespace moho
