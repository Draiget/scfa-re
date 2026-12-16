// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"

namespace scfa::gal
{
  struct HeadAdapterMode
  {
    std::uint32_t width = 0;       // +0x00
    std::uint32_t height = 0;      // +0x04
    std::uint32_t refreshRate = 0; // +0x08
  };

  SCFA_LAYOUT_ASSERT(sizeof(HeadAdapterMode) == 0x0C, "HeadAdapterMode size must be 0x0C");

  struct HeadSampleOption
  {
    HeadSampleOption() = default;

    /**
     * Copies one sample-option lane, including scalar sample settings and
     * owned label text.
     */
    HeadSampleOption(const HeadSampleOption& other);
    HeadSampleOption& operator=(const HeadSampleOption&) = default;

    std::uint32_t sampleType = 0;    // +0x00
    std::uint32_t sampleQuality = 0; // +0x04
    fa::string label{};              // +0x08
  };

  SCFA_LAYOUT_ASSERT(sizeof(HeadSampleOption) == 0x24, "HeadSampleOption size must be 0x24");

  class Head
  {
  public:
    /**
     * Initializes one GAL head descriptor and zeroes scalar/runtime
     * vector lanes.
     */
    Head();

    /**
     * Initializes one GAL head descriptor from explicit adapter handle, window handle, windowed flag, pixel dimensions,
     * and frames-per-second payload. Name/vector lanes are left empty and match the default-ctor state.
     */
    Head(
      void* handle,
      void* window,
      bool windowed,
      std::uint32_t width,
      std::uint32_t height,
      std::uint32_t framesPerSecond
    );

    /**
     * Copies one head descriptor lane, including nested sample/mode/format
     * vector payloads and owned display text.
     */
    Head(const Head& other);

    /**
     * Copies one head descriptor lane in-place, including owned text and nested
     * vector payloads.
     */
    Head& operator=(const Head& other);

    /**
     * Tears down `Head` vector/string payload lanes.
     */
    virtual ~Head();

    /**
     * Reports whether `format` appears in this head's first valid-format
     * list.
     */
    [[nodiscard]] bool HasCapability1(std::int32_t format) const;

    /**
     * Reports whether `format` appears in this head's second valid-format
     * list.
     */
    [[nodiscard]] bool HasCapability2(std::int32_t format) const;

  public:
    void* mHandle = nullptr;                    // +0x04
    void* mWindow = nullptr;                    // +0x08
    bool mWindowed = false;                     // +0x0C
    std::uint8_t padding0x0D_[3]{};             // +0x0D
    std::uint32_t mWidth = 0;                   // +0x10
    std::uint32_t mHeight = 0;                  // +0x14
    std::uint32_t framesPerSecond = 0;          // +0x18
    std::uint32_t antialiasingHigh = 0;         // +0x1C
    std::uint32_t antialiasingLow = 0;          // +0x20
    fa::string name{};                          // +0x24
    fa::vector<HeadSampleOption> mStrs{};       // +0x40
    fa::vector<HeadAdapterMode> adapterModes{}; // +0x50
    fa::vector<std::int32_t> validFormats2{};   // +0x60
    fa::vector<std::int32_t> validFormats1{};   // +0x70
  };

  SCFA_LAYOUT_ASSERT(offsetof(Head, mHandle) == 0x04, "Head::mHandle offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(Head, mWindow) == 0x08, "Head::mWindow offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(Head, mWindowed) == 0x0C, "Head::mWindowed offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(Head, mWidth) == 0x10, "Head::mWidth offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(Head, mHeight) == 0x14, "Head::mHeight offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(Head, framesPerSecond) == 0x18, "Head::framesPerSecond offset must be 0x18");
  SCFA_LAYOUT_ASSERT(offsetof(Head, antialiasingHigh) == 0x1C, "Head::antialiasingHigh offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(Head, antialiasingLow) == 0x20, "Head::antialiasingLow offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(Head, name) == 0x24, "Head::name offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(Head, mStrs) == 0x40, "Head::mStrs offset must be 0x40");
  SCFA_LAYOUT_ASSERT(offsetof(Head, adapterModes) == 0x50, "Head::adapterModes offset must be 0x50");
  SCFA_LAYOUT_ASSERT(offsetof(Head, validFormats2) == 0x60, "Head::validFormats2 offset must be 0x60");
  SCFA_LAYOUT_ASSERT(offsetof(Head, validFormats1) == 0x70, "Head::validFormats1 offset must be 0x70");
  SCFA_LAYOUT_ASSERT(sizeof(Head) == 0x80, "Head size must be 0x80");
} // namespace scfa::gal
