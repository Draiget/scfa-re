// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/sim/SOCellPos.h"

namespace gpg
{
  template <class T>
  class RFastVectorType;

  /**
   * Reflection/indexing adapter for `gpg::fastvector<moho::SOCellPos>`. Unlike
   * the `EntId` sibling, `moho::SOCellPos` is a real struct
   * (moho/sim/SOCellPos.h) with its own `static gpg::RType* sType` cache slot,
   * so this adapter's GetName/SerLoad/SerSave read/write that member directly,
   * no name-keyed workaround needed.
   */
  template <>
  class RFastVectorType<moho::SOCellPos> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    /**
     * Constructs and preregisters the reflection descriptor for
     * `gpg::fastvector<moho::SOCellPos>`.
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
    sizeof(RFastVectorType<moho::SOCellPos>) == 0x68,
    "RFastVectorType<Moho::SOCellPos> size must be 0x68"
  );

  /**
   * Constructs the `fastvector<moho::SOCellPos>` reflection descriptor.
   */
  void register_RFastVectorType_SOCellPos();
} // namespace gpg
