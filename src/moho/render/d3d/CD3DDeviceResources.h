// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/Vector.h"
#include "moho/misc/CDiskWatch.h"
#include "moho/misc/ID3DDeviceResources.h"
#include "moho/render/d3d/CD3DDepthStencil.h"
#include "moho/render/d3d/CD3DIndexSheet.h"
#include "moho/render/d3d/CD3DRenderTarget.h"
#include "moho/render/d3d/CD3DVertexFormat.h"
#include "moho/render/d3d/CD3DVertexSheet.h"
#include "moho/render/d3d/CD3DVertexStream.h"
#include "moho/render/textures/CD3DDynamicTextureSheet.h"
#include "moho/render/d3d/RD3DTextureResource.h"

namespace moho
{
  class CD3DDevice;
  class CD3DEffect;
  class ID3DRenderTarget;

  class CD3DDeviceResources final : public ID3DDeviceResources, public CDiskWatchListener
  {
  public:
    /**
     * Initializes D3D resource-owner state, embedded list heads/wrappers, and
     * vertex/effect cache vectors.
     */
    CD3DDeviceResources();

    /**
     * Releases embedded sheet/target wrappers and clears vector storage.
     */
    ~CD3DDeviceResources();

    /**
     * Stores one global mip-skip level and reloads all tracked texture resources.
     */
    void SetSkipMipLevels(int mipSkipLevels) override;

    /**
     * Returns the current global mip-skip level.
     */
    [[nodiscard]] int GetSkipMipLevels() const override;

    /**
     * Creates one render-target wrapper and links it into the render-target lane.
     */
    RenderTargetHandle& CreateRenderTarget(RenderTargetHandle& outTarget, int width, int height, int format) override;

    /**
     * Compatibility lane that forwards context payload into `CreateRenderTarget`.
     */
    RenderTargetHandle& Func3(RenderTargetHandle& outTarget, const scfa::gal::RenderTargetContext& context) override;

    /**
     * Creates one depth-stencil wrapper and links it into depth-stencil lane.
     */
    DepthStencilHandle&
    CreateDepthStencil(DepthStencilHandle& outDepthStencil, int width, int height, int format) override;

    /**
     * Returns cached vertex format by token or creates/stores one on miss.
     */
    CD3DVertexFormat* GetVertexFormat(int formatToken) override;

    /**
     * Creates one vertex sheet with internally-owned stream lanes and links it
     * into the matching availability list.
     */
    CD3DVertexSheet*
    NewVertexSheet(std::uint32_t streamUsageToken, int streamFrequencyToken, CD3DVertexFormat* vertexFormat) override;

    /**
     * Creates one index-sheet wrapper and links it into static/dynamic lane.
     */
    CD3DIndexSheet* CreateIndexSheet(bool dynamicUsage, int size) override;

    /**
     * Creates one vertex-stream wrapper from format lane metadata.
     */
    CD3DVertexStream* Func5(
      std::uint32_t dynamicUsageToken,
      int formatElementIndex,
      int streamWidth,
      CD3DVertexFormat* vertexFormat
    ) override;

    /**
     * Creates one vertex sheet from caller-provided stream lanes and links it
     * into the matching availability list.
     */
    CD3DVertexSheet* Func6(
      std::uint32_t streamUsageToken,
      int streamFrequencyToken,
      CD3DVertexFormat* vertexFormat,
      CD3DVertexStream** streams
    ) override;

    /**
     * Loads one texture resource by path, with optional fallback, and moves the
     * resolved resource node to the tracked texture list head.
     */
    TextureResourceHandle& GetTexture(
      TextureResourceHandle& outTexture,
      const char* path,
      CResourceWatcher* resourceWatcher,
      bool allowFallback
    ) override;

    /**
     * Resolves one prefetch payload for a texture path.
     */
    PrefetchDataHandle& LoadPrefetchData(PrefetchDataHandle& outPrefetchData, const char* path) override;

    /**
     * Legacy texture-load lane that performs fallback loading and list relink.
     */
    TextureResourceHandle& Func7(TextureResourceHandle& outTexture, const char* path) override;

    /**
     * Creates one in-memory texture resource wrapper from location+blob payload.
     */
    TextureResourceHandle&
    GetTextureSheet(TextureResourceHandle& outTexture, const char* location, void* data, std::size_t size) override;

    /**
     * Creates one dynamic texture sheet, links it into tracking list, and
     * recreates the backing texture.
     */
    DynamicTextureSheetHandle&
    CreateDynamicTextureSheet2(DynamicTextureSheetHandle& outSheet, int width, int height, int format) override;

    /**
     * Creates one non-archive dynamic texture sheet and recreates its texture.
     */
    DynamicTextureSheetHandle&
    NewDynamicTextureSheet(DynamicTextureSheetHandle& outSheet, int width, int height, int format) override;

    /**
     * Creates one archive-mode dynamic texture sheet and recreates its texture.
     */
    DynamicTextureSheetHandle&
    CreateDynamicTextureSheet(DynamicTextureSheetHandle& outSheet, int width, int height, int format) override;

