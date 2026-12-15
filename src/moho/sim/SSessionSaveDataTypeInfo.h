// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class SSessionSaveDataTypeInfo final : public gpg::RType
  {
  public:
    SSessionSaveDataTypeInfo();

    ~SSessionSaveDataTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);
  };

  SCFA_LAYOUT_ASSERT(sizeof(SSessionSaveDataTypeInfo) == 0x64, "SSessionSaveDataTypeInfo size must be 0x64");

  void register_SSessionSaveDataTypeInfoStartup();
} // namespace moho
