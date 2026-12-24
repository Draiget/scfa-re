// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/render/HiddenUnits.h"

#include <algorithm>

#include "scfa/core/utils/Logging.h"
#include "scfa/gal/Device.hpp"
#include "scfa/gal/DeviceContext.hpp"
#include "scfa/gal/GpuDriven.h"
#include "moho/console/CConCommand.h"
#include "moho/math/IVector2.h"
#include "moho/mesh/Mesh.h"
#include "moho/misc/ID3DDeviceResources.h"
#include "moho/render/GroundHeights.h"
#include "moho/render/HiddenUnitsShader.h"
#include "moho/render/RenderFeatures.h"
#include "moho/render/camera/EyeRelative.h"
#include "moho/render/camera/GeomCamera3.h"
#include "moho/render/d3d/CD3DDepthStencil.h"
#include "moho/render/d3d/CD3DDevice.h"
#include "moho/render/d3d/CD3DRenderTarget.h"

namespace moho
{
  // Added in our engine implementation: see HiddenUnits.h.
  int ren_HiddenUnits = kHiddenUnitsDefaultLevel;
  static float ren_HiddenUnitsBias = 1.0f;

  namespace
  {
    TConVar<int> gTConVar_ren_HiddenUnits(
      "ren_HiddenUnits",
      "Units standing behind a hill or a cliff show through the ground: 0 off, 1 an outline, 2 an outline over a "
      "darkened shape (default). Direct3D 11, 12 and Vulkan; Options, Video has the same setting. Render only.",
      &ren_HiddenUnits
    );

    TConVar<float> gTConVar_ren_HiddenUnitsBias(
      "ren_HiddenUnitsBias",
      "How far behind the ground, in world units along the view, a unit must be before ren_HiddenUnits draws it "
      "(1 by default). Higher keeps foundations and units on a slope out; lower shows units just behind a crest.",
      &ren_HiddenUnitsBias
    );

    // The Options > Video entry (render features registry). Live: the renderer reads the console variable each frame.
    const bool gRegisteredFeature = [] {
      using render::Api;
      render::Feature feature;
      feature.key = "hidden_units";
      feature.after = "fps_limit";
      feature.title = "Units Behind Terrain";
      feature.tip = "Shows units that stand behind a hill or a cliff through the ground. Outline draws their contour, "
                    "Silhouette also darkens their shape. Only units you can already see are drawn, so it gives no "
                    "information the strategic icons don't. Render only, never affects the game. Takes effect at once.";
      feature.console = "ren_HiddenUnits";
      feature.states = {{"Off", "off"}, {"Outline", "outline"}, {"Silhouette", "silhouette"}};
      feature.defaultLevel = kHiddenUnitsDefaultLevel;
      feature.apis[static_cast<int>(Api::D3D9)].reason = "the pass is one of the engine's own GPU programs";
      feature.apis[static_cast<int>(Api::D3D10)].reason = "the Direct3D 10 renderer does not start";
      feature.apis[static_cast<int>(Api::D3D11)].supported = true;
      feature.apis[static_cast<int>(Api::D3D12)].supported = true;
      feature.apis[static_cast<int>(Api::Vulkan)].supported = true;
      feature.apply = [](const int level) {
        ren_HiddenUnits = level;
      };
      render::RegisterFeature(feature);
      return true;
    }();

    constexpr int kUnitDepthFormat = 9; // half float: the clip-space z of a unit runs up to the far plane
    constexpr int kDepthFormat = 3;     // the head's own depth and stencil format
  } // namespace

  HiddenUnits& HiddenUnits::Get()
  {
    static HiddenUnits sHiddenUnits;
    return sHiddenUnits;
  }

  bool HiddenUnits::IsActive()
  {
    if (ren_HiddenUnits <= 0) {
      return false;
    }
    scfa::gal::Device* const device = scfa::gal::Device::GetInstance();
    if (device == nullptr) {
      return false;
    }
    if (device != mDevice) {
      *this = HiddenUnits();
      mDevice = device;
      const scfa::gal::DeviceContext* const context = device->GetDeviceContext();
      const bool modern = context != nullptr &&
        (context->mDeviceType == scfa::gal::DeviceApi::Direct3D11 ||
         context->mDeviceType == scfa::gal::DeviceApi::Direct3D12 ||
         context->mDeviceType == scfa::gal::DeviceApi::Vulkan);
      if (modern && (device->GetGpuDrivenFeatures() & scfa::gal::kGpuFeatureVertexPulling) != 0U) {
        scfa::gal::GpuProgramDesc desc{};
        desc.name = "HiddenUnits";
        desc.source = kHiddenUnitsShaderSource;
        desc.sourceBytes = sizeof(kHiddenUnitsShaderSource) - 1U;
        desc.vertexEntry = "HiddenVS";
        desc.pixelEntry = "HiddenPS";
        desc.blend = scfa::gal::GpuBlend::AlphaBlend;
        desc.colorWriteMask = 0x07U; // alpha is the glow amount the bloom pass reads
        desc.depthTest = true;
        desc.depthWrite = false;
        desc.depthFunc = scfa::gal::GpuCompare::Greater; // behind what the head's depth holds: the ground
        desc.cullBackFaces = false;
        mProgram = device->CreateGpuProgram(desc);
      }
      mSupported = mProgram != nullptr;
      if (!mSupported) {
        scfa::Warnf("Units behind terrain (ren_HiddenUnits): not available on this renderer");
      }
    }
    return mSupported;
  }

