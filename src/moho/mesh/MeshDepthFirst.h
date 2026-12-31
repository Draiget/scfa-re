// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

/**
 * Added in our engine implementation (ren_TreeDepthFirst, ren_UnitDepthFirst): which batches of models are drawn with
 * the depth-first copy of their technique (MeshDepthFirstPatch.h). The copy sends the triangles twice to light fewer
 * pixels, so it is for models that are large on the screen.
 */
namespace moho
{
  class CD3DEffect;
}

namespace moho::depthfirst
{
  /**
   * What the choice asks of a batch: how many models, how many pixels one is across, the triangles of one.
   */
  struct BatchSize
  {
    std::size_t models = 0U;
    float pixelsAcross = 0.0f;
    std::uint32_t triangles = 0U;
  };

  /**
   * Squared pixels across a whole batch needs, for its extra draw, and a model needs for each of its triangles.
   */
  inline constexpr float kBatchPixels = 40000.0f;
  inline constexpr float kTrianglePixels = 16.0f;

  /**
   * Whether fewer lit pixels are worth sending the batch's triangles twice.
   */
  [[nodiscard]] constexpr bool Pays(
    const BatchSize& batch
  ) noexcept
  {
    const float square = batch.pixelsAcross * batch.pixelsAcross;
    return batch.triangles != 0U && square * static_cast<float>(batch.models) >= kBatchPixels &&
      square >= kTrianglePixels * static_cast<float>(batch.triangles);
  }

  /**
   * A switch's answer for a batch: 0 never, 1 where it pays, 2 always.
   */
  [[nodiscard]] constexpr bool Applies(
    const int setting,
    const BatchSize& batch
  ) noexcept
  {
    return setting >= 2 || (setting == 1 && Pays(batch));
  }

  /**
   * The copy of `technique` to draw a batch with, or null to draw it as it is, as below high graphics and while
   * `effect`, the loaded mesh.fx, has no copy or its shaders are not ready.
   */
  [[nodiscard]] const char* TechniqueFor(CD3DEffect& effect, std::string_view technique, const BatchSize& batch);
} // namespace moho::depthfirst
