// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "legacy/containers/Vector.h"
#include "moho/mesh/MeshThumbnailRenderer.h"
#include "moho/misc/CountedObject.h"
#include "moho/render/BoundaryRenderer.h"
#include "moho/render/CRenFrame.h"
#include "moho/render/Clutter.h"
#include "moho/render/MapImager.h"
#include "moho/render/RangeRenderer.h"
#include "moho/render/Shadow.h"
#include "moho/render/Silhouette.h"
#include "moho/render/VisionRenderer.h"
#include "moho/render/d3d/CD3DFont.h"
#include "moho/render/d3d/WD3DViewport.h"
#include "moho/sim/CDebugCanvas.h"
#include "moho/math/Vector2.h"

class ShellMouseEvent;

namespace moho
{
  /**
   * Added in our engine implementation: when set, the viewport leaves the keyboard focus where it is as the mouse
   * leaves it, instead of giving it to the second head's window (OnMouseLeave). The map editor sets it while it
   * draws the view into its panels' window, the second head: the real cursor is then never over the viewport's
   * own window, so the game saw the mouse leave all the time and the keys went to the panels.
   */
  extern bool gViewportLeaveKeepsFocus;

  /**
   * Added in our engine implementation: called at the start of each head's frame, right after the mesh thumbnails
   * render and before the head's own target is bound again (so it may render into targets of its own).
   */
  extern void (*gViewportBeforeFrame)(int head);

  class IRenderWorldView;
  /**
   * Added in our engine implementation: when set, the viewport draws this one of its world views and skips the others
   * (they stay registered). The map editor sets it to its own view while a play runs behind it, so the editor's map
   * shows and the session's world views wait. Null in the game.
   */
  extern IRenderWorldView* gViewportOnlyView;

  class CD3DDepthStencil;
  class CD3DDynamicTextureSheet;
  class CD3DPrimBatcher;
  class CD3DRenderTarget;
  class CD3DTextureBatcher;
  class CWldMap;
  class CWldSession;
  class ID3DRenderTarget;
  class ID3DTextureSheet;
  class IRenderWorldView;
  class IWldTerrainRes;
  class TerrainCommon;
  struct GeomCamera3;

  /**
   * One head's bloom post-process: two half-size targets the blur ping-pongs
   * between and the two frame quads that draw into them.
   *
   * Constructed and destroyed as the `WRenViewport::mBloomRenderers[2]` array
   * (stride 0xAC).
   */
  class CBloomRenderer
  {
  public:
    /**
     * Default-constructs the targets and frames, then zeroes the extent and
     * head - in the body, after the members, as the stores run.
     */
    CBloomRenderer();

    /**
     * `ResetRenderTargets()`, then the members go in reverse order.
     */
    ~CBloomRenderer();

    /**
     * Binds this renderer to `head`: caches half the head's extent, creates the two half-size targets, and lays out
     * both frame quads - the composite pass at half size, the extract pass at the full head size.
     */
    int Init(int head);

    /**
     * Destroys both frames' vertex sheets and drops both targets.
     */
    void ResetRenderTargets() noexcept;

    /**
     * Copies the glowing part of the head's back buffer into the extract target, blurs it `ren_BloomBlurCount` times
     * between the two targets, and adds the result back onto the back buffer.
     */
    void DoBloom(float amount);

  private:
    /**
     * Draws the composite quad at half size with `technique`, sampling `texture`.
     */
    void RenderToBlur(const char* technique, std::shared_ptr<ID3DRenderTarget> texture);

    /**
     * Draws the extract quad over the whole head with "TFrameAdd", sampling
     * `texture`.
     */
    void RenderToBackBuffer(std::shared_ptr<ID3DRenderTarget> texture);

  public:
    // Half the head's extent.
    std::uint32_t mWidth;                                  // +0x00
    std::uint32_t mHeight;                                 // +0x04
    std::shared_ptr<ID3DRenderTarget> mRenderTargets[2];   // +0x08
    CRenFrame mExtractFrame;                               // +0x18
    CRenFrame mCompositeFrame;                             // +0x60
    std::uint32_t mHead;                                   // +0xA8
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CBloomRenderer, mRenderTargets) == 0x08,
    "moho::CBloomRenderer::mRenderTargets offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CBloomRenderer, mExtractFrame) == 0x18,
    "moho::CBloomRenderer::mExtractFrame offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CBloomRenderer, mCompositeFrame) == 0x60,
    "moho::CBloomRenderer::mCompositeFrame offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CBloomRenderer, mHead) == 0xA8, "moho::CBloomRenderer::mHead offset must be 0xA8");
  SCFA_LAYOUT_ASSERT(sizeof(CBloomRenderer) == 0xAC, "moho::CBloomRenderer size must be 0xAC");

