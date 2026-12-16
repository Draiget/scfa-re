// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <type_traits>
#include <cstddef>
#include <cstdint>
#include <utility>

#include <memory>
#include "legacy/containers/AutoPtr.h"
#include "legacy/containers/List.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "legacy/containers/Map.h"
#include "moho/misc/ID3DDeviceResources.h"
#include "moho/render/camera/VTransform.h"
#include "scfa/core/containers/Rect2.h"
#include "moho/math/AxisAlignedBox3.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

namespace scfa
{
  using StrArg = const char*;
  class BinaryReader;
  class BinaryWriter;
  class BitArray2D;
} // namespace scfa

namespace LuaPlus
{
  class LuaState;
}

namespace moho
{
  struct CBackgroundTaskControl;
  class CHeightField;
  class Cartographic;
  class CWaterShaderProperties;
  class CD3DDynamicTextureSheet;
  class CDecalManager;
  struct CStratumMaterial;
  class CWldMap;
  class CWldTerrainRes;
  struct GeomCamera3;
  class IDecalManager;
  class ID3DTextureSheet;
  class IWldTerrainRes;
  class RD3DTextureResource;
  class SkyDome;
  class STIMap;
  class StratumMaterial;
  struct Vector4f;
  class WaveSystem;

  struct CWldPropEntry
  {
    fa::string mBlueprintPath; // +0x00
    VTransform mTransform;     // +0x1C
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(CWldPropEntry, mBlueprintPath) == 0x00,
    "CWldPropEntry::mBlueprintPath offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWldPropEntry, mTransform) == 0x1C, "CWldPropEntry::mTransform offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(sizeof(CWldPropEntry) == 0x38, "CWldPropEntry size must be 0x38");

  struct CWldProps
  {
    /**
     * Loads map prop descriptors into the pre-sized props-entry storage.
     */
    [[nodiscard]] bool Load(scfa::BinaryReader& reader, CBackgroundTaskControl& loadControl);

    /**
     * Saves all prop entries as blueprint path + position + rotation matrix
     * lanes in the world-map binary format.
     */
    [[nodiscard]] bool Save(scfa::BinaryWriter& writer) const;

    /**
     * The whole object is one vector head: the proxy at `+0x00` and
     * `{_Myfirst, _Mylast, _Myend}` at `+0x04`, `+0x08`, `+0x0C`. The growth
     * cap the resize checks is 0x04924924, which is `0xFFFFFFFF / 0x38` for
     * this element.
     */
    fa::vector<CWldPropEntry> mEntries; // +0x00
  };
  SCFA_LAYOUT_ASSERT(sizeof(CWldProps) == 0x10, "CWldProps size must be 0x10");

  /**
   * Allocates one `CWldProps` object and clears entry-storage pointer lanes.
   */
  [[nodiscard]] CWldProps* WLD_CreateProps();

  /**
   * Heap-allocates one `CWldMap`, loads it in preview-only mode via `MapLoad`, and returns the auto_ptr; if the load
   * did not produce a preview chunk (`mMapPreviewChunk == nullptr`), tears the map down and returns an empty auto_ptr.
   */
  [[nodiscard]] fa::auto_ptr<CWldMap> WLD_LoadMapPreview(scfa::StrArg mapPath);

  /**
   * Allocates one terrain-resource instance used by world map load/new flows.
   */
  [[nodiscard]] IWldTerrainRes* WLD_CreateTerrainRes();

  /**
   * Added in our engine implementation (dedicated-server plan WPL.4): the client's
   * terrain resource for WLD_CreateTerrainRes (`new CWldTerrainRes()`).
   * moho/terrain/CWldTerrainRes.cpp sets it during static initialisation.
   */
  using TerrainResFactoryHook = IWldTerrainRes* (*)();
  extern TerrainResFactoryHook sTerrainResFactory;

  /**
   * Added in our engine implementation (dedicated-server plan WPL.4):
   * RWldMapPreviewChunk::Load's preview texture, from the device resources: the
   * texture sheet `_mappreview.dds` made from `payload` (`payloadSize` bytes), or
   * the fallback texture when `payloadSize` is 0. moho/terrain/CWldTerrainRes.cpp
   * sets it during static initialisation; without a client a preview loads with no
   * texture.
   */
  using PreviewTextureLoadHook = std::shared_ptr<ID3DTextureSheet> (*)(char* payload, std::size_t payloadSize);
  extern PreviewTextureLoadHook sPreviewTextureLoad;

