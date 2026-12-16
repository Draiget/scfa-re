// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

namespace scfa::gal
{
  class AdapterModeD3D9
  {
  public:
    /**
     * Initializes one adapter-mode lane with width/height/refresh-rate
     * scalar values.
     */
    AdapterModeD3D9(std::uint32_t width, std::uint32_t height, std::uint32_t refreshRate);

    /**
     * Copy-constructs one adapter-mode lane by cloning width/height/
     * refresh-rate scalar values.
     */
    AdapterModeD3D9(const AdapterModeD3D9& other);

    /**
     * Owns the scalar-deleting destructor thunk for AdapterModeD3D9 instances.
     */
    virtual ~AdapterModeD3D9();

  public:
    std::uint32_t width_ = 0;       // +0x04
    std::uint32_t height_ = 0;      // +0x08
    std::uint32_t refreshRate_ = 0; // +0x0C
  };

  SCFA_LAYOUT_ASSERT(offsetof(AdapterModeD3D9, width_) == 0x04, "AdapterModeD3D9::width_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(AdapterModeD3D9, height_) == 0x08, "AdapterModeD3D9::height_ offset must be 0x08");
  SCFA_LAYOUT_ASSERT(
    offsetof(AdapterModeD3D9, refreshRate_) == 0x0C,
    "AdapterModeD3D9::refreshRate_ offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(AdapterModeD3D9) == 0x10, "AdapterModeD3D9 size must be 0x10");
} // namespace scfa::gal
