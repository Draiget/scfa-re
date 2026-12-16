// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

#include "platform/Platform.h"

#include "scfa/core/containers/String.h"
#include "scfa/core/utils/SharedPtrUtils.h"
#include "legacy/containers/Vector.h"
#include "moho/math/Vector3f.h"
#include "moho/misc/CountedObject.h"
#include "moho/render/d3d/CD3DFontTypes.h"
#include "moho/math/Vector2.h"

namespace moho
{
  class CD3DPrimBatcher;

  class CD3DFont : public CountedObject
  {
  public:
    struct SKerningPair
    {
      wchar_t mLeft;  // +0x00
      wchar_t mRight; // +0x02
      float mAmount;  // +0x04
    };

    using SCharInfo = CD3DFontCharInfo;

    using SCharInfoPage = fa::vector<SCharInfo>;
    using SCharInfoPages = fa::vector<SCharInfoPage>;
    using KerningPairVector = fa::vector<SKerningPair>;

    /**
     * Looks up or creates one cached D3D font object for point-size + face-name.
     */
    [[nodiscard]] static CountedPtr<CD3DFont> Create(std::int32_t pointSize, scfa::StrArg faceName);

    /** HFONT Initializes D3D font metrics, glyph-page cache lanes, and kerning pairs from one Win32 font handle. */
    explicit CD3DFont(HFONT font);

    /**
     * Releases Win32 font/DC/bitmap resources and tears down glyph + kerning
     * container ownership lanes.
     */
    ~CD3DFont() override;

    /** int Executes the scalar-deleting-dtor thunk path used by intrusive release callsites. */
    CD3DFont* Release(std::int32_t destroyNow);

    /**
     * wchar_t Returns cached glyph metrics/texture info for one UTF-16 codepoint, building the glyph page/atlas data on
     * first use.
     */
    const SCharInfo& GetCharInfo(wchar_t chText);

    /// Added in our engine implementation (ren_GlyphAdvanceOnly): GetCharInfo(chText).mAdvance without
    /// building the glyph for it.
    [[nodiscard]] float GetCharAdvance(wchar_t chText);

    /** float, float Draws one UTF-8 string along caller-provided axis vectors and returns the final pen position. */
    [[nodiscard]] Vector3f Render(
      scfa::StrArg text,
      CD3DPrimBatcher* primBatcher,
      const Vector3f& origin,
      const Vector3f& xAxis,
      const Vector3f& yAxis,
      std::uint32_t color,
      float glyphScale,
      float maxAdvance
    );

    /**
     * unsigned int, float, float Projects one 2D text draw into 3D render space and dispatches to `Render(...)` with
     * screen-space axes.
     */
    void Render2D(
      scfa::StrArg text,
      CD3DPrimBatcher* primBatcher,
      const moho::math::Vector2f& origin,
      std::uint32_t color,
      float glyphScale,
      float maxAdvance
    );

    /**
     * Returns cumulative glyph advance for one UTF-8 string.
     */
    [[nodiscard]] float GetAdvance(scfa::StrArg text, std::int32_t flags);

    /**
     * Returns the UTF-8 character index closest to the caller-provided advance.
     */
    [[nodiscard]] std::int32_t GetNearestCharacterIndex(scfa::StrArg text, float targetAdvance);

    /**
     * Added in our engine implementation (issue #304): a family from `LoadFont`, whose metrics change when
     * its atlas arrives.
     */
    [[nodiscard]] bool IsModFont() const;
    void PollModFont();

  public:
    HFONT mFont;      // +0x08
    bool mIsTruetype; // +0x0C
    std::uint8_t mPad0D[0x03];
    float mHeight;                   // +0x10
    float mAscent;                   // +0x14
    float mDescent;                  // +0x18
    float mInternalLeading;          // +0x1C
    float mExternalLeading;          // +0x20
    float mAveCharWidth;             // +0x24
    float mOverhang;                 // +0x28
    SCharInfoPages mCharInfo;        // +0x2C
    KerningPairVector mKerningPairs; // +0x3C
    HDC mDeviceContext;              // +0x4C
    HBITMAP mBitmap;                 // +0x50
  };

  SCFA_LAYOUT_ASSERT(sizeof(CD3DFont::SKerningPair) == 0x08, "moho::CD3DFont::SKerningPair size must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DFont::SKerningPair, mLeft) == 0x00,
    "moho::CD3DFont::SKerningPair::mLeft offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DFont::SKerningPair, mRight) == 0x02,
    "moho::CD3DFont::SKerningPair::mRight offset must be 0x02"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DFont::SKerningPair, mAmount) == 0x04,
    "moho::CD3DFont::SKerningPair::mAmount offset must be 0x04"
  );

  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mFont) == 0x08, "moho::CD3DFont::mFont offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mIsTruetype) == 0x0C, "moho::CD3DFont::mIsTruetype offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mHeight) == 0x10, "moho::CD3DFont::mHeight offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mAscent) == 0x14, "moho::CD3DFont::mAscent offset must be 0x14");
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DFont, mExternalLeading) == 0x20,
    "moho::CD3DFont::mExternalLeading offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mCharInfo) == 0x2C, "moho::CD3DFont::mCharInfo offset must be 0x2C");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mKerningPairs) == 0x3C, "moho::CD3DFont::mKerningPairs offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mDeviceContext) == 0x4C, "moho::CD3DFont::mDeviceContext offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(offsetof(CD3DFont, mBitmap) == 0x50, "moho::CD3DFont::mBitmap offset must be 0x50");
  SCFA_LAYOUT_ASSERT(sizeof(CD3DFont) == 0x54, "moho::CD3DFont size must be 0x54");
  /**
   * Added in our engine implementation (ren_GlyphCache): writes the glyphs rasterized since the cache was last written,
   * once none was added for a few seconds, or at once with `now`. Cheap when there is nothing new.
   */
  void REN_SaveGlyphCache(bool now);
} // namespace moho