  /**
   * Added in our engine implementation (dedicated-server plan WPL.4): the terrain resource a map loads into without a
   * client (moho/sim/WldTerrainResHeadless.cpp).
   */
  [[nodiscard]] IWldTerrainRes* WLD_CreateHeadlessTerrainRes();

  struct RWldMapPreviewChunk
  {
    /**
     * Initializes preview texture ownership, preview size metadata, and preview name to
     * an empty state.
     */
    RWldMapPreviewChunk();

    /**
     * Captures the provided texture-sheet handle, preview size, and preview
     * display name into this chunk.
     */
    RWldMapPreviewChunk(
      std::shared_ptr<ID3DTextureSheet> textureSheet,
      const moho::math::Vector2f& previewSize,
      const char* previewName
    );

    /**
     * Releases owned preview-name storage and drops preview texture ownership.
     */
    ~RWldMapPreviewChunk();

    /**
     * Returns one retained shared texture-sheet handle for this preview chunk.
     */
    [[nodiscard]] std::shared_ptr<ID3DTextureSheet> GetTextureSheet();

    /**
     * Loads preview metadata/blob data from stream and resolves a runtime texture
     * sheet handle for this chunk.
     */
    [[nodiscard]] bool Load(scfa::BinaryReader& reader, CBackgroundTaskControl& loadControl);

    /**
     * Writes the preview-chunk header (`0xBEEFFEED` magic, version 2, preview width/height, UTF-16 preview name
     * including its terminator, and a zero metadata-entry count).
     */
    [[nodiscard]] bool Save(scfa::BinaryWriter& writer);

