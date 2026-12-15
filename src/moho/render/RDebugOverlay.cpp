// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "RDebugOverlay.h"

#include <typeinfo>

#include "gpg/core/utils/Global.h"

namespace moho
{
  gpg::RType* RDebugOverlay::sType = nullptr;

  /**
   * Initializes the debug-overlay base lane and seeds intrusive links as a
   * singleton ring.
   */
  RDebugOverlay::RDebugOverlay() = default;

  RDebugOverlay::~RDebugOverlay() = default;

  void RDebugOverlay::Tick(
    Sim* /*sim*/
  )
  {}

  /**
   * Creates one reflected object through `typeInfo`, upcasts it to
   * `RDebugOverlay`, and returns the typed object pointer.
   */
  RDebugOverlay* RDebugOverlay::NewPtr(
    gpg::RType& typeInfo
  )
  {
    if (typeInfo.newRefFunc_ == nullptr) {
      return nullptr;
    }

    const gpg::RRef source = typeInfo.newRefFunc_();

    gpg::RType* overlayType = sType;
    if (overlayType == nullptr) {
      overlayType = gpg::LookupRType(typeid(RDebugOverlay));
      sType = overlayType;
    }

    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, overlayType);
    if (upcast.mObj == nullptr) {
      gpg::HandleAssertFailure("result", 540, "c:\\work\\rts\\main\\code\\src\\libs\\gpgcore/reflection/reflection.h");
      return nullptr;
    }

    return static_cast<RDebugOverlay*>(upcast.mObj);
  }
} // namespace moho
