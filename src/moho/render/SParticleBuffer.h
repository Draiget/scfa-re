// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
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
    static_assert(sizeof(Instanced) == 0x5C, "ParticleBuffer::Instanced size must be 0x5C");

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
     * Ensures particle GPU resources exist, then returns the memory of `count` instances from the start: a new fill.
     */
    [[nodiscard]] Instanced* Lock(int count);

    /**
     * Ensures particle GPU resources exist, then returns the memory of one instance subrange, or nullptr outside it.
     */
    [[nodiscard]] Instanced* Lock(int start, int count);

    /**
     * Ends a `Lock`. The instances reach the card when a draw needs them there.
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

    /**
     * Added in our engine implementation: the instances as written, `Size()` of them, or nullptr before the first lock.
     */
    [[nodiscard]] const Instanced* Instances() const noexcept
    {
      return mInstances.get();
    }

  public:
    int mMaxParticles;
    bool mInitialized;
    std::shared_ptr<scfa::gal::VertexFormat> mVertexFormat;
    std::shared_ptr<scfa::gal::VertexBuffer> mQuadVertexBuffer;
    std::shared_ptr<scfa::gal::VertexBuffer> mInstanceVertexBuffer;
    std::shared_ptr<scfa::gal::IndexBuffer> mQuadIndexBuffer;

  private:
    /**
     * Added in our engine implementation: makes the card's instance buffer hold the first `end` instances.
     */
    [[nodiscard]] bool SendToCard(int end);

    // Added in our engine implementation: every lock writes here, once per particle. The card's own buffer takes the
    // instances only for a draw of this buffer alone; a gathered draw copies them from here.
    std::unique_ptr<Instanced[]> mInstances;
    int mOnCard = 0; // how many leading instances the card's buffer holds

    /**
     * Lazily creates particle vertex/index GPU resources and seeds static quad data.
     */
    [[nodiscard]] bool Initialize();
  };
} // namespace moho
