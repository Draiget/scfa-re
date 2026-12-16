// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "legacy/containers/String.h"
#include "moho/containers/TDatList.h"

namespace moho
{
  class RDebugOverlayClass : public scfa::RType
  {
  public:
    /**
     * Initializes one debug-overlay type descriptor with self-linked intrusive
     * list node lanes and empty token/description strings.
     */
    RDebugOverlayClass();

    /**
     * Returns cached reflection descriptor for `RDebugOverlayClass`.
     */
    [[nodiscard]]
    scfa::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    scfa::RRef GetDerivedObjectRef() override;

    ~RDebugOverlayClass() override;

    /**
     * Stores overlay description/token labels and links this descriptor into
     * the process-global debug-overlay-class registry list.
     */
    void RegisterOverlayClass(const char* overlayDescription, const char* overlayToken);

  public:
    // RTTI has `scfa::DListItem<RDebugOverlayClass>` as a base at +0x68. RType
    // holds no noncopyable, so the rule that moves CNetTCPConnection's and
    // CEconomyEvent's nodes does not apply; MSVC8 left these four bytes anyway.
    // VS2022 puts such a base at +0x64, so the node stays a member behind this
    // word until the compiler's rule is pinned down.
    std::uint32_t mOverlayClassPad0064;                       // +0x64
    TDatListItem<RDebugOverlayClass, void> mOverlayClassLink; // +0x68
    fa::string mOverlayToken;                                 // +0x70
    fa::string mOverlayDescription;                           // +0x8C
  };

  /**
   * Returns the registry of debug-overlay classes: a function-local static list, constructed on first use with its
   * destructor registered with `atexit`.
   */
  [[nodiscard]]
  TDatList<RDebugOverlayClass, void>& GetDbgOverlays();

  SCFA_LAYOUT_ASSERT(
    offsetof(RDebugOverlayClass, mOverlayClassPad0064) == 0x64,
    "RDebugOverlayClass::mOverlayClassPad0064 offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RDebugOverlayClass, mOverlayClassLink) == 0x68,
    "RDebugOverlayClass::mOverlayClassLink offset must be 0x68"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RDebugOverlayClass, mOverlayToken) == 0x70,
    "RDebugOverlayClass::mOverlayToken offset must be 0x70"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(RDebugOverlayClass, mOverlayDescription) == 0x8C,
    "RDebugOverlayClass::mOverlayDescription offset must be 0x8C"
  );
  SCFA_LAYOUT_ASSERT(sizeof(RDebugOverlayClass) == 0xA8, "RDebugOverlayClass size must be 0xA8");
} // namespace moho
