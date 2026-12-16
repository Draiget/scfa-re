// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"
#include "moho/particles/SWorldBeam.h"

namespace moho
{
  /**
   * Constructs and preregisters reflection metadata for `SWorldBeam::BlendMode`.
   */
  class SWorldBeam_BlendModeTypeInfo final : public scfa::REnumType
  {
  public:
    SWorldBeam_BlendModeTypeInfo();

    ~SWorldBeam_BlendModeTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWorldBeam_BlendModeTypeInfo) == 0x78, "SWorldBeam_BlendModeTypeInfo size must be 0x78");

  /**
   * Constructs and preregisters the cached `SWorldBeam::BlendMode` reflection descriptor.
   */
  void register_SWorldBeam_BlendModeTypeInfo();

  /**
   * Constructs and preregisters reflection metadata for `SWorldBeam`.
   */
  class SWorldBeamTypeInfo final : public scfa::RType
  {
  public:
    SWorldBeamTypeInfo();

    ~SWorldBeamTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWorldBeamTypeInfo) == 0x64, "SWorldBeamTypeInfo size must be 0x64");

  /**
   * Constructs and preregisters the cached `SWorldBeam` reflection descriptor.
   */
  void register_SWorldBeamTypeInfo();
} // namespace moho
