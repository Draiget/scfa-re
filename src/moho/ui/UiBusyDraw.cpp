// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// Added in our engine implementation: the busy spinner's drawing and switch (UiBusy.h).

#include "moho/ui/UiBusy.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>

#include "moho/console/TConVarbool.h"
#include "moho/render/font/MsdfTextGpuRenderer.h"
#include "moho/ui/UiShape.h"

namespace moho
{
  bool ui_BusyIndicator = true;

  TConVar<bool> gTConVar_ui_BusyIndicator(
    "ui_BusyIndicator",
    "While slow frames (over 0.2 s each) fill 0.7 s of the last second, the engine draws a small turning spinner in "
    "the middle of the screen (1, the default), so a slow window reads as busy rather than hung; 0 never draws it.",
    &ui_BusyIndicator
  );

  namespace
  {
    [[nodiscard]] double SteadySeconds()
    {
      using Clock = std::chrono::steady_clock;
      return std::chrono::duration<double>(Clock::now().time_since_epoch()).count();
    }

    [[nodiscard]] std::uint32_t WithAlpha(
      const std::uint32_t rgb,
      const float alpha
    )
    {
      const auto a = static_cast<std::uint32_t>(std::lround(std::clamp(alpha, 0.0f, 1.0f) * 255.0f));
      return (a << 24) | (rgb & 0x00FFFFFFu);
    }

    // A filled circle centred at x, y (screen pixels) of `radius`.
    [[nodiscard]] UiShapeLayer Dot(
      const float x,
      const float y,
      const float radius,
      const std::uint32_t color
    )
    {
      UiShapeLayer layer;
      layer.mKind = UiShapeKind::Circle;
      layer.mPoints[0] = x;
      layer.mPoints[1] = y;
      layer.mPoints[2] = radius;
      layer.mFillTop = color;
      layer.mFillBottom = color;
      return layer;
    }
  } // namespace

  void UI_DrawBusyIndicator(
    const int head,
    CD3DPrimBatcher& batcher,
    const float width,
    const float height
  )
  {
    static UiBusyState sState; // the interface draws on one thread, head 0 once a frame
    if (head != 0) {
      return;
    }
    const double now = SteadySeconds();
    const float alpha = sState.OnFrame(now);
    MsdfTextGpuRenderer& renderer = MsdfTextGpuRenderer::Get();
    if (!ui_BusyIndicator || alpha <= 0.0f || !renderer.IsActive() || width <= 0.0f || height <= 0.0f) {
      return;
    }
    const float scale = std::max(UiShapeGlobalScale(), 0.5f);
    const float cx = std::floor(width * 0.5f);
    const float cy = std::floor(height * 0.5f);
    // a dark disc behind, then the ring of dots, the leading one brightest
    const UiShapeLayer layers[1] = {Dot(cx, cy, 24.0f * scale, WithAlpha(0x000000u, 0.55f))};
    UiShapeQuad quad;
    for (const UiShapeLayer& layer : layers) {
      if (
        !UiShapeBuild(layer, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, quad) ||
        !renderer.QueueShape(batcher, quad, WithAlpha(0xFFFFFFu, alpha))
      ) {
        return;
      }
    }
    constexpr float kTwoPi = 6.28318531f;
    for (int i = 0; i < kUiBusyDots; ++i) {
      const float angle = kTwoPi * static_cast<float>(i) / static_cast<float>(kUiBusyDots) - kTwoPi * 0.25f;
      const float x = cx + std::cos(angle) * 13.0f * scale;
      const float y = cy + std::sin(angle) * 13.0f * scale;
      const UiShapeLayer dot = Dot(x, y, 2.6f * scale, WithAlpha(0xE6E6E6u, UiBusyDotAlpha(i, now)));
      if (
        !UiShapeBuild(dot, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, quad) ||
        !renderer.QueueShape(batcher, quad, WithAlpha(0xFFFFFFu, alpha))
      ) {
        return;
      }
    }
  }
} // namespace moho
