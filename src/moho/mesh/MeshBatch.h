// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <array>
#include <vector>

#include <cstddef>
#include <cstdint>

#include <memory>
#include "legacy/containers/Vector.h"

namespace scfa::gal
{
  class IndexBuffer;
  class VertexBuffer;
  class VertexFormat;
} // namespace scfa::gal

namespace moho
{
  class MeshInstance;
  class MeshLOD;
  class RScmResource;

  /**
   * Base mesh batch interface/state shared by software/hardware batch implementations.
   *
   * Address evidence:
   */
  class MeshBatch
  {
  public:
    /**
     * Initializes base batch state, counters, remap storage and resource handles.
     */
    MeshBatch();

    /**
     * Releases batch handles/remap buffers and base resource ownership.
     */
    virtual ~MeshBatch();

    /**
     * Seeds per-batch metadata from mesh/resource input and prepares remap state.
     */
    virtual void Initialize(
      const MeshLOD* lod,
      bool remapToReferenceResource,
      std::shared_ptr<RScmResource> referenceResource,
      std::shared_ptr<RScmResource> currentResource
    );

    [[nodiscard]] virtual std::int32_t GetBoneCount() const;

    [[nodiscard]] virtual std::int32_t GetAttachCount() const;

    /**
     * Dispatches instance rendering in derived-defined batch slices. `reflectedOnly` is the reflection pass: when set,
     * `FillBatch` packs only instances whose `MeshInstance::isReflected` flag is still on.
     */
    virtual void Render(const fa::vector<MeshInstance*>& meshInstances, bool reflectedOnly);

  protected:
    // Slots 5-9 in MeshBatch vtable (implemented by concrete batchers).
    virtual void PrepareBatch(std::int32_t instanceCount) = 0;
    virtual void BindBuffers() = 0;
    virtual void EndBatch() = 0;
    virtual void DrawBatch(std::int32_t packedCount) = 0;
    virtual std::int32_t FillBatch(MeshInstance**& current, MeshInstance** end, bool reflectedOnly) = 0;

  public:
    std::uint8_t mUseBoneRemap; // +0x04
    std::uint8_t pad_05_07[0x03]{};
    std::shared_ptr<RScmResource> mCurrentResource;   // +0x08
    std::int32_t mVertexCount;                        // +0x10
    std::int32_t mIndexCount;                         // +0x14
    std::int32_t mTriangleCount;                      // +0x18
    std::int32_t mBoneCount;                          // +0x1C
    std::int32_t mAttachCount;                        // +0x20
    std::int32_t mMaxInstancesPerDraw;                // +0x24
    std::int32_t mActiveInstanceBudget;               // +0x28
    fa::vector<std::int32_t> mBoneRemapIndices;       // +0x2C
    std::uint8_t mUseSecondaryData;                   // +0x3C
    std::uint8_t pad_3D_3F[0x03]{};
    std::int32_t mParameterAnnotation;                       // +0x40
    std::shared_ptr<scfa::gal::VertexFormat> mVertexFormat;  // +0x44 the batch's vertex declaration
    std::shared_ptr<scfa::gal::IndexBuffer> mIndexBuffer;    // +0x4C the batch's static index buffer
  };

