// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"
#include "moho/misc/CountedObject.h"

namespace gpg
{
  class ReadArchive;
  class WriteArchive;
} // namespace gpg

namespace moho
{
  class CParticleTexture;
  template <class T>
  class RCountedPtrType;

  /**
   * Models one intrusive counted-pointer lane to `CParticleTexture` used by
   * world beam/particle payload serialization.
   */
  using CountedPtr_CParticleTexture = CountedPtr<CParticleTexture>;

  SCFA_LAYOUT_ASSERT(sizeof(CountedPtr_CParticleTexture) == 0x04, "CountedPtr_CParticleTexture size must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(CountedPtr_CParticleTexture, tex) == 0x00,
    "CountedPtr_CParticleTexture::tex offset must be 0x00"
  );

  template <>
  class RCountedPtrType<moho::CParticleTexture> final : public gpg::RType, public gpg::RIndexed
  {
  public:
    RCountedPtrType();
    ~RCountedPtrType() override;

    [[nodiscard]] const char* GetName() const override;
    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;
    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;
    [[nodiscard]] const gpg::RIndexed* IsPointer() const override;
    void Init() override;
    gpg::RRef SubscriptIndex(void* obj, int ind) const override;
    size_t GetCount(void* obj) const override;

    static void SerLoad(gpg::ReadArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
    static void SerSave(gpg::WriteArchive* archive, void* objectPtr, int version, gpg::RRef* ownerRef);
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(RCountedPtrType<moho::CParticleTexture>) == 0x68,
    "RCountedPtrType<CParticleTexture> size must be 0x68"
  );

  /**
   * Returns the raw particle-texture pointer lane from one counted-pointer
   * wrapper.
   */
  [[nodiscard]] CParticleTexture*
  GetCountedParticleTextureRawPointer(const CountedPtr_CParticleTexture& countedTexture) noexcept;

  /**
   * Releases one counted particle-texture pointer lane and clears it.
   */
  void ResetCountedParticleTexturePtr(CountedPtr_CParticleTexture& countedTexture) noexcept;

  /**
   * Rebinds one counted particle-texture pointer lane while preserving
   * intrusive reference-count semantics.
   */
  CountedPtr_CParticleTexture*
  AssignCountedParticleTexturePtr(CountedPtr_CParticleTexture* target, CParticleTexture* texture) noexcept;

  gpg::RType* preregister_CountedPtrCParticleTextureType();

  void register_CountedPtrCParticleTextureType();

  gpg::RType* preregister_FastVectorCountedPtrCParticleTextureType();

  void register_FastVectorCountedPtrCParticleTextureType();
} // namespace moho
