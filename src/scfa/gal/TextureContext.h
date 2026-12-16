// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/streams/MemBufferStream.h"
#include "legacy/containers/String.h"

namespace scfa::gal
{
  /**
   * Added in our engine implementation: the gal texture format of four 32-bit
   * floats per texel (`D3DFMT_A32B32G32R32F`, which the D3D9 backend's format
   * table pairs with 18). The skinning palette texture uses it.
   */
  inline constexpr std::uint32_t kTextureFormatFloat4 = 18u;

  class TextureContext
  {
  public:
    /**
     * Initializes texture-context metadata and string/control lanes to zero.
     */
    TextureContext();

    /**
     * Copy-constructs one texture-context payload, cloning the location string
     * lane and incrementing shared-data ownership.
     */
    TextureContext(const TextureContext& other);

    /**
     * Initializes archive-backed texture source metadata from one location
     * string plus explicit format and dimensions.
     */
    TextureContext(const char* location, std::uint32_t format, std::uint32_t width, std::uint32_t height);

    /**
     * Initializes archive-backed texture source metadata from one location
     * string, one retained shared data buffer view, and explicit format/dimensions.
     */
    TextureContext(
      const char* location,
      const scfa::MemBuffer<const char>& data,
      std::uint32_t format,
      std::uint32_t width,
      std::uint32_t height
    );

    /**
     * Copies texture-context payload fields and shared-count ownership lanes.
     */
    void AssignFrom(const TextureContext& other);

    /**
     * Releases texture payload shared-count ownership and tears down object state.
     */
    virtual ~TextureContext();

  public:
    void SetDataBuffer(const scfa::MemBuffer<const char>& data);
    void ClearDataBuffer() noexcept;
    [[nodiscard]] std::size_t DataSizeBytes() const noexcept;

    std::uint32_t source_ = 0;                 // +0x04
    fa::string location_{};                    // +0x08
    scfa::MemBuffer<const char> dataBuffer_{}; // +0x24, shared owner and native pointer bounds
    std::uint32_t type_ = 0;                   // +0x34
    std::uint32_t usage_ = 0;                  // +0x38
    std::uint32_t format_ = 0;                 // +0x3C
    std::uint32_t mipmapLevels_ = 0;           // +0x40
    std::uint32_t reserved0x44_ = 0;           // +0x44
    std::uint32_t width_ = 0;                  // +0x48
    std::uint32_t height_ = 0;                 // +0x4C
    std::uint32_t reserved0x50_ = 0;           // +0x50
  };

  SCFA_LAYOUT_ASSERT(offsetof(TextureContext, source_) == 0x04, "TextureContext::source_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(TextureContext, location_) == 0x08, "TextureContext::location_ offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(TextureContext, dataBuffer_) == 0x24, "TextureContext::dataBuffer_ offset must be 0x24");
  SCFA_LAYOUT_ASSERT(sizeof(scfa::MemBuffer<const char>) == 0x10, "TextureContext data buffer size must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(TextureContext, type_) == 0x34, "TextureContext::type_ offset must be 0x34");
  SCFA_LAYOUT_ASSERT(
    offsetof(TextureContext, mipmapLevels_) == 0x40,
    "TextureContext::mipmapLevels_ offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(offsetof(TextureContext, width_) == 0x48, "TextureContext::width_ offset must be 0x48");
  SCFA_LAYOUT_ASSERT(offsetof(TextureContext, height_) == 0x4C, "TextureContext::height_ offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(sizeof(TextureContext) == 0x54, "TextureContext size must be 0x54");
} // namespace scfa::gal
