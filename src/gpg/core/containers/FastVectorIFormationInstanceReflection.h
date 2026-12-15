// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/ai/IFormationInstance.h"

namespace gpg
{
  template <class T>
  class RFastVectorType;

  /**
   * Reflection/indexing adapter for
   * `gpg::fastvector<moho::IFormationInstance*>`.
   */
  template <>
  class RFastVectorType<moho::IFormationInstance*> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    /**
     * Constructs and preregisters the reflection descriptor for
     * `gpg::fastvector<moho::IFormationInstance*>`.
     */
    RFastVectorType();

    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::IFormationInstance*>) == 0x68,
    "RFastVectorType<Moho::IFormationInstance*> size must be 0x68"
  );

  /**
   * Constructs the `fastvector<moho::IFormationInstance*>` reflection
   * descriptor.
   */
  void register_RFastVectorType_IFormationInstance();
} // namespace gpg
