// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later

#include "scfa/core/utils/SharedSetting.h"
namespace moho
{
  scfa::TSharedSetting<bool> ren_Terrain{true};
  scfa::TSharedSetting<bool> ren_Skirt{true};
  scfa::TSharedSetting<bool> ren_Water{true};
  scfa::TSharedSetting<bool> ren_Reflection{true};
  scfa::TSharedSetting<bool> ren_SkyDome{true};
  scfa::TSharedSetting<bool> ren_Fx{true};
  scfa::TSharedSetting<bool> ren_ErrorCache{true};
  scfa::TSharedSetting<bool> fog_DistanceFog{true};
  scfa::TSharedSetting<bool> snd_SpewSound{false};
  scfa::TSharedSetting<bool> snd_CheckDistance{true};
  scfa::TSharedSetting<bool> snd_CheckLOS{true};
  scfa::TSharedSetting<bool> debug_movie{false};

  /**
   * Frame-driver debug toggles read by WRenViewport::RenderAllHeads /
   * WRenViewport::Render.
   */
  scfa::TSharedSetting<bool> ren_RenderNothing{false};
  scfa::TSharedSetting<bool> ren_ShowWireframe{false};
  scfa::TSharedSetting<bool> ren_OnlyFirstView{false};

  /**
   * Shadow-map tuning latched by Shadow::Init.
   */
  scfa::TSharedSetting<bool> ren_ShadowBlur{true};
  scfa::TSharedSetting<int> ren_ShadowSize{1024};

  /**
   * Two more of the same never-defined kind, and the worst placed of the lot.
   * `ren_Shadows` is the first thing WRenViewport::RenderShadows tests, and
   * `ren_UnitSilhouette` gates the silhouette pass inside WRenViewport::Render
   * - so every frame read both of them through a /FORCE'd null and faulted
   * before drawing anything.
   */
  scfa::TSharedSetting<bool> ren_Shadows{true};
  scfa::TSharedSetting<bool> ren_UnitSilhouette{false};

  /**
   * Render/UI/editor toggles that were declared extern all over the tree but
   * never defined anywhere. The link runs with /FORCE, so each one resolved to
   * the image base instead of failing - and the first byte there is 'M' from
   * the MZ header, so every one of these bools read back as true. That is how
   * the frame-time bar HUD came to draw during startup and take an access
   * violation in CD3DPrimBatcher::SetTexture.
   *
   * These start at zero.
   */
  scfa::TSharedSetting<bool> ren_Ui{true};
  scfa::TSharedSetting<bool> ren_NormalDecals{true};
  scfa::TSharedSetting<bool> ren_Splats{true};
  scfa::TSharedSetting<bool> ren_GenerateMesh{true};
  scfa::TSharedSetting<bool> ren_Decals{true};
  scfa::TSharedSetting<bool> ren_ClipDecals{true};
  /**
   * Added in our engine implementation: 4 (was 2) clips fewer decals away, and ren_DecalFadeFraction 0.25 (was 0.5)
   * fades them in instead of popping them up. FAF's interface sets the same values in a game.
   */
  scfa::TSharedSetting<int> ren_ClipDecalLevel{4};
  scfa::TSharedSetting<bool> ren_IgnoreDecalLOD{false};
  scfa::TSharedSetting<int> ren_DecalFidelity{0};
  scfa::TSharedSetting<bool> ren_bicubicnormals{true};
  scfa::TSharedSetting<float> ren_ShadowCoeff{3.0f};
  scfa::TSharedSetting<float> ren_ShadowLOD{250.0f};
  scfa::TSharedSetting<bool> ren_glowingDecals{true};
  scfa::TSharedSetting<bool> ren_ForceUpdateMinimapTerrain{true};
  scfa::TSharedSetting<bool> ren_Bloom{true};
  scfa::TSharedSetting<bool> ed_EnableHook{true};
  scfa::TSharedSetting<bool> ren_Oblivion{false};
  scfa::TSharedSetting<bool> ren_ShowNormals{false};
  /**
   * Gates the terrain dirty-rect debug overlay, read.
   */
  scfa::TSharedSetting<bool> ren_ShowDirtyTerrain{false};
  scfa::TSharedSetting<bool> ren_DecalOverDraw{false};
  scfa::TSharedSetting<bool> ren_ShowFrameTimes{false};
  scfa::TSharedSetting<bool> ren_ShowNetworkStats{false};
  scfa::TSharedSetting<bool> ren_ShowBandwidthUsage{false};
  scfa::TSharedSetting<bool> UI_ShowControlUnderMouse{false};

  /**
   * Save/restore triple read and cleared by WRenViewport::RenderPreviewImage
   * around the strategic-map preview render pass, alongside the
   * ren_Ui/ren_Fx/fog_DistanceFog/ren_Shadows toggles above.
   */
  scfa::TSharedSetting<bool> ren_WorldBorder{true};
  scfa::TSharedSetting<bool> ren_Select{true};
  scfa::TSharedSetting<bool> ren_fog{true};

