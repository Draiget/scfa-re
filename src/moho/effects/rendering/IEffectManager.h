// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "scfa/core/containers/String.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  class RType;
} // namespace scfa

namespace moho
{
  class CHostedEffectManager;
  class Entity;
  class IEffect;
  struct RBeamBlueprint;
  class Sim;

  /**
   * Stores beam endpoint transform defaults used by beam-spawn payload lanes.
   */
  struct SCreateBeamTransform
  {
    std::array<float, 4> mOrientation; // +0x00
    moho::math::Vector3<float> mPosition; // +0x10
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamTransform, mOrientation) == 0x00,
    "SCreateBeamTransform::mOrientation offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamTransform, mPosition) == 0x10,
    "SCreateBeamTransform::mPosition offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(SCreateBeamTransform) == 0x1C, "SCreateBeamTransform size must be 0x1C");

  /**
   * Carries one beam-spawn request from sim-console command parsing into
   * `IEffectManager::CreateBeam`.
   */
  struct SCreateBeamParams
  {
    /**
     * Initializes one beam create payload with default attachment, geometry,
     * texture, transform, and blend-mode lanes.
     */
    SCreateBeamParams();

    Entity* mAttachEntity;                // +0x00
    std::int32_t mAttachBoneIndex;        // +0x04
    std::int32_t mAttachArmyIndex;        // +0x08
    moho::math::Vector3<float> mStart;    // +0x0C
    moho::math::Vector3<float> mEnd;      // +0x18
    float mLifetime;                      // +0x24
    float mWidth;                         // +0x28
    float mTextureScale;                  // +0x2C
    fa::string mTexture;                  // +0x30
    SCreateBeamTransform mSpawnTransform; // +0x4C
    std::int32_t mBlendMode;              // +0x68
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamParams, mAttachEntity) == 0x00,
    "SCreateBeamParams::mAttachEntity offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamParams, mAttachBoneIndex) == 0x04,
    "SCreateBeamParams::mAttachBoneIndex offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamParams, mAttachArmyIndex) == 0x08,
    "SCreateBeamParams::mAttachArmyIndex offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SCreateBeamParams, mStart) == 0x0C, "SCreateBeamParams::mStart offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SCreateBeamParams, mEnd) == 0x18, "SCreateBeamParams::mEnd offset must be 0x18");
  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamParams, mLifetime) == 0x24,
    "SCreateBeamParams::mLifetime offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SCreateBeamParams, mWidth) == 0x28, "SCreateBeamParams::mWidth offset must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamParams, mTextureScale) == 0x2C,
    "SCreateBeamParams::mTextureScale offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SCreateBeamParams, mTexture) == 0x30, "SCreateBeamParams::mTexture offset must be 0x30");
  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamParams, mSpawnTransform) == 0x4C,
    "SCreateBeamParams::mSpawnTransform offset must be 0x4C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SCreateBeamParams, mBlendMode) == 0x68,
    "SCreateBeamParams::mBlendMode offset must be 0x68"
  );

  class IEffectManager
  {
  public:
    static scfa::RType* sType;

    [[nodiscard]]
    static scfa::RType* StaticGetClass();

  protected:
    /**
     * Initializes the interface base vtable for effect-manager ownership.
     */
    IEffectManager();

  public:
    virtual ~IEffectManager();

    [[nodiscard]]
    virtual Sim* GetSim() const = 0;

    virtual IEffect* CreateEmitter(moho::math::Vector3<float> position, const char* blueprintName, int armyIndex) = 0;

    virtual IEffect* CreateAttachedEmitter(Entity* entity, int boneIndex, const char* blueprintName, int armyIndex) = 0;

    virtual IEffect* CreateEmitterAtBone(Entity* entity, int boneIndex, const char* blueprintName, int armyIndex) = 0;

    virtual IEffect* CreateEmitterAtEntity(Entity* entity, const char* blueprintName, int armyIndex) = 0;

    virtual IEffect* CreateEmitterOnEntity(Entity* entity, const char* blueprintName, int armyIndex) = 0;

    virtual IEffect* CreateBeam(const RBeamBlueprint* beamBlueprint, int armyIndex) = 0;

    /**
     * Creates one beam from the packed request contract. Concrete binary
     * ownership belongs to the `CEffectManagerImpl` override.
     */
    virtual IEffect* CreateBeam(const SCreateBeamParams& params) = 0;

    virtual IEffect* CreateBeamEntityToEntity(
      Entity* sourceEntity,
      int sourceBoneIndex,
      Entity* targetEntity,
      int targetBoneIndex,
      const RBeamBlueprint* beamBlueprint,
      int armyIndex
    ) = 0;

    virtual IEffect* AttachBeamEntityToEntity(
      Entity* sourceEntity,
      int sourceBoneIndex,
      Entity* targetEntity,
      int targetBoneIndex,
      const RBeamBlueprint* beamBlueprint,
      int armyIndex
    ) = 0;

    virtual IEffect* CreateTrail(Entity* entity, int boneIndex, const char* blueprintName, int armyIndex) = 0;

    virtual void CreateLightParticle(
      moho::math::Vector3<float> position,
      const fa::string& texturePrimary,
      const fa::string& textureSecondary,
      float size,
      float lifetime,
      int armyIndex
    ) = 0;

    virtual void Tick() = 0;

    virtual void DestroyEffect(IEffect* effect) = 0;

    virtual void PurgeDestroyedEffects() = 0;

    /**
     * Added in our engine implementation (server mode, plan WP9.3), after its slots: the manager that hosts effects
     * outside a `Sim` (the server-mode client, moho/effects/rendering/CHostedEffectManager.h), or null for the sim's.
     */
    [[nodiscard]] virtual const CHostedEffectManager* AsHosted() const noexcept;
  };

  SCFA_LAYOUT_ASSERT(sizeof(IEffectManager) == 0x4, "IEffectManager size must be 0x4");
  static_assert(std::is_polymorphic<IEffectManager>::value, "IEffectManager must remain polymorphic");
} // namespace moho
