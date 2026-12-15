// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  struct SOCellPos;
} // namespace moho

namespace gpg
{
  template <class T>
  class RFastVectorType;

  /**
   * Reflection/indexing adapter for `gpg::fastvector<unsigned int>`.
   */
  template <>
  class RFastVectorType<unsigned int> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    /**
     * Constructs and preregisters the reflection descriptor for
     * `gpg::fastvector<unsigned int>`.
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

  SCFA_LAYOUT_ASSERT(sizeof(RFastVectorType<unsigned int>) == 0x68, "RFastVectorType<unsigned int> size must be 0x68");

  /**
   * Constructs the `fastvector<unsigned int>` reflection descriptor.
   */
  void register_RFastVectorType_uint();

  [[nodiscard]] RType* ResolveFastVectorUIntType();

  /** Resizes reflected dword-array fastvector storage and fills newly appended lanes with `*fillValue`. */
  void FastVectorUIntResize(const unsigned int* fillValue, unsigned int newSize, void* objectStorage);

  /** Resizes reflected `moho::SOCellPos` fastvector storage and fills newly appended lanes with `*fillValue`. */
  void FastVectorSOCellPosResize(const moho::SOCellPos* fillValue, unsigned int newSize, void* objectStorage);
} // namespace gpg