  void HiddenUnits::ReleaseTargets()
  {
    mUnitDepth.reset();
    mDepth.reset();
    mWidth = 0;
    mHeight = 0;
  }

  bool HiddenUnits::EnsureTargets(
    const int width,
    const int height
  )
  {
    // Grown, never shrunk before the device's targets go: the views of a split screen ask for different sizes.
    if (mUnitDepth != nullptr && mDepth != nullptr && width <= mWidth && height <= mHeight) {
      return true;
    }
    ReleaseTargets();
    CD3DDevice* const device = D3D_GetDevice();
    ID3DDeviceResources* const resources = device != nullptr ? device->GetResources() : nullptr;
    if (resources == nullptr) {
      return false;
    }
    resources->CreateRenderTarget(mUnitDepth, width, height, kUnitDepthFormat);
    resources->CreateDepthStencil(mDepth, width, height, kDepthFormat);
    if (mUnitDepth == nullptr || mDepth == nullptr) {
      scfa::Warnf("Units behind terrain (ren_HiddenUnits): no %dx%d targets; nothing is drawn", width, height);
      ReleaseTargets();
      return false;
    }
    mWidth = width;
    mHeight = height;
    return true;
  }

  void HiddenUnits::Render(
    const GeomCamera3& camera,
    CHeightField& field,
    const int head,
    const int x,
    const int y,
    const int width,
    const int height
  )
  {
    // An orthographic view has no eye to move a depth towards.
    if (
      !mSupported || width < 8 || height < 8 || camera.projection.r[2].w == 0.0f || camera.projection.r[2].z == 0.0f
    ) {
      return;
    }
    MeshRenderer* const meshes = MeshRenderer::GetInstance();
    CD3DDevice* const device = D3D_GetDevice();
    if (meshes == nullptr || device == nullptr || !meshes->HasUnitDepth() || !EnsureTargets(x + width, y + height)) {
      return;
    }
    GroundHeights& heights = GroundHeights::Get();
    if (!heights.Upload(*mDevice, field)) {
      return;
    }
    ID3DRenderTarget::SurfaceHandle unitDepth{};
    (void)mUnitDepth->GetSurface(unitDepth);
    if (!unitDepth) {
      return;
    }

    math::Vector2i position(x, y);
    math::Vector2i size(width, height);
    device->SetRenderTarget1(mUnitDepth.get(), mDepth.get(), true, 0, 1.0f, 0);
    device->SetViewport(&position, &size, 0.0f, 1.0f);
    // Colour without alpha, the state the terrain pass leaves for the passes that follow: the depth goes to red.
    device->SetColorWriteState(true, false);
    meshes->RenderUnitDepth(camera);

    device->SetRenderTarget2(head, false, 0, 1.0f, 0);
    device->SetViewport(&position, &size, 0.0f, 1.0f);
    HiddenUnitsConstants constants = MakeHiddenUnitsConstants(
      camera.projection.r[2].z,
      camera.projection.r[3].z,
      camera.projection.r[2].w,
      camera.projection.r[3].w,
      std::min(ren_HiddenUnits, 2),
      ren_HiddenUnitsBias,
      x,
      y,
      width,
      height
    );
    const scfa::gal::Matrix toWorld = EyeRelativeInverseViewProjection(camera);
    static_assert(sizeof(toWorld) == sizeof(constants.inverseViewProjection));
    SetHiddenUnitsGround(
      constants, &toWorld.r[0].x, &camera.inverseView.r[3].x, heights.Across(), heights.Down(), heights.Stride()
    );
    scfa::gal::GpuDrawCall draw{};
    draw.program = mProgram.get();
    draw.bindings.constants = &constants;
    draw.bindings.constantBytes = sizeof(constants);
    draw.bindings.readBuffers[1] = heights.Buffer();
    draw.bindings.targets[0] = unitDepth.get();
    draw.vertexCountPerInstance = 3U;
    draw.instanceCount = 1U;
    mDevice->DrawGpuProgram(draw);
  }
} // namespace moho
