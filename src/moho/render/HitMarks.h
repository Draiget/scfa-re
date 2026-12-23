// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

namespace scfa::gal
{
  class Device;
  class GpuBuffer;
  class GpuProgram;
} // namespace scfa::gal

namespace moho
{
  struct GeomCamera3;
  struct SDecalInfo;
  class STIMap;

  extern int ren_HitMarks;

  /**
   * Added in our engine implementation (`ren_HitMarks`): craters and burnt ground where weapons hit, kept for minutes.
   * The game lays a scorch splat at each hit that fades within seconds; each one the player gets to see leaves a mark
   * here. Client only: nothing of it is in the sim. Direct3D 12 and Vulkan.
   */
  class HitMarks
  {
  public:
    [[nodiscard]] static HitMarks& Get();

    [[nodiscard]] bool IsActive();

    /** A splat or decal came from the sim (CDecalManager::AddDecals); what is no scorch mark is left out. */
    void Add(const SDecalInfo& decal);

    /** Draws into the bound colour and depth targets, on the lit ground and before the grass. */
    void Render(
      const GeomCamera3& camera,
      const STIMap& map,
      scfa::gal::GpuBuffer* sunOnGround,
      int x,
      int y,
      int width,
      int height
    );

  private:
    struct Record
    {
      float at[2];
      float radius;
      float pit;
      float burn;
      std::int32_t madeAt;  // game ticks
      std::int32_t freshAt; // of the last hit
      std::int32_t goneAt;
      float crowd = 0.0f; // how much soot of other marks lies on the same ground
      float share = 1.0f; // of the soot there that is this mark's, on its way to 1 / (1 + crowd)
    };

    /** Drops the marks whose time is over, those of another game, and those a rewound replay hasn't made yet. */
    void Tidy();

    /** Counts the mark into (`sign` 1) or out of (-1) the crowd of those its soot overlaps, and its own crowd anew. */
    void Crowd(std::size_t index, float sign);

    void Remove(std::size_t index);

    scfa::gal::Device* mDevice = nullptr;
    bool mSupported = false;
    std::shared_ptr<scfa::gal::GpuProgram> mProgram;
    std::shared_ptr<scfa::gal::GpuBuffer> mMarks;
    std::vector<Record> mRecords;
    std::unordered_map<std::uint64_t, std::int32_t> mSeen; // where a scorch was laid, until the tick it is gone
    std::int32_t mTidiedAt = -1;
    const void* mSession = nullptr;
    float mSettledAt = 0.0f; // game ticks
  };
} // namespace moho
