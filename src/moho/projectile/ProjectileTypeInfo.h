// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class ProjectileTypeInfo final : public scfa::RType
  {
  public:
    ProjectileTypeInfo();

    ~ProjectileTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    static void AddBase_Entity(scfa::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(ProjectileTypeInfo) == 0x64, "ProjectileTypeInfo size must be 0x64");

  /**
   * Constructs the startup `ProjectileTypeInfo` object.
   */
  void register_ProjectileTypeInfo();
} // namespace moho
