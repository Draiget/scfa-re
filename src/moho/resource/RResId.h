// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/String.h"

namespace moho
{
  /**
   * Reflection type init sets `sizeof(RResId) = 0x1C`.
   */
  struct RResId
  {
    /**
     * Saves this object's members. Inlined into
     * `gpg::SerSaveLoadHelper<RResId>::Serialize`.
     */
    void MemberSerialize(gpg::WriteArchive* archive);

    /**
     * Loads this object's members. Inlined into
     * `gpg::SerSaveLoadHelper<RResId>::Deserialize`.
     */
    void MemberDeserialize(gpg::ReadArchive* archive);

    static gpg::RType* sType;

    [[nodiscard]] static gpg::RType* StaticGetClass();

    fa::string name;
  };

  /**
   * Completes a resource path using the source-file directory and collapses
   * separator / `.` / `..` path segments into canonical form.
   */
  [[nodiscard]] fa::string RES_CompletePath(gpg::StrArg resourceName, gpg::StrArg sourceName);

  /**
   * Reflection descriptor for `RResId` with filename lexical semantics.
   */
  class RResIdType final : public gpg::RType
  {
  public:
    RResIdType();

    ~RResIdType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    bool SetLexical(const gpg::RRef& ref, const char* lexical) const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(offsetof(RResId, name) == 0x00, "RResId::name offset must be 0x00");
  SCFA_LAYOUT_ASSERT(sizeof(RResId) == 0x1C, "RResId size must be 0x1C");
  SCFA_LAYOUT_ASSERT(sizeof(RResIdType) == 0x64, "RResIdType size must be 0x64");
} // namespace moho
