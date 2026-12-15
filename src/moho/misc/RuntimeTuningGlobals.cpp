// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
namespace moho
{
  bool ren_Terrain = true;
  bool ren_Skirt = true;
  bool ren_Water = true;
  bool ren_Reflection = true;
  bool ren_SkyDome = true;
  bool ren_Fx = true;
  bool ren_ErrorCache = true;
  bool fog_DistanceFog = true;
  bool snd_SpewSound = false;
  bool snd_CheckDistance = true;
  bool snd_CheckLOS = true;
  bool debug_movie = false;

  // Frame-driver debug toggles read by WRenViewport::RenderAllHeads /
  // WRenViewport::Render.
  bool ren_RenderNothing = false;
  bool ren_ShowWireframe = false;
  bool ren_OnlyFirstView = false;

  // Shadow-map tuning latched by Shadow::Init.
  bool ren_ShadowBlur = true;
  int ren_ShadowSize = 1024;

  // Two more of the same never-defined kind, and the worst placed of the lot.
  // `ren_Shadows` is the first thing WRenViewport::RenderShadows tests, and
  // `ren_UnitSilhouette` gates the silhouette pass inside WRenViewport::Render
  // - so every frame read both of them through a /FORCE'd null and faulted
  // before drawing anything.
  bool ren_Shadows = true;         // 0x00F57E53 = 0x01
  bool ren_UnitSilhouette = false;

  // Render/UI/editor toggles that were declared extern all over the tree but
  // never defined anywhere. The link runs with /FORCE, so each one resolved to
  // the image base instead of failing - and the first byte there is 'M' from
  // the MZ header, so every one of these bools read back as true. That is how
  // the frame-time bar HUD came to draw during startup and take an access
  // violation in CD3DPrimBatcher::SetTexture.
  //
  // Addresses in the zero-fill tail of .data carry no bytes in the image and
  // therefore start at zero.
  bool ren_Ui = true;                        // 0x00F57DE7 = 0x01
  bool ren_NormalDecals = true;              // 0x00F57DDE = 0x01
  bool ren_Splats = true;                    // 0x00F57DDF = 0x01
  bool ren_GenerateMesh = true;              // 0x00F57DE0 = 0x01
  bool ren_Decals = true;                    // 0x00F57DDD = 0x01
  bool ren_ClipDecals = true;                // 0x00F57B7F = 0x01
  int ren_ClipDecalLevel = 2;                // 0x00F57DB4 = 2
  bool ren_IgnoreDecalLOD = false;
  int ren_DecalFidelity = 0;
  bool ren_bicubicnormals = true;            // 0x00F57DC1 = 0x01
  float ren_ShadowCoeff = 3.0f;              // 0x00F57E00 = 3.0f
  float ren_ShadowLOD = 250.0f;              // 0x00F57E04 = 250.0f
  bool ren_glowingDecals = true;             // 0x00F57DE1 = 0x01
  bool ren_ForceUpdateMinimapTerrain = true; // 0x00F57DE2 = 0x01
  bool ren_Bloom = true;                     // 0x00F57E51 = 0x01
  bool ed_EnableHook = true;                 // 0x00F57E55 = 0x01
  bool ren_Oblivion = false;
  bool ren_ShowNormals = false;
  /// Gates the terrain dirty-rect debug overlay, read.
  bool ren_ShowDirtyTerrain = false;
  bool ren_DecalOverDraw = false;
  bool ren_ShowFrameTimes = false;
  bool ren_ShowNetworkStats = false;
  bool ren_ShowBandwidthUsage = false;
  bool UI_ShowControlUnderMouse = false;

  // Save/restore triple read and cleared by WRenViewport::RenderPreviewImage
  // around the strategic-map preview render pass, alongside the
  // ren_Ui/ren_Fx/fog_DistanceFog/ren_Shadows toggles above.
  bool ren_WorldBorder = true; // 0x00F57E48 = 0x01
  bool ren_Select = true;      // 0x00F57E4C = 0x01
  bool ren_fog = true;         // 0x00F57E4D = 0x01

