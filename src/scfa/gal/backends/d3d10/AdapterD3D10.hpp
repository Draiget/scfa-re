// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <dxgi.h>

#include "legacy/containers/Vector.h"

namespace scfa::gal
{
  struct AdapterModeD3D10
  {
    std::uint32_t format_ = 0U;          // +0x00 (DXGI_FORMAT)
    IDXGIOutput* output_ = nullptr;      // +0x04
    DXGI_OUTPUT_DESC outputDesc_{};      // +0x08 (0x5C bytes)
    fa::vector<DXGI_MODE_DESC> modes_{}; // +0x64
  };

  SCFA_LAYOUT_ASSERT(offsetof(AdapterModeD3D10, format_) == 0x00, "AdapterModeD3D10::format_ offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(AdapterModeD3D10, output_) == 0x04, "AdapterModeD3D10::output_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(AdapterModeD3D10, outputDesc_) == 0x08,
    "AdapterModeD3D10::outputDesc_ offset must be 0x08"
  );
  /**
   * `modes_` starts at +0x64, not +0x68: the word at +0x64 is the legacy
   * vector's own `myProxy_` lane, not a descriptor pad.
   *
   * Proof — the signed divide-by-116 sequence.
   */
  SCFA_LAYOUT_ASSERT(offsetof(AdapterModeD3D10, modes_) == 0x64, "AdapterModeD3D10::modes_ offset must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(AdapterModeD3D10) == 0x74, "AdapterModeD3D10 size must be 0x74");

  class AdapterD3D10
  {
  public:
    /**
     * Initializes one adapter wrapper from one DXGI adapter pointer and
     * captures the adapter descriptor payload.
     */
    explicit AdapterD3D10(IDXGIAdapter* dxgiAdapter);

    /**
     * Copy-constructs one adapter wrapper by cloning descriptor payload and
     * deep-copying cached mode vectors from `other`.
     */
    AdapterD3D10(const AdapterD3D10& other);

    /**
     * Copy-assigns adapter pointer/descriptor lanes and deep-copies the
     * cached mode-vector lane from `other`.
     */
    AdapterD3D10& operator=(const AdapterD3D10& other);

    /**
     * Enumerates outputs and cached display-mode lists for the DXGI format
     * probe set into the local mode cache.
     */
    int ProbeOutputsAndModes();

    /**
     * Owns the scalar-deleting destructor thunk and releases retained
     * adapter-mode heap storage.
     */
    virtual ~AdapterD3D10();

  public:
    IDXGIAdapter* dxgiAdapter_ = nullptr;  // +0x04
    DXGI_ADAPTER_DESC description_{};      // +0x08
    fa::vector<AdapterModeD3D10> modes_{}; // +0x12C
  };

  SCFA_LAYOUT_ASSERT(offsetof(AdapterD3D10, dxgiAdapter_) == 0x04, "AdapterD3D10::dxgiAdapter_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(AdapterD3D10, description_) == 0x08, "AdapterD3D10::description_ offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(AdapterD3D10, modes_) == 0x12C, "AdapterD3D10::modes_ offset must be 0x12C");
  SCFA_LAYOUT_ASSERT(sizeof(AdapterD3D10) == 0x13C, "AdapterD3D10 size must be 0x13C");
} // namespace scfa::gal
