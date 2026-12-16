// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/serialization/SBlackListInfo.h"

namespace scfa
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::SBlackListInfo>`.
   */
  template <>
  class RVectorType<moho::SBlackListInfo> final : public scfa::RType, public scfa::RIndexed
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
    sizeof(RVectorType<moho::SBlackListInfo>) == 0x68,
    "RVectorType<SBlackListInfo> size must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(sizeof(fa::vector<moho::SBlackListInfo>) == 0x10, "fa::vector<SBlackListInfo> size must be 0x10");

  /**
   * Creates a typed `RRef` lane for one `SBlackListInfo` object pointer.
   */
  scfa::RRef* RRef_SBlackListInfo(scfa::RRef* outRef, moho::SBlackListInfo* value);

} // namespace scfa

namespace moho
{
  /**
   * Constructs/preregisters RTTI for `vector<SBlackListInfo>`.
   */
  [[nodiscard]] scfa::RType* register_SBlackListInfoVectorType_00();

  /**
   * Registers `vector<SBlackListInfo>` reflection.
   */
  void register_SBlackListInfoVectorType();
} // namespace moho