    std::shared_ptr<ID3DTextureSheet> mPreviewTexture;   // +0x00
    moho::math::Vector2f mPreviewSize;                   // +0x08
    fa::string mPreviewName;                             // +0x10
  };
  SCFA_LAYOUT_ASSERT(
    sizeof(std::shared_ptr<ID3DTextureSheet>) == 0x08,
    "boost::shared_ptr<ID3DTextureSheet> size must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RWldMapPreviewChunk, mPreviewTexture) == 0x00,
    "RWldMapPreviewChunk::mPreviewTexture offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RWldMapPreviewChunk, mPreviewSize) == 0x08,
    "RWldMapPreviewChunk::mPreviewSize offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RWldMapPreviewChunk, mPreviewName) == 0x10,
    "RWldMapPreviewChunk::mPreviewName offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RWldMapPreviewChunk) == 0x2C, "RWldMapPreviewChunk size must be 0x2C");

  struct TerrainEnvironmentLookupEntry
  {
    /**
     * Default-constructs an empty environment-lookup slot: an empty SSO environment name and a null texture handle.
     * This is the value `operator[]` inserts the first time a given environment key is seen.
     */
    TerrainEnvironmentLookupEntry() = default;

    /**
     * Stores one environment lookup name and one resolved terrain texture
     * resource handle.
     */
    TerrainEnvironmentLookupEntry(const fa::string& environmentName, std::shared_ptr<RD3DTextureResource> texture);

    fa::string mEnvironmentName;                     // +0x00
    std::shared_ptr<RD3DTextureResource> mTexture;   // +0x1C
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(TerrainEnvironmentLookupEntry, mEnvironmentName) == 0x00,
    "TerrainEnvironmentLookupEntry::mEnvironmentName offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(TerrainEnvironmentLookupEntry, mTexture) == 0x1C,
    "TerrainEnvironmentLookupEntry::mTexture offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(TerrainEnvironmentLookupEntry) == 0x24, "TerrainEnvironmentLookupEntry size must be 0x24");

  /**
   * Implicit pair destructor, member-destroyed in reverse declaration order:
   * tears down `second` (the `fa::string` at offset +0x1C, fields at
   * +0x34/+0x20/+0x30 relative to the pair) then `first` (offset +0x00, fields
   * at +0x18/+0x04/+0x14) -- releasing each string's heap buffer when its
   * capacity is >= 0x10 (the SSO threshold) and resetting it to the empty-SSO
   * state (`_Myres=0xF, _Mysize=0, buffer[0]=0`), matching the inline-expanded
   * form of `fa::string::tidy()` applied twice.
   */
  /**
   * The release build strips the debug proxy for this lane, so the triple is
   * 0x0C and the second template argument is `false`.
   */
  using TerrainNormalMapHandleArray = fa::vector<std::shared_ptr<CD3DDynamicTextureSheet>, false>;
  SCFA_LAYOUT_ASSERT(sizeof(TerrainNormalMapHandleArray) == 0x0C, "TerrainNormalMapHandleArray size must be 0x0C");

  /**
   * Every tree mechanic (lower-bound search, hinted insert, erase, in-order
   * increment) is `fa::map`'s own address-cited template member rather than a
   * per-field reimplementation.
   */
  using TerrainEnvironmentLookupMap = fa::map<fa::string, TerrainEnvironmentLookupEntry>;
  SCFA_LAYOUT_ASSERT(sizeof(TerrainEnvironmentLookupMap) == 0x0C, "TerrainEnvironmentLookupMap size must be 0x0C");

  /**
   * The edit-mode word buffer at +0x9B0: the `{proxy, begin, end, capacity}`
   * storage of a VC8 `std::vector<bool>`, which this tree models as
   * `fa::detail::vector_bool_storage`.
   */
  using TerrainEditWordBuffer = fa::detail::vector_bool_storage;
  SCFA_LAYOUT_ASSERT(sizeof(TerrainEditWordBuffer) == 0x10, "TerrainEditWordBuffer size must be 0x10");

  /**
   * The debug dirty-rect list at +0x9D8. `{proxy, head, size}` with
   * `{next, prev, value}` nodes is a VC8 `std::list`, i.e. `fa::list`:
   * a 0x0C header and 0x18 nodes for a 0x10-byte `scfa::Rect2i`.
   */
  // Changed in our engine implementation (64-bit): SyncTerrain walks the rectangles the player has not seen yet on
  // every beat; one block of memory is faster to walk than a chain of nodes.
  using TerrainDirtyRectList = std::conditional_t<sizeof(void*) == 4, fa::list<scfa::Rect2i>, fa::vector<scfa::Rect2i>>;
  SCFA_LAYOUT_ASSERT(sizeof(TerrainDirtyRectList) == 0x0C, "TerrainDirtyRectList size must be 0x0C");

  using TerrainEnvironmentLookupPair = std::pair<fa::string, fa::string>;
  using TerrainEnvironmentLookupPairs = fa::vector<TerrainEnvironmentLookupPair>;
  SCFA_LAYOUT_ASSERT(sizeof(TerrainEnvironmentLookupPair) == 0x38, "TerrainEnvironmentLookupPair size must be 0x38");

  struct SNormalMapInfo
  {
    float mXResolution;                                  // +0x00
    float mYResolution;                                  // +0x04
    float mScaleBiasX;                                   // +0x08
    float mScaleBiasY;                                   // +0x0C
    float mOffsetScaleX;                                 // +0x10
    float mOffsetScaleY;                                 // +0x14
    float mOffsetScaleZ;                                 // +0x18
    float mOffsetScaleW;                                 // +0x1C
    std::shared_ptr<CD3DDynamicTextureSheet> mTexture;   // +0x20
    float mTileOriginX;                                  // +0x28
    float mTileOriginY;                                  // +0x2C
    float mWidth;                                        // +0x30
    float mHeight;                                       // +0x34
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mXResolution) == 0x00,
    "SNormalMapInfo::mXResolution offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mYResolution) == 0x04,
    "SNormalMapInfo::mYResolution offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SNormalMapInfo, mScaleBiasX) == 0x08, "SNormalMapInfo::mScaleBiasX offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SNormalMapInfo, mScaleBiasY) == 0x0C, "SNormalMapInfo::mScaleBiasY offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mOffsetScaleX) == 0x10,
    "SNormalMapInfo::mOffsetScaleX offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mOffsetScaleY) == 0x14,
    "SNormalMapInfo::mOffsetScaleY offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mOffsetScaleZ) == 0x18,
    "SNormalMapInfo::mOffsetScaleZ offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mOffsetScaleW) == 0x1C,
    "SNormalMapInfo::mOffsetScaleW offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SNormalMapInfo, mTexture) == 0x20, "SNormalMapInfo::mTexture offset must be 0x20");
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mTileOriginX) == 0x28,
    "SNormalMapInfo::mTileOriginX offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SNormalMapInfo, mTileOriginY) == 0x2C,
    "SNormalMapInfo::mTileOriginY offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(SNormalMapInfo, mWidth) == 0x30, "SNormalMapInfo::mWidth offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(SNormalMapInfo, mHeight) == 0x34, "SNormalMapInfo::mHeight offset must be 0x34");
  SCFA_LAYOUT_ASSERT(sizeof(SNormalMapInfo) == 0x38, "SNormalMapInfo size must be 0x38");

