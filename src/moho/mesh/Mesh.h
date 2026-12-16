// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <vector>

#include <memory>
#include "scfa/core/containers/FastVector.h"
#include "scfa/core/containers/String.h"
#include "legacy/containers/Map.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/mesh/SpatialDb.h"
#include "moho/mesh/MeshBatchKey.h"
#include "moho/mesh/MeshEnvironment.h"
#include "moho/render/d3d/ShaderVar.h"
#include "moho/containers/TDatList.h"
#include "moho/resource/CResourceWatcher.h"
#include "moho/render/camera/VTransform.h"
#include "moho/math/AxisAlignedBox3.h"
#include "moho/math/Box3.h"
#include "moho/math/Sphere3.h"
#include "moho/math/Vector2.h"

namespace moho
{
  class CGeomSolid3;
  class UserEntity;
  class CAniPose;
  class CD3DPrimBatcher;
  class CDebugCanvas;
  class MeshBatch;
  class Mesh;
  class MeshMaterial;
  class MeshInstance;
  class CD3DDynamicTextureSheet;
  class ID3DTextureSheet;
  class RD3DTextureResource;
  class ID3DRenderTarget;
  class ID3DDepthStencil;
  class Shadow;
  struct ShaderVar;
  enum EEntityType : std::uint32_t;
  struct Vector4f;
  struct RMeshBlueprint;
  struct RMeshBlueprintLOD;
  class RScmResource;
  struct GeomCamera3;

  /**
   * Bounding-sphere probe used by spatial-shard sphere collect lanes
   * (`SpatialDB<MeshInstance>::CollectInSphere` / `SpatialShardData::CollectInSphere`).
   */
  struct SphereBoundsProbe
  {
    moho::math::Vector3f center;
    float radius;
  };

  /**
   * Copies one whole 4x4 transform element by element and returns the destination - the out-of-line `VMatrix4` copy
   * MSVC emitted for `HardwareMeshBatch::FillBatch`'s two per-instance staging writes.
   */
  VMatrix4* CopyTransform4x4(VMatrix4* destination, const VMatrix4& source);

  class MeshMaterial
  {
  public:
    enum PARAM : std::int32_t
    {
      PARAM_GENERIC = 0,
      PARAM_FRACTION_COMPLETE = 1,
      PARAM_FRACTION_HEALTH = 2,
      PARAM_LIFETIME = 3,
      PARAM_AUXILIARY = 4,
    };

    virtual ~MeshMaterial();

    MeshMaterial();

    MeshMaterial(const MeshMaterial&) = default;

    /**
     * Copies annotation/texture-sheet handles and runtime tags from one material.
     */
    MeshMaterial& operator=(const MeshMaterial& rhs);

    /**
     * Builds one material from one mesh LOD blueprint descriptor.
     */
    static std::shared_ptr<MeshMaterial>
    Create(const RMeshBlueprintLOD& blueprintLod, CResourceWatcher* resourceWatcher);

    /**
     * Creates one mesh material and resolves per-texture sheet handles from paths.
     */
    static std::shared_ptr<MeshMaterial> Create(
      const fa::string& shaderName,
      const fa::string& albedoName,
      const fa::string& normalsName,
      const fa::string& specularName,
      const fa::string& lookupName,
      const fa::string& secondaryName,
      CResourceWatcher* resourceWatcher
    );

  public:
    // These are sheet handles held at the interface, not at a leaf type.
    // `MeshMaterial::Create` fills five of them from
    // `ID3DDeviceResources::GetTexture` -- vtable slot 10 (`+0x28`), dispatched
    // and stored into `+0x20`/`+0x24` -- which yields `RD3DTextureResource`.
    // `mEnvironmentSheet` additionally takes the terrain's per-environment
    // lookup, a different concrete sheet. The one type that both producers and
    // the `ShaderVar::GetTexture` consumer accept is their shared
    // `ID3DTextureSheet` base, which sits at offset 0 in each.
    fa::string mShaderAnnotation;                          // +0x04
    std::shared_ptr<ID3DTextureSheet> mAlbedoSheet;        // +0x20
    std::shared_ptr<ID3DTextureSheet> mNormalsSheet;       // +0x28
    std::shared_ptr<ID3DTextureSheet> mSpecularSheet;      // +0x30
    std::shared_ptr<ID3DTextureSheet> mLookupSheet;        // +0x38
    std::shared_ptr<ID3DTextureSheet> mSecondarySheet;     // +0x40
    std::shared_ptr<ID3DTextureSheet> mEnvironmentSheet;   // +0x48
    std::int32_t mShaderIndex;                             // +0x50
    // The two technique names the cartographic and depth passes resolve from
    // `mShaderAnnotation` the first time they reach this material, each with
    // the byte that records it was looked up -- an empty name is a valid,
    // cached answer.
    fa::string mCartographicTechnique;   // +0x54
    fa::string mDepthTechnique;          // +0x70
    bool mCartographicTechniqueResolved; // +0x8C
    bool mDepthTechniqueResolved;        // +0x8D
    std::uint8_t mPad8E_8F[0x02]{};
  };

  class MeshLOD
  {
  protected:
    /**
     * Initializes one empty runtime LOD lane with default cutoff/material state
     * and null shared-resource handles.
     */
    MeshLOD();

  public:
    /**
     * Initializes one runtime LOD from blueprint/material/resource fallback state.
     */
    MeshLOD(
      const RMeshBlueprintLOD& blueprintLod,
      std::shared_ptr<RScmResource> previousResource,
      std::shared_ptr<MeshMaterial> material,
      CResourceWatcher* ownerWatcher
    );

