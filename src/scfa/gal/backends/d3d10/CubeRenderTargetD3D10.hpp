// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/gal/CubeRenderTarget.hpp"
#include "scfa/gal/CubeRenderTargetContext.hpp"

namespace scfa
{
  namespace gal
  {
    class CubeRenderTargetD3D10 : public CubeRenderTarget
    {
    public:
      /**
       * Default-initializes one D3D10 cube-render-target wrapper and default-constructs the embedded cube-render-target
       * context lane (dimension and format both zeroed).
       */
      CubeRenderTargetD3D10();

      /**
       * Initializes one cube-render-target wrapper and default-constructs the
       * embedded context lane.
       */
      explicit CubeRenderTargetD3D10(const CubeRenderTargetContext* context);
      /**
       * Owns the deleting-destructor path for the wrapper and delegates body cleanup.
       */
      ~CubeRenderTargetD3D10() override;

      /**
       * Returns the embedded cube-render-target context lane at `this+0x04`.
       */
      CubeRenderTargetContext* GetContext() override;

    public:
      CubeRenderTargetContext context_{}; // +0x04
    };

    SCFA_LAYOUT_ASSERT(
      offsetof(CubeRenderTargetD3D10, context_) == 0x04,
      "CubeRenderTargetD3D10::context_ offset must be 0x04"
    );
    SCFA_LAYOUT_ASSERT(sizeof(CubeRenderTargetD3D10) == 0x10, "CubeRenderTargetD3D10 size must be 0x10");
  } // namespace gal
} // namespace scfa