    /**
     * Accepts a shader fill request and returns success. The original backend
     * leaves the texture unchanged and releases its copied strong handle.
     */
    bool FillDynamicTexture(const char* shaderName, const char* shaderSource, DynamicTextureSheetHandle sheet) override;

    /**
     * Copies one render-target surface into a dynamic texture sheet, allocating
     * a replacement sheet when dimensions do not match.
     */
    DynamicTextureSheetHandle& Func10(
      DynamicTextureSheetHandle& outSheet,
      ID3DRenderTarget* sourceRenderTarget,
      DynamicTextureSheetHandle currentSheet
    ) override;

    /**
     * Finds one compiled effect by exact name.
     */
    CD3DEffect* FindEffect(const char* effectName) override;

    /**
     * Emits one per-texture byte-usage report and total to the output stream.
     */
    void DumpPreloadedTextures(scfa::Stream* stream) override;

    /**
     * Reacts to watched file changes by hot-reloading effect/texture resources.
     */
    void OnDiskWatchEvent(const SDiskWatchEvent& event) override;

    /**
     * Binds owning device pointer used by resource creation lanes.
     */
    void SetDevice(CD3DDevice* device);

    /**
     * bool devInit Recreates runtime D3D buffers/surfaces for tracked resources after one device reset and either
     * recompiles effects (`devInit=true`) or forwards reset notifications to loaded effects (`devInit=false`).
     */
    void InitResources(bool devInit);

    /**
     * Deletes cached vertex-format wrappers and resets the active cache range.
     */
    void ClearCachedVertexFormats();

    /**
     * Added in our engine implementation: rebuilds the effect of this name ("mesh", "terrain", "water2") from its
     * source with the patches that are wanted now.
     */
    bool ReloadEffectNamed(const char* effectName);

  private:
    /**
     * Moves one vertex-sheet node into the static/dynamic ownership lane.
     */
    void LinkVertexSheet(CD3DVertexSheet* vertexSheet);

    /**
     * Moves one index-sheet node into the static/dynamic ownership lane.
     */
    void LinkIndexSheet(CD3DIndexSheet* indexSheet);

    void TrackTextureResource(RD3DTextureResource* textureResource);

    /**
     * Rebuilds one effect from disk for hot-reload and replaces the previous
     * effect object in the active effect vector.
     */
    void ReloadEffectFile(const fa::string& effectPath);

    /**
     * Clears existing effects and compiles all `/effects/ *.fx` resources.
     */
    void DevResInitResources();

  public:
    std::int32_t mMipSkipLevels;                          // +0x34
    CD3DDevice* mDevice;                                  // +0x38
    CD3DVertexSheet mVertexSheet1;                        // +0x3C
    CD3DVertexSheet mVertexSheet2;                        // +0x7C
    CD3DIndexSheet mIndexSheet1;                          // +0xBC
    CD3DIndexSheet mIndexSheet2;                          // +0xE4
    CD3DRenderTarget mRenderTarget;                       // +0x10C
    CD3DDepthStencil mDepthStencil;                       // +0x134
    TDatListItem<RD3DTextureResource, void> mTextureList; // +0x160
    CD3DDynamicTextureSheet mTextureSheet;                // +0x168
    fa::vector<CD3DVertexFormat*> mVertexFormats;         // +0x1D8
    fa::vector<CD3DEffect*> mEffects;                     // +0x1E8
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mMipSkipLevels) == 0x34,
    "CD3DDeviceResources::mMipSkipLevels offset must be 0x34"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mDevice) == 0x38,
    "CD3DDeviceResources::mDevice offset must be 0x38"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mVertexSheet1) == 0x3C,
    "CD3DDeviceResources::mVertexSheet1 offset must be 0x3C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mVertexSheet2) == 0x7C,
    "CD3DDeviceResources::mVertexSheet2 offset must be 0x7C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mIndexSheet1) == 0xBC,
    "CD3DDeviceResources::mIndexSheet1 offset must be 0xBC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mIndexSheet2) == 0xE4,
    "CD3DDeviceResources::mIndexSheet2 offset must be 0xE4"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mRenderTarget) == 0x10C,
    "CD3DDeviceResources::mRenderTarget offset must be 0x10C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mDepthStencil) == 0x134,
    "CD3DDeviceResources::mDepthStencil offset must be 0x134"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mTextureList) == 0x160,
    "CD3DDeviceResources::mTextureList offset must be 0x160"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mTextureSheet) == 0x168,
    "CD3DDeviceResources::mTextureSheet offset must be 0x168"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mVertexFormats) == 0x1D8,
    "CD3DDeviceResources::mVertexFormats offset must be 0x1D8"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDeviceResources, mEffects) == 0x1E8,
    "CD3DDeviceResources::mEffects offset must be 0x1E8"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CD3DDeviceResources) == 0x1F8, "CD3DDeviceResources size must be 0x1F8");
} // namespace moho