  /**
   * The map's distance fog. WRenViewport::FogOn reads +0x00..+0x08 times 255 as the colour's red, green and
   * blue, and +0x0C and +0x10 (plus the viewport's offset) as where the fog starts and where it is full.
   */
  struct SFogInfo
  {
    float mColorR;                      // +0x00
    float mColorG;                      // +0x04
    float mColorB;                      // +0x08
    float mStart;                       // +0x0C
    float mEnd;                         // +0x10
    std::uint8_t mUnknown14_2F[0x1C]{}; // +0x14
  };
  SCFA_LAYOUT_ASSERT(sizeof(SFogInfo) == 0x30, "SFogInfo size must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(SFogInfo, mColorR) == 0x00, "SFogInfo::mColorR offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SFogInfo, mEnd) == 0x10, "SFogInfo::mEnd offset must be 0x10");

  /**
   * Chart dimensions handed by value into `CWldTerrainRes::Reset`.
   */
  struct SChartSize
  {
    std::int32_t mWidth;  // +0x00
    std::int32_t mHeight; // +0x04
  };
  SCFA_LAYOUT_ASSERT(offsetof(SChartSize, mWidth) == 0x00, "SChartSize::mWidth offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SChartSize, mHeight) == 0x04, "SChartSize::mHeight offset must be 0x04");
  SCFA_LAYOUT_ASSERT(sizeof(SChartSize) == 0x08, "SChartSize size must be 0x08");

  /**
   * The terrain interface every consumer holds. Its vtable has its own
   * destructor in slot 0 and `_purecall` in the other 76; `CWldTerrainRes` is
   * the only implementation. The one field is the map it owns, at +0x04: a
   * vfptr-only base keeps it there, which is how the derived object can be
   * 8-aligned (through `WaveSystem`'s `fastvector_n`) and still read `[this+4]`
   * as the map.
   */
  class IWldTerrainRes
  {
  public:
    /**
     * Deletes the owned `mMap`.
     */
    virtual ~IWldTerrainRes();

    [[nodiscard]] virtual bool GetBool() const = 0;
    [[nodiscard]] virtual const Cartographic& GetCartographic() const = 0;
    [[nodiscard]] virtual Cartographic& GetCartographic() = 0;
    [[nodiscard]] virtual const SkyDome& GetSkyDome() const = 0;
    [[nodiscard]] virtual SkyDome& GetSkyDome() = 0;
    virtual void SetSkycube(const fa::string& texturePath) = 0;
    [[nodiscard]] virtual const fa::string& GetSkycubeFile() const = 0;
    [[nodiscard]] virtual std::shared_ptr<ID3DTextureSheet> GetSkycube() const = 0;
    virtual void SetBackground(const fa::string& texturePath) = 0;
    [[nodiscard]] virtual const fa::string& GetBackgroundFile() const = 0;
    [[nodiscard]] virtual std::shared_ptr<ID3DTextureSheet> GetBackground() const = 0;
    virtual void AddEnvLookup(const fa::string& environmentKey, const fa::string& texturePath) = 0;
    virtual void RemoveEnvLookup(const fa::string& environmentKey) = 0;
    [[nodiscard]] virtual std::shared_ptr<ID3DTextureSheet> GetEnvLookup(const fa::string& environmentKey) const = 0;
    virtual void EnumerateEnvLookup(TerrainEnvironmentLookupPairs& outPairs) const = 0;
    virtual void ClearEnvLookup() = 0;
    virtual void SetTopographicSamples(std::int32_t sampleCount) = 0;
    [[nodiscard]] virtual std::int32_t GetTopographicSamples() const = 0;
    virtual void SetHypsometricColor(std::int32_t colorIndex, std::uint32_t colorValue) = 0;
    [[nodiscard]] virtual std::uint32_t GetHypsometricColor(std::int32_t colorIndex) const = 0;
    virtual void SetImagerElevationOffset(float elevationOffset) = 0;
    [[nodiscard]] virtual float GetImagerElevationOffset() const = 0;
    virtual bool Reset(SChartSize chartSize, LuaPlus::LuaState* state) = 0;
    [[nodiscard]] virtual moho::math::AxisAlignedBox3f GetWorldBounds() const = 0;
    [[nodiscard]] virtual StratumMaterial& GetStratumMaterial() = 0;
    [[nodiscard]] virtual WaveSystem* GetWaveSystem() = 0;
    virtual void UpdateWaveSystem(const GeomCamera3& camera, float elapsedSeconds, std::int32_t tick) = 0;
    [[nodiscard]] virtual std::shared_ptr<ID3DTextureSheet> GetWaterMap() const = 0;
    virtual void UpdateWaterMap(const scfa::Rect2i& rect) = 0;
    virtual void UpdateWaterMap() = 0;
    [[nodiscard]] virtual moho::math::Vector2f GetWaterMapSize() const = 0;
    virtual void UpdateNormalMap(const scfa::Rect2i& rect) = 0;
    virtual void NotifyMapChange(const scfa::Rect2i& rect) = 0;
    [[nodiscard]] virtual scfa::BitArray2D* GetDebugDirtyTerrain() = 0;
    [[nodiscard]] virtual const TerrainDirtyRectList& GetDebugDirtyRects() const = 0;
    [[nodiscard]] virtual std::int32_t GetNormalMapCount() = 0;
    [[nodiscard]] virtual SNormalMapInfo GetNormalMapInfo(std::int32_t index) const = 0;
    virtual void UpdateStratumMask(
      std::int32_t stratumIndex,
      const std::uint8_t* sourceMask,
      std::int32_t columnStart,
      std::int32_t rowStart,
      std::int32_t columnEnd,
      std::int32_t rowEnd
    ) = 0;
    virtual void UpdateStratumMask(std::int32_t stratumIndex, const std::uint8_t* sourceMask) = 0;
    virtual void GetStratumMask(std::int32_t stratumIndex, std::uint8_t* outMask) = 0;
    [[nodiscard]] virtual float GetLightingMultiplier() const = 0;
    virtual void SetLightingMultiplier(const float& multiplier) = 0;
    [[nodiscard]] virtual moho::math::Vector3f GetSunDirection() const = 0;
    virtual void SetSunDirection(const moho::math::Vector3f& direction) = 0;
    [[nodiscard]] virtual moho::math::Vector3f GetSunAmbience() const = 0;
    virtual void SetSunAmbience(const moho::math::Vector3f& ambience) = 0;
    [[nodiscard]] virtual moho::math::Vector3f GetSunColor() const = 0;
    virtual void SetSunColor(const moho::math::Vector3f& color) = 0;
    [[nodiscard]] virtual moho::math::Vector3f GetShadowFillColor() const = 0;
    virtual void SetShadowFillColor(const moho::math::Vector3f& color) = 0;
    [[nodiscard]] virtual Vector4f GetSpecularColor() const = 0;
    virtual void SetSpecularColor(const Vector4f& color) = 0;
    [[nodiscard]] virtual float GetBloom() const = 0;
    virtual void SetBloom(float bloom) = 0;
    [[nodiscard]] virtual const SFogInfo& GetFogInfo() const = 0;
    virtual void SetFogInfo(const SFogInfo& fogInfo) = 0;
    virtual void WaterEnabled(bool enabled) = 0;
    virtual void SetWaterElevation(float elevation) = 0;
    virtual void SetWaterElevationDeep(float elevation) = 0;
    virtual void SetWaterElevationAbyss(float elevation) = 0;
    [[nodiscard]] virtual bool SetPlayableMapRect(const scfa::Rect2i& rect) = 0;
    [[nodiscard]] virtual const scfa::Rect2i* GetPlayableMapRect(scfa::Rect2i& outRect) const = 0;
    [[nodiscard]] virtual bool IsInPlayableRect(const moho::math::Vector3f& worldPos) = 0;
    virtual void SetWaterShaderProperties(const CWaterShaderProperties& properties) = 0;
    [[nodiscard]] virtual CWaterShaderProperties* GetWaterShaderProperties() = 0;
    [[nodiscard]] virtual std::uint8_t* GetWaterFoam() = 0;
    [[nodiscard]] virtual std::uint8_t* GetWaterFlatness() = 0;
    [[nodiscard]] virtual std::uint8_t* GetWaterDepthBias() = 0;
    [[nodiscard]] virtual bool IsInEditMode() const = 0;
    virtual void EnterEditMode(CBackgroundTaskControl& loadControl) = 0;
    virtual void ExitEditMode() = 0;
    virtual void SyncTerrain(const CHeightField* source) = 0;
    [[nodiscard]]
    virtual bool Load(scfa::BinaryReader& reader, LuaPlus::LuaState* state, CBackgroundTaskControl& loadControl) = 0;
    virtual bool Save(scfa::BinaryWriter& writer) = 0;
    [[nodiscard]] virtual bool Finalize() = 0;
    [[nodiscard]] virtual IDecalManager* GetDecalManager() = 0;

    /**
     * Added in our engine implementation, with the result of calling `NotifyMapChange` for each in order, which is what
     * this default does.
     */
    virtual void NotifyMapChanges(const scfa::Rect2i* rects, std::size_t count);

  protected:
    /**
     * Initializes one terrain-resource interface base and clears playable-rect
     * source ownership to null.
     */
    IWldTerrainRes();

  public:
    /**
     * Not a distinct binary function - every caller inlines the same `mMap->mHeightField.get()` chase
     * (`IWldTerrainRes+0x04` -> `STIMap+0x00`), `CUIWorldView`'s build-drag adjacency pass among them.
     */
    [[nodiscard]] CHeightField* GetHeightField() const;

    /**
     * Not a distinct binary function - every caller inlines the same `mMap->mWaterEnabled` field read. Promoted to a
     * public accessor for the same reason as `GetHeightField()`.
     */
    [[nodiscard]] bool IsWaterEnabled() const;

    /**
     * Not a distinct binary function - every caller inlines the same `mMap->mWaterElevation` field read. Promoted to a
     * public accessor for the same reason as `GetHeightField()`.
     */
    [[nodiscard]] float GetWaterElevation() const;

    /**
     * Returns one clamped terrain height sample at `(x,z)` converted from
     * 16-bit height words into world height units (`* 1/128`).
     */
    [[nodiscard]] float GetHeightAt(std::int32_t x, std::int32_t z) const;

    /**
     * The terrain's map data, owned by this interface: `~IWldTerrainRes`
     * deletes it, `GetPlayableMapRect` reads `mPlayableRect` out of it at +0x08
     * - the cartographic view, the splat and clutter passes, the map imager,
     * the console's map queries - follows it straight into `STIMap`.
     */
    STIMap* mMap; // +0x004
  };

  /**
   * owning layout for CWldMap. Preview chunk, terrain resource, and world props
   * ownership are tracked as three adjacent pointers.
   */
  class CWldMap
  {
  public:
    /**
     * Resets owned map resources, then performs guarded teardown of any
     * remaining preview/terrain/props pointers.
     */
    ~CWldMap();

    /**
     * Creates fresh terrain/props resources for a new map and resets prior
     * owned state.
     */
    [[nodiscard]] bool MapNew(std::int32_t width, std::int32_t height, LuaPlus::LuaState* state);

    /**
     * Loads map preview + terrain + props from disk stream with staged load
     * progress updates.
     */
    [[nodiscard]]
    bool MapLoad(scfa::StrArg mapName, LuaPlus::LuaState* state, bool previewOnly, CBackgroundTaskControl& loadControl);

  private:
    /**
     * Releases and clears all owned preview/terrain/props resources.
     */
    void Reset();

  public:
    RWldMapPreviewChunk* mMapPreviewChunk; // +0x00
    IWldTerrainRes* mTerrainRes;           // +0x04
    CWldProps* mProps;                     // +0x08
  };
  SCFA_LAYOUT_ASSERT(offsetof(CWldMap, mMapPreviewChunk) == 0x00, "CWldMap::mMapPreviewChunk offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CWldMap, mTerrainRes) == 0x04, "CWldMap::mTerrainRes offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(CWldMap, mProps) == 0x08, "CWldMap::mProps offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(CWldMap) == 0x0C, "CWldMap size must be 0x0C");
} // namespace moho
