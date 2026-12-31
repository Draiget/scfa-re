// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

/**
 * Added in our engine implementation (`ren_ParticleTrim`): a particle drawn as a polygon of up to eight corners round
 * the part of its texture that shows, in place of the whole square, whose empty corners the card shades for nothing.
 *
 * What may be cut off is what adds exactly nothing: the hull holds every place of the texture where the lookup can
 * give anything but 0, in each of the frames and strips the shader can show and in each mip level it reads. So the
 * picture is the square's, whatever the ramp, the blend and the target's format. Only a card's filter, which weighs
 * texels in 256 steps, may round a place in the texture to the next step in the polygon's triangles.
 *   - A lookup mixes texels up to half a texel away, in the level it reads: each texel that isn't 0 counts that much
 *     larger, round the texture's edges as well, as the lookup may wrap there.
 *   - A pixel at the polygon's edge is shaded at its middle, which may lie outside when it has several samples, and an
 *     anisotropic lookup reads along the pixel's length: the hull is larger by both.
 *   - The coarser the level, the farther all that reaches, so a texture has two hulls: a close one for particles that
 *     are at least as large on the screen as their texture, which read the largest level only, and a wider one for
 *     those down to a quarter of that. The vertex shader picks, and gives smaller ones the whole square.
 * Particles whose blend, texture or shader isn't known keep the square.
 *
 * ParticleTrimPatch.cpp writes the vertex shaders, ParticleTrimCache.cpp works the hulls out off the frame thread.
 */
namespace moho::lights
{
  struct Rgba8Image;
}

namespace moho::particletrim
{
  constexpr std::uint32_t kCorners = 8U;
  constexpr std::uint32_t kSteps = 2048U;    // across the square, in PackCorner
  constexpr std::uint32_t kMostFrames = 64U; // of a texture, each way

  /**
   * Which texels a blend shows.
   */
  enum class Shown : std::uint8_t
  {
    Unknown, // the square is drawn
    Alpha,   // those with an alpha: the source is multiplied by it
    Colour,  // those with a colour: it isn't
    Both,    // those with an alpha and a colour: their product is added
    Either,  // those with one of them: the colour is added, and the alpha takes the ground away
  };

  /**
   * The particles' frames in the texture: `across` frames of an animation and `down` strips of them.
   */
  struct Frames
  {
    std::uint16_t across = 1U;
    std::uint16_t down = 1U;

    [[nodiscard]] bool operator==(const Frames&) const = default;
  };

  /**
   * A polygon in the square, (0, 0) to (1, 1), convex; the last corner is repeated when it has fewer than eight.
   */
  struct Hull
  {
    std::array<float, kCorners> corners; // PackCorner; the first below 0: the square
    float area = 1.0F;                   // the part of the square that is drawn

    Hull()
    {
      corners.fill(-1.0F);
    }
    [[nodiscard]] bool Trims() const noexcept
    {
      return corners[0] >= 0.0F;
    }
  };

  /**
   * A corner in one float, which holds it exactly: x and y in kSteps from 0 to kSteps.
   */
  [[nodiscard]] constexpr float PackCorner(
    const std::uint32_t x,
    const std::uint32_t y
  ) noexcept
  {
    return static_cast<float>(x + 4096U * y);
  }
  /**
   * Its two coordinates, 0 to 1.
   */
  [[nodiscard]] std::pair<double, double> UnpackCorner(float corner) noexcept;

  /**
   * How far a hull goes: down to which mip level a particle that is drawn with it may read.
   */
  constexpr std::array<std::uint32_t, 2U> kHullLevels = {0U, 2U};

  /**
   * What is drawn of a texture.
   */
  struct Shape
  {
    std::array<Hull, kHullLevels.size()> hulls; // the close one, then the wide one
    float texels = 0.0F;                        // of a frame's longer side

    [[nodiscard]] bool Trims() const noexcept
    {
      return hulls[0].Trims();
    }
    /**
     * The least pixels on the screen, from side to side, of a square that `hulls[hull]` may stand for.
     */
    [[nodiscard]] float LeastPixels(std::size_t hull) const noexcept;
  };

  /**
   * The hull of a texture from its levels, the largest first, for particles that read down to `coarsest`. Levels it
   * lacks are made from the last one, as a loader may do. The square where trimming saves too little.
   */
  [[nodiscard]] Hull
  FindHull(std::span<const lights::Rgba8Image> levels, Shown shown, Frames frames, std::uint32_t coarsest);

  /**
   * The hulls of a .dds file, of which the card has all levels but the `skipped` largest; without any when the file
   * can't be read.
   */
  [[nodiscard]] Shape
  FindShape(std::span<const std::uint8_t> file, Shown shown, Frames frames, std::uint32_t skipped = 0U);

  constexpr std::uint32_t kVectors = 5U; // of four floats, of a particle's shape in the shader's table

  /**
   * Writes `shape` as the vertex shader reads it, 4 * kVectors floats; nullptr for the square.
   */
  void WriteShape(const Shape* shape, float* out) noexcept;

  /**
   * A technique whose particles may be trimmed.
   */
  struct Technique
  {
    std::string name;
    Shown shown = Shown::Unknown;
    bool animated = false; // the frames matter
  };

  /**
   * Teaches particle.fx's vertex shaders the polygons, for draws of up to `runs` shapes, and lists in `techniques` the
   * ones whose particles may be trimmed; false with the text untouched when it isn't what the shaders are known from.
   */
  bool AddParticleTrim(std::string& source, std::uint32_t runs, std::vector<Technique>& techniques);

  /**
   * The techniques of the effect that is loaded now, set as it is built.
   */
  void SetBuiltTechniques(std::vector<Technique> techniques);
  [[nodiscard]] const Technique* FindTechnique(std::string_view name) noexcept;
  [[nodiscard]] bool TechniquesBuilt() noexcept;
  /**
   * Counts the calls of SetBuiltTechniques.
   */
  [[nodiscard]] std::uint32_t BuiltVersion() noexcept;

  /**
   * The shape of the texture in `file`, a path as RD3DTextureResource has it; nullptr until it is worked out. Render
   * thread only; the pointer stays good until StopShapes.
   */
  [[nodiscard]] const Shape* FindShapeOf(std::string_view file, Shown shown, Frames frames, std::uint32_t skipped);

  /**
   * At the end of the game: the thread that works them out ends.
   */
  void StopShapes();
} // namespace moho::particletrim