  SCFA_LAYOUT_ASSERT(offsetof(MeshBatch, mUseBoneRemap) == 0x04, "MeshBatch::mUseBoneRemap offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatch, mCurrentResource) == 0x08, "MeshBatch::mCurrentResource offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatch, mVertexCount) == 0x10, "MeshBatch::mVertexCount offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatch, mBoneCount) == 0x1C, "MeshBatch::mBoneCount offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatch, mAttachCount) == 0x20, "MeshBatch::mAttachCount offset must be 0x20");
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshBatch, mBoneRemapIndices) == 0x2C,
    "MeshBatch::mBoneRemapIndices offset must be 0x2C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(MeshBatch, mParameterAnnotation) == 0x40,
    "MeshBatch::mParameterAnnotation offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatch, mVertexFormat) == 0x44, "MeshBatch::mVertexFormat offset must be 0x44");
  SCFA_LAYOUT_ASSERT(offsetof(MeshBatch, mIndexBuffer) == 0x4C, "MeshBatch::mIndexBuffer offset must be 0x4C");
  SCFA_LAYOUT_ASSERT(sizeof(MeshBatch) == 0x54, "MeshBatch size must be 0x54");

  /**
   * Hardware (GPU-instanced) mesh batch backend.
   *
   * 10 slots; overrides slot 0 (dtor), slot 1 (`Initialize`), slot 5
   * (`PrepareBatch`), slot 6 (`BindBuffers`), slot 7 (`EndBatch`), slot 8
   * (`DrawBatch`) and slot 9 (`FillBatch`); inherits slots 2/3/4
   * (`GetBoneCount`/`GetAttachCount`/ `Render`) from `MeshBatch`.
   *
   * Layout (complete-object size 0x68 = base 0x54 + 0x14):
   *   - `+0x44` / `+0x4C` are the base's vertex format and static index
   *     buffer, which `Initialize` creates.
   *   - `+0x54` static (all-instances) vertex buffer.
   *   - `+0x5C` dynamic (per-instance) vertex buffer.
   *   - `+0x64` CPU scratch buffer for per-instance vertex staging.
   *
   * Field offsets/types byte-verified from the construction path and the
   * batch-draw path.
   */
  class HardwareMeshBatch : public MeshBatch
  {
  public:
    /**
     * Base `MeshBatch` construction, this class's vptr, the derived buffer handles and scratch pointer null, then
     * `Initialize` with the two by-value resources to build the GPU buffers.
     */
    HardwareMeshBatch(
      const MeshLOD* lod,
      bool remapToReferenceResource,
      std::shared_ptr<RScmResource> referenceResource,
      std::shared_ptr<RScmResource> currentResource
    );

    /**
     * Destroys one `HardwareMeshBatch`: releases this batch's own GPU resources through `ReleaseGpuResources`, then -
     * implicitly, via the per-member and base-class teardown the compiler inserts after this body.
     */
    ~HardwareMeshBatch() override;

    /**
     * Runs base `MeshBatch::Initialize` to seed counters from the mesh resource, then builds the GPU static index
     * buffer (verbatim copy of the SCM 16-bit index data), the GPU vertex declaration.
     */
    void Initialize(
      const MeshLOD* lod,
      bool remapToReferenceResource,
      std::shared_ptr<RScmResource> referenceResource,
      std::shared_ptr<RScmResource> currentResource
    ) override;

    // --- Concrete backend slot overrides (bodies out of this pass's scope) ---
    void PrepareBatch(std::int32_t instanceCount) override;
    void BindBuffers() override;
    void EndBatch() override;
    void DrawBatch(std::int32_t packedCount) override;
    /**
     * Packs one draw call's worth of per-instance vertex records out of `[current, end)`, fills the global GPU skinning
     * palettes for skinned batches.
     */
    std::int32_t FillBatch(MeshInstance**& current, MeshInstance** end, bool reflectedOnly) override;

    // --- Additions made in our engine implementation ---------------------------
    //
    // The bone palette texture: when the mesh effect is compiled with
    // FAF_BONE_TEXTURE it reads the skinning palette from a vertex texture
    // instead of the two 80-entry shader-constant arrays, which lifts the cap
    // of 80 / bones instances per skinned draw. MeshRenderer::Batch writes
    // every skinned instance's bones up front; see BonePaletteTexture in
    // HardwareMeshBatch.cpp.

    /** True when the loaded mesh effect reads its bones from the texture. */
    [[nodiscard]] static bool UsesBoneTexture();

    /** Empties the texture down to its identity block, for a new batch map. */
    static void BeginBonePalettes();

    /** Writes the bones of every posed instance of one skinned bucket. */
    void PrepareBonePalettes(const fa::vector<MeshInstance*>& instances);

    /** Sends the bones written since the last upload to the GPU. */
    static void UploadBonePalettes();

    /**
     * Releases the default-pool resources all hardware batches share - the bone palette texture and the per-instance
     * ring buffer - ahead of a device reset or shutdown. Both are rebuilt on first use.
     */
    static void ReleaseSharedBuffers();

  private:
    /**
     * Added in our engine implementation. How many instances one draw may carry: the budget `Initialize` derived, or,
     * for a skinned batch reading the bone palette texture, the device's primitive cap.
     */
    [[nodiscard]] std::int32_t InstanceCap(bool boneTexture) const;

    /**
     * Releases every GPU-resource handle this batch owns - the base batch's index buffer and vertex declaration
     * handles, and this batch's own static and dynamic vertex buffers.
     */
    void ReleaseGpuResources() noexcept;

  public:
    // +0x54 static (all-instances) GPU vertex buffer built in Initialize.
    std::shared_ptr<scfa::gal::VertexBuffer> mStaticVertexBuffer;
    // +0x5C dynamic (per-instance) GPU vertex buffer grown by PrepareBatch.
    // FAF: stays empty; the records go to the shared instance ring buffer.
    std::shared_ptr<scfa::gal::VertexBuffer> mDynamicVertexBuffer;
    // +0x64 CPU scratch buffer for per-instance vertex staging.
    void* mScratchVertexData = nullptr;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(HardwareMeshBatch, mStaticVertexBuffer) == 0x54,
    "HardwareMeshBatch::mStaticVertexBuffer offset must be 0x54"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(HardwareMeshBatch, mDynamicVertexBuffer) == 0x5C,
    "HardwareMeshBatch::mDynamicVertexBuffer offset must be 0x5C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(HardwareMeshBatch, mScratchVertexData) == 0x64,
    "HardwareMeshBatch::mScratchVertexData offset must be 0x64"
  );
  SCFA_LAYOUT_ASSERT(sizeof(HardwareMeshBatch) == 0x68, "HardwareMeshBatch size must be 0x68");

  class MeshInstance;
  /** ren_RayTracedShadows: `meshInstance`'s world transform per bone under `batch` (HardwareMeshBatch.cpp). */
  bool MeshInstanceRayTransforms(
    const MeshBatch& batch,
    MeshInstance& meshInstance,
    std::vector<std::array<float, 12>>& out
  );
} // namespace moho
