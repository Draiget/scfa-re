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

    SCFA_PACKED_PLACE(moho::math::Vector3<float> mStart);       // +0x78
    SCFA_PACKED_PLACE(moho::math::Vector3<float> mEnd);         // +0x84
    SCFA_PACKED_PLACE(BlendMode mBlendMode = BlendMode::Mode0); // +0xC8
    VTransform mCurStart;                    // +0x00
    VTransform mLastStart;                   // +0x1C
    bool mFromStart = false;                 // +0x38
    std::uint8_t mPadding39[3]{};            // +0x39
    VTransform mCurEnd;                      // +0x3C
    VTransform mLastEnd;                     // +0x58
    float mLastInterpolation = 0.0f;         // +0x74
    SCFA_RETAIL_PLACE(moho::math::Vector3<float> mStart); // +0x78
    SCFA_RETAIL_PLACE(moho::math::Vector3<float> mEnd);   // +0x84
    float mWidth = 0.0f;                     // +0x90
    Vector4f mStartColor;                    // +0x94
    Vector4f mEndColor;                      // +0xA4
    CountedPtr_CParticleTexture mTexture1;   // +0xB4
    CountedPtr_CParticleTexture mTexture2;   // +0xB8
    float mUShift = 0.0f;                    // +0xBC
    float mVShift = 0.0f;                    // +0xC0
    float mRepeatRate = 0.0f;                // +0xC4
    SCFA_RETAIL_PLACE(BlendMode mBlendMode = BlendMode::Mode0); // +0xC8

    /**
     * Loads one world-beam payload from archive in the original field order.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves one world-beam payload to archive in the original field order.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mCurStart) == 0x00, "SWorldBeam::mCurStart offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mLastStart) == 0x1C, "SWorldBeam::mLastStart offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mFromStart) == 0x38, "SWorldBeam::mFromStart offset must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mCurEnd) == 0x3C, "SWorldBeam::mCurEnd offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mLastEnd) == 0x58, "SWorldBeam::mLastEnd offset must be 0x58");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWorldBeam, mLastInterpolation) == 0x74,
    "SWorldBeam::mLastInterpolation offset must be 0x74"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mStart) == 0x78, "SWorldBeam::mStart offset must be 0x78");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mEnd) == 0x84, "SWorldBeam::mEnd offset must be 0x84");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mWidth) == 0x90, "SWorldBeam::mWidth offset must be 0x90");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mStartColor) == 0x94, "SWorldBeam::mStartColor offset must be 0x94");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mEndColor) == 0xA4, "SWorldBeam::mEndColor offset must be 0xA4");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mTexture1) == 0xB4, "SWorldBeam::mTexture1 offset must be 0xB4");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mTexture2) == 0xB8, "SWorldBeam::mTexture2 offset must be 0xB8");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mUShift) == 0xBC, "SWorldBeam::mUShift offset must be 0xBC");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mVShift) == 0xC0, "SWorldBeam::mVShift offset must be 0xC0");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mRepeatRate) == 0xC4, "SWorldBeam::mRepeatRate offset must be 0xC4");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldBeam, mBlendMode) == 0xC8, "SWorldBeam::mBlendMode offset must be 0xC8");
  SCFA_LAYOUT_ASSERT(sizeof(SWorldBeam) == 0xCC, "SWorldBeam size must be 0xCC");
} // namespace moho
