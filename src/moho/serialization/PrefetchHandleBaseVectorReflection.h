// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/serialization/PrefetchHandleBase.h"

namespace scfa
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::PrefetchHandleBase>`.
   */
  template <>
  class RVectorType<moho::PrefetchHandleBase> final : public scfa::RType, public scfa::RIndexed
  {
  public:
    ~RVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const scfa::RRef& ref) const override;

    [[nodiscard]] const scfa::RIndexed* IsIndexed() const override;

    void Init() override;

    scfa::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RVectorType<moho::PrefetchHandleBase>) == 0x68,
    "RVectorType<PrefetchHandleBase> size must be 0x68"
  );

  RRef* RRef_PrefetchHandleBase(RRef* outRef, moho::PrefetchHandleBase* value);

  [[nodiscard]] RType* ResolvePrefetchHandleBaseVectorType();
} // namespace scfa
