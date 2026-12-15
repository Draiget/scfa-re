// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"
#include "moho/unit/core/IUnit.h"

namespace moho
{
  template <class T>
  class RWeakPtrType;

  /**
   * Constructs/preregisters RTTI metadata for `IUnit`.
   */
  [[nodiscard]] gpg::RType* preregister_IUnitTypeInfoStartup();

  /**
   * Constructs/preregisters RTTI metadata for `WeakPtr<IUnit>`.
   */
  [[nodiscard]] gpg::RType* preregister_WeakPtrIUnitTypeStartup();

  /**
   * Reflection helper specialization for `WeakPtr<IUnit>`.
   */
  template <>
  class RWeakPtrType<IUnit> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    /**
     * Builds/caches lexical type name `"WeakPtr<%s>"` from `IUnit` reflection type.
     */
    const char* GetName() const override;

    /**
     * Returns `"NULL"` for empty weak pointers, otherwise wraps pointee lexical with brackets.
     */
    fa::string GetLexical(const gpg::RRef& ref) const override;

    const gpg::RIndexed* IsIndexed() const override;

    const gpg::RIndexed* IsPointer() const override;

    /**
     * Initializes size/version and weak-pointer serialization callbacks.
     */
    void Init() override;

    /**
     * Returns element 0 as `RRef` (asserts on any other index).
     */
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    /**
     * Returns 1 only when weak pointer has a non-sentinel target.
     */
    size_t GetCount(void* obj) const override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RWeakPtrType<IUnit>) == 0x68, "RWeakPtrType<IUnit> size must be 0x68");
} // namespace moho

namespace gpg
{
  template <class T>
  class RFastVectorType;

  /**
   * Reflection helper specialization for `fastvector<WeakPtr<IUnit>>`.
   */
  template <>
  class RFastVectorType<moho::WeakPtr<moho::IUnit>> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    /**
     * Builds/caches lexical type name `"fastvector<%s>"` from `WeakPtr<IUnit>` reflection type.
     */
    const char* GetName() const override;

    /**
     * Appends vector size info to the base lexical string.
     */
    fa::string GetLexical(const gpg::RRef& ref) const override;

    const gpg::RIndexed* IsIndexed() const override;

    /**
     * Initializes size/version and vector serialization callbacks.
     */
    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::WeakPtr<moho::IUnit>>) == 0x68,
    "RFastVectorType<WeakPtr<IUnit>> size must be 0x68"
  );

  /**
   * Constructs/preregisters RTTI metadata for
   * `gpg::fastvector<moho::WeakPtr<moho::IUnit>>`.
   */
  [[nodiscard]] gpg::RType* preregister_FastVectorWeakPtrIUnitTypeStartup();
} // namespace gpg
