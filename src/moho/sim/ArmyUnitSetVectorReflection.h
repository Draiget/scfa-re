// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/entity/Entity.h"

namespace gpg
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::EntitySetTemplate<moho::Unit>>`.
   */
  template <>
  class RVectorType<moho::EntitySetTemplate<moho::Unit>> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    /**
     * Tears down one `RVectorType<EntitySetTemplate<Unit>>` descriptor and
     * releases inherited `gpg::RType` reflection storage lanes.
     */
    ~RVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    /**
     * Appends the element count to the base `RType::GetLexical` text.
     */
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;
    void Init() override;

    /**
     * (`gpg::RIndexed` sub-vtable).
     */
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    /**
     * +0x8 (`gpg::RIndexed` sub-vtable).
     */
    void SetCount(void* obj, int count) const override;

  private:
    // Canonical RVectorType<T> callbacks; emitted template addresses are
    // documented in the reconstruction report.
    static void SerLoad(ReadArchive* archive, void* objectPtr, int version, RRef* ownerRef);
    static void SerSave(WriteArchive* archive, void* objectPtr, int version, RRef* ownerRef);
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RVectorType<moho::EntitySetTemplate<moho::Unit>>) == 0x68,
    "RVectorType<EntitySetTemplate<Unit>> size must be 0x68"
  );

  /**
   * Builds one reflected, dynamically-typed reference for `EntitySetTemplate<Unit>`, adjusting for multiple inheritance
   * via `IsDerivedFrom` when the dynamic type differs from the base.
   */
  gpg::RRef* MakeUnitSetDerivedRef(gpg::RRef* outRef, moho::EntitySetTemplate<moho::Unit>* value);

  [[nodiscard]] gpg::RType* ResolveEntitySetTemplateUnitVectorType();
} // namespace gpg

namespace moho
{
  /**
   * Constructs/preregisters RTTI for `vector<EntitySetTemplate<Unit>>`.
   */
  [[nodiscard]] gpg::RType* register_EntitySetTemplateUnitVectorType();

  /**
   * Registers `vector<EntitySetTemplate<Unit>>` reflection.
   */
  void register_EntitySetTemplateUnitVectorTypeStartup();
} // namespace moho
