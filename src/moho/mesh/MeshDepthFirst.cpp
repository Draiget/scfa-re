// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/mesh/MeshDepthFirst.h"

#include <memory>

#include "moho/console/CConCommand.h"
#include "moho/misc/StartupHelpers.h"
#include "moho/render/d3d/CD3DEffectTechnique.h"
#include "scfa/gal/Effect.hpp"

namespace moho::depthfirst
{
  namespace
  {
    int ren_TreeDepthFirst = 1;
    TConVar<int> gTConVar_ren_TreeDepthFirst(
      "ren_TreeDepthFirst",
      "Direct3D 12 / Vulkan: near trees write the depth of their leaves first and light only the pixels that are seen "
      "(1, the default, where they are large enough on the screen for it to pay; 2 always), or light every pixel of "
      "the leaf cards and cut them out afterwards (0). The picture is the same. Read at each batch.",
      &ren_TreeDepthFirst
    );

    int ren_UnitDepthFirst = 1;
    TConVar<int> gTConVar_ren_UnitDepthFirst(
      "ren_UnitDepthFirst",
      "Direct3D 12 / Vulkan: units and buildings write their depth first and light few of the parts that others hide "
      "(1, the default, where they are large enough on the screen for it to pay; 2 always), or light their parts in "
      "the order of the model (0). The picture is the same. Read at each batch.",
      &ren_UnitDepthFirst
    );

    using State = scfa::gal::Effect::TechniqueState;

    struct Copy
    {
      std::string_view technique;
      const char* copy;
      const char* built; // the copy's name in the effect file
      const int* setting;
      State state = State::Preparing;
    };

    Copy gCopies[] = {
      {"NormalMappedAlpha",
       "NormalMappedAlphaDepthFirst",
       "NormalMappedAlphaDepthFirst_HighFidelity",
       &ren_TreeDepthFirst},
      {"UndulatingNormalMappedAlpha",
       "UndulatingNormalMappedAlphaDepthFirst",
       "UndulatingNormalMappedAlphaDepthFirst_HighFidelity",
       &ren_TreeDepthFirst},
      {"Unit", "UnitDepthFirst", "UnitDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"Metal", "MetalDepthFirst", "MetalDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"Insect", "InsectDepthFirst", "InsectDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"Aeon", "AeonDepthFirst", "AeonDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"Seraphim", "SeraphimDepthFirst", "SeraphimDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"AeonCZAR", "AeonCZARDepthFirst", "AeonCZARDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"UEFNavy", "UEFNavyDepthFirst", "UEFNavyDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"CybranNavy", "CybranNavyDepthFirst", "CybranNavyDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"AeonNavy", "AeonNavyDepthFirst", "AeonNavyDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"SeraphimNavy", "SeraphimNavyDepthFirst", "SeraphimNavyDepthFirst_HighFidelity", &ren_UnitDepthFirst},
      {"NomadsUnit", "NomadsUnitDepthFirst", "NomadsUnitDepthFirst_HighFidelity", &ren_UnitDepthFirst},
    };
    std::weak_ptr<scfa::gal::Effect> gEffect; // the one the states are of
  } // namespace

  const char* TechniqueFor(
    CD3DEffect& effect,
    const std::string_view technique,
    const BatchSize& batch
  )
  {
    // The copies are of the high-fidelity techniques only.
    if (graphics_Fidelity != 2) {
      return nullptr;
    }
    for (Copy& copy : gCopies) {
      if (copy.technique != technique) {
        continue;
      }
      if (!Applies(*copy.setting, batch)) {
        return nullptr;
      }
      const std::shared_ptr<scfa::gal::Effect> loaded = effect.GetBaseEffect();
      if (loaded == nullptr) {
        return nullptr;
      }
      if (gEffect.lock() != loaded) {
        gEffect = loaded;
        for (Copy& other : gCopies) {
          other.state = State::Preparing;
        }
      }
      if (copy.state == State::Preparing) {
        copy.state = loaded->CheckTechnique(copy.built);
      }
      return copy.state == State::Ready ? copy.copy : nullptr;
    }
    return nullptr;
  }
} // namespace moho::depthfirst
