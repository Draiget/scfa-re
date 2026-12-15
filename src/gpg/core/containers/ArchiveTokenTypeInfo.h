// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace gpg
{
  class ArchiveTokenTypeInfo final : public gpg::REnumType
  {
  public:
    ArchiveTokenTypeInfo();

    ~ArchiveTokenTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    void AddEnums();
  };

  SCFA_LAYOUT_ASSERT(sizeof(ArchiveTokenTypeInfo) == 0x78, "ArchiveTokenTypeInfo size must be 0x78");

  /**
   * Runs preregistration for `ArchiveTokenTypeInfo` and installs exit cleanup.
   */
  void register_ArchiveTokenTypeInfoStartup();
} // namespace gpg
