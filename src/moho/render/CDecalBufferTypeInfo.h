// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class CDecalBufferTypeInfo : public scfa::RType
  {
  public:
    ~CDecalBufferTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Sets `CDecalBuffer` size metadata and reflection allocation/deallocation
     * callback lanes, then finalizes the type.
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CDecalBufferTypeInfo) == 0x64, "CDecalBufferTypeInfo size must be 0x64");
} // namespace moho