    /**
     * Initializes one runtime LOD from pre-resolved resource/material shared
     * pointers without blueprint-load side effects.
     */
    MeshLOD(std::shared_ptr<RScmResource> resource, std::shared_ptr<MeshMaterial> material);

    virtual ~MeshLOD();

    /**
     * Reloads model/material resources from one blueprint LOD entry.
     */
    void Load(
      const RMeshBlueprintLOD& blueprintLod,
      std::shared_ptr<RScmResource> previousResource,
      std::shared_ptr<MeshMaterial> material,
      CResourceWatcher* ownerWatcher
    );

    /**
     * Releases loaded resource/material state for this LOD.
     */
    void Clear();

    /**
     * Clears cached batch handles for this LOD.
     */
    void ResetBatches();

    /**
     * Lazily builds this LOD's static (non-remapped) hardware mesh batch on first use — when the batch handle is empty,
     * a mesh resource is present and runtime instancing is enabled — then returns a retained copy of the cached handle.
     */
    std::shared_ptr<MeshBatch>& GetStaticBatch(std::shared_ptr<MeshBatch>& outBatch);

    /**
     * Lazily builds this LOD's skinned (bone-remapped) hardware mesh batch on first use, then returns a retained copy
     * of the cached handle. Identical to GetStaticBatch except it enables the reference-resource bone remap.
     */
    std::shared_ptr<MeshBatch>& GetSkinnedBatch(std::shared_ptr<MeshBatch>& outBatch);

    /**
     * Stores one LOD cutoff distance threshold.
     */
    void SetCutoff(float cutoffValue);

  public:
    std::uint8_t useDissolve; // +0x04
    std::uint8_t pad_05_07[0x03]{};
    float cutoff;                                     // +0x08
    MeshMaterial mat;                                 // +0x0C
    std::shared_ptr<RScmResource> previousResource;   // +0x9C
    std::shared_ptr<RScmResource> res;                // +0xA4
    std::uint8_t scrolling;                           // +0xAC
    std::uint8_t occlude;                             // +0xAD
    std::uint8_t silhouette;                          // +0xAE
    std::uint8_t pad_AF{};
    std::shared_ptr<RMeshBlueprintLOD> lodBlueprintCopy; // +0xB0
    std::shared_ptr<MeshBatch> staticBatch;              // +0xB8
    std::shared_ptr<MeshBatch> dynamicBatch;             // +0xC0
  };

  class Mesh : public CResourceWatcher
  {
  protected:
    /**
     * Initializes base mesh state lanes before resource/material loading.
     */
    Mesh();

  public:
    Mesh(const RMeshBlueprint* blueprint, std::shared_ptr<MeshMaterial> material);

    /**
     * Initializes a mesh with one pre-resolved resource/material LOD lane.
     */
    Mesh(std::shared_ptr<RScmResource> resource, std::shared_ptr<MeshMaterial> material);

    virtual ~Mesh();

    virtual void OnResourceChanged(scfa::StrArg resourcePath);

    void Load(const RMeshBlueprint* blueprint, std::shared_ptr<MeshMaterial> material);

    void Clear();

    /**
     * Resets cached batch handles for every loaded LOD.
     */
    void ResetBatches();

    /**
     * Selects the first matching LOD for the supplied distance and dissolve
     * range settings.
     */
    [[nodiscard]] const MeshLOD* ComputeLOD(float distance) const;

    /**
     * Returns the cutoff value from the last loaded mesh LOD, or zero when no
     * LODs are available.
     */
    [[nodiscard]] float GetMaxCutoff() const;

    /**
     * Returns the blueprint sort-order lane when a blueprint is bound, else
     * `0.0f`.
     */
    [[nodiscard]] float GetSortOrder() const;

    MeshLOD* CreateLOD(const RMeshBlueprintLOD& blueprintLod, std::shared_ptr<MeshMaterial> material);

    /**
     * Adds one direct resource/material-backed mesh LOD entry.
     */
    MeshLOD* CreateLOD(std::shared_ptr<RScmResource> resource, std::shared_ptr<MeshMaterial> material);

    [[nodiscard]] std::shared_ptr<RScmResource> GetResource(std::int32_t lodIndex) const;

  public:
    const RMeshBlueprint* bp;                 // +0x20
    std::shared_ptr<MeshMaterial> material;   // +0x24
    std::uint32_t unk2C;                      // +0x2C
    fa::vector<MeshLOD*> lods;                // +0x30
    std::uint32_t unk3C;                      // +0x3C
  };

  class MeshKey
  {
  public:
    MeshKey(const RMeshBlueprint* blueprint, std::shared_ptr<MeshMaterial> meshMaterial);

    MeshKey(const MeshKey& rhs);

    virtual ~MeshKey();

    [[nodiscard]] bool Equals(const MeshKey& rhs) const noexcept;

    /**
     * No standalone binary address: this trivial two-field comparison is compiler-inlined at every call site. Orders
     * keys lexicographically by (blueprint pointer, material object pointer).
     */
    [[nodiscard]] bool LessThan(const MeshKey& rhs) const noexcept;

  public:
    const RMeshBlueprint* blueprint;              // +0x04
    std::shared_ptr<MeshMaterial> meshMaterial;   // +0x08
  };

  /**
   * Comparator for `MeshRendererMeshCacheTree`'s `fa::map` instantiation.
   * Stateless, so the tree's empty-base optimisation of the comparator
   * (`fa::detail::rb_compare_carrier`) still applies, matching
   * `MeshBatchKeyLess` (`MeshBatchKey.h`) for the sibling batch-bucket tree.
   */
  struct MeshKeyLess
  {
    [[nodiscard]] static bool operator()(
      const MeshKey& lhs,
      const MeshKey& rhs
    ) noexcept
    {
      return lhs.LessThan(rhs);
    }
  };

