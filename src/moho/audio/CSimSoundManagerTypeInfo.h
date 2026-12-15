// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CSimSoundManagerTypeInfo : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters `CSimSoundManager` reflection type metadata.
     */
    CSimSoundManagerTypeInfo();

    ~CSimSoundManagerTypeInfo() override;

    /**
     * Returns reflection type-name literal for `CSimSoundManager`.
     */
    [[nodiscard]] const char* GetName() const override;

    /**
     * Initializes reflection metadata for `CSimSoundManager` (`sizeof = 0x720`)
     * and registers `ISoundManager` as base metadata.
     */
    void Init() override;

  private:
    /**
     * Registers `ISoundManager` as reflection base at subobject offset `0`.
     */
    static void AddBase_ISoundManager(gpg::RType* typeInfo);
  };

  /**
   * Forces `CSimSoundManagerTypeInfo` startup construction and installs
   * `atexit` cleanup.
   */
  void register_CSimSoundManagerTypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(CSimSoundManagerTypeInfo) == 0x64, "CSimSoundManagerTypeInfo size must be 0x64");
} // namespace moho
