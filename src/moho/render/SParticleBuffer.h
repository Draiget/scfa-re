// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>

namespace scfa::gal
{
  class IndexBuffer;
  class VertexBuffer;
  class VertexFormat;
} // namespace scfa::gal

namespace moho
{
  class ParticleBuffer
  {
  public:
    struct Instanced
    {
      std::uint8_t data[0x5C];
    };
    SCFA_LAYOUT_ASSERT(sizeof(Instanced) == 0x5C, "ParticleBuffer::Instanced size must be 0x5C");

    /**
     * Initializes particle-buffer state lanes and null GPU resource handles.
     */
    ParticleBuffer();

    /**
     * Tears down particle-buffer runtime state and releases retained GPU resources.
     */
    virtual ~ParticleBuffer();

    /**
     * Releases all retained GPU handles and clears count/initialized lanes.
     */
    void Shutdown();

    /**
     * Releases all retained GPU handles and clears initialized lane only.
     */
    void Reset();

    /**
     * Returns configured maximum particle count.
     */
    [[nodiscard]] int Size() const;

    /**
     * Ensures particle GPU resources exist, then locks instance data from start.
     */
    [[nodiscard]] Instanced* Lock(int count);

    /**
     * Ensures particle GPU resources exist, then locks one instance-data subrange.
     */
    [[nodiscard]] Instanced* Lock(int start, int count);

    /**
     * Ensures particle GPU resources exist, then unlocks instance data stream.
     */
    void UnlockInstanceBuffer();

    /**
     * Binds particle instance/quad buffers and renders one instanced-pass chain.
     */
    void Render(int count, int startIndex);

    /**
     * Added in our engine implementation (`ren_ParticleBatch`): `Render`, but with the instance data read from
     * `instances` (the same layout) instead of this buffer's own.
     */
    void RenderInstances(const std::shared_ptr<scfa::gal::VertexBuffer>& instances, int count, int startIndex);

  public:
    int mMaxParticles;                                               // +0x04
    bool mInitialized;                                               // +0x08
    std::uint8_t mPadding09[3];                                      // +0x09
    std::shared_ptr<scfa::gal::VertexFormat> mVertexFormat;          // +0x0C
    std::shared_ptr<scfa::gal::VertexBuffer> mQuadVertexBuffer;      // +0x14
    std::shared_ptr<scfa::gal::VertexBuffer> mInstanceVertexBuffer;  // +0x1C
    std::shared_ptr<scfa::gal::IndexBuffer> mQuadIndexBuffer;        // +0x24

  private:
    /**
     * Lazily creates particle vertex/index GPU resources and seeds static quad data.
     */
    [[nodiscard]] bool Initialize();
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(ParticleBuffer, mMaxParticles) == 0x04,
    "ParticleBuffer::mMaxParticles offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ParticleBuffer, mInitialized) == 0x08,
    "ParticleBuffer::mInitialized offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ParticleBuffer, mVertexFormat) == 0x0C,
    "ParticleBuffer::mVertexFormat offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ParticleBuffer, mQuadVertexBuffer) == 0x14,
    "ParticleBuffer::mQuadVertexBuffer offset must be 0x14"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ParticleBuffer, mInstanceVertexBuffer) == 0x1C,
    "ParticleBuffer::mInstanceVertexBuffer offset must be 0x1C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(ParticleBuffer, mQuadIndexBuffer) == 0x24,
    "ParticleBuffer::mQuadIndexBuffer offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(sizeof(ParticleBuffer) == 0x2C, "ParticleBuffer size must be 0x2C");
} // namespace moho