  /**
   * RTTI lists one base, `TDatListItem<MeshInstance, void>` at mdisp 4: the
   * renderer's instance ring link sits right after the vptr. The constructor
   * self-links it first, and the destructor unlinks it last, after every
   * member.
   */
  class MeshInstance : public TDatListItem<MeshInstance, void>
  {
  public:
    MeshInstance(
      const moho::math::Vector3f& scale,
      SpatialDB<MeshInstance>* spatialDbStorage,
      std::int32_t gameTick,
      std::int32_t color,
      bool isStaticPose,
      std::shared_ptr<Mesh> mesh
    );

    /**
     * `delete instance` dispatches through it.
     */
    virtual ~MeshInstance();

    [[nodiscard]] std::shared_ptr<Mesh> GetMesh() const;

    /**
     * Advances the global mesh frame counter and snapshots the current render
     * frame interpolation value.
     */
    static void SetCurrentInterpolant();

    /**
     * Stores one per-instance hidden/cull visibility flag.
     */
    void Cull(bool hidden);

    /**
     * Stores one per-instance render scale vector.
     */
    void SetScale(const moho::math::Vector3f& scale);

    /**
     * Stores one packed per-instance color value.
     */
    void SetColor(std::uint32_t color);

    /**
     * Resets mesh LOD batch handles for this instance when a mesh owner exists.
     */
    void ResetBatches();

    /**
     * Clamps and stores one dissolve factor in `[0.0, 1.0]`.
     */
    void SetDissolve(float dissolveValue);

    /**
     * Applies start/end stance transforms, flags interpolation refresh, and
     * marks stance/bounds state dirty when transform data changed.
     */
    void SetStance(const VTransform& startTransform, const VTransform& endTransform);

    /**
     * Freezes the last rendered pose and invalidates interpolation on unlock.
     */
    void LockPose(bool lockPose);

    /**
     * Applies one pose-aware stance update lane for static-pose meshes: updates pose handles, refreshes interpolation
     * markers, and conditionally updates transform/bounds state.
     */
    void SetStance(
      const VTransform& startTransform,
      const VTransform& endTransform,
      bool forceRefresh,
      std::shared_ptr<CAniPose> startPoseArg,
      std::shared_ptr<CAniPose> endPoseArg
    );

    /**
     * Added in our engine implementation: the two `SetStance` overloads without their last step, the republish of the
     * swept bounds into `db`. True when that republish is due; the caller then runs `RepublishStanceBounds()`.
     */
    [[nodiscard]] bool ApplyStance(const VTransform& startTransform, const VTransform& endTransform);
    [[nodiscard]] bool ApplyStance(
      const VTransform& startTransform,
      const VTransform& endTransform,
      bool forceRefresh,
      const std::shared_ptr<CAniPose>& startPoseArg,
      const std::shared_ptr<CAniPose>& endPoseArg
    );

    /// Added in our engine implementation: `SetStance`'s last step - republish the swept
    /// stance bounds into `db`.
    void RepublishStanceBounds();

    /** Recomputes interpolated transform fields for the current global interpolant. When a stance update is pending. */
    void UpdateInterpolatedFields();

    /// Added in our engine implementation: whether UpdateInterpolatedFields would do work now (its
    /// early-out test, inverted).
    [[nodiscard]] bool InterpolatedFieldsStale() const noexcept
    {
      return !(
        sCurrentInterpolant == currInterpolant || (frameCounter == sFrameCounter && interpolationStateFresh != 0u)
      );
    }

    /**
     * Refreshes interpolation state and returns current interpolated position.
     */
    [[nodiscard]] moho::math::Vector3f GetInterpolatedPos() const;

    /**
     * Recomputes the interpolated pose lane used by skeleton-debug rendering. When the instance is static-pose and not
     * locked.
     */
    [[nodiscard]] std::shared_ptr<CAniPose> ComputeDebugPose();

    /**
     * Returns cached swept AABB lanes; when stale, rebuilds from start/end
     * stance transforms using scaled mesh-resource bounds.
     */
    [[nodiscard]] moho::math::AxisAlignedBox3f GetSweptAlignedBox() const;

