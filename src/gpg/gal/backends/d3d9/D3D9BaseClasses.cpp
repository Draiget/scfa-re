// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// The abstract base classes' out-of-line members. Nothing here uses Direct3D 9, so the Vulkan
// backend links this file too (the Linux client, issue #255).
#include "gpg/gal/CubeRenderTarget.hpp"
#include "gpg/gal/EffectTechnique.hpp"
#include "gpg/gal/IndexBuffer.hpp"
#include "gpg/gal/PipelineState.hpp"
#include "gpg/gal/RenderTarget.hpp"

namespace gpg::gal
{

  /**
   * Installs the abstract technique vtable.
   */
  EffectTechnique::EffectTechnique() = default;

  /**
   * Reinstalls the abstract technique vtable. Both backend destructors inline
   * it.
   */
  EffectTechnique::~EffectTechnique() = default;

  /**
   * Installs the abstract index-buffer vtable.
   */
  IndexBuffer::IndexBuffer() = default;

  /**
   * Reinstalls the abstract index-buffer vtable. Both backend destructors
   * inline it.
   */
  IndexBuffer::~IndexBuffer() = default;

  /**
   * Installs the abstract render-target vtable.
   */
  RenderTarget::RenderTarget() = default;

  /**
   * Reinstalls the abstract render-target vtable. Both derived destructors
   * inline it.
   */
  RenderTarget::~RenderTarget() = default;

  /**
   * Installs the abstract cube-render-target vtable.
   */
  CubeRenderTarget::CubeRenderTarget() = default;

  /**
   * Reinstalls the abstract cube-render-target vtable. The derived destructors
   * inline it.
   */
  CubeRenderTarget::~CubeRenderTarget() = default;

  /**
   * Installs the abstract pipeline-state vtable and returns `this`. Both
   * backend constructors inline it.
   */
  PipelineState::PipelineState() = default;

  /**
   * Reinstalls the abstract pipeline-state vtable (no `this` in eax, so this is the destructor, not the constructor it
   * used to be annotated as). Called from both backends' pipeline-state constructor unwind paths and destructors.
   */
  PipelineState::~PipelineState() = default;
  namespace
  {
  } // namespace

} // namespace gpg::gal
