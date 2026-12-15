// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CEfxBeamTypeInfo final : public gpg::RType
  {
  public:
    ~CEfxBeamTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    void Init() override;

  private:
    static gpg::RRef NewRef();

    static gpg::RRef CtrRef(void* objectStorage);

    static void Delete(void* objectStorage);

    static void Destruct(void* objectStorage);

    static void AddBase_CEffectImpl(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CEfxBeamTypeInfo) == 0x64, "CEfxBeamTypeInfo size must be 0x64");

  /**
   * Constructs and preregisters startup RTTI metadata for `moho::CEfxBeam`.
   */
  gpg::RType* register_CEfxBeamTypeInfo_00();

  /**
   * Registers `CEfxBeam` RTTI bootstrap and installs process-exit cleanup.
   */
  void register_CEfxBeamTypeInfo();
} // namespace moho
