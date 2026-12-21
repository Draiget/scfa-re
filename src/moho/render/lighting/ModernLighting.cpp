// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/lighting/ModernLighting.h"

#include <algorithm>
#include <cstring>

#include "scfa/core/utils/Logging.h"
#include "scfa/gal/EffectVariable.hpp"
#include "moho/console/CConCommand.h"
#include "moho/render/HdrRenderer.h"
#include "moho/render/d3d/CD3DDevice.h"
#include "moho/render/d3d/CD3DDeviceResources.h"
#include "moho/render/d3d/ShaderVar.h"
#include "moho/render/lighting/ModernLightingPatch.h"

namespace moho::lighting
{
  int ren_ModernLighting = 0;
  static float ren_ModernSun = 1.4f;
  static float ren_ModernSky = 1.1f;
  static float ren_ModernExposure = 0.75f;
  static float ren_ModernReflection = 0.7f;
  static float ren_ModernFill = 0.5f;
  static float ren_ModernAmbient = 0.5f;
  static float ren_ModernSkyMip = 7.0f;

  static TConVar<int> gTConVar_ren_ModernLighting(
    "ren_ModernLighting",
    "Lighting of units and ground: 1 modern (linear light, the sun through a GGX highlight, the sky from the "
    "environment, exposure and a filmic curve), 0 (the default) FAF's lighting. Direct3D 11, 12 and Vulkan; mesh.fx "
    "and "
    "terrain.fx are built again when it changes. See docs/MODERN_LIGHTING.md",
    &ren_ModernLighting
  );
  static TConVar<float> gTConVar_ren_ModernSun(
    "ren_ModernSun",
    "Modern lighting: the sun's strength on the map's sun colour and multiplier (1.4).",
    &ren_ModernSun
  );
  static TConVar<float> gTConVar_ren_ModernSky(
    "ren_ModernSky",
    "Modern lighting: the sky's strength, its diffuse light and its reflection (1.1).",
    &ren_ModernSky
  );
  static TConVar<float> gTConVar_ren_ModernExposure(
    "ren_ModernExposure",
    "Modern lighting: exposure of the lit surface before the curve (0.75).",
    &ren_ModernExposure
  );
  static TConVar<float> gTConVar_ren_ModernReflection(
    "ren_ModernReflection",
    "Modern lighting: share of the highlight and the environment's reflection kept (0.7; the game's sky pictures "
    "hold no light above white, so all of it turns metal into a pale mirror).",
    &ren_ModernReflection
  );
  static TConVar<float> gTConVar_ren_ModernFill(
    "ren_ModernFill",
    "Modern lighting: share of the map's shadow fill colour in the shadow side's light (0.5).",
    &ren_ModernFill
  );
  static TConVar<float> gTConVar_ren_ModernAmbient(
    "ren_ModernAmbient",
    "Modern lighting: share of the map's ambient colour (times its light multiplier) in the shadow side's light (0.5).",
    &ren_ModernAmbient
  );
  static TConVar<float> gTConVar_ren_ModernSkyMip(
    "ren_ModernSkyMip",
    "Modern lighting: the environment cube's level that lights units from all sides (7; the rough mirror goes up to "
    "it).",
    &ren_ModernSkyMip
  );

  namespace
  {
    struct Built
    {
      bool known = false;
      bool wanted = false;
    };

    Built gMesh;
    Built gTerrain;

    // The parameters of one effect. Never destroyed: the effect unlinks its shader-vars when it goes, which may be
    // after static destruction would have run.
    struct EffectVars
    {
      ShaderVar light{};
      ShaderVar light2{};
      ShaderVar sky{};

      explicit EffectVars(
        const char* effectFile
      )
      {
        RegisterShaderVar(kLightParameter, &light, effectFile);
        RegisterShaderVar(kLightParameter2, &light2, effectFile);
        RegisterShaderVar(kSkyParameter, &sky, effectFile);
      }
    };

    struct State
    {
      EffectVars mesh{"mesh"};
      EffectVars terrain{"terrain"};
    };

    State& GetState()
    {
      static State* const state = new State();
      return *state;
    }

    void SetVec(
      ShaderVar& var,
      const float (&v)[4]
    )
    {
      if (var.Exists()) {
        var.mEffectVariable->SetVector(v);
      }
    }

    void Bind(
      EffectVars& vars,
      const float (&light)[4],
      const float (&light2)[4],
      const float (&sky)[4]
    )
    {
      SetVec(vars.light, light);
      SetVec(vars.light2, light2);
      SetVec(vars.sky, sky);
    }

    bool Rebuild(
      CD3DDeviceResources& resources,
      const char* effect,
      Built& built
    )
    {
      if (!built.known || built.wanted == ModernLightingWanted()) {
        return false;
      }
      built.wanted = ModernLightingWanted(); // first: a failed rebuild must not repeat every frame
      const bool rebuilt = resources.ReloadEffectNamed(effect);
      scfa::Logf(
        "Modern lighting: %s.fx rebuilt %s the patch (%s)",
        effect,
        built.wanted ? "with" : "without",
        rebuilt ? "ok" : "the effect could not be rebuilt"
      );
      return rebuilt;
    }
  } // namespace

  bool ModernLightingWanted()
  {
    return ren_ModernLighting != 0;
  }

  void SetModernLightingBuilt(
    const char* const effect,
    const bool wanted
  )
  {
    Built& built = std::strcmp(effect, "terrain") == 0 ? gTerrain : gMesh;
    built.known = true;
    built.wanted = wanted;
  }

  bool ApplyModernLightingLive()
  {
    CD3DDevice* const device = D3D_GetDevice();
    ID3DDeviceResources* const resources = device != nullptr ? device->GetResources() : nullptr;
    if (resources == nullptr) {
      return false;
    }
    auto& concrete = *static_cast<CD3DDeviceResources*>(resources);
    const bool mesh = Rebuild(concrete, "mesh", gMesh);
    const bool terrain = Rebuild(concrete, "terrain", gTerrain);
    return mesh || terrain;
  }

  void BindModernLightingFrame()
  {
    if (!ModernLightingWanted()) {
      return;
    }
    // the curve here unless the HDR pass maps the frame with one of its own
    const bool hdrCurve = HdrRenderer::Get().InView() && ren_HdrCurve != 0;
    const float light[4] = {
      std::clamp(ren_ModernSun, 0.0f, 8.0f),
      std::clamp(ren_ModernSky, 0.0f, 8.0f),
      std::clamp(ren_ModernExposure, 0.05f, 8.0f),
      std::clamp(ren_ModernReflection, 0.0f, 1.0f),
    };
    const float light2[4] = {
      std::clamp(ren_ModernFill, 0.0f, 4.0f),
      std::clamp(ren_ModernAmbient, 0.0f, 4.0f),
      hdrCurve ? 0.0f : 1.0f,
      std::clamp(ren_ModernSkyMip, 0.0f, 10.0f),
    };
    const float sky[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    State& state = GetState();
    Bind(state.mesh, light, light2, sky);
    Bind(state.terrain, light, light2, sky);
  }
} // namespace moho::lighting
