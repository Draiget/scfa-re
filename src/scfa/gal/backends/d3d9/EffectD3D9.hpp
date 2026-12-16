// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <d3dx9effect.h>

#include <memory>
#include <memory>
#include "scfa/gal/Effect.hpp"
#include "scfa/gal/EffectContext.hpp"
#include "legacy/containers/Vector.h"

namespace scfa::gal
{
  class EffectTechnique;
  class EffectVariable;

  /**
   * `enable_shared_from_this` is the first declared base: both constructors
   * build its weak-this (+0x04) before the `Effect` subobject, and MSVC still
   * places the polymorphic `Effect` at +0x00. The techniques and variables it
   * hands out hold it weakly through `shared_from_this()` and lock it on every
   * call.
   */
  class EffectD3D9 : public std::enable_shared_from_this<EffectD3D9>, public Effect
  {
  public:
    /**
     * Starts from an empty context and a null effect, then adopts `context` and `effect` through `SetEffect`.
     * `DeviceD3D9`'s two effect builders construct it.
     */
    EffectD3D9(const EffectContext& context, ID3DXEffect* effect);

    /**
     * `Reset()`; the context, the `Effect` base and the weak-this then go
     * as a member and bases.
     */
    ~EffectD3D9() override;

    /**
     * Returns the context the effect was built from.
     */
    EffectContext* GetContext() override;

    /**
     * Walks the D3DX effect's valid techniques and appends a wrapper for
     * each to `outTechniques`.
     */
    void GetTechniques(fa::vector<std::shared_ptr<EffectTechnique>>& outTechniques) override;

    /**
     * Wraps the effect parameter called `name`; throws when there is none.
     */
    std::shared_ptr<EffectVariable> GetVariable(const char* name) override;

    /**
     * Wraps the technique called `name`; throws when there is none.
     */
    std::shared_ptr<EffectTechnique> GetTechnique(const char* name) override;

    /**
     * Points the effect at the pipeline state's state manager again and
     * forwards the reset to D3DX.
     */
    void OnReset() override;

    /**
     * Forwards the device loss to D3DX.
     */
    void OnLost() override;

    /**
     * Returns the D3DX effect; throws when there is none.
     */
    ID3DXEffect* GetDxEffect();

    /**
     * Releases the D3DX effect and assigns an empty context over the
     * current one.
     */
    void Reset();

    /**
     * Resets, copies `context`, adopts `effect`, then empties the copied
     * source buffer: the effect keeps the settings but not the bytes.
     */
    void SetEffect(const EffectContext& context, ID3DXEffect* effect);

  public:
    EffectContext effectContext_;     // +0x0C
    ID3DXEffect* dxEffect_ = nullptr; // +0x70
  };

  SCFA_LAYOUT_ASSERT(offsetof(EffectD3D9, effectContext_) == 0x0C, "EffectD3D9::effectContext_ offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(EffectD3D9, dxEffect_) == 0x70, "EffectD3D9::dxEffect_ offset must be 0x70");
  SCFA_LAYOUT_ASSERT(sizeof(EffectD3D9) == 0x74, "EffectD3D9 size must be 0x74");
} // namespace scfa::gal
