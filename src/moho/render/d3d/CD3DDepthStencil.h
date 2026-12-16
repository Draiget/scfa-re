// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "scfa/gal/DepthStencilTargetContext.hpp"
#include "scfa/gal/DepthStencilTarget.hpp"
#include "moho/containers/TDatList.h"
#include "moho/render/ID3DDepthStencil.h"

namespace moho
{
  class CD3DDevice;

  class CD3DDepthStencil : public ID3DDepthStencil
  {
  public:
    using SurfaceHandle = ID3DDepthStencil::SurfaceHandle;

    /**
     * Initializes intrusive-list links, clears owner lane, and seeds empty
     * depth-stencil context/surface ownership state.
     */
    CD3DDepthStencil();

    /**
     * CD3DDevice *,boost::shared_ptr<scfa::gal::DepthStencilTarget> Initializes intrusive-list links, stores owner
     * lane, and captures one incoming depth-stencil surface ownership handle.
     */
    CD3DDepthStencil(CD3DDevice* ownerDevice, SurfaceHandle surface);

    /**
     * Releases owned depth-stencil surface state, destroys embedded context
     * lanes, and unlinks this node from its intrusive ring.
     */
    ~CD3DDepthStencil() override;

    /**
     * Deletes this wrapper instance through the virtual destructor path.
     */
    void Destroy() override;

    /**
     * boost::shared_ptr<scfa::gal::DepthStencilTarget> &
     *
     * Copies retained depth-stencil surface ownership into caller storage.
     */
    SurfaceHandle& GetSurface(SurfaceHandle& outSurface) override;

  private:
    /**
     * Releases retained depth-stencil surface ownership and clears handle lanes.
     */
    void ReleaseSurfaceHandle();

  public:
    /**
     * Rebuilds depth-stencil surface ownership from retained context lanes.
     */
    bool RecreateFromContext();

    /**
     * Clears current surface ownership, updates owner/context dimensions, and
     * rebuilds one depth-stencil surface.
     */
    bool ConfigureAndRecreate(CD3DDevice* ownerDevice, int width, int height, int format);

  public:
    TDatListItem<CD3DDepthStencil, void> mLink;        // +0x04
    CD3DDevice* mOwnerDevice;                          // +0x0C
    scfa::gal::DepthStencilTargetContext mDepthContext; // +0x10
    SurfaceHandle mSurface;                            // +0x24
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CD3DDepthStencil::SurfaceHandle) == 0x08,
    "CD3DDepthStencil::SurfaceHandle size must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CD3DDepthStencil, mLink) == 0x04, "CD3DDepthStencil::mLink offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDepthStencil, mOwnerDevice) == 0x0C,
    "CD3DDepthStencil::mOwnerDevice offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DDepthStencil, mDepthContext) == 0x10,
    "CD3DDepthStencil::mDepthContext offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CD3DDepthStencil, mSurface) == 0x24, "CD3DDepthStencil::mSurface offset must be 0x24");
  SCFA_LAYOUT_ASSERT(sizeof(CD3DDepthStencil) == 0x2C, "CD3DDepthStencil size must be 0x2C");
} // namespace moho
