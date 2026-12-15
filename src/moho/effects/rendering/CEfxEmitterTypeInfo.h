// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  /**
   * Reflection TypeInfo descriptor for `moho::CEfxEmitter`.
   * Inherits `gpg::RType` and registers lifetime/reflection
   * callbacks for the emitter effect type.
   */
  class CEfxEmitterTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters RTTI ownership for `CEfxEmitter`.
     */
    CEfxEmitterTypeInfo();

    /**
     * Releases reflected base/field vectors for `CEfxEmitterTypeInfo`.
     */
    ~CEfxEmitterTypeInfo() override;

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

  SCFA_LAYOUT_ASSERT(sizeof(CEfxEmitterTypeInfo) == 0x64, "CEfxEmitterTypeInfo size must be 0x64");

  /**
   * Constructs and preregisters startup RTTI metadata for `moho::CEfxEmitter`.
   */
  gpg::RType* register_CEfxEmitterTypeInfo_00();

  /**
   * Registers `CEfxEmitter` RTTI bootstrap and installs process-exit cleanup.
   */
  void register_CEfxEmitterTypeInfoStartup();
} // namespace moho
