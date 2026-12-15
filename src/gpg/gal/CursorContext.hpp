// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "gpg/gal/Texture.hpp"
#include "platform/Platform.h"

namespace gpg::gal
{
  /**
   * A hardware cursor image: the hotspot and the texture holding the pixels.
   * `CD3DDevice::SetCursor` fills one in place - hotspot into +0x04/+0x08, the
   * texture handle into +0x0C/+0x10 with a use-count retain - and hands it to
   * `Device::SetCursor`.
   */
  class CursorContext
  {
  public:
    /**
     * Initializes a zero hotspot and an empty texture handle.
     */
    CursorContext();

    /**
     * Copies the two hotspot ints out of `hotspot` and retains the by-value
     * texture handle (`ret 0xC`: one pointer, one 8-byte handle).
     */
    CursorContext(const POINT& hotspot, std::shared_ptr<Texture> texture);

    /**
     * Releases the texture handle.
     */
    virtual ~CursorContext();

  public:
    std::int32_t hotspotX_ = 0;          // +0x04
    std::int32_t hotspotY_ = 0;          // +0x08
    std::shared_ptr<Texture> texture_;   // +0x0C
  };

  SCFA_LAYOUT_ASSERT(offsetof(CursorContext, hotspotX_) == 0x04, "CursorContext::hotspotX_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(CursorContext, hotspotY_) == 0x08, "CursorContext::hotspotY_ offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(CursorContext, texture_) == 0x0C, "CursorContext::texture_ offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(sizeof(CursorContext) == 0x14, "CursorContext size must be 0x14");
} // namespace gpg::gal
