// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/misc/RangeExtractor.h"

namespace moho
{
  class CounterIntelExtractor : public RangeExtractor
  {
  public:
    ~CounterIntelExtractor() override;

    [[nodiscard]] bool Range(
      SRangeExtractionPayload* outRange,
      const RUnitBlueprint* unitBlueprint,
      const moho::math::Vector3f& center
    ) const override;

    [[nodiscard]] bool
    Extract(SRangeExtractionPayload* outRange, const UserEntity* userEntity, float interpolationAlpha) const override;
  };

#if SCFA_ARCH_X86
  SCFA_LAYOUT_ASSERT(sizeof(CounterIntelExtractor) == 0x04, "CounterIntelExtractor size must be 0x04");
#endif
} // namespace moho