  public:
    // +0x04..+0x0B: the TDatListItem<MeshInstance, void> base.
    SpatialDBEntry<MeshInstance> db;     // +0x0C
    std::shared_ptr<Mesh> mesh;          // +0x14
    std::int32_t color;                  // +0x1C
    float meshColor;                     // +0x20
    const GeomCamera3* visibilityCamera; // +0x24, null or the camera that owns this clutter
    std::uint8_t isHidden;               // +0x28
    std::uint8_t isReflected;            // +0x29
    std::uint8_t pad_2A_2B[0x02]{};
    std::int32_t gameTick;               // +0x2C
    float uniformScale;                  // +0x30
    moho::math::Vector3f scale;          // +0x34
    VTransform endTransform;             // +0x40
    VTransform startTransform;           // +0x5C
    moho::math::Quaternionf curOrientation;    // +0x78
    moho::math::Vector3f interpolatedPosition; // +0x88
    moho::math::Vector2f scroll1;              // +0x94
    moho::math::Vector2f scroll2;              // +0x9C
    std::uint8_t hasStanceUpdatePending; // +0xA4
    std::uint8_t isStaticPose;           // +0xA5
    std::uint8_t isLocked;               // +0xA6
    // Added in our engine implementation in the padding (ren_MeshPoseStill): curPose already holds
    // startPose and endPose, which match, so blending them again would give the same pose.
    std::uint8_t poseStill{};              // +0xA7
    std::shared_ptr<const CAniPose> startPose; // +0xA8
    std::shared_ptr<const CAniPose> endPose;   // +0xB0
    std::shared_ptr<CAniPose> curPose;     // +0xB8
    float dissolve;                        // +0xC0
    float parameters;                      // +0xC4
    float fractionCompleteParameter;       // +0xC8
    float fractionHealthParameter;         // +0xCC
    float lifetimeParameter;               // +0xD0
    float auxiliaryParameter;              // +0xD4
    /**
     * Frame stamp this instance's interpolation state was last refreshed on.
     *
     * A signed lane here would promote to a negative `int` against the static's
     * positive one for every value above 127, so the "already refreshed this
     * frame" half of `UpdateInterpolatedFields`' guard would never fire across
     * half of each 256-frame wrap.
     */
    std::uint8_t frameCounter;            // +0xD8
    std::uint8_t interpolationStateFresh; // +0xD9
    std::uint8_t pad_DA_DB[0x02]{};
    float currInterpolant;    // +0xDC
    moho::math::Sphere3f sphere; // +0xE0
    float xMin;               // +0xF0
    float yMin;               // +0xF4
    float zMin;               // +0xF8
    float xMax;               // +0xFC
    float yMax;               // +0x100
    float zMax;               // +0x104
    moho::math::Box3f box;    // +0x108
    float renderMinX;         // +0x144
    float renderMinY;         // +0x148
    float renderMinZ;         // +0x14C
    float renderMaxX;         // +0x150
    float renderMaxY;         // +0x154
    float renderMaxZ;         // +0x158
    std::uint8_t boundsValid; // +0x15C
    std::uint8_t pad_15D_15F[0x03]{};

  public:
    static std::uint8_t sFrameCounter;
    static float sCurrentInterpolant;
  };

  /**
   * The cache does not keep meshes alive - the mapped value is a weak
   * reference.
   *
   * Routed through the canonical `fa::map<K,T,Less>`
   * (`legacy/containers/ Map.h`/`RbTree.h`) rather than a hand-rolled tree:
   * this instantiation's
   * `buy_node`/`buy_head`/`insert_unique`/`insert_at`/`link_and_rebalance`/
   * `rb_decrement`/`lower_bound_node`/`find_node`/`~rb_tree()` members are all
   * cited to real addresses in `RbTree.h` -- this is the same node/head layout
   * (12-byte `{proxy, head, size}` header, EBO'd comparator) every other real
   * `fa::map`/`fa::set` instantiation in this codebase already uses, matching
   * `MeshBatchBucketTree` (`MeshBatchKey.h`), this file's own sibling
   * batch-bucket tree.
   */
  using MeshRendererMeshCacheTree = fa::map<MeshKey, std::weak_ptr<Mesh>, MeshKeyLess>;

  /**
   * Process-wide mesh-render shader-constant lane.
   *
   * All 25 register against the effect file "mesh".
   */
  struct MeshShaderVarSet
  {
    ShaderVar anisotropicTexture;
    ShaderVar insectTexture;
    ShaderVar dissolveTexture;
    ShaderVar time;
    ShaderVar mirrored;
    ShaderVar lodBasis;
    ShaderVar viewMatrix;
    ShaderVar projMatrix;
    ShaderVar terrainScale;
    ShaderVar lightMultiplier;
    ShaderVar sunDirection;
    ShaderVar sunDiffuse;
    ShaderVar sunAmbient;
    ShaderVar shadowFill;
    ShaderVar surfaceElevation;
    ShaderVar abyssElevation;
    ShaderVar minimumElevation;
    ShaderVar maximumElevation;
    ShaderVar waterRamp;
    ShaderVar shadowsEnabled;
    ShaderVar shadowMatrix;
    ShaderVar shadowTexture;
    ShaderVar shadowBias;
    ShaderVar shadowSize;
    ShaderVar shadowBlur;

    MeshShaderVarSet();
  };

  [[nodiscard]] MeshShaderVarSet& GetMeshShaderVars();

  /**
   * One GPU skinning-palette entry: a 16-byte `float4` lane. The engine stores
   * per-bone translation vectors (`transPalette`) and per-bone quaternions
   * (`rotPalette`) as arrays of these, uploaded to the mesh skinning shader.
   */
  struct SkinPaletteEntry
  {
    float x;
    float y;
    float z;
    float w;
  };

  /**
   * Skinning-palette storage lane embedded at `+0x48` of a `MeshShaderPaletteVar`.
   *
   * Registration (`register_MeshShaderVar`) reserves the palette to
   * `kPaletteCapacity` (80) zeroed entries; the buffer is grown/relocated by the
   * reserve helpers.
   */
  /**
   * Layout-identical to `fa::vector<SkinPaletteEntry>` (`myProxy_@+0x00`,
   * `first_@+0x04`, `last_@+0x08`, `end_@+0x0C`) -- not a bespoke type. What
   * looked like an unused leading "reserved header" word is the vector's own
   * debug-proxy slot.
   */
  struct MeshShaderPaletteBuffer : fa::vector<SkinPaletteEntry>
  {
    /// Max bone count the skinning palette is reserved to (0x50 entries).
    static constexpr std::uint32_t kPaletteCapacity = 0x50;

