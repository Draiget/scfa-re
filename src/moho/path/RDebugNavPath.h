// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/render/RDebugOverlay.h"

namespace moho
{
  class Sim;

  class RDebugNavPath : public RDebugOverlay
  {
  public:
    static gpg::RType* sType;

    /**
     * Initializes the nav-path overlay vtable lane and inherited intrusive
     * debug-overlay links.
     */
    RDebugNavPath();

    /**
     * Returns cached reflection descriptor for `RDebugNavPath`.
     */
    [[nodiscard]]
    gpg::RType* GetClass() const override;

    /**
     * Packs `{this, GetClass()}` as a reflection reference handle.
     */
    gpg::RRef GetDerivedObjectRef() override;

    ~RDebugNavPath() override;

    /**
     * Iterates all sim units and draws debug overlays for each navigator path.
     */
    void Tick(Sim* sim) override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(RDebugNavPath) == 0x0C, "RDebugNavPath size must be 0x0C");
} // namespace moho
