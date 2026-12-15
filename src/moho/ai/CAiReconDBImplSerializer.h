// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class SReconKeyTypeInfo : public gpg::RType
  {
  public:
    /**
     * Releases reflected base/field vectors and runs scalar-delete thunk lane.
     */
    ~SReconKeyTypeInfo() override;

    /**
     * Returns reflection type name for `SReconKey`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Sets reflection payload size and finalizes `gpg::RType` init path.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SReconKeyTypeInfo) == 0x64, "SReconKeyTypeInfo size must be 0x64");

  /**
   * Preregisters `SReconKey` RTTI.
   */
  void register_SReconKeyTypeInfo();

} // namespace moho
