// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace gpg
{
  class SerConstructResult;
  class SerSaveConstructArgsResult;
} // namespace gpg

namespace moho
{
  class CUnitCommandQueueTypeInfo : public gpg::RType
  {
  public:
    CUnitCommandQueueTypeInfo();

    ~CUnitCommandQueueTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    static void AddBase_Broadcaster_EUnitCommandQueueStatus(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CUnitCommandQueueTypeInfo) == 0x64, "CUnitCommandQueueTypeInfo size must be 0x64");

  void register_CUnitCommandQueueTypeInfo();
} // namespace moho
