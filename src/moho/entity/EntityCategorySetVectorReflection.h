// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/entity/EntityCategorySetTypeInfo.h"

namespace gpg
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::EntityCategorySet>`.
   */
  template <>
  class RVectorType<moho::EntityCategorySet> final : public gpg::RType, public gpg::RIndexed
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
    sizeof(RVectorType<moho::EntityCategorySet>) == 0x68,
    "RVectorType<EntityCategorySet> size must be 0x68"
  );

  SCFA_LAYOUT_ASSERT(
    sizeof(fa::vector<moho::EntityCategorySet>) == 0x10,
    "fa::vector<moho::EntityCategorySet> size must be 0x10"
  );
} // namespace gpg

namespace moho
{
  /**
   * Constructs and preregisters RTTI for `vector<EntityCategorySet>`.
   */
  [[nodiscard]] gpg::RType* register_EntityCategorySetVectorType();

  /**
   * Registers `vector<EntityCategorySet>` reflection.
   */
  void register_EntityCategorySetVectorTypeStartup();

  /**
   * Per-T canonical-template-helper binding for the engine-instantiated
   * `fa::vector<EntityCategorySet>::push_back(const&)` fast/slow-path body (40-byte element stride).
   */
  void PushBackEntityCategorySetVector(fa::vector<EntityCategorySet>& destination, const EntityCategorySet& value);
} // namespace moho
