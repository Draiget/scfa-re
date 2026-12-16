// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/core/reflection/Reflection.h"

namespace moho
{
  class RRuleGameRulesImplTypeInfo : public scfa::RType
  {
  public:
    /**
     * Constructs and preregisters the reflection descriptor for
     * `RRuleGameRulesImpl`.
     */
    RRuleGameRulesImplTypeInfo();

    /**
     * Scalar deleting destructor thunk for RRuleGameRulesImplTypeInfo.
     */
    ~RRuleGameRulesImplTypeInfo() override;

    /**
     * Returns the reflection type label for RRuleGameRulesImpl.
     */
    [[nodiscard]]
    const char* GetName() const override;

    /**
     * Sets RRuleGameRulesImpl size metadata, registers the RRuleGameRules base,
     * and finalizes reflection type setup.
     */
    void Init() override;

  private:
    /**
     * Registers RRuleGameRules as reflected base at subobject offset +0x00.
     */
    static void AddBase_RRuleGameRules(scfa::RType* typeInfo);
  };

  /**
   * Materializes and startup-registers `RRuleGameRulesImplTypeInfo`.
   */
  void register_RRuleGameRulesImplTypeInfoStartup();

  SCFA_LAYOUT_ASSERT(sizeof(RRuleGameRulesImplTypeInfo) == 0x64, "RRuleGameRulesImplTypeInfo size must be 0x64");
} // namespace moho