  int ren_BloomBlurCount = 2;                // 0x00F57E7C = 2
  float ren_BandwidthDisplaySeconds = 10.0f; // 0x00F57E84 = 10.0f
  float ren_BandwidthDisplayKernel = 1.0f;   // 0x00F57E88 = 1.0f

  // Session-beat toggles read by `CWldSession::DoBeat` / `SessionFrame`.
  // `ren_FogOfWar` is the only one with a byte in the image (0x00F57DC3 = 1);
  // the other two sit in the zero-fill tail of .data and therefore start false.
  bool ren_FogOfWar = true; // 0x00F57DC3 = 0x01
  /// Added in our engine implementation: the map editor's "Hide the fog". The renderer leaves
  /// the fog-of-war overlay out while it is set; `ren_FogOfWar` itself is the sim's, rewritten
  /// from each beat.
  bool ren_FogOfWarHidden = false;
  /// Gates the playable-boundary pass in WRenViewport::Render, read.
  bool ren_PlayableBoundary = true; // 0x00F57E4E = 0x01
  bool dbg_Metronome = false;
  /// Free-runs the beat drain: the frame loop stops waiting for the tick clock
  /// and consumes every packet the sim has queued.
  bool wld_RunWithTheWind = false;

  int snd_index = 0;

  // Every value here is the initialiser read straight out of that block; the
  // ones that were wrong are why the world view sat at a shallow, oblique angle
  // instead of looking down the way the original does.
  float cam_NearZoom = 5.0f;
  float cam_NearPitch = 40.0f;
  float cam_ZoomAmount = 0.4f;
  float cam_ZoomSpeedLarge = 5.0f;
  float cam_ZoomSpeedSmall = 0.5f;
  float cam_NearFOV = 65.0f;
  float cam_FarFOV = 60.0f;
  /// 89.9 degrees, i.e. all but straight down. At the 60 this carried, the
  /// zoomed-out view stayed steeply oblique and the map read as tilted.
  float cam_FarPitch = 89.9f;
  float cam_SpinSpeed = 360.0f;
  /// zero, so a spin cannot drop the camera through the horizon.
  float cam_MinSpinPitch = 0.1f;
  float cam_ShakeMult = 1.0f;
  float cam_PanSpeed = 1.0f;
  float cam_EntityBoxExpand = 20.0f;
  float ren_BorderSize = 5.0f;          // 0x00F57DB8
  float ren_SyncTerrainLOD = 128.0f;    // 0x00F579A0
  float ren_FrameTimeSeconds = 1.0f;    // 0x00F57E5C
  float wld_SkewRateAdjustBase = 1.03f; // 0x00F57A08
  // With wld_SkewCorrection on, 15% gives back a stall of a few hundred ms in a few
  // seconds.
  float wld_SkewRateAdjustMax = 1.15f;    // 0x00F57A0C
  float fog_OffsetMultiplier = 1.01f;     // 0x00F57E60
  float ren_ShoreErrorCoeff = 0.4f;       // 0x00F57DBC
  float ren_DecalAlbedoLodCutoff = 15.0f; // 0x00F579BC
  float ren_DecalNormalLodCutoff = 6.0f;  // 0x00F579B8
  float ren_DecalFlatTol = 0.05f;         // 0x00F579C4
  float ren_DecalFadeFraction = 0.5f;     // 0x00F579C0
  // 0x00F57DB0. This is the screen-error threshold
  // `CTesselator::GetIntersectionResult` scales the view-space depth by:
  // maxAllowedError = shoreErrorCoeff * projectedDepth * ren_maxViewError
  // return (tierMaxError < maxAllowedError) ? kAccept : kSplit; With 1.0f and a
  // camera ~900 units from the terrain the threshold came out around 900, which
  // no real tier error ever exceeds, so EVERY quadtree node returned kAccept
  // and the entire map tessellated to a single quad - `mSkirtStartIndex == 6`,
  // i.e. 2 triangles, measured live. The terrain draw then "succeeded"
  // (DrawNormals returned true) while emitting nothing, which is why the 3D
  // viewport rendered empty while the HUD drew normally.
  float ren_maxViewError = 0.003f;
} // namespace moho