  scfa::TSharedSetting<int> ren_BloomBlurCount{2};
  scfa::TSharedSetting<float> ren_BandwidthDisplaySeconds{10.0f};
  scfa::TSharedSetting<float> ren_BandwidthDisplayKernel{1.0f};

  /**
   * Session-beat toggles read by `CWldSession::DoBeat` / `SessionFrame`.
   * `ren_FogOfWar` starts true; the other two start false.
   */
  scfa::TSharedSetting<bool> ren_FogOfWar{true};
  /**
   * Added in our engine implementation: the map editor's "Hide the fog". The renderer leaves
   * the fog-of-war overlay out while it is set; `ren_FogOfWar` itself is the sim's, rewritten
   * from each beat.
   */
  bool ren_FogOfWarHidden = false;
  /**
   * Gates the playable-boundary pass in WRenViewport::Render, read.
   */
  scfa::TSharedSetting<bool> ren_PlayableBoundary{true};
  scfa::TSharedSetting<bool> dbg_Metronome{false};
  /**
   * Free-runs the beat drain: the frame loop stops waiting for the tick clock
   * and consumes every packet the sim has queued.
   */
  scfa::TSharedSetting<bool> wld_RunWithTheWind{false};

  int snd_index = 0;

  /**
   * Every value here is the initialiser read straight out of that block; the
   * ones that were wrong are why the world view sat at a shallow, oblique angle
   * instead of looking down the way the original does.
   */
  scfa::TSharedSetting<float> cam_NearZoom{5.0f};
  scfa::TSharedSetting<float> cam_NearPitch{40.0f};
  scfa::TSharedSetting<float> cam_ZoomAmount{0.4f};
  scfa::TSharedSetting<float> cam_ZoomSpeedLarge{5.0f};
  scfa::TSharedSetting<float> cam_ZoomSpeedSmall{0.5f};
  scfa::TSharedSetting<float> cam_NearFOV{65.0f};
  scfa::TSharedSetting<float> cam_FarFOV{60.0f};
  /**
   * 89.9 degrees, i.e. all but straight down. At the 60 this carried, the
   * zoomed-out view stayed steeply oblique and the map read as tilted.
   */
  scfa::TSharedSetting<float> cam_FarPitch{89.9f};
  scfa::TSharedSetting<float> cam_SpinSpeed{360.0f};
  /**
   * zero, so a spin cannot drop the camera through the horizon.
   */
  scfa::TSharedSetting<float> cam_MinSpinPitch{0.1f};
  scfa::TSharedSetting<float> cam_ShakeMult{1.0f};
  scfa::TSharedSetting<float> cam_PanSpeed{1.0f};
  scfa::TSharedSetting<float> cam_EntityBoxExpand{20.0f};
  scfa::TSharedSetting<float> ren_BorderSize{5.0f};
  scfa::TSharedSetting<float> ren_SyncTerrainLOD{128.0f};
  scfa::TSharedSetting<float> ren_FrameTimeSeconds{1.0f};
  scfa::TSharedSetting<float> wld_SkewRateAdjustBase{1.03f};
  /**
   * With wld_SkewCorrection on, 15% gives back a stall of a few hundred ms in a few
   * seconds.
   */
  scfa::TSharedSetting<float> wld_SkewRateAdjustMax{1.15f};
  scfa::TSharedSetting<float> fog_OffsetMultiplier{1.01f};
  scfa::TSharedSetting<float> ren_ShoreErrorCoeff{0.4f};
  scfa::TSharedSetting<float> ren_DecalAlbedoLodCutoff{15.0f};
  scfa::TSharedSetting<float> ren_DecalNormalLodCutoff{6.0f};
  scfa::TSharedSetting<float> ren_DecalFlatTol{0.05f};
  scfa::TSharedSetting<float> ren_DecalFadeFraction{0.25f};
  /**
   * This is the screen-error threshold
   * `CTesselator::GetIntersectionResult` scales the view-space depth by:
   * maxAllowedError = shoreErrorCoeff * projectedDepth * ren_maxViewError
   * return (tierMaxError < maxAllowedError) ? kAccept : kSplit; With 1.0f and a
   * camera ~900 units from the terrain the threshold came out around 900, which
   * no real tier error ever exceeds, so EVERY quadtree node returned kAccept
   * and the entire map tessellated to a single quad - `mSkirtStartIndex == 6`,
   * i.e. 2 triangles, measured live. The terrain draw then "succeeded"
   * (DrawNormals returned true) while emitting nothing, which is why the 3D
   * viewport rendered empty while the HUD drew normally.
   */
  float ren_maxViewError = 0.003f;
} // namespace moho