    /**
     * Reserve/resize dispatch that forces the palette to exactly `kPaletteCapacity` entries: when currently shorter (or
     * empty) it grows via `insert(end(), n, value)`. Invoked at registration time from `register_MeshShaderVar`.
     */
    void ReserveToPaletteCapacity();
  };

  /**
   * Extended shader-var used for the two GPU mesh-skinning palettes. The base
   * `ShaderVar` (0x48 bytes) is registered against the `"mesh"` effect file; the
   * embedded `MeshShaderPaletteBuffer` at `+0x48` holds the per-bone palette that
   * is reserved to 80 entries at registration and uploaded to the shader during
   * batch fill.
   */
  struct MeshShaderPaletteVar : ShaderVar
  {
    MeshShaderPaletteBuffer mPalette; // +0x48
  };

  /**
   * Registers one mesh skinning-palette shader-var against the `"mesh"` effect file, clears its embedded palette buffer
   * triplet, and reserves the palette to `MeshShaderPaletteBuffer::kPaletteCapacity` (80) entries.
   */
  MeshShaderPaletteVar* register_MeshShaderVar(const char* name, MeshShaderPaletteVar* paletteVar);

  /**
   * CRT static-init registration thunk for the translation-palette shader-var:
   * registers `meshShaderVarTransPalette` under the HLSL name `"transPalette"`.
   */
  void register_MeshShaderVarTransPalette();

  /**
   * CRT static-init registration thunk for the rotation-palette shader-var:
   * registers `meshShaderVarRotPalette` under the HLSL name `"rotPalette"`.
   */
  void register_MeshShaderVarRotPalette();

  /**
   * Translation skinning-palette shader-var.
   */
  extern MeshShaderPaletteVar meshShaderVarTransPalette;

  /**
   * Rotation skinning-palette shader-var.
   */
  extern MeshShaderPaletteVar meshShaderVarRotPalette;

  SCFA_LAYOUT_ASSERT(sizeof(SkinPaletteEntry) == 0x10, "SkinPaletteEntry size must be 0x10");
  SCFA_LAYOUT_ASSERT(sizeof(MeshShaderPaletteBuffer) == 0x10, "MeshShaderPaletteBuffer size must be 0x10");
  static_assert(
    sizeof(MeshShaderPaletteBuffer) == sizeof(fa::vector<SkinPaletteEntry>),
    "MeshShaderPaletteBuffer must add no state beyond fa::vector<SkinPaletteEntry>"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshShaderPaletteVar, mPalette) == 0x48,
    "MeshShaderPaletteVar::mPalette offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(sizeof(MeshShaderPaletteVar) == 0x58, "MeshShaderPaletteVar size must be 0x58");

  /**
   * Added in our engine implementation (water bodies, .plans/water-levels/PLAN.md): with `set`, mirrored mesh passes
   * (`MeshRenderer::Render` with flags 2) reflect at `elevation` instead of the sea, for a lake's reflection; without.
   */
  void MESH_SetMirrorElevation(bool set, float elevation) noexcept;

  /**
   * Added in our engine implementation (ren_ShadowCasterCull): the part of the world the shadow map
   * shades this frame, the view frustum cut at the shadow distance (planes with outward normals,
   * `n.x - constant > 0` outside) and the lowest terrain in it. While `active`, MeshRenderer::Batch
   * drops a mesh whose bounding sphere, moved along the light down to that terrain, stays outside one
   * of the planes: its shadow can't fall on anything in view. `margin` widens every sphere so the blur
   * and the filter around a shadow's edge still see the casters just outside.
   */
  struct ShadowCasterRegion
  {
    static constexpr std::uint32_t kMaxPlanes = 8U;
    bool active = false;
    std::uint32_t planeCount = 0U;
    float planes[kMaxPlanes][4]{}; // normal x, y, z, constant
    float light[3]{};              // the direction the light travels, unit length, pointing down
    float floorY = 0.0f;
    float margin = 0.0f;

    [[nodiscard]] bool MayShadow(
      const moho::math::Sphere3f& sphere
    ) const noexcept
    {
      if (light[1] > -0.05f) {
        return true; // a light this low reaches far; keep every caster
      }
      const float radius = sphere.Radius + margin;
      const float drop = sphere.Center.y + radius - floorY;
      const float reach = (drop > 0.0f ? drop : 0.0f) / -light[1];
      for (std::uint32_t index = 0U; index < planeCount; ++index) {
        const float* const plane = planes[index];
        const float distance =
          plane[0] * sphere.Center.x + plane[1] * sphere.Center.y + plane[2] * sphere.Center.z - plane[3];
        const float along = plane[0] * light[0] + plane[1] * light[1] + plane[2] * light[2];
        const float nearest = distance + (along < 0.0f ? reach * along : 0.0f);
        if (nearest > radius) {
          return false;
        }
      }
      return true;
    }
  };

  /// Set by Shadow::RenderShadowMap around its mesh batches; inactive otherwise.
  extern ShadowCasterRegion gShadowCasterRegion;

  /**
   * Added in our engine implementation (ren_RayTracedShadows, render/RayScene.cpp): true while the shadow pass
   * leaves materials whose depth technique is plain "Depth" out of the map, because rays shadow them.
   */
  extern bool gMeshDepthSkipsTraced;
  /**
   * Added in our engine implementation (ren_RayAlphaShadows): true while the shadow pass also leaves the alpha-tested
   * materials ("DepthClip", "UndulatingDepthClip": trees) out of the map, because rays shadow them too.
   */
  extern bool gMeshDepthSkipsAlpha;
  /**
   * Added in our engine implementation: the material takes part in the depth pass with the plain "Depth" technique
   * (opaque) and is not a unit under construction (MeshMaterialUnderConstruction).
   */
  bool MeshMaterialTraced(MeshMaterial& material);
  /**
   * Added in our engine implementation: a build shader (UEFBuild, CybranBuild, AeonBuild, SeraphimBuild...): a
   * unit under construction.
   */
  bool MeshMaterialUnderConstruction(const MeshMaterial& material);
  /**
   * Added in our engine implementation: the material's depth technique cuts it out by its
   * albedo's alpha ("DepthClip", "UndulatingDepthClip").
   */
  bool MeshMaterialAlphaTraced(MeshMaterial& material);

