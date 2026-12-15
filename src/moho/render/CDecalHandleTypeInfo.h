// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class CDecalHandleTypeInfo : public gpg::RType
  {
  public:
    /**
     * Initializes the base `gpg::RType` lane, installs the `CDecalHandleTypeInfo` vtable, and pre-registers this type
     * against `typeid(CDecalHandle)` into the gpg pre-RType map.
     */
    CDecalHandleTypeInfo();

    ~CDecalHandleTypeInfo() override;

    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Sets `CDecalHandle` size metadata and hook function pointers for
     * reflection construction/destruction lanes, then finalizes the type.
     */
    void Init() override;

  private:
    /**
     * Registers `CScriptObject` as base metadata at subobject offset `0`.
     */
    static void AddBase_CScriptObject(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(CDecalHandleTypeInfo) == 0x64, "CDecalHandleTypeInfo size must be 0x64");
  /**
   * Constructs and pre-registers the CDecalHandle type descriptor.
   */
  void register_CDecalHandleTypeInfo();
} // namespace moho
