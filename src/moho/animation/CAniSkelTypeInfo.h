// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CAniSkelTypeInfo : public gpg::RType
  {
  public:
    ~CAniSkelTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    /**
     * Initializes reflection metadata for `CAniSkel` (`sizeof = 0x2C`).
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAniSkelTypeInfo) == 0x64, "CAniSkelTypeInfo size must be 0x64");

  /**
   * Constructs/preregisters startup RTTI metadata for `CAniSkel`.
   */
  [[nodiscard]] gpg::RType* preregister_CAniSkelTypeInfo();

  /**
   * Preregisters `CAniSkel` RTTI.
   */
  void register_CAniSkelTypeInfo();
} // namespace moho
