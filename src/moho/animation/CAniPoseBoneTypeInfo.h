// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/animation/CAniPose.h"

namespace moho
{
  class CAniPoseBoneTypeInfo final : public gpg::RType
  {
  public:
    ~CAniPoseBoneTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    /**
     * Initializes reflection metadata for `CAniPoseBone` (`sizeof = 0x4C`).
     */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CAniPoseBoneTypeInfo) == 0x64, "CAniPoseBoneTypeInfo size must be 0x64");

  /**
   * Constructs/preregisters startup RTTI metadata for `CAniPoseBone`.
   */
  [[nodiscard]] gpg::RType* preregister_CAniPoseBoneTypeInfo();

  /**
   * Preregisters `CAniPoseBone` RTTI.
   */
  void register_CAniPoseBoneTypeInfo();

  /**
   * Constructs/preregisters startup RTTI metadata for
   * `gpg::fastvector<CAniPoseBone>`.
   */
  [[nodiscard]] gpg::RType* preregister_FastVectorCAniPoseBoneType();

  /**
   * Preregisters `fastvector<CAniPoseBone>` RTTI.
   */
  void register_FastVectorCAniPoseBoneType();
} // namespace moho

namespace gpg
{
  template <class T>
  class RFastVectorType;

  template <>
  class RFastVectorType<moho::CAniPoseBone> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    /**
     * Initializes reflected fast-vector size/version and serializer callbacks.
     */
    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::CAniPoseBone>) == 0x68,
    "RFastVectorType<CAniPoseBone> size must be 0x68"
  );
} // namespace gpg
