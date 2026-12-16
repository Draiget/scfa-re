// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/containers/Rect2.h"
#include "moho/render/camera/GeomCamera3.h"
#include "moho/math/Quaternion.h"

namespace moho
{
  class ID3DTextureSheet;
  class MeshInstance;

  class MeshThumbnail
  {
  public:
    /**
     * Initializes one empty thumbnail request with default camera state, identity-forward orientation lane, magenta
     * tint sentinel, and normalized output rectangle `[0,0,1,1]`.
     */
    MeshThumbnail();

    /**
     * Deep-copies the embedded camera payload and value-copy lanes, then
     * bumps shared ownership on the output-sheet smart pointer lane.
     */
    MeshThumbnail(const MeshThumbnail& rhs);

    /**
     * Member-wise copy assignment, the implicit operator's shape: `requestId`, `camera` through
     * `GeomCamera3::operator=`, `meshInstance`, `orientation`, `color`, `outputRect`.
     */
    MeshThumbnail& operator=(const MeshThumbnail& rhs);

    /**
     * Initializes one thumbnail request payload with camera/mesh/output metadata.
     */
    MeshThumbnail(
      const GeomCamera3& camera,
      std::uint32_t requestId,
      MeshInstance* meshInstance,
      const moho::math::Quaternionf& orientation,
      std::uint32_t color,
      const scfa::Rect2f& outputRect,
      const std::shared_ptr<ID3DTextureSheet>& outputSheet
    );

    /**
     * Releases output-sheet ownership and destroys embedded camera payload.
     */
    virtual ~MeshThumbnail();

  public:
    // +0x04 is the vfptr's padding and +0x0C the camera's: the class is
    // 8-aligned through `camera`, and the constructor and copy skip both.
    std::uint32_t requestId;                         // +0x08
    GeomCamera3 camera;                              // +0x10
    MeshInstance* meshInstance;                      // +0x2D8
    moho::math::Quaternionf orientation;             // +0x2DC
    std::uint32_t color;                             // +0x2EC
    scfa::Rect2f outputRect;                         // +0x2F0
    std::shared_ptr<ID3DTextureSheet> outputSheet;   // +0x300
  };

  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnail, requestId) == 0x08, "MeshThumbnail::requestId offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnail, camera) == 0x10, "MeshThumbnail::camera offset must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshThumbnail, meshInstance) == 0x2D8,
    "MeshThumbnail::meshInstance offset must be 0x2D8"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnail, orientation) == 0x2DC, "MeshThumbnail::orientation offset must be 0x2DC");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnail, color) == 0x2EC, "MeshThumbnail::color offset must be 0x2EC");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnail, outputRect) == 0x2F0, "MeshThumbnail::outputRect offset must be 0x2F0");
  SCFA_LAYOUT_ASSERT(offsetof(MeshThumbnail, outputSheet) == 0x300, "MeshThumbnail::outputSheet offset must be 0x300");
  SCFA_LAYOUT_ASSERT(sizeof(MeshThumbnail) == 0x308, "MeshThumbnail size must be 0x308");
} // namespace moho
