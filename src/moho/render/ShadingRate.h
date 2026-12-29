// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation (ren_ShadingRate).
//
// Ground that lies whole under snow shows through it by a seventh at most, yet its layers, shadows and decals cost as
// much as on a summer's day. A card that shades by a picture of rates can work out one colour there for a block of
// pixels. Each frame a compute pass says for each tile of the target whether it shows such ground alone, and the passes
// of the ground's colour and its decals shade by that. The ground's normals stay fine, as the snow takes its relief
// from them, and so do the snow itself, edges, depth and everything that stands on the ground.

#include <cstdint>
#include <memory>

namespace scfa::gal
{
  class Device;
  class GpuBuffer;
  class GpuProgram;
} // namespace scfa::gal

namespace moho
{
  extern int ren_ShadingRate;

  /** What the last frame showed and this frame's camera, as TemporalAA holds them. */
  struct ShadingRateFrame
  {
    scfa::gal::GpuBuffer* historyDistance = nullptr;
    const void* inverseViewProjection = nullptr; ///< this frame's, without the camera's position (16 floats)
    float viewW[4]{};                            ///< this frame's view-projection w column
    float eye[3]{};
    int viewWidth = 0; ///< the history's size
    int viewHeight = 0;
    int drawnX = 0; ///< where in the target the world is drawn this frame, and how large
    int drawnY = 0;
    int drawnWidth = 0;
    int drawnHeight = 0;
  };

  class ShadingRate
  {
  public:
    [[nodiscard]] static ShadingRate& Get();

    /** Works out this frame's tiles; every pixel is shaded when no ground lies whole under snow. */
    void Update(scfa::gal::Device& device, const ShadingRateFrame& frame);
    /** No tiles until the next `Update`: every pixel is shaded. */
    void Drop();
    [[nodiscard]] bool Ready() const noexcept
    {
      return mReady;
    }

    /** Logs how many of the last tiles shade how coarsely; waits for the graphics card. */
    void Report();

  private:
    [[nodiscard]] bool Prepare(scfa::gal::Device& device, std::uint32_t words);

    scfa::gal::Device* mDevice = nullptr;
    std::shared_ptr<scfa::gal::GpuProgram> mProgram;
    std::shared_ptr<scfa::gal::GpuBuffer> mRates;
    std::uint32_t mTilesX = 0U;
    std::uint32_t mTilesY = 0U;
    std::uint32_t mRowWords = 0U;
    bool mReady = false;
  };

  /** The draws inside shade as coarsely as the tiles say. */
  class ShadingRateScope
  {
  public:
    ShadingRateScope();
    ~ShadingRateScope();
    ShadingRateScope(const ShadingRateScope&) = delete;
    ShadingRateScope& operator=(const ShadingRateScope&) = delete;

  private:
    scfa::gal::Device* mDevice = nullptr;
  };
} // namespace moho
