// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "moho/entity/SEntAttachInfo.h"
#include "moho/math/VMatrix4.h"
#include "moho/effects/rendering/IEffect.h"

namespace moho
{

  class CEffectImpl : public IEffect
  {
  public:
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;

    /**
     * Initializes effect parameter inline vectors, detached entity attachment
     * state, and identity matrix defaults.
     */
    CEffectImpl();

    /**
     * Initializes one manager-bound effect lane using `IEffect` manager/script constructor flow, then seeds the same
     * inline-vector and attachment defaults as the no-arg constructor.
     */
    CEffectImpl(CEffectManagerImpl* manager, int scriptObjectToken);

    ~CEffectImpl() override;

    void OnInit(std::int32_t paramIndex, const char* paramName) override;

    fa::string* GetStringParam(std::int32_t paramIndex) override;

    CParticleTexture** GetTextureParam(CParticleTexture** outTexture, std::int32_t paramIndex) override;

    float GetFloatParam(std::int32_t paramIndex) override;

    moho::math::Vector3f* GetVectorParam(moho::math::Vector3f* outValue, std::int32_t paramIndex) override;

    Vector4f* GetQuatParam(Vector4f* outValue, std::int32_t paramIndex) override;

    SEfxCurve* GetCurveParam(std::int32_t paramIndex) override;

    void SetFloatParam(std::int32_t paramIndex, float value) override;

    void SetVectorParam(std::int32_t paramIndex, const moho::math::Vector3f* value) override;

    void SetNParam(std::int32_t paramIndex, const float* values, std::int32_t valueCount) override;

    void SetCurveParam(std::int32_t paramIndex, const SEfxCurve* curve) override;

    void SetEntity(Entity* entity) override;

    void SetBone(Entity* entity, std::int32_t boneIndex) override;

    virtual void Invalidate(std::int32_t paramIndex, std::int32_t valueCount);

    virtual void Invalidate2(std::int32_t paramIndex);

    virtual void Interpolate();

    /**
     * Returns cached reflection descriptor for `CEffectImpl`.
     */
    [[nodiscard]]
    static scfa::RType* StaticGetClass();

  public:
    SCFA_PACKED_PLACE(scfa::fastvector_n<float, 26> mParams);                      // +0x48
    SCFA_PACKED_PLACE(scfa::fastvector_n<CParticleTexture*, 2> mParticleTextures); // +0xC0
    SCFA_PACKED_PLACE(scfa::fastvector_n<fa::string, 2> mStrings);                 // +0xD8
    SCFA_PACKED_PLACE(SEntAttachInfo mEntityInfo);                                // +0x120
    SCFA_PACKED_PLACE(std::uint8_t mNewAttachment);                               // +0x14C
    SCFA_PACKED_PLACE(std::uint8_t mPad14D[0x03]);                                // +0x14D
    SCFA_PACKED_PLACE(VMatrix4 mMatrix);                                          // +0x150
    std::uint32_t mUnknown44;                                  // +0x44
    SCFA_RETAIL_PLACE(scfa::fastvector_n<float, 26> mParams);  // +0x48
    SCFA_RETAIL_PLACE(scfa::fastvector_n<CParticleTexture*, 2> mParticleTextures); // +0xC0
    SCFA_RETAIL_PLACE(scfa::fastvector_n<fa::string, 2> mStrings);                 // +0xD8
    SCFA_RETAIL_PLACE(SEntAttachInfo mEntityInfo);                                // +0x120
    SCFA_RETAIL_PLACE(std::uint8_t mNewAttachment);                               // +0x14C
    SCFA_RETAIL_PLACE(std::uint8_t mPad14D[0x03]);                                // +0x14D
    SCFA_RETAIL_PLACE(VMatrix4 mMatrix);                                          // +0x150
  };

  SCFA_LAYOUT_ASSERT(offsetof(CEffectImpl, mUnknown44) == 0x44, "CEffectImpl::mUnknown44 offset must be 0x44");
  SCFA_LAYOUT_ASSERT(offsetof(CEffectImpl, mParams) == 0x48, "CEffectImpl::mParams offset must be 0x48");
  SCFA_LAYOUT_ASSERT(sizeof(CEffectImpl::mParams) == 0x78, "CEffectImpl::mParams size must be 0x78");
  SCFA_LAYOUT_ASSERT(
    sizeof(CEffectImpl::mParticleTextures) == 0x18,
    "CEffectImpl::mParticleTextures size must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CEffectImpl::mStrings) == 0x48, "CEffectImpl::mStrings size must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(CEffectImpl, mParams.start_) == 0x48, "CEffectImpl::mParams.start_ offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(CEffectImpl, mParams.end_) == 0x4C, "CEffectImpl::mParams.end_ offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CEffectImpl, mParams.capacity_) == 0x50,
    "CEffectImpl::mParams.capacity_ offset must be 0x50"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CEffectImpl, mParams.originalVec_) == 0x54,
    "CEffectImpl::mParams.originalVec_ offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CEffectImpl, mParams.inlineVec_) == 0x58,
    "CEffectImpl::mParams.inlineVec_ offset must be 0x58"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CEffectImpl, mParticleTextures) == 0xC0,
    "CEffectImpl::mParticleTextures offset must be 0xC0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CEffectImpl, mParticleTextures.inlineVec_) == 0xD0,
    "CEffectImpl::mParticleTextures.inlineVec_ offset must be 0xD0"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CEffectImpl, mStrings) == 0xD8, "CEffectImpl::mStrings offset must be 0xD8");
  SCFA_LAYOUT_ASSERT(
    offsetof(CEffectImpl, mStrings.inlineVec_) == 0xE8,
    "CEffectImpl::mStrings.inlineVec_ offset must be 0xE8"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CEffectImpl, mEntityInfo) == 0x120, "CEffectImpl::mEntityInfo offset must be 0x120");
  SCFA_LAYOUT_ASSERT(
    offsetof(CEffectImpl, mNewAttachment) == 0x14C,
    "CEffectImpl::mNewAttachment offset must be 0x14C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CEffectImpl, mMatrix) == 0x150, "CEffectImpl::mMatrix offset must be 0x150");
  SCFA_LAYOUT_ASSERT(sizeof(CEffectImpl) == 0x190, "CEffectImpl size must be 0x190");
} // namespace moho
