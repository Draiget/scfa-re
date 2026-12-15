// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/serialization/SBlackListInfo.h"

namespace gpg
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::SBlackListInfo>`.
   */
  template <>
  class RVectorType<moho::SBlackListInfo> final : public gpg::RType, public gpg::RIndexed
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
    sizeof(RVectorType<moho::SBlackListInfo>) == 0x68,
    "RVectorType<SBlackListInfo> size must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(sizeof(fa::vector<moho::SBlackListInfo>) == 0x10, "fa::vector<SBlackListInfo> size must be 0x10");

  /**
   * Creates a typed `RRef` lane for one `SBlackListInfo` object pointer.
   */
  gpg::RRef* RRef_SBlackListInfo(gpg::RRef* outRef, moho::SBlackListInfo* value);

} // namespace gpg

namespace moho
{
  /**
   * Constructs/preregisters RTTI for `vector<SBlackListInfo>`.
   */
  [[nodiscard]] gpg::RType* register_SBlackListInfoVectorType_00();

  /**
   * Registers `vector<SBlackListInfo>` reflection.
   */
  void register_SBlackListInfoVectorType();
} // namespace moho
