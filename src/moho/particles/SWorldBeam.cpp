// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/particles/SWorldBeam.h"

#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{

  [[nodiscard]] gpg::RType* ResolveSWorldBeamBlendModeType()
  {
    return gpg::CachedLookup<moho::SWorldBeam::BlendMode>(moho::SWorldBeam::sBlendModeType);
  }

  void InitializeIdentityBeamTransform(
    moho::VTransform& transform
  ) noexcept
  {
    transform.orient_.w = 1.0f;
    transform.orient_.x = 0.0f;
    transform.orient_.y = 0.0f;
    transform.orient_.z = 0.0f;
    transform.pos_.x = 0.0f;
    transform.pos_.y = 0.0f;
    transform.pos_.z = 0.0f;
  }
} // namespace

namespace moho
{
  SWorldBeam::SWorldBeam()
  {
    InitializeIdentityBeamTransform(mCurStart);
    InitializeIdentityBeamTransform(mLastStart);
    InitializeIdentityBeamTransform(mCurEnd);
    InitializeIdentityBeamTransform(mLastEnd);

    mTexture1 = CountedPtr_CParticleTexture{};
    mTexture2 = CountedPtr_CParticleTexture{};
  }

  void SWorldBeam::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->Read(gpg::RTypeOf<moho::VTransform>(), &mCurStart, nullOwner);
    archive->Read(gpg::RTypeOf<moho::VTransform>(), &mLastStart, nullOwner);
    archive->ReadBool(&mFromStart);
    archive->Read(gpg::RTypeOf<moho::VTransform>(), &mCurEnd, nullOwner);
    archive->Read(gpg::RTypeOf<moho::VTransform>(), &mLastEnd, nullOwner);
    archive->ReadFloat(&mLastInterpolation);
    archive->Read(gpg::RTypeOf<moho::math::Vector3<float>>(), &mStart, nullOwner);
    archive->Read(gpg::RTypeOf<moho::math::Vector3<float>>(), &mEnd, nullOwner);
    archive->ReadFloat(&mWidth);
    archive->Read(gpg::RTypeOf<moho::Vector4f>(), &mStartColor, nullOwner);
    archive->Read(gpg::RTypeOf<moho::Vector4f>(), &mEndColor, nullOwner);
    archive->Read(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mTexture1, nullOwner);
    archive->Read(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mTexture2, nullOwner);
    archive->ReadFloat(&mUShift);
    archive->ReadFloat(&mVShift);
    archive->Read(ResolveSWorldBeamBlendModeType(), &mBlendMode, nullOwner);
  }

  void SWorldBeam::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    archive->Write(gpg::RTypeOf<moho::VTransform>(), &mCurStart, nullOwner);
    archive->Write(gpg::RTypeOf<moho::VTransform>(), &mLastStart, nullOwner);
    archive->WriteBool(mFromStart);
    archive->Write(gpg::RTypeOf<moho::VTransform>(), &mCurEnd, nullOwner);
    archive->Write(gpg::RTypeOf<moho::VTransform>(), &mLastEnd, nullOwner);
    archive->WriteFloat(mLastInterpolation);
    archive->Write(gpg::RTypeOf<moho::math::Vector3<float>>(), &mStart, nullOwner);
    archive->Write(gpg::RTypeOf<moho::math::Vector3<float>>(), &mEnd, nullOwner);
    archive->WriteFloat(mWidth);
    archive->Write(gpg::RTypeOf<moho::Vector4f>(), &mStartColor, nullOwner);
    archive->Write(gpg::RTypeOf<moho::Vector4f>(), &mEndColor, nullOwner);
    archive->Write(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mTexture1, nullOwner);
    archive->Write(gpg::RTypeOf<moho::CountedPtr_CParticleTexture>(), &mTexture2, nullOwner);
    archive->WriteFloat(mUShift);
    archive->WriteFloat(mVShift);
    archive->Write(ResolveSWorldBeamBlendModeType(), &mBlendMode, nullOwner);
  }
} // namespace moho

namespace moho
{
  struct SWorldBeamSerializer : gpg::SerSaveLoadHelper<SWorldBeam>
  {};
} // namespace moho

namespace
{
  moho::SWorldBeamSerializer gSWorldBeamSerializer;
} // namespace
