// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/unit/core/IUnit.h"

namespace gpg
{
  template <class T>
  class RFastVectorType;

  /**
   * Reflection/indexing adapter for `gpg::fastvector<moho::EntId>`.
   *
   * Every element access this adapter performs, though, treats storage as a
   * flat array of 4-byte words -- the exact layout
   * `RFastVectorType<unsigned int>` uses. That is why the linker folds this
   * class's `SetCount` and `SerLoad` resize call into the very same compiled
   * body as `gpg::FastVectorUIntResize`.
   */
  template <>
  class RFastVectorType<moho::EntId> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    /**
     * Constructs and preregisters the reflection descriptor for
     * `gpg::fastvector<moho::EntId>`.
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

  SCFA_LAYOUT_ASSERT(sizeof(RFastVectorType<moho::EntId>) == 0x68, "RFastVectorType<Moho::EntId> size must be 0x68");

  /**
   * Constructs the `fastvector<moho::EntId>` reflection descriptor.
   */
  void register_RFastVectorType_EntId();
} // namespace gpg
