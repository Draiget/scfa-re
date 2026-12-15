// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/misc/RangeExtractor.h"

namespace moho
{
  class SonarExtractor : public RangeExtractor
  {
  public:
    ~SonarExtractor() override;

    [[nodiscard]] bool Range(
      SRangeExtractionPayload* outRange,
      const RUnitBlueprint* unitBlueprint,
      const moho::math::Vector3f& center
    ) const override;

    [[nodiscard]] bool
    Extract(SRangeExtractionPayload* outRange, const UserEntity* userEntity, float interpolationAlpha) const override;
  };

#if SCFA_ARCH_X86
  SCFA_LAYOUT_ASSERT(sizeof(SonarExtractor) == 0x04, "SonarExtractor size must be 0x04");
#endif
} // namespace moho
