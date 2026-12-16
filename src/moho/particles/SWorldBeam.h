// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/math/Vector4f.h"
#include "moho/render/camera/VTransform.h"
#include "moho/particles/CParticleTextureCountedPtr.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
  class RType;
} // namespace scfa

namespace moho
{
  struct SWorldBeam
  {
    enum class BlendMode : std::int32_t
    {
      Mode0 = 0,
      Mode1 = 1,
      Mode2 = 2,
      Mode3 = 3,
    };

    inline static scfa::RType* sType = nullptr;
    inline static scfa::RType* sBlendModeType = nullptr;

    /**
     * Initializes the four endpoint transforms to identity rotation and zero
     * translation, and constructs both counted texture-pointer lanes.
     */
    SWorldBeam();

    SCFA_PACKED_PLACE(moho::math::Vector3<float> mStart);
    SCFA_PACKED_PLACE(moho::math::Vector3<float> mEnd);
    SCFA_PACKED_PLACE(BlendMode mBlendMode = BlendMode::Mode0);
    VTransform mCurStart;
    VTransform mLastStart;
    bool mFromStart = false;
    std::uint8_t mPadding39[3]{};
    VTransform mCurEnd;
    VTransform mLastEnd;
    float mLastInterpolation = 0.0f;
    SCFA_RETAIL_PLACE(moho::math::Vector3<float> mStart);
    SCFA_RETAIL_PLACE(moho::math::Vector3<float> mEnd);
    float mWidth = 0.0f;
    Vector4f mStartColor;
    Vector4f mEndColor;
    CountedPtr_CParticleTexture mTexture1;
    CountedPtr_CParticleTexture mTexture2;
    float mUShift = 0.0f;
    float mVShift = 0.0f;
    float mRepeatRate = 0.0f;
    SCFA_RETAIL_PLACE(BlendMode mBlendMode = BlendMode::Mode0);

    /**
     * Loads one world-beam payload from archive in the original field order.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves one world-beam payload to archive in the original field order.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };
} // namespace moho