  /**
   * One world view the game viewport draws: the view, the head it draws on, its
   * draw order, and the terrain renderer AddWorldView made for it.
   */
  struct SWorldViewInfo
  {
    IRenderWorldView* mView;                   // +0x00
    std::int32_t mHead;                        // +0x04
    std::int32_t mDepth;                       // +0x08
    std::shared_ptr<TerrainCommon> mTerrain;   // +0x0C
  };

  SCFA_LAYOUT_ASSERT(offsetof(SWorldViewInfo, mDepth) == 0x08, "moho::SWorldViewInfo::mDepth offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SWorldViewInfo, mTerrain) == 0x0C, "moho::SWorldViewInfo::mTerrain offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(sizeof(SWorldViewInfo) == 0x14, "moho::SWorldViewInfo size must be 0x14");

  /**
   * The game viewport: the D3D window the world is rendered into, with every
   * renderer the world pass uses.
   *
   * It overrides slot 1 (the deleting destructor), slot 6 (rows 0x00F5AB58})
   * and the six device hooks 131-136; slot 124 stays WD3DViewport's
   * MSWWindowProc. Allocated by REN_CreateGameViewport as
   * `operator new(0x21A8)`.
   *
   * The member order is the constructor's, which runs them in this sequence and
   * leaves the screen/head block uninitialised, and the destructor's, which
   * undoes them in reverse and has no body of its own.
   */
  class WRenViewport : public WD3DViewport
  {
  public:
    /**
     * Builds the D3D window, default-constructs every renderer, and sets the
     * head count from `hasSecondHead`.
     */
    WRenViewport(ShellWindow* parent, scfa::StrArg title, const ShellSize& size, bool hasSecondHead);

    /**
     * Nothing beyond the member destructors and ~WD3DViewport.
     */
    ~WRenViewport() override;

    /**
     * Builds every device-dependent resource the viewport renders through: the texture and primitive batchers (only
     * when `createBatchers` - the first bind), the debug font, each renderer's resources, the dynamic texture sheet.
     */
    void D3DWindowOnDeviceInit(bool createBatchers) override;

    /**
     * One engine frame: resets the frame's render stats, ticks each world view, advances the mesh interpolant, then
     * renders each head. A paint that arrives while one is already in progress is dropped.
     */
    void D3DWindowOnDeviceRender() override;

    /**
     * The inverse of D3DWindowOnDeviceInit: drops every device-dependent resource so none of them survives into
     * IDirect3DDevice9::Reset, which fails outright while a default-pool surface is still referenced.
     */
    void D3DWindowOnDeviceExit(bool fullShutdown) override;

    /**
     * Renders a top-down strategic snapshot of the loaded map into the preview sheet GetPreviewImage returns: one
     * Render against a throwaway camera framed on the map.
     */
    void RenderPreviewImage(bool forceRegenerate) override;

    /**
     * Returns the dynamic texture sheet the preview is rendered into.
     */
    std::shared_ptr<ID3DTextureSheet> GetPreviewImage() override;

    /**
     * Returns the primitive batcher.
     */
    CD3DPrimBatcher* GetPrimBatcher() const override;

    /**
     * Once the GAL device is ready, gives keyboard focus to the first head's
     * window.
     */
    void OnMouseEnter(ShellMouseEvent& event);

    /**
     * Once the GAL device is ready and there is a second head, gives keyboard
     * focus to that head's window.
     */
    void OnMouseLeave(ShellMouseEvent& event);

    /**
     * Re-adds `view` in depth order with a new terrain renderer bound to the
     * loaded map's terrain.
     */
    void AddWorldView(IRenderWorldView* view, int head, int depth);

    /**
     * Erases the first entry for `view`.
     */
    void RemoveWorldView(IRenderWorldView* view);

  private:
    /**
     * Renders one head: binds its targets, then runs the terrain, mesh, effects, water, shadow, bloom and UI passes for
     * each world view in `worldViews` that draws on it.
     */
    void Render(int head, fa::vector<SWorldViewInfo>& worldViews);

    /**
     * Draws the UI and the debug overlays over the head's full extent.
     */
    void RenderUI(const fa::vector<SWorldViewInfo>& worldViews);

    /**
     * Draws where `camera` meets the ground as an outline.
     */
    void RenderCameraOutline(const GeomCamera3* camera, float groundY, bool useFocusedColor);

    /**
     * Renders the cartographic (map-mode) views of `head`; returns how many it
     * drew.
     */
    unsigned int RenderCartographic(int head, fa::vector<SWorldViewInfo>& worldViews);

    void TransformTerrainNormals();

    void RenderCompositeTerrain(TerrainCommon* terrain);

    /**
     * Binds the sky target for the head and draws the terrain's sky dome. The symbol names SkyDome::Render, but `this`
     * is the viewport: it reads mHead, mScreenPos, mScreenSize and mCam.
     */
    void RenderSkyDome();

    void RenderWaterMask(TerrainCommon* terrain);

    /**
     * At medium fidelity and above, copies the head's primary target into the refraction sheet; `clampToViewportRect`
     * limits the copy to the local viewport rect.
     */
    void RenderCopyForRefraction(bool clampToViewportRect);

    void RenderMeshes(int meshFlags, bool mirrored);

    void RenderEffects(bool renderWaterSurface);

    void RenderRefractingEffects();

    void RenderWater(TerrainCommon* terrain);

    void RenderReflections();

    /// Added in our engine implementation (water bodies): the lake reflection after the sea's; `meshes` false when
    /// reflections are off, which still clears the target lakes sample.
    void RenderWaterBodyReflection(bool meshes);

    /// Added in our engine implementation (water bodies): drops the lake reflection
    /// targets with the device.
    static void ReleaseWaterBodyReflections();

    void SetViewportToLocalScreen();

    /**
     * Added in our engine implementation: one world view of `Render`'s per-view
     * loop.
     */
    void RenderWorldView(SWorldViewInfo* worldView, int head, const SWorldViewInfo* begin, bool regenerateShoreline);

    /**
     * Added in our engine implementation: FXAA, sharpening and grading (ren_Fxaa, ren_Sharpen,
     * ren_Grade) over the world view being drawn, inside its viewport, before its overlay pass.
     */
    void RenderWorldViewPostEffects();

    void UpdateRenderViewportCoordinates();

    void FogOn(float offsetMultiplier);

    void FogOff();

    void RenderTerrainNormals(TerrainCommon* terrain);

  public:
    CBloomRenderer mBloomRenderers[2];        // +0x0128
    CRenFrame mFrame;                         // +0x0280
    CDebugCanvas mDebugCanvas;                // +0x02C8
    moho::math::Vector2i mScreenPos;          // +0x0308
    moho::math::Vector2i mScreenSize;         // +0x0310
    moho::math::Vector2i mFullScreen;         // +0x0318
    std::int32_t mHead;                       // +0x0320
    bool mHasSecondaryHead;                   // +0x0324
    std::int32_t mNumHeads;                   // +0x0328
    MapImager mMapImager;                     // +0x032C
    MeshThumbnailRenderer mThumbnailRenderer; // +0x0340
    RangeRenderer mRangeRenderer;             // +0x037C
    VisionRenderer mVisionRenderer;           // +0x0410
    BoundaryRenderer mBoundaryRenderer;       // +0x0488
    Shadow mShadowRenderer;                   // +0x04F0
    Clutter mClutter;                         // +0x0808
    Silhouette mSilhouetteRenderer;           // +0x2134
    // The session Render is drawing: stored, read and cleared. The fog-of-war
    // guard reads [ebx+488h] from the same register, CWldSession::FocusArmy,
    // which pins the type.
    CWldSession* mSession;                             // +0x2140
    fa::vector<SWorldViewInfo> mWorldViews;            // +0x2144
    std::shared_ptr<CD3DTextureBatcher> mTexBatcher;   // +0x2154
    std::shared_ptr<CD3DPrimBatcher> mPrimBatcher;     // +0x215C
    // Concrete types, not the interfaces: D3DWindowOnDeviceInit fills them
    // from ID3DDeviceResources::CreateRenderTarget / CreateDepthStencil.
    std::shared_ptr<CD3DRenderTarget> mPrimaryTargetLocks[2];        // +0x2164
    std::shared_ptr<CD3DRenderTarget> mSecondaryTargetLocks[2];      // +0x2174
    std::shared_ptr<CD3DDepthStencil> mDepthStencilLocks[2];         // +0x2184
    std::shared_ptr<CD3DDynamicTextureSheet> mDynamicTextureSheet;   // +0x2194
    GeomCamera3* mCam;                                               // +0x219C
    CountedPtr<CD3DFont> mFont;                                      // +0x21A0

    DECLARE_EVENT_TABLE()
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mBloomRenderers) == 0x128,
    "moho::WRenViewport::mBloomRenderers offset must be 0x128"
  );
  SCFA_LAYOUT_ASSERT(offsetof(WRenViewport, mFrame) == 0x280, "moho::WRenViewport::mFrame offset must be 0x280");
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mDebugCanvas) == 0x2C8,
    "moho::WRenViewport::mDebugCanvas offset must be 0x2C8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mScreenPos) == 0x308,
    "moho::WRenViewport::mScreenPos offset must be 0x308"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mFullScreen) == 0x318,
    "moho::WRenViewport::mFullScreen offset must be 0x318"
  );
  SCFA_LAYOUT_ASSERT(offsetof(WRenViewport, mHead) == 0x320, "moho::WRenViewport::mHead offset must be 0x320");
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mHasSecondaryHead) == 0x324,
    "moho::WRenViewport::mHasSecondaryHead offset must be 0x324"
  );
  SCFA_LAYOUT_ASSERT(offsetof(WRenViewport, mNumHeads) == 0x328, "moho::WRenViewport::mNumHeads offset must be 0x328");
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mMapImager) == 0x32C,
    "moho::WRenViewport::mMapImager offset must be 0x32C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mThumbnailRenderer) == 0x340,
    "moho::WRenViewport::mThumbnailRenderer offset must be 0x340"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mRangeRenderer) == 0x37C,
    "moho::WRenViewport::mRangeRenderer offset must be 0x37C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mVisionRenderer) == 0x410,
    "moho::WRenViewport::mVisionRenderer offset must be 0x410"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mBoundaryRenderer) == 0x488,
    "moho::WRenViewport::mBoundaryRenderer offset must be 0x488"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mShadowRenderer) == 0x4F0,
    "moho::WRenViewport::mShadowRenderer offset must be 0x4F0"
  );
  SCFA_LAYOUT_ASSERT(offsetof(WRenViewport, mClutter) == 0x808, "moho::WRenViewport::mClutter offset must be 0x808");
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mSilhouetteRenderer) == 0x2134,
    "moho::WRenViewport::mSilhouetteRenderer offset must be 0x2134"
  );
  SCFA_LAYOUT_ASSERT(offsetof(WRenViewport, mSession) == 0x2140, "moho::WRenViewport::mSession offset must be 0x2140");
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mWorldViews) == 0x2144,
    "moho::WRenViewport::mWorldViews offset must be 0x2144"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mTexBatcher) == 0x2154,
    "moho::WRenViewport::mTexBatcher offset must be 0x2154"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mPrimBatcher) == 0x215C,
    "moho::WRenViewport::mPrimBatcher offset must be 0x215C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mPrimaryTargetLocks) == 0x2164,
    "moho::WRenViewport::mPrimaryTargetLocks offset must be 0x2164"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mSecondaryTargetLocks) == 0x2174,
    "moho::WRenViewport::mSecondaryTargetLocks offset must be 0x2174"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mDepthStencilLocks) == 0x2184,
    "moho::WRenViewport::mDepthStencilLocks offset must be 0x2184"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(WRenViewport, mDynamicTextureSheet) == 0x2194,
    "moho::WRenViewport::mDynamicTextureSheet offset must be 0x2194"
  );
  SCFA_LAYOUT_ASSERT(offsetof(WRenViewport, mCam) == 0x219C, "moho::WRenViewport::mCam offset must be 0x219C");
  SCFA_LAYOUT_ASSERT(offsetof(WRenViewport, mFont) == 0x21A0, "moho::WRenViewport::mFont offset must be 0x21A0");
  // mFont ends at +0x21A4; the last four bytes are tail padding (nothing in the
  // binary touches +0x21A4). Shadow makes the class 8-byte aligned.
  SCFA_LAYOUT_ASSERT(sizeof(WRenViewport) == 0x21A8, "moho::WRenViewport size must be 0x21A8");

  extern WRenViewport* ren_Viewport;

  /**
   * `new WRenViewport(parent, title, wxSize(size.x, size.y), hasSecondHead)`.
   */
  [[nodiscard]] WD3DViewport*
  REN_CreateGameViewport(ShellWindow* parent, scfa::StrArg title, const moho::math::Vector2i& size, bool hasSecondHead);

  /**
   * Toggles skeleton display and forwards the new value to the sim driver's
   * sync filter, when there is one.
   */
  void REN_ShowSkeletons();

  /**
   * Returns the loaded map's terrain resource, or null when no map is bound.
   */
  [[nodiscard]] IWldTerrainRes* REN_GetTerrainRes();

  /**
   * The map the renderer draws (`REN_GetTerrainRes`). The world session sets it to its own map when it is
   * constructed and clears it when it is destroyed; `REN_SetWldMap` sets it otherwise.
   */
  extern CWldMap* sWldMap;

  /**
   * Stores `map` in `sWldMap`. The game never calls it; the original map editor
   * drew its own map through it, as the editor here does between plays.
   */
  void REN_SetWldMap(CWldMap* map);
} // namespace moho
