// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/resource/CParticleTexture.h"

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  gpg::RType* CParticleTexture::sType = nullptr;

  CParticleTexture::CParticleTexture(
    const char* const texturePath
  )
    : CountedObject()
    , mTexturePath()
    , mTextureResource()
  {
    mTexturePath.assign_owned(texturePath != nullptr ? texturePath : "");
  }

  CParticleTexture::~CParticleTexture()
  {
    mTextureResource.reset();
    mTexturePath.tidy(true, 0u);
  }

} // namespace moho

namespace moho
{
  void CParticleTexture::MemberConstruct(
    gpg::ReadArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    fa::string path;
    archive.ReadString(&path);
    result.SetUnowned(gpg::MakeRRef(new CParticleTexture(path.c_str())), 1u);
  }

  void CParticleTexture::MemberSaveConstructArgs(
    gpg::WriteArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerSaveConstructArgsResult& result
  )
  {
    archive.WriteString(&mTexturePath);
    result.SetUnowned(1u);
  }

  struct CParticleTextureSaveConstruct : gpg::SerSaveConstructHelper<CParticleTexture>
  {};

  struct CParticleTextureConstruct : gpg::SerConstructHelper<CParticleTexture>
  {};
} // namespace moho

namespace
{
  moho::CParticleTextureSaveConstruct gCParticleTextureSaveConstruct;

  moho::CParticleTextureConstruct gCParticleTextureConstruct;
} // namespace
