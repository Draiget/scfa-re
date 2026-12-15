// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <d3dx9effect.h>

#include <memory>
#include <memory>
#include "gpg/gal/EffectTechnique.hpp"
#include "legacy/containers/String.h"

namespace gpg::gal
{
  class EffectD3D9;

  /**
   * Holds its effect weakly and locks it on every call, so a technique that
   * outlives its effect throws "attempt to use invalid effect" instead of
   * touching a released `ID3DXEffect`.
   */
  class EffectTechniqueD3D9 : public EffectTechnique
  {
  public:
    /**
     * Keeps `name`, a weak reference to `effect` and the technique handle; throws "invalid effect specified" (line 36)
     * when the effect is already gone.
     */
    EffectTechniqueD3D9(const char* name, std::shared_ptr<EffectD3D9> effect, D3DXHANDLE handle);

    /**
     * Nothing of its own: the weak effect reference and the name go as
     * members, then the `EffectTechnique` base.
     */
    ~EffectTechniqueD3D9() override;

    /**
     * Returns the technique name.
     */
    fa::string* GetName() override;

    /**
     * Makes this the effect's technique and begins it; returns the number
     * of passes.
     */
    int BeginTechnique() override;

    /**
     * Ends the technique and clears the begin/end tracking.
     */
    void EndTechnique() override;

    /**
     * Begins pass `pass` of the active technique.
     */
    void BeginPass(int pass) override;

    /**
     * Ends the active pass.
     */
    void EndPass() override;

    /**
     * Added in our engine implementation. Sends effect parameters changed since `BeginPass` to the device
     * (`ID3DXEffect::CommitChanges`), so one begun pass can issue several draws with different parameter values.
     */
    void CommitChanges();

    /**
     * Reads the technique's bool annotation `annotationName`.
     */
    bool GetAnnotationBool(bool* outValue, const fa::string& annotationName) override;

    /**
     * Reads the technique's int annotation `annotationName`.
     */
    bool GetAnnotationInt(int* outValue, const fa::string& annotationName) override;

    /**
     * Reads the technique's float annotation `annotationName`.
     */
    bool GetAnnotationFloat(float* outValue, const fa::string& annotationName) override;

    /**
     * Reads the technique's string annotation `annotationName`.
     */
    bool GetAnnotationString(fa::string* outValue, const fa::string& annotationName) override;

  public:
    fa::string name_;                    // +0x04
    std::weak_ptr<EffectD3D9> effect_;   // +0x20
    D3DXHANDLE handle_ = nullptr;        // +0x28
    bool beginEndActive_ = false;        // +0x2C
    std::uint8_t beginEndPadding_[3]{};  // +0x2D
  };

  SCFA_LAYOUT_ASSERT(offsetof(EffectTechniqueD3D9, name_) == 0x04, "EffectTechniqueD3D9::name_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(EffectTechniqueD3D9, effect_) == 0x20,
    "EffectTechniqueD3D9::effect_ offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EffectTechniqueD3D9, handle_) == 0x28,
    "EffectTechniqueD3D9::handle_ offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(EffectTechniqueD3D9, beginEndActive_) == 0x2C,
    "EffectTechniqueD3D9::beginEndActive_ offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(EffectTechniqueD3D9) == 0x30, "EffectTechniqueD3D9 size must be 0x30");
} // namespace gpg::gal
