// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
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
  struct SWorldParticle
  {
    enum class BlendMode : std::int32_t
    {
      Mode0 = 0,
      Mode1 = 1,
      Mode2 = 2,
      Mode3 = 3,
    };

    enum class ZMode : std::int32_t
    {
      Mode0 = 0,
      Mode1 = 1,
      Mode2 = 2,
      Mode3 = 3,
    };

    inline static scfa::RType* sType = nullptr;
    inline static scfa::RType* sBlendModeType = nullptr;
    inline static scfa::RType* sZModeType = nullptr;

    /**
     * Initializes one world-particle payload with default resistance, size,
     * blend/z modes, texture lanes, and army-index sentinel.
     */
    SWorldParticle();

    /**
     * Air drag, from `REmitterBlueprint::ParticleResistance`. Not an "is this
     * particle alive" flag: `CEfxEmitter::UpdateCurve` fills it from the
     * blueprint's resistance switch, the render bucket keys on it, and
     * `SParticleRenderBucket::SelectTechnique` publishes it to the
     * particle shader's drag-enabled variable.
     */
    bool mDragEnabled = false;                // +0x00
    std::uint8_t mPadding01[3]{};             // +0x01
    float mResistance = 0.0f;                 // +0x04
    moho::math::Vector3<float> mPos;          // +0x08
    moho::math::Vector3<float> mDir;          // +0x14
    moho::math::Vector3<float> mAccel;        // +0x20
    float mInterop = 0.0f;                    // +0x2C
    float mLifetime = 0.0f;                   // +0x30
    float mFramerate = 0.0f;                  // +0x34
    float mValue1 = 0.0f;                     // +0x38
    float mTextureSelection = 0.0f;           // +0x3C
    float mValue3 = 0.0f;                     // +0x40
    float mRampSelection = 0.0f;              // +0x44
    float mBeginSize = 0.0f;                  // +0x48
    float mEndSize = 0.0f;                    // +0x4C
    float mAngle = 0.0f;                      // +0x50
    float mRotationCurve = 0.0f;              // +0x54
    float mReserved54 = 0.0f;                 // +0x58
    CountedPtr_CParticleTexture mTexture;     // +0x5C
    CountedPtr_CParticleTexture mRampTexture; // +0x60
    fa::string mTypeTag;                      // +0x64
    std::int32_t mArmyIndex = 0;              // +0x80
    BlendMode mBlendMode = BlendMode::Mode0;  // +0x84
    ZMode mZMode = ZMode::Mode0;              // +0x88

    /**
     * Loads one world-particle payload from archive in the original field order.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Saves one world-particle payload to archive in the original field order.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SWorldParticle, mDragEnabled) == 0x00,
    "SWorldParticle::mDragEnabled offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mResistance) == 0x04, "SWorldParticle::mResistance offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mPos) == 0x08, "SWorldParticle::mPos offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mDir) == 0x14, "SWorldParticle::mDir offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mAccel) == 0x20, "SWorldParticle::mAccel offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mInterop) == 0x2C, "SWorldParticle::mInterop offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mLifetime) == 0x30, "SWorldParticle::mLifetime offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mFramerate) == 0x34, "SWorldParticle::mFramerate offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mValue1) == 0x38, "SWorldParticle::mValue1 offset must be 0x38");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWorldParticle, mTextureSelection) == 0x3C,
    "SWorldParticle::mTextureSelection offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mValue3) == 0x40, "SWorldParticle::mValue3 offset must be 0x40");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWorldParticle, mRampSelection) == 0x44,
    "SWorldParticle::mRampSelection offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mBeginSize) == 0x48, "SWorldParticle::mBeginSize offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mEndSize) == 0x4C, "SWorldParticle::mEndSize offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mAngle) == 0x50, "SWorldParticle::mAngle offset must be 0x50");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWorldParticle, mRotationCurve) == 0x54,
    "SWorldParticle::mRotationCurve offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mReserved54) == 0x58, "SWorldParticle::mReserved54 offset must be 0x58");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mTexture) == 0x5C, "SWorldParticle::mTexture offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SWorldParticle, mRampTexture) == 0x60,
    "SWorldParticle::mRampTexture offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mTypeTag) == 0x64, "SWorldParticle::mTypeTag offset must be 0x64");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mArmyIndex) == 0x80, "SWorldParticle::mArmyIndex offset must be 0x80");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mBlendMode) == 0x84, "SWorldParticle::mBlendMode offset must be 0x84");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldParticle, mZMode) == 0x88, "SWorldParticle::mZMode offset must be 0x88");
  SCFA_LAYOUT_ASSERT(sizeof(SWorldParticle) == 0x8C, "SWorldParticle size must be 0x8C");
} // namespace moho