  /**
   * The game never changes it.
   */
  extern std::uint32_t ren_ThumbnailClearColor;
  /**
   * The field of view (degrees) of a thumbnail asked for while it is above 0: a perspective camera framing the mesh's
   * bounding sphere, for the map editor's unit icons (FAF Studio's icon recipe). The game never changes it; the
   * editor sets it around one request.
   */
  extern float ren_ThumbnailFov;

  class MeshRenderer
  {
  public:
    MeshRenderer();

    virtual ~MeshRenderer();

    static MeshRenderer* GetInstance();

    /**
     * Releases global sheet handles, clears per-instance LOD batches, and resets batch-bucket state.
     */
    void Reset();

    /**
     * Performs reset-time cleanup and detaches the intrusive instance-list sentinel.
     */
    void Shutdown();

    /**
     * Resizes mesh spatial-db grid lanes to current map width/height.
     */
    void UpdateMapSize(std::int32_t width, std::int32_t height);

    MeshInstance* CreateMeshInstance(
      std::int32_t gameTick,
      std::int32_t color,
      const RMeshBlueprint* blueprint,
      const moho::math::Vector3f& scale,
      bool isStaticPose,
      std::shared_ptr<MeshMaterial> material
    );

    MeshInstance* CreateMeshInstance(
      std::int32_t gameTick,
      std::int32_t color,
      const moho::math::Vector3f& scale,
      bool isStaticPose,
      std::shared_ptr<Mesh> mesh
    );

    /**
     * Builds a one-LOD mesh directly from a resolved resource/material pair, stamps the LOD cutoff, and creates an
     * instance through the shared_ptr<Mesh> overload.
     */
    MeshInstance* CreateMeshInstance(
      std::int32_t gameTick,
      std::int32_t color,
      std::shared_ptr<RScmResource> resource,
      const moho::math::Vector3f& scale,
      bool isStaticPose,
      std::shared_ptr<MeshMaterial> material,
      float lodCutoff
    );

    /**
     * Dispatches cartographic rendering through this renderer's owned batch
     * tree.
     */
    void RenderCartographic(
      float surfaceElevation,
      float minimumElevation,
      float maximumElevation,
      const GeomCamera3& camera
    );

    /**
     * Dispatches one depth-only pass through this renderer's owned batch tree.
     */
    void RenderDepth(const GeomCamera3& camera);

    /**
     * Dispatches one standard mesh render pass using the renderer-owned batch
     * map (`meshes`) as the fourth argument.
     */
    void Render(std::int32_t meshFlags, const GeomCamera3& camera, Shadow* shadow);

    /**
     * Rebuilds the renderer's per-key render-batch map for one frame. Clears the owned `meshes` bucket tree, collects
     * every renderable mesh instance whose bounds intersect the camera frustum from the mesh spatial DB.
     */
    void Batch(std::int32_t gameTick, float deltaFrame, const GeomCamera3& camera, const Vector4f& fadePlane);

    /// Added in our engine implementation (ren_ShadowTileReuse): one bucket of
    /// a saved batch.
    struct SavedBucket
    {
      MeshBatchKey key;
      std::vector<MeshInstance*> instances;
    };

    /// Added in our engine implementation (ren_ShadowTileReuse): copies the non-empty
    /// buckets of `meshes`.
    void SaveBatch(std::vector<SavedBucket>& out) const;

    /**
     * Added in our engine implementation (ren_ShadowTileReuse): what Batch gives for `camera` when an earlier Batch of
     * the same frame used a camera volume holding all of `camera`'s and the same fade plane.
     */
    void BatchFromSaved(
      std::int32_t gameTick,
      float deltaFrame,
      const GeomCamera3& camera,
      const std::vector<SavedBucket>& saved
    );

    /**
     * Renders one mesh instance with one thumbnail camera into the caller- provided color/depth targets: clears + binds
     * the targets, selects the mesh effect and top-LOD technique, binds the material's albedo/normals/ specular sheets.
     */
    void RenderThumbnail(
      const GeomCamera3& camera,
      MeshInstance* meshInstance,
      ID3DRenderTarget* renderTarget,
      ID3DDepthStencil* depthStencil
    );

    /**
     * Lazily loads the renderer's four global/shared texture resources (dissolve, mesh-environment cube map,
     * anisotropic lookup, insect lookup) from the active D3D device resources.
     */
    void LoadGlobalTextures();

    /**
     * Binds the mesh-render shader-constant lane for one render pass before batch iteration begins: global lookup
     * textures, frame time, mirror flag, view/projection matrices.
     */
    void ConfigureShader(const GeomCamera3& camera, Shadow* shadow, bool mirrored);

    /**
     * Renders every mesh instance in the cache with skeleton-debug overlays
     * and a shared prim batcher state.
     */
    void RenderSkeletons(
      CD3DPrimBatcher* debugBatcher,
      CDebugCanvas* debugCanvas,
      const GeomCamera3& camera,
      bool showBoneNames
    );

