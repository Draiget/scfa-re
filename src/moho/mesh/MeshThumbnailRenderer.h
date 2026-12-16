// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/containers/Rect2.h"
#include "moho/mesh/MeshThumbnail.h"
#include "moho/math/Vector3.h"

namespace scfa::gal
{
  class Texture;
}

namespace moho
{
  class ID3DDepthStencil;
  class ID3DRenderTarget;
  class ID3DTextureSheet;
  class TextureD3D9;
  class MeshInstance;
  struct RMeshBlueprint;

  struct MeshThumbnailNode
  {
    MeshThumbnailNode* next; // +0x00
    MeshThumbnailNode* prev; // +0x04
    MeshThumbnail value;     // +0x08
  };

  struct MeshThumbnailQueue
  {
    void* proxy;             // +0x00
    MeshThumbnailNode* head; // +0x04
    std::uint32_t size;      // +0x08
  };

  class MeshThumbnailRenderer
  {
  public:
    /**
     * Initializes thumbnail renderer resources and both intrusive request queues.
     */
    MeshThumbnailRenderer();

    /**
     * Releases render-target state and tears down pending/completed request queues.
     */
    virtual ~MeshThumbnailRenderer();

    /**
     * Assigns one monotonic request id, snapshots request payload, and pushes it
     * onto the pending thumbnail queue.
     */
    [[nodiscard]] std::uint32_t EnqueuePreparedRequest(
      MeshInstance* meshInstance,
      const GeomCamera3& camera,
      const moho::math::Quaternionf& orientation,
      std::uint32_t color,
      const scfa::Rect2f& outputRect,
      const std::shared_ptr<ID3DTextureSheet>& outputSheet
    );

    /**
     * Builds a mesh instance from blueprint input, derives one thumbnail camera
     * transform, then forwards to prepared-request enqueue.
     */
    [[nodiscard]] std::uint32_t PushRequest(
      const RMeshBlueprint* blueprint,
      const moho::math::Quaternionf& orientation,
      std::uint32_t color,
      const moho::math::Vector3f& viewOffsetHint,
      const std::shared_ptr<ID3DTextureSheet>& outputSheet,
      const scfa::Rect2f& outputRect
    );

    /**
     * Processes all currently pending requests and moves successfully rendered
     * entries to the completed queue.
     */
    void ProcessPendingRequests();

    /** Releases render-target/depth-stencil ownership and marks targets as uninitialized. */
    void ReleaseTargets();

  private:
    /**
     * Lazily initializes thumbnail texture/render-target/depth-stencil resources.
     */
    void EnsureTargets();

    /**
     * Renders one queued thumbnail entry and writes it into the destination texture sheet.
     */
    [[nodiscard]] bool RenderThumbnail(MeshThumbnail& request);

    void ClearQueue(MeshThumbnailQueue& queue);

  public:
    std::uint8_t mRenderResourcesInitialized; // +0x04
    std::uint8_t mPad05_07[0x03]{};
    /** The read-back copy of the colour target, 512 x 512 (EnsureTargets). */
    std::shared_ptr<scfa::gal::Texture> mThumbnailTexture;  // +0x08
    std::shared_ptr<ID3DRenderTarget> mColorTarget;         // +0x10
    std::shared_ptr<ID3DDepthStencil> mDepthStencil;        // +0x18
    std::uint32_t mNextRequestId;                           // +0x20
    MeshThumbnailQueue mPendingRequests;                    // +0x24
    MeshThumbnailQueue mCompletedRequests;                  // +0x30
  };

  /**
   * Forwards one thumbnail request into the active global viewport renderer queue.
   */
  [[nodiscard]] std::uint32_t REN_RequestThumbnail(
    const RMeshBlueprint* blueprint,
    const moho::math::Quaternionf& orientation,
    std::uint32_t color,
    const moho::math::Vector3f& viewOffsetHint,
    std::shared_ptr<ID3DTextureSheet> outputSheet,
    const scfa::Rect2f& outputRect
  );

  SCFA_LAYOUT_ASSERT(
    sizeof(std::shared_ptr<scfa::gal::Texture>) == 0x08,
    "boost::shared_ptr<scfa::gal::Texture> size must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(std::shared_ptr<ID3DRenderTarget>) == 0x08,
    "boost::shared_ptr<ID3DRenderTarget> size must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    sizeof(std::shared_ptr<ID3DDepthStencil>) == 0x08,
    "boost::shared_ptr<ID3DDepthStencil> size must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnailNode, next) == 0x00, "MeshThumbnailNode::next offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnailNode, prev) == 0x04, "MeshThumbnailNode::prev offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnailNode, value) == 0x08, "MeshThumbnailNode::value offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(MeshThumbnailNode) == 0x310, "MeshThumbnailNode size must be 0x310");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnailQueue, proxy) == 0x00, "MeshThumbnailQueue::proxy offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnailQueue, head) == 0x04, "MeshThumbnailQueue::head offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnailQueue, size) == 0x08, "MeshThumbnailQueue::size offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(MeshThumbnailQueue) == 0x0C, "MeshThumbnailQueue size must be 0x0C");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnailRenderer, mRenderResourcesInitialized) == 0x04,
    "MeshThumbnailRenderer::mRenderResourcesInitialized offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnailRenderer, mThumbnailTexture) == 0x08,
    "MeshThumbnailRenderer::mThumbnailTexture offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnailRenderer, mColorTarget) == 0x10,
    "MeshThumbnailRenderer::mColorTarget offset must be 0x10"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnailRenderer, mDepthStencil) == 0x18,
    "MeshThumbnailRenderer::mDepthStencil offset must be 0x18"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnailRenderer, mNextRequestId) == 0x20,
    "MeshThumbnailRenderer::mNextRequestId offset must be 0x20"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnailRenderer, mPendingRequests) == 0x24,
    "MeshThumbnailRenderer::mPendingRequests offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnailRenderer, mCompletedRequests) == 0x30,
    "MeshThumbnailRenderer::mCompletedRequests offset must be 0x30"
  );
  SCFA_LAYOUT_ASSERT(sizeof(MeshThumbnailRenderer) == 0x3C, "MeshThumbnailRenderer size must be 0x3C");
} // namespace moho
