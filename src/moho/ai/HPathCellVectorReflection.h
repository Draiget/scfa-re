// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/ai/CAiPathFinder.h"

namespace gpg
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::HPathCell>` — the
   * value-element sibling of `RVectorType<moho::SimArmy*>`. `HPathCell` is a
   * 4-byte packed path-grid cell, so the element (de)serialize lanes read/write
   * cell *values* through `moho::HPathCell::sType`.
   */
  template <>
  class RVectorType<moho::HPathCell> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RVectorType<moho::HPathCell>) == 0x68, "RVectorType<HPathCell> size must be 0x68");
  SCFA_LAYOUT_ASSERT(sizeof(fa::vector<moho::HPathCell>) == 0x10, "fa::vector<HPathCell> size must be 0x10");
} // namespace gpg

namespace moho
{
  /**
   * Constructs/preregisters the startup-owned reflection descriptor for
   * `std::vector<moho::HPathCell>` under `typeid(std::vector<HPathCell>)`.
   */
  [[nodiscard]] gpg::RType* register_HPathCellVectorType_00();

  /**
   * Registers `vector<HPathCell>` reflection.
   */
  void register_HPathCellVectorType();
} // namespace moho
