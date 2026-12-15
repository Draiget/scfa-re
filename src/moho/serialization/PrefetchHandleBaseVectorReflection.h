// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/serialization/PrefetchHandleBase.h"

namespace gpg
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::PrefetchHandleBase>`.
   */
  template <>
  class RVectorType<moho::PrefetchHandleBase> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RVectorType<moho::PrefetchHandleBase>) == 0x68,
    "RVectorType<PrefetchHandleBase> size must be 0x68"
  );

  RRef* RRef_PrefetchHandleBase(RRef* outRef, moho::PrefetchHandleBase* value);

  [[nodiscard]] RType* ResolvePrefetchHandleBaseVectorType();
} // namespace gpg
