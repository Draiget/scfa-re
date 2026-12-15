// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/particles/SWorldParticle.h"

#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

  [[nodiscard]] gpg::RType* ResolveSWorldParticleBlendModeType()
  {
    return gpg::CachedLookup<moho::SWorldParticle::BlendMode>(moho::SWorldParticle::sBlendModeType);
  }

  [[nodiscard]] gpg::RType* ResolveSWorldParticleZModeType()
  {
    return gpg::CachedLookup<moho::SWorldParticle::ZMode>(moho::SWorldParticle::sZModeType);
  }
} // namespace

namespace moho
{
  /**
   * Initializes one world-particle payload with default resistance, size,
   * blend/z modes, texture lanes, and army-index sentinel.
   */
  SWorldParticle::SWorldParticle()
    : mDragEnabled(false)
    , mPadding01{}
    , mResistance(0.07f)
    , mPos{0.0f, 0.0f, 0.0f}
    , mDir{0.0f, 0.0f, 0.0f}
    , mAccel{0.0f, 0.0f, 0.0f}
    , mInterop(0.0f)
    , mLifetime(0.0f)
    , mFramerate(0.0f)
    , mValue1(0.0f)
    , mTextureSelection(0.0f)
    , mValue3(0.0f)
    , mRampSelection(0.0f)
    , mBeginSize(1.0f)
    , mEndSize(1.0f)
    , mAngle(0.0f)
    , mRotationCurve(0.0f)
    , mReserved54(0.0f)
    , mTexture{}
    , mRampTexture{}
    , mTypeTag()
    , mArmyIndex(-1)
    , mBlendMode(BlendMode::Mode3)
    , mZMode(ZMode::Mode0)
  {}

  void SWorldParticle::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->ReadBool(&mDragEnabled);
    archive->ReadFloat(&mResistance);
    archive->Read(gpg::RTypeOf<moho::math::Vector3<float>>(), &mPos, nullOwner);
    archive->Read(gpg::RTypeOf<moho::math::Vector3<float>>(), &mDir, nullOwner);
    archive->Read(gpg::RTypeOf<moho::math::Vector3<float>>(), &mAccel, nullOwner);
    archive->ReadFloat(&mInterop);
    archive->ReadFloat(&mLifetime);
    archive->ReadFloat(&mFramerate);
    archive->ReadFloat(&mValue1);
    archive->ReadFloat(&mTextureSelection);
    archive->ReadFloat(&mValue3);
    archive->ReadFloat(&mRampSelection);
    archive->ReadFloat(&mBeginSize);
    archive->ReadFloat(&mEndSize);
    archive->ReadFloat(&mAngle);
    archive->ReadFloat(&mRotationCurve);
    archive->ReadFloat(&mReserved54);
    archive->Read(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mTexture, nullOwner);
    archive->Read(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mRampTexture, nullOwner);
    archive->ReadString(&mTypeTag);
    archive->ReadInt(&mArmyIndex);
    archive->Read(ResolveSWorldParticleBlendModeType(), &mBlendMode, nullOwner);
    archive->Read(ResolveSWorldParticleZModeType(), &mZMode, nullOwner);
  }

  void SWorldParticle::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->WriteBool(mDragEnabled);
    archive->WriteFloat(mResistance);
    archive->Write(gpg::RTypeOf<moho::math::Vector3<float>>(), &mPos, nullOwner);
    archive->Write(gpg::RTypeOf<moho::math::Vector3<float>>(), &mDir, nullOwner);
    archive->Write(gpg::RTypeOf<moho::math::Vector3<float>>(), &mAccel, nullOwner);
    archive->WriteFloat(mInterop);
    archive->WriteFloat(mLifetime);
    archive->WriteFloat(mFramerate);
    archive->WriteFloat(mValue1);
    archive->WriteFloat(mTextureSelection);
    archive->WriteFloat(mValue3);
    archive->WriteFloat(mRampSelection);
    archive->WriteFloat(mBeginSize);
    archive->WriteFloat(mEndSize);
    archive->WriteFloat(mAngle);
    archive->WriteFloat(mRotationCurve);
    archive->WriteFloat(mReserved54);
    archive->Write(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mTexture, nullOwner);
    archive->Write(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mRampTexture, nullOwner);
    archive->WriteString(const_cast<fa::string*>(&mTypeTag));
    archive->WriteInt(mArmyIndex);
    archive->Write(ResolveSWorldParticleBlendModeType(), &mBlendMode, nullOwner);
    archive->Write(ResolveSWorldParticleZModeType(), &mZMode, nullOwner);
  }
} // namespace moho

namespace moho
{
  struct SWorldParticleSerializer : gpg::SerSaveLoadHelper<SWorldParticle>
  {};
} // namespace moho

namespace
{
  moho::SWorldParticleSerializer gSWorldParticleSerializer;
} // namespace
