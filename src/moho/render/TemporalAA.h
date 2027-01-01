// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation.
//
// Added in our engine implementation (`ren_Taa`): temporal anti-aliasing for the first world view on Direct3D 12
// and Vulkan (scfa/gal/upscale/TemporalUpscaler.h). `Jitter` hands the world passes a copy of the view's camera whose
// projection is moved by a sub-pixel offset that changes every frame; the view's overlay (strategic icons) draws with
// the unmoved camera, so it stays pixel-exact. `Resolve`, in the post passes, blends the frame with the reprojected
// history and replaces FXAA while it runs. Off by default.

#include <cstdint>

#include "moho/render/UnitMotion.h"
#include "moho/render/camera/GeomCamera3.h"
#include "scfa/gal/upscale/TemporalUpscaler.h"

namespace scfa::gal
{
  class Device;
  class RenderTarget;
} // namespace scfa::gal

namespace moho
{
  class MeshRenderer;
  struct ScaledWorldDepth;

  extern int ren_Taa;
  extern float ren_RenderScale;
  extern int ren_TaaSharp;

  class TemporalAA
  {
  public:
    [[nodiscard]] static TemporalAA& Get();

    /**
     * `ren_Taa` is on, the renderer is Direct3D 12 or Vulkan with compute, and the programs built.
     */
    [[nodiscard]] bool IsActive();

    /**
     * This frame's camera for the world passes: `camera` with its projection moved by this frame's offset and, with
     * ren_RenderScale under 1, a smaller viewport. With `larger`, ren_RenderScale above 1, the world is drawn into
     * targets of its own (REN_BeginScaledWorld) and brought to the view's size before the resolve, so the offset is one
     * of the view's own pixels.
     */
    [[nodiscard]] GeomCamera3*
    Jitter(const GeomCamera3& camera, bool allowScale, bool larger, int windowWidth, int windowHeight);

    /**
     * The view's full rectangle this frame (origin x, y, width, height), what the post passes and overlays use.
     */
    [[nodiscard]] const int* FullRect() const noexcept
    {
      return mFullRect;
    }

    /**
     * A frame was jittered and waits for its resolve.
     */
    [[nodiscard]] bool Pending() const noexcept
    {
      return mPending;
    }

    /**
     * The units of the view that moved since the last frame (ren_TaaMotion), once `meshes` holds its batch.
     */
    void NoteUnits(const MeshRenderer& meshes);

    /**
     * The end of a world view: a frame the resolve didn't take is dropped (its history isn't trusted).
     */
    void EndView() noexcept
    {
      if (mPending) {
        mPending = false;
        mUpscaler.Forget();
      }
      EndWorldTextures();
    }

    /**
     * A preview picture is being drawn (WRenViewport::RenderPreviewImage): no offset, no history.
     */
    void SetPreviewRender(
      bool preview
    ) noexcept
    {
      mPreview = preview;
    }
    [[nodiscard]] bool PreviewRender() const noexcept
    {
      return mPreview;
    }

    /**
     * Blends the view with its last frames: into the bound target, or with `composite` off into ResolvedFrame or, where
     * that is none, for DrawResult. False when it was not made: the picture is as it was drawn, in DrawnRect.
     */
    [[nodiscard]] bool Resolve(
      scfa::gal::RenderTarget& copy,
      const ScaledWorldDepth& worldDepth,
      const scfa::view::Area& view,
      bool composite = true
    );

    /**
     * The part of the view that the world was drawn into, smaller than FullRect with a 3D resolution under 100 %.
     */
    [[nodiscard]] scfa::view::Area DrawnRect() const noexcept
    {
      return {mFullRect[0], mFullRect[1], mLowWidth, mLowHeight};
    }

    /**
     * The texture that holds the picture, for sharpening and grading; none where DrawResult draws it.
     */
    [[nodiscard]] scfa::gal::RenderTarget* ResolvedFrame() const noexcept
    {
      return mUpscaler.Picture();
    }

    /**
     * Draws the picture into the bound target.
     */
    void DrawResult(
      const scfa::view::Area& view
    )
    {
      mUpscaler.Draw(view);
    }

  private:
    /**
     * Textures are read as their effects ask again: the interface and other views aren't rebuilt from several frames.
     */
    static void EndWorldTextures() noexcept;
    /**
     * ren_ShadingRate: the tiles of this frame, from what the last one showed.
     */
    void UpdateShadingRate();

    scfa::gal::TemporalUpscaler mUpscaler;
    UnitMotion mUnitMotion; // ren_TaaMotion
    bool mPending = false;
    bool mPreview = false;
    /**
     * What the last frames belong to: another camera, map or replay time is another picture.
     */
    const GeomCamera3* mHistoryCamera = nullptr;
    const void* mHistoryMap = nullptr;
    int mHistoryTick = 0;
    float mHistoryEye[3]{};
    std::uint32_t mFrame = 0U;
    std::uint32_t mFrameDrawn = 0U; // the number of the frame being drawn, whose offset it has
    float mScale = 1.0f;            // ren_RenderScale this frame
    int mLowWidth = 0;              // the area the world is drawn into this frame
    int mLowHeight = 0;
    float mJitterPixels[2]{}; // this frame's offset in drawn pixels (x right, y down)
    int mFullRect[4]{};       // the view's rectangle at full size
    GeomCamera3 mJittered;
    scfa::gal::Matrix mViewProjection{};        // this frame's unmoved view-projection
    scfa::gal::Matrix mInverseViewProjection{}; // and its inverse, without the camera's position (EyeRelative.h)
    float mEye[3]{};                            // the camera's position for it
  };
} // namespace moho
