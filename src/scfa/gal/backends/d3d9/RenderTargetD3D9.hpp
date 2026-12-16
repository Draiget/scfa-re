// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <d3d9.h>

#include "scfa/gal/RenderTarget.hpp"
#include "scfa/gal/RenderTargetContext.hpp"

namespace scfa::gal
{
  class RenderTargetD3D9 : public RenderTarget
  {
  public:
    /**
     * Initializes one empty D3D9 render-target wrapper with default context
     * and cleared retained texture/surface lanes.
     */
    RenderTargetD3D9();

    /**
     * Initializes one render-target wrapper and binds caller context plus
     * one native texture payload.
     */
    RenderTargetD3D9(const RenderTargetContext* context, IDirect3DTexture9* renderTexture);

    /**
     * Surface-wrap overload used by `DeviceD3D9::CreateHeads`. Wraps one pre-existing `IDirect3DSurface9*` without an
     * owning render-target context, resets lane state, stores the surface as the retained render-target payload.
     */
    explicit RenderTargetD3D9(IDirect3DSurface9* backBufferSurface);

    /**
     * Releases the surface and the texture.
     */
    ~RenderTargetD3D9() override;

    /**
     * Releases the surface and the texture and empties the context.
     */
    void Reset();

    /**
     * Takes `surface` over and sizes the context from its description. The
     * surface constructor inlines it.
     */
    void SetSurface(IDirect3DSurface9* surface);

    /**
     * Returns the embedded render-target context lane at `this+0x04`.
     */
    RenderTargetContext* GetContext() override;

    /**
     * Returns the retained `IDirect3DSurface9*` lane at `this+0x14`. All five callers consume it as a surface:
     * `DeviceD3D9::StretchRect` (both operands), `CreateRenderTarget`, `Func4` (`D3DXSaveSurfaceToFile`).
     */
    IDirect3DSurface9* GetSurface();

    /**
     * Returns the texture at `this+0x18`. Its single caller is `EffectVariableD3D9::SetRenderTarget`, which hands it
     * straight to `ID3DXEffect::SetTexture` - the texture, not the surface derived from it.
     */
    IDirect3DTexture9* GetTexture();

    /**
     * Returns a GDI device context for the retained render surface - `IDirect3DSurface9::GetDC` (vtable slot 15) on the
     * `this+0x14` lane - or null when there is no surface.
     */
    HDC GetDC() override;

    /**
     * Resets prior render-target state, stores one context + texture payload,
     * then acquires and caches level-0 render surface state.
     */
    void SetRenderTexture(const RenderTargetContext* context, IDirect3DTexture9* renderTexture);

  public:
    RenderTargetContext context_{}; // +0x04
    // `SetRenderTexture` stores the caller's texture at +0x18 and writes
    // `GetSurfaceLevel(texture, 0)` into +0x14; the surface lane is then the
    // object `GetDesc` (slot 12) and `GetDC` (slot 15) are dispatched on. Keep
    // the two apart - handing D3DX the surface where a texture belongs faults
    // inside the d3d9 draw, not at bind time.
    IDirect3DSurface9* surface_ = nullptr; // +0x14
    IDirect3DTexture9* texture_ = nullptr; // +0x18
  };

  SCFA_LAYOUT_ASSERT(offsetof(RenderTargetD3D9, context_) == 0x04, "RenderTargetD3D9::context_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(RenderTargetD3D9, surface_) == 0x14, "RenderTargetD3D9::surface_ offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(RenderTargetD3D9, texture_) == 0x18, "RenderTargetD3D9::texture_ offset must be 0x18");
  SCFA_LAYOUT_ASSERT(sizeof(RenderTargetD3D9) == 0x1C, "RenderTargetD3D9 size must be 0x1C");
} // namespace scfa::gal
