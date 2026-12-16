// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <memory>
#include "legacy/containers/String.h"
#include "moho/misc/CountedObject.h"

namespace scfa
{
  class RType;
}

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class RD3DTextureResource;

  class CParticleTexture : public CountedObject
  {
  public:
    /**
     * Reads the texture path and builds a texture on it for an archive load, handed back unowned. Inlined into
     * `SerConstructHelper<CParticleTexture>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves the texture path. Inlined into
     * `SerSaveConstructHelper<CParticleTexture>::SaveConstructArgs`.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    using TextureResourceHandle = std::shared_ptr<RD3DTextureResource>;

    static scfa::RType* sType;

    explicit CParticleTexture(const char* texturePath);

    ~CParticleTexture() override;

    /**
     * boost::shared_ptr<RD3DTextureResource> & Lazily resolves one texture resource from device resources by path and
     * returns retained shared ownership.
     */
    TextureResourceHandle& GetTexture(TextureResourceHandle& outTexture);

  public:
    fa::string mTexturePath;                // +0x08
    TextureResourceHandle mTextureResource; // +0x24
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CParticleTexture::TextureResourceHandle) == 0x08,
    "CParticleTexture::TextureResourceHandle size must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CParticleTexture, mTexturePath) == 0x08,
    "CParticleTexture::mTexturePath offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CParticleTexture, mTextureResource) == 0x24,
    "CParticleTexture::mTextureResource offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CParticleTexture) == 0x2C, "CParticleTexture size must be 0x2C");
} // namespace moho