    void RenderCartographic(
      float surfaceElevation,
      float minimumElevation,
      float maximumElevation,
      const GeomCamera3& camera,
      MeshBatchBucketTree& meshMap
    );

    void RenderDepth(const GeomCamera3& camera, MeshBatchBucketTree& meshMap);

    /**
     * Draws the silhouette overlay: an `Occlude` pass over the batch tree
     * followed by a `Silhouette` pass, each gated on its own per-LOD flag.
     */
    void RenderSilhouette(const GeomCamera3& camera);

    /**
     * Draws one batch map of mesh instances with the active material shader
     * state and optional shadow lane.
     */
    void Render(std::int32_t meshFlags, const GeomCamera3& camera, Shadow* shadow, MeshBatchBucketTree& meshMap);

    /** Added in our engine implementation. */
    void PrepareBonePalettes();

  public:
    /**
     * Hands the distance fog `WRenViewport::FogOn`/`FogOff` set on the device to the mesh effect too. A mesh effect
     * compiled with FAF_BONE_TEXTURE runs shader model 3 pixel shaders, which Direct3D 9 does not fog.
     */
    static void SetDistanceFog(
      bool enabled,
      const scfa::gal::Matrix* projection,
      float fogStart,
      float fogEnd,
      std::uint32_t fogColor
    );

    [[nodiscard]] std::shared_ptr<Mesh>
    FindOrCreateMesh(const RMeshBlueprint* blueprint, std::shared_ptr<MeshMaterial> material);

    MeshEnvironment meshEnvironment;         // +0x04
    MeshRendererMeshCacheTree meshCacheTree; // +0x60
    // Global/shared texture lanes loaded by LoadGlobalTextures. They are the
    // owning resource handles, not the extracted `TextureD3D9`, so the lane
    // type is `RD3DTextureResource`.
    std::shared_ptr<RD3DTextureResource> dissolveTex;            // +0x6C
    std::shared_ptr<RD3DTextureResource> meshEnvironmentTex;     // +0x74
    std::shared_ptr<RD3DTextureResource> anisotropiclookupTex;   // +0x7C
    std::shared_ptr<RD3DTextureResource> insectlookupTex;        // +0x84
    TDatList<MeshInstance, void> instances;                      // +0x8C
    std::int32_t instanceListSize;                               // +0x94
    float deltaFrame;                                            // +0x98
    std::uint32_t instanceListStateFlags;                        // +0x9C
    MeshBatchBucketTree meshes;                                  // +0xA0
    /**
     * The renderer's own spatial database, 0x90 bytes inline.
     *
     * This used to be an 8-byte `SpatialDB_MeshInstance` plus a separate
     * `meshSpatialDbStorage[0x88]` tail, because that one type had to stand in
     * for both the database and the per-object entry handle. With the database
     * templated the whole 0x90 bytes are named, and the tail array is gone --
     * as is the bug it was patching, where `shardEnd` (+0x08) read past the
     * end of the singleton and the first world-view frame faulted walking from
     * a null `shardBegin` to a garbage `shardEnd`.
     */
    SpatialDB<MeshInstance> meshSpatialDb; // +0xAC
  };

  SCFA_LAYOUT_ASSERT(sizeof(SpatialDB<MeshInstance>) == 0x90, "SpatialDB size must be 0x90");
  SCFA_LAYOUT_ASSERT(sizeof(SpatialDBEntry<MeshInstance>) == 0x08, "SpatialDBEntry size must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mShaderAnnotation) == 0x04,
    "MeshMaterial::mShaderAnnotation offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshMaterial, mAlbedoSheet) == 0x20, "MeshMaterial::mAlbedoSheet offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(MeshMaterial, mNormalsSheet) == 0x28, "MeshMaterial::mNormalsSheet offset must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mSpecularSheet) == 0x30,
    "MeshMaterial::mSpecularSheet offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshMaterial, mLookupSheet) == 0x38, "MeshMaterial::mLookupSheet offset must be 0x38");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mSecondarySheet) == 0x40,
    "MeshMaterial::mSecondarySheet offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mEnvironmentSheet) == 0x48,
    "MeshMaterial::mEnvironmentSheet offset must be 0x48"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshMaterial, mShaderIndex) == 0x50, "MeshMaterial::mShaderIndex offset must be 0x50");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mCartographicTechnique) == 0x54,
    "MeshMaterial::mCartographicTechnique offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mDepthTechnique) == 0x70,
    "MeshMaterial::mDepthTechnique offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mCartographicTechniqueResolved) == 0x8C,
    "MeshMaterial::mCartographicTechniqueResolved offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshMaterial, mDepthTechniqueResolved) == 0x8D,
    "MeshMaterial::mDepthTechniqueResolved offset must be 0x8D"
  );
  SCFA_LAYOUT_ASSERT(sizeof(MeshMaterial) == 0x90, "MeshMaterial size must be 0x90");

  SCFA_LAYOUT_ASSERT(offsetof(MeshLOD, useDissolve) == 0x04, "MeshLOD::useDissolve offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MeshLOD, cutoff) == 0x08, "MeshLOD::cutoff offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(MeshLOD, previousResource) == 0x9C, "MeshLOD::previousResource offset must be 0x9C");
  SCFA_LAYOUT_ASSERT(offsetof(MeshLOD, res) == 0xA4, "MeshLOD::res offset must be 0xA4");
  SCFA_LAYOUT_ASSERT(offsetof(MeshLOD, lodBlueprintCopy) == 0xB0, "MeshLOD::lodBlueprintCopy offset must be 0xB0");
  SCFA_LAYOUT_ASSERT(offsetof(MeshLOD, staticBatch) == 0xB8, "MeshLOD::staticBatch offset must be 0xB8");
  SCFA_LAYOUT_ASSERT(offsetof(MeshLOD, dynamicBatch) == 0xC0, "MeshLOD::dynamicBatch offset must be 0xC0");
  SCFA_LAYOUT_ASSERT(sizeof(MeshLOD) == 0xC8, "MeshLOD size must be 0xC8");

  SCFA_LAYOUT_ASSERT(offsetof(Mesh, bp) == 0x20, "Mesh::bp offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(Mesh, material) == 0x24, "Mesh::material offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(Mesh, lods) == 0x30, "Mesh::lods offset must be 0x30");
