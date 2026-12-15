// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"
#include "legacy/containers/Vector.h"
#include "moho/sim/CIntelGrid.h"

namespace gpg
{
  template <class T>
  class RVectorType;

  /**
   * Reflection/indexing adapter for `fa::vector<moho::SDelayedSubVizInfo>`.
   */
  template <>
  class RVectorType<moho::SDelayedSubVizInfo> final : public gpg::RType, public gpg::RIndexed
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

  SCFA_LAYOUT_ASSERT(
    sizeof(RVectorType<moho::SDelayedSubVizInfo>) == 0x68,
    "RVectorType<SDelayedSubVizInfo> size must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(fa::vector<moho::SDelayedSubVizInfo>) == 0x10,
    "fa::vector<SDelayedSubVizInfo> size must be 0x10"
  );

  /**
   * Creates a typed `RRef` lane for one `SDelayedSubVizInfo` object pointer.
   */
  gpg::RRef* RRef_SDelayedSubVizInfo(gpg::RRef* outRef, moho::SDelayedSubVizInfo* value);
} // namespace gpg

namespace moho
{
  struct SDelayedSubVizInfoSerializer : gpg::SerSaveLoadHelper<SDelayedSubVizInfo>
  {};

  /**
   * Forces this translation unit's global `SDelayedSubVizInfoSerializer`
   * instance to link into the reflection bootstrap sequence.
   */
  void register_SDelayedSubVizInfoSerializer();

  /**
   * Constructs/preregisters reflection metadata for `SDelayedSubVizInfo`.
   */
  [[nodiscard]] gpg::RType* preregister_SDelayedSubVizInfoTypeInfo();

  [[nodiscard]] gpg::RType* register_SDelayedSubVizInfoVectorType();

  /**
   * Registers the delayed-sub-viz vector RTTI lane.
   */
  void register_SDelayedSubVizInfoVectorTypeStartup();
} // namespace moho
