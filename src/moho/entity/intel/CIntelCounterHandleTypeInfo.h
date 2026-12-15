// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CIntelCounterHandleTypeInfo : public gpg::RType
  {
  public:
    /**
     * Scalar deleting destructor thunk for CIntelCounterHandleTypeInfo.
     */
    ~CIntelCounterHandleTypeInfo() override;

    /**
     * Returns the reflection type label for CIntelCounterHandle.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Sets CIntelCounterHandle size metadata, registers CIntelPosHandle as
     * reflected base, and finalizes the reflected type.
     */
    void Init() override;

  private:
    /**
     * Adds CIntelPosHandle base metadata to the CIntelCounterHandle type.
     */
    static void AddBase_CIntelPosHandle(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CIntelCounterHandleTypeInfo) == 0x64, "CIntelCounterHandleTypeInfo size must be 0x64");
} // namespace moho