#if defined(MOHO_STRICT_LAYOUT_ASSERTS)
  SCFA_LAYOUT_ASSERT(sizeof(Mesh) == 0x40, "Mesh size must be 0x40");
#endif

  SCFA_LAYOUT_ASSERT(offsetof(MeshKey, blueprint) == 0x04, "MeshKey::blueprint offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MeshKey, meshMaterial) == 0x08, "MeshKey::meshMaterial offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(MeshKey) == 0x10, "MeshKey size must be 0x10");

  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, db) == 0x0C, "MeshInstance::db offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, mesh) == 0x14, "MeshInstance::mesh offset must be 0x14");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshInstance, visibilityCamera) == 0x24,
    "MeshInstance::visibilityCamera offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, isHidden) == 0x28, "MeshInstance::isHidden offset must be 0x28");
  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, isReflected) == 0x29, "MeshInstance::isReflected offset must be 0x29");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshInstance, hasStanceUpdatePending) == 0xA4,
    "MeshInstance::hasStanceUpdatePending offset must be 0xA4"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, startPose) == 0xA8, "MeshInstance::startPose offset must be 0xA8");
  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, curPose) == 0xB8, "MeshInstance::curPose offset must be 0xB8");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshInstance, interpolationStateFresh) == 0xD9,
    "MeshInstance::interpolationStateFresh offset must be 0xD9"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, sphere) == 0xE0, "MeshInstance::sphere offset must be 0xE0");
  SCFA_LAYOUT_ASSERT(offsetof(MeshInstance, box) == 0x108, "MeshInstance::box offset must be 0x108");
  SCFA_LAYOUT_ASSERT(sizeof(MeshInstance) == 0x160, "MeshInstance size must be 0x160");
  SCFA_LAYOUT_ASSERT(sizeof(TDatList<MeshInstance, void>) == 0x08, "TDatList<MeshInstance, void> size must be 0x08");

  // MeshRendererMeshCacheTree is fa::map<MeshKey, boost::weak_ptr<Mesh>,
  // MeshKeyLess> -- the 12-byte {proxy, head, size} header this size guards
  // is shared by every fa::map/fa::set instantiation regardless of
  // K/V/Less (comparator EBO'd away), already spot-checked generically in
  // Map.h (`static_assert(sizeof(map<void*, void*>) == 0x0C, ...)`). Only
  // the overall size needs re-asserting here, to guard MeshRenderer's own
  // layout below.
  SCFA_LAYOUT_ASSERT(sizeof(MeshRendererMeshCacheTree) == 0x0C, "MeshRendererMeshCacheTree size must be 0x0C");

  SCFA_LAYOUT_ASSERT(
    offsetof(MeshRenderer, meshEnvironment) == 0x04,
    "MeshRenderer::meshEnvironment offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshRenderer, meshCacheTree) == 0x60, "MeshRenderer::meshCacheTree offset must be 0x60");
  SCFA_LAYOUT_ASSERT(offsetof(MeshRenderer, dissolveTex) == 0x6C, "MeshRenderer::dissolveTex offset must be 0x6C");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshRenderer, meshEnvironmentTex) == 0x74,
    "MeshRenderer::meshEnvironmentTex offset must be 0x74"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshRenderer, anisotropiclookupTex) == 0x7C,
    "MeshRenderer::anisotropiclookupTex offset must be 0x7C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshRenderer, insectlookupTex) == 0x84,
    "MeshRenderer::insectlookupTex offset must be 0x84"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshRenderer, instances) == 0x8C, "MeshRenderer::instances offset must be 0x8C");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshRenderer, instanceListSize) == 0x94,
    "MeshRenderer::instanceListSize offset must be 0x94"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshRenderer, deltaFrame) == 0x98, "MeshRenderer::deltaFrame offset must be 0x98");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshRenderer, instanceListStateFlags) == 0x9C,
    "MeshRenderer::instanceListStateFlags offset must be 0x9C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshRenderer, meshes) == 0xA0, "MeshRenderer::meshes offset must be 0xA0");
  SCFA_LAYOUT_ASSERT(offsetof(MeshRenderer, meshSpatialDb) == 0xAC, "MeshRenderer::meshSpatialDb offset must be 0xAC");
  // 0xAC + 0x90 (the inline spatial database) = 0x13C.
  SCFA_LAYOUT_ASSERT(sizeof(MeshRenderer) == 0x13C, "MeshRenderer size must be 0x13C");

  /**
   * Per-(T,Deleter) named helper binding the engine-instantiated `boost::shared_ptr<Mesh>::shared_ptr(Mesh*, Deleter)`
   * ctor body.
   */
  void ConstructSharedMeshWithCacheEvictingDeleter(
    std::shared_ptr<Mesh>& out,
    Mesh* raw,
    MeshRendererMeshCacheTree& tree,
    const MeshKey& key
  );
} // namespace moho
