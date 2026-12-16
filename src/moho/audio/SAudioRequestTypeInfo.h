// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  struct SAudioRequest;

  class SAudioRequestTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Constructs and preregisters `SAudioRequest` reflection type metadata.
     */
    SAudioRequestTypeInfo();

    ~SAudioRequestTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  void register_SAudioRequestTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(SAudioRequestTypeInfo) == 0x64, "SAudioRequestTypeInfo size must be 0x64");
} // namespace moho
