// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/render/DynamicResolution.h"

#include <algorithm>
#include <cstdlib>

#include "scfa/core/utils/Logging.h"
#include "scfa/gal/RenderProfiler.h"
#include "scfa/gal/backends/common/DynamicResolution.h"
#include "moho/console/CConCommand.h"
#include "moho/misc/StartupHelpers.h"

namespace moho
{
  float ren_RenderScaleFps = 0.0f;
  float ren_RenderScaleFpsFloor = 0.5f;

  namespace
  {
    TConVar<float> gTConVar_ren_RenderScaleFps(
      "ren_RenderScaleFps",
      "With ren_Taa: the frame rate the render resolution is chosen to hold. Each frame the world is drawn at a share "
      "of the view between 0.5 and ren_RenderScale, smaller while frames are late because of the graphics card and "
      "back up when it has time to spare; a frame the processor made late changes nothing. 0 (default): the share is "
      "ren_RenderScale.",
      &ren_RenderScaleFps
    );
    TConVar<float> gTConVar_ren_RenderScaleFpsFloor(
      "ren_RenderScaleFpsFloor",
      "ren_RenderScaleFps: the smallest share of the view the world is drawn at, 0.5 (default) to 1. A larger floor "
      "keeps the picture sharper and gives up the frame rate sooner.",
      &ren_RenderScaleFpsFloor
    );

    void ApplyCommandLine()
    {
      static bool applied = false;
      if (applied) {
        return;
      }
      applied = true;
      fa::vector<fa::string> args;
      if (!CFG_GetArgOption("/renderscalefps", 1U, &args) || args.empty()) {
        return;
      }
      const float value = static_cast<float>(std::atof(args[0].c_str()));
      if (value >= 0.0f && value <= 1000.0f) {
        ren_RenderScaleFps = value;
      } else {
        scfa::Warnf(
          "/renderscalefps %s is not a frame rate (0 to 1000); it stays at %.0f", args[0].c_str(), ren_RenderScaleFps
        );
      }
    }

    // Calls without a newly presented frame after which the device is taken to have stopped reporting (another
    // device took over, one that does not measure): a view asks once a frame, a few views a few times.
    constexpr std::uint32_t kStaleCalls = 16U;

    scfa::gal::DynamicResolution gController;
    std::uint32_t gLastFrame = 0U;
    std::uint32_t gCallsSinceFrame = 0U;
    float gShare = 1.0f;
  } // namespace

  float REN_DynamicRenderScale(
    const float ceiling
  )
  {
    ApplyCommandLine();
    const scfa::gal::FramePacing& pacing = scfa::gal::gFramePacing;
    if (!(ren_RenderScaleFps > 0.0f) || pacing.gpuWaitMs < 0.0f) {
      gController.Reset();
      gShare = ceiling;
      return ceiling;
    }
    // One decision for each presented frame, however many times a frame asks.
    if (pacing.frame != gLastFrame) {
      gLastFrame = pacing.frame;
      gCallsSinceFrame = 0U;
      scfa::gal::DynamicResolution::Settings settings;
      settings.targetFps = ren_RenderScaleFps;
      // Written so that a value that is no number gives 0.5 too.
      settings.floor = ren_RenderScaleFpsFloor >= 0.5f ? std::min(ren_RenderScaleFpsFloor, 1.0f) : 0.5f;
      settings.ceiling = ceiling;
      gShare = gController.Frame(settings, pacing.frameMs, pacing.gpuWaitMs);
    } else if (++gCallsSinceFrame > kStaleCalls) {
      gCallsSinceFrame = kStaleCalls;
      gController.Reset();
      gShare = ceiling;
      return ceiling;
    }
    gShare = std::clamp(gShare, std::min(0.5f, ceiling), ceiling);
    SCFA_PROFILE_COUNT("ren.renderscale.percent", gShare * 100.0f + 0.5f);
    return gShare;
  }
} // namespace moho
