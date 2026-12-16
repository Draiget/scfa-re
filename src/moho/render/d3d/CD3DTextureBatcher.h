// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/containers/Rect2.h"
#include "legacy/containers/Set.h"
#include "legacy/containers/Vector.h"

namespace moho
{
  class CD3DBatchTexture;
  class CD3DDynamicTextureSheet;
  class ID3DTextureSheet;

  /**
   * Added in our engine implementation: `ren_TextureAtlasCache`. CD3DTextureBatcher::AddTexture runs
   * for each glyph and strategic icon, and its tree search with a shared handle copy was 2 % of an
   * uncapped frame. With this on it first looks at a small table of the last entries found, by
   * texture address.
   */
  extern bool ren_TextureAtlasCache;

  /**
   * Packs multiple `CD3DBatchTexture` payloads into one dynamic texture sheet
   * and returns cached UV rectangles keyed by source texture handle.
   */
  class CD3DTextureBatcher final
  {
  public:
    struct TextureAtlasEntry
    {
      std::shared_ptr<CD3DBatchTexture> mTexture;   // +0x00
      scfa::Rect2f mUvRect;                         // +0x08
    };

    struct TextureAtlasEntryLess
    {
      /**
       * Orders atlas entries by shared-owner control block, then raw pointee.
       */
      [[nodiscard]] bool operator()(const TextureAtlasEntry& lhs, const TextureAtlasEntry& rhs) const noexcept;
    };

    using AvailableRectVector = fa::vector<scfa::Rect2i>;
    using DynamicTextureSheetHandle = std::shared_ptr<CD3DDynamicTextureSheet>;
    using TextureAtlasSet = fa::set<TextureAtlasEntry, TextureAtlasEntryLess>;
    using PixelByteVector = fa::vector<std::uint8_t>;

    /**
     * Initializes the 1024x1024 composite atlas, allocates one byte-packed
     * backing store, and creates one dynamic texture sheet.
     */
    CD3DTextureBatcher();

    /**
     * Added in our engine implementation: the same atlas at another size (a multiple of 4 in both directions). The
     * terrain splat atlas uses 2048x2048 (`ren_SplatAtlasFix`, CWldSplat.h).
     */
    CD3DTextureBatcher(std::int32_t width, std::int32_t height);

    /**
     * Releases atlas buffers, tree nodes, and retained dynamic-sheet ownership.
     */
    ~CD3DTextureBatcher();

    /**
     * Returns cached UVs for one batch texture or allocates new atlas space,
     * uploads the texture payload, and stores one new UV mapping.
     */
    [[nodiscard]] const scfa::Rect2f* AddTexture(const std::shared_ptr<CD3DBatchTexture>& texture);

    /**
     * Clears atlas mappings/free-rect lanes, restores one full free rectangle,
     * and zeroes the byte buffer.
     */
    void Reset();

    /**
     * Uploads dirty atlas bytes to the dynamic texture and returns the retained
     * sheet handle as `ID3DTextureSheet`.
     */
    [[nodiscard]] std::shared_ptr<ID3DTextureSheet> GetCompositeTexture();

  private:
    /**
     * Selects the best-fit free rectangle (top-most, then left-most) that can
     * fit the requested dimensions.
     */
    [[nodiscard]] bool FindRect(scfa::Rect2i& outRect, int width, int height) const;

    /**
     * Removes one allocated rectangle from the free list and re-inserts
     * remaining split fragments.
     */
    void AllocateRect(const scfa::Rect2i& allocatedRect);

    /**
     * Inserts one free rectangle while removing dominated fragments and skipping
     * insertion when fully covered by an existing entry.
     */
    void AddAvailableRect(const scfa::Rect2i& rect);

  public:
    std::int32_t mWidth;                    // +0x00
    std::int32_t mHeight;                   // +0x04
    AvailableRectVector mRects;             // +0x08
    DynamicTextureSheetHandle mDynTexSheet; // +0x18
    TextureAtlasSet mMap;                   // +0x20
    std::uint8_t mDirty;                    // +0x2C
    std::uint8_t mPad2D[0x03];              // +0x2D
    PixelByteVector mPixels;                // +0x30
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CD3DTextureBatcher::TextureAtlasEntry) == 0x18,
    "CD3DTextureBatcher::TextureAtlasEntry size must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CD3DTextureBatcher, mWidth) == 0x00, "CD3DTextureBatcher::mWidth offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DTextureBatcher, mHeight) == 0x04, "CD3DTextureBatcher::mHeight offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DTextureBatcher, mRects) == 0x08, "CD3DTextureBatcher::mRects offset must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DTextureBatcher, mDynTexSheet) == 0x18,
    "CD3DTextureBatcher::mDynTexSheet offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CD3DTextureBatcher, mMap) == 0x20, "CD3DTextureBatcher::mMap offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DTextureBatcher, mDirty) == 0x2C, "CD3DTextureBatcher::mDirty offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DTextureBatcher, mPixels) == 0x30, "CD3DTextureBatcher::mPixels offset must be 0x30");
  SCFA_LAYOUT_ASSERT(sizeof(CD3DTextureBatcher) == 0x40, "CD3DTextureBatcher size must be 0x40");
} // namespace moho
