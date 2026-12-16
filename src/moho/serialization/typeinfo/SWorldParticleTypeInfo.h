// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "scfa/core/reflection/Reflection.h"
#include "moho/particles/SWorldParticle.h"

namespace moho
{
  /**
   * Constructs and preregisters reflection metadata for `SWorldParticle::BlendMode`.
   */
  class SWorldParticle_BlendModeTypeInfo final : public scfa::REnumType
  {
  public:
    SWorldParticle_BlendModeTypeInfo();

    ~SWorldParticle_BlendModeTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(SWorldParticle_BlendModeTypeInfo) == 0x78,
    "SWorldParticle_BlendModeTypeInfo size must be 0x78"
  );

  /**
   * Constructs and preregisters the cached `SWorldParticle::BlendMode` reflection descriptor.
   */
  void register_SWorldParticle_BlendModeTypeInfo();

  /**
   * Constructs and preregisters reflection metadata for `SWorldParticle::ZMode`.
   */
  class SWorldParticle_ZModeTypeInfo final : public scfa::REnumType
  {
  public:
    SWorldParticle_ZModeTypeInfo();

    ~SWorldParticle_ZModeTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWorldParticle_ZModeTypeInfo) == 0x78, "SWorldParticle_ZModeTypeInfo size must be 0x78");

  /**
   * Constructs and preregisters the cached `SWorldParticle::ZMode` reflection descriptor.
   */
  void register_SWorldParticle_ZModeTypeInfo();

  /**
   * Constructs and preregisters reflection metadata for `SWorldParticle`.
   */
  class SWorldParticleTypeInfo final : public scfa::RType
  {
  public:
    SWorldParticleTypeInfo();

    ~SWorldParticleTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SWorldParticleTypeInfo) == 0x64, "SWorldParticleTypeInfo size must be 0x64");

  /**
   * Constructs and preregisters the cached `SWorldParticle` reflection descriptor.
   */
  void register_SWorldParticleTypeInfo();
} // namespace moho
