// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/particles/CParticleTextureCountedPtr.h"
#include "moho/math/Vector3.h"

namespace moho
{
  /**
   * One trail ribbon segment queued for rendering, the third element type of
   * `SParticleBuffer` alongside `SWorldParticle` (+0x00) and `SWorldBeam`
   * (+0x20). `CEfxTrailEmitter::Tick` pushes one per sub-tick and
   * `CWorldParticles` re-buckets it by texture/tag/blend mode before
   * `UploadPendingTrailsIntoWorkItem` expands it into four vertices.
   *
   * Naming: unlike its two siblings this struct is not reflected -- there is no
   * `SWorldTrail` type info, serializer or RTTI descriptor. The name follows
   * the two siblings it shares `SParticleBuffer` with. Every offset below, by
   * contrast.
   */
  struct SWorldTrail
  {

    /// Ribbon start, the trail point interpolated at `(tick, 0.0)`.
    moho::math::Vector3<float> mStartPos; // +0x00

    /// Ribbon end, the trail point interpolated at `(tick, interpScale)`.
    moho::math::Vector3<float> mEndPos; // +0x0C

    /**
     * Ribbon tangent at `mStartPos`: the *previous* segment's normalized
     * direction, carried across ticks in `CEfxTrailEmitter::mSerializedTrailPosition`
     * (and equal to `mEndTangent` on the emitter's first tick, when there is no
     * previous segment). The vertex packer emits it negated for one side of the
     * quad and plain for the other, which is what makes it a tangent and not a
     * position.
     */
    moho::math::Vector3<float> mStartTangent; // +0x18

    /// Ribbon tangent at `mEndPos`: this segment's normalized direction.
    moho::math::Vector3<float> mEndTangent; // +0x24

    /**
     * Age in frames of each ribbon end. `UploadPendingTrailsIntoWorkItem`
     * advances both by `frameDelta + 1` every time the segment is uploaded, so
     * they run up towards `mLifetime`.
     */
    float mStartAge = 0.0f; // +0x30
    float mEndAge = 0.0f;   // +0x34

    /// Lifetime in frames (blueprint `TrailLength`); the work-item interval is `mLifetime + 1`.
    float mLifetime = 0.0f; // +0x38

    /// Emitter age when this segment was emitted, negated; advanced with the two ages above.
    float mEmitterAge = 0.0f; // +0x3C

    /**
     * Texture U coordinate at each ribbon end: blueprint `TextureRepeatRate`
     * times the accumulated trail length before and after this segment, so the
     * sheet scrolls with distance travelled rather than with time.
     */
    float mTexCoordStart = 0.0f; // +0x40
    float mTexCoordEnd = 0.0f;   // +0x44

    /// Blueprint `SortOrder`; the primary bucket-key sort scalar.
    float mSortOrder = 0.0f; // +0x48

    /// Blueprint `StartSize`; the ribbon half-width handed to every vertex.
    float mSize = 0.0f; // +0x4C

    /// Blueprint `RepeatTexture`, resolved through `CEfxTrailEmitter::mParticleTextures[0]`.
    CountedPtr_CParticleTexture mTexture; // +0x50

    /// Blueprint `RampTexture`, resolved through `CEfxTrailEmitter::mParticleTextures[1]`.
    CountedPtr_CParticleTexture mRampTexture; // +0x54

    /// Effect technique family; always the literal `"TPolyTrail"`.
    const char* mTypeTag = nullptr; // +0x58

    /**
     * Blueprint `BlendMode`, a `std::int32_t` and not a float: the bucket-key
     * comparator loads this lane with `mov`/`cmp`/`setl` -- a signed integer
     * compare -- where it loads the sort scalar at +0x00 with
     * `movss`/`ucomiss`. It used to be declared `float uvScalar` here and in
     * all three structs it flows through, with a `std::memcpy` at each end of
     * the chain to launder the type back.
     */
    std::int32_t mBlendMode = 0; // +0x5C
  };

  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mStartPos) == 0x00, "SWorldTrail::mStartPos offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mEndPos) == 0x0C, "SWorldTrail::mEndPos offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mStartTangent) == 0x18, "SWorldTrail::mStartTangent offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mEndTangent) == 0x24, "SWorldTrail::mEndTangent offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mStartAge) == 0x30, "SWorldTrail::mStartAge offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mEndAge) == 0x34, "SWorldTrail::mEndAge offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mLifetime) == 0x38, "SWorldTrail::mLifetime offset must be 0x38");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mEmitterAge) == 0x3C, "SWorldTrail::mEmitterAge offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mTexCoordStart) == 0x40, "SWorldTrail::mTexCoordStart offset must be 0x40");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mTexCoordEnd) == 0x44, "SWorldTrail::mTexCoordEnd offset must be 0x44");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mSortOrder) == 0x48, "SWorldTrail::mSortOrder offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mSize) == 0x4C, "SWorldTrail::mSize offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mTexture) == 0x50, "SWorldTrail::mTexture offset must be 0x50");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mRampTexture) == 0x54, "SWorldTrail::mRampTexture offset must be 0x54");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mTypeTag) == 0x58, "SWorldTrail::mTypeTag offset must be 0x58");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldTrail, mBlendMode) == 0x5C, "SWorldTrail::mBlendMode offset must be 0x5C");
  SCFA_LAYOUT_ASSERT(sizeof(SWorldTrail) == 0x60, "SWorldTrail size must be 0x60");
} // namespace moho
