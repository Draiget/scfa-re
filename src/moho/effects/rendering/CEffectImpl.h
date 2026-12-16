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
    SCFA_PACKED_PLACE(scfa::fastvector_n<float, 26> mParams);
    SCFA_PACKED_PLACE(scfa::fastvector_n<CParticleTexture*, 2> mParticleTextures);
    SCFA_PACKED_PLACE(scfa::fastvector_n<fa::string, 2> mStrings);
    SCFA_PACKED_PLACE(SEntAttachInfo mEntityInfo);
    SCFA_PACKED_PLACE(std::uint8_t mNewAttachment);
    SCFA_PACKED_PLACE(std::uint8_t mPad14D[0x03]);
    SCFA_PACKED_PLACE(VMatrix4 mMatrix);
    std::uint32_t mUnknown44;
    SCFA_RETAIL_PLACE(scfa::fastvector_n<float, 26> mParams);
    SCFA_RETAIL_PLACE(scfa::fastvector_n<CParticleTexture*, 2> mParticleTextures);
    SCFA_RETAIL_PLACE(scfa::fastvector_n<fa::string, 2> mStrings);
    SCFA_RETAIL_PLACE(SEntAttachInfo mEntityInfo);
    SCFA_RETAIL_PLACE(std::uint8_t mNewAttachment);
    SCFA_RETAIL_PLACE(std::uint8_t mPad14D[0x03]);
    SCFA_RETAIL_PLACE(VMatrix4 mMatrix);
  };
} // namespace moho
