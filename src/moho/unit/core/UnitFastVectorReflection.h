// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/containers/FastVector.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class Entity;
  class ReconBlip;
} // namespace moho

namespace gpg
{
  template <class T>
  class RFastVectorType;

  template <>
  class RFastVectorType<moho::WeakPtr<moho::Entity>> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::WeakPtr<moho::Entity>>) == 0x68,
    "RFastVectorType<WeakPtr<Entity>> size must be 0x68"
  );

  template <>
  class RFastVectorType<moho::ReconBlip*> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~RFastVectorType() override;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RFastVectorType<moho::ReconBlip*>) == 0x68,
    "RFastVectorType<ReconBlip*> size must be 0x68"
  );
} // namespace gpg

namespace moho
{
  /**
   * Constructs/preregisters RTTI for `fastvector<WeakPtr<Entity>>`.
   */
  [[nodiscard]] gpg::RType* register_FastVectorWeakPtrEntityType_00();

  /**
   * Registers `fastvector<WeakPtr<Entity>>` reflection.
   */
  void register_FastVectorWeakPtrEntityType();

  /**
   * Constructs/preregisters RTTI for `fastvector<ReconBlip*>`.
   */
  [[nodiscard]] gpg::RType* register_FastVectorReconBlipPtrType_00();

  /**
   * Registers `fastvector<ReconBlip*>` reflection.
   */
  void register_FastVectorReconBlipPtrType();
} // namespace moho
