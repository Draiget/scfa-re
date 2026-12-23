// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/render/HitMarks.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <string>
#include <string_view>

#include "scfa/core/utils/Logging.h"
#include "scfa/gal/Device.hpp"
#include "scfa/gal/GpuDriven.h"
#include "moho/console/CConCommand.h"
#include "moho/math/VMatrix4.h"
#include "moho/mesh/Mesh.h"
#include "moho/render/BoundDepthSupport.h"
#include "moho/render/CDecalTypes.h"
#include "moho/render/GroundHeights.h"
#include "moho/render/GroundPatchShader.h"
#include "moho/render/HitMarksShader.h"
#include "moho/render/WRenViewport.h"
#include "moho/render/Weather.h"
#include "moho/render/camera/GeomCamera3.h"
#include "moho/sim/CWldMap.h"
#include "moho/sim/CWldSession.h"
#include "moho/sim/STIMap.h"

namespace moho
{
  int ren_HitMarks = 0;

  namespace
  {
    int ren_HitMarksSeconds = 300;

    TConVar<int> gTConVar_ren_HitMarks(
      "ren_HitMarks",
      "Craters and burnt ground stay where weapons hit (1); 0 off, the default. Direct3D 12 and Vulkan",
      &ren_HitMarks
    );
    TConVar<int> gTConVar_ren_HitMarksSeconds(
      "ren_HitMarksSeconds",
      "ren_HitMarks: how long a mark stays after the last hit there, in seconds of game time (300 the default)",
      &ren_HitMarksSeconds
    );

    constexpr std::size_t kMostMarks = 3000U;
    constexpr std::array<std::uint32_t, 3> kCells = {6U, 12U, 20U}; // a grid's cells of one unit or more along a side
    constexpr float kReach = 2.4f;                                  // the shader's MARK_REACH
    constexpr float kSmallestPixels = 1.5f;                         // of a crater's radius on screen
    constexpr float kFadeTicks = 300.0f;
    constexpr std::size_t kMostSeen = 8192U;
    constexpr std::int32_t kSeenTicks = 6000; // how long a scorch with no end of its own may be sent again

    struct MarkInstance
    {
      float at[2];
      float radius;
      float pit;
      float burn;
      float strength;
      float seed;
      float share;
    };

    struct HitMarksConstants
    {
      VMatrix4 viewProjection;
      float viewRect[4];
      float eye[4];
      float field[4];
      float sun[4];
      float grid[4];
    };
    static_assert(sizeof(HitMarksConstants) == 144, "HitMarksConstants matches the shader's cbuffer");

    /** How much of the ground two circles cover in common, 0 (apart) to 1 (one middle). */
    [[nodiscard]] float Overlap(
      const float (&a)[2],
      const float aReach,
      const float (&b)[2],
      const float bReach
    )
    {
      const float dx = a[0] - b[0];
      const float dz = a[1] - b[1];
      const float apart = dx * dx + dz * dz;
      const float both = aReach + bReach;
      return apart < both * both ? 1.0f - std::sqrt(apart) / both : 0.0f;
    }

    /** A destroyed unit's scorch stays over 200 seconds; a hit's at most 8 seconds and 17 more for each unit across. */
    [[nodiscard]] bool IsDeath(
      const SDecalInfo& decal,
      const float across,
      const std::int32_t tick
    )
    {
      if (decal.mStartTick == 0U) {
        return decal.mIsSplat == 0U; // a game on our server sends no end: hits lay splats, larger units decals
      }
      const auto ticks = static_cast<float>(static_cast<std::int32_t>(decal.mStartTick) - tick);
      return ticks > 100.0f + 170.0f * across;
    }

    [[nodiscard]] bool IsScorch(
      const SDecalInfo& decal
    )
    {
      const std::string_view texture(decal.mTexName1.c_str(), decal.mTexName1.size());
      const std::string_view type(decal.mType.c_str(), decal.mType.size());
      return texture.find("scorch") != std::string_view::npos && (decal.mIsSplat != 0U || type == "Albedo");
    }
  } // namespace

  HitMarks& HitMarks::Get()
  {
    static HitMarks sMarks;
    return sMarks;
  }

  bool HitMarks::IsActive()
  {
    if (ren_HitMarks <= 0) {
      return false;
    }
    scfa::gal::Device* const device = scfa::gal::Device::GetInstance();
    if (device == nullptr) {
      return false;
    }
    if (device != mDevice) {
      mDevice = device;
      mMarks.reset();
      mProgram.reset();
      constexpr std::uint32_t kNeeded = scfa::gal::kGpuFeatureVertexPulling | scfa::gal::kGpuFeatureCompute;
      if (BackendReadsBoundDepth(*device) && (device->GetGpuDrivenFeatures() & kNeeded) == kNeeded) {
        const std::string source = std::string(kGroundPatchShaderSource) + kHitMarksShaderSource;
        scfa::gal::GpuProgramDesc draw{};
        draw.source = source.c_str();
        draw.sourceBytes = source.size();
        draw.colorWriteMask = 0x07U; // alpha is the glow amount and the water mask
        draw.depthTest = true;
        draw.depthFunc = scfa::gal::GpuCompare::LessEqual;
        draw.name = "HitMarks";
        draw.vertexEntry = "MarkVS";
        draw.pixelEntry = "MarkPS";
        draw.blend = scfa::gal::GpuBlend::MultiplyDouble;
        mProgram = device->CreateGpuProgram(draw);
      }
      mSupported = mProgram != nullptr;
      scfa::Logf("Hit marks: %s on this renderer", mSupported ? "drawn" : "not");
    }
    return mSupported;
  }

  void HitMarks::Tidy()
  {
    const CWldSession* const session = WLD_GetActiveSession();
    if (session != mSession) {
      mSession = session;
      mRecords.clear();
      mSeen.clear();
      mTidiedAt = -1;
    }
    if (session == nullptr || session->mGameTick == mTidiedAt) {
      return;
    }
    const std::int32_t tick = session->mGameTick;
    if (tick < mTidiedAt) {
      mSeen.clear(); // a rewound replay sends what it lays again
    }
    mTidiedAt = tick;
    if (mSeen.size() > kMostSeen) {
      std::erase_if(mSeen, [tick](const auto& seen) {
        return tick >= seen.second;
      });
    }
    for (std::size_t i = 0U; i < mRecords.size();) {
      if (tick >= mRecords[i].goneAt || tick + 20 < mRecords[i].madeAt) {
        Remove(i);
      } else {
        ++i;
      }
    }
  }

  void HitMarks::Crowd(
    const std::size_t index,
    const float sign
  )
  {
    Record& mark = mRecords[index];
    const float reach = mark.radius * (0.5f + 1.35f * mark.burn);
    float crowd = 0.0f;
    for (std::size_t i = 0U; i < mRecords.size(); ++i) {
      if (i == index) {
        continue;
      }
      Record& other = mRecords[i];
      const float common = Overlap(mark.at, reach, other.at, other.radius * (0.5f + 1.35f * other.burn));
      if (common > 0.0f) {
        other.crowd = std::max(other.crowd + sign * common * std::min(0.35f + 1.1f * mark.burn, 1.0f), 0.0f);
        crowd += common * std::min(0.35f + 1.1f * other.burn, 1.0f);
      }
    }
    mark.crowd = crowd;
  }

  void HitMarks::Remove(
    const std::size_t index
  )
  {
    Crowd(index, -1.0f);
    mRecords.erase(mRecords.begin() + static_cast<std::ptrdiff_t>(index));
  }

  void HitMarks::Add(
    const SDecalInfo& decal
  )
  {
    if (ren_HitMarks <= 0 || !IsScorch(decal)) {
      return; // tread marks, building pads and the like
    }
    Tidy();
    const auto* const session = static_cast<const CWldSession*>(mSession);
    const float across = std::max(decal.mSize.x, decal.mSize.z);
    if (session == nullptr || !std::isfinite(across) || across < 0.3f) {
      return;
    }
    const std::int32_t tick = session->mGameTick;
    // a scorch is sent again when a replay's viewer looks through another army; its number is soon another's
    const std::uint64_t place = (static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(decal.mPos.x)) << 32U) |
      std::bit_cast<std::uint32_t>(decal.mPos.z);
    const std::int32_t until = decal.mStartTick != 0U ? static_cast<std::int32_t>(decal.mStartTick) : tick + kSeenTicks;
    if (const auto [seen, isNew] = mSeen.try_emplace(place, until); !isNew) {
      const bool again = tick < seen->second;
      seen->second = until;
      if (again) {
        return;
      }
    }
    const bool death = IsDeath(decal, across, tick);
    const std::int32_t stays = std::clamp(ren_HitMarksSeconds, 10, 7200) * 10;
    Record made{};
    made.at[0] = decal.mPos.x;
    made.at[1] = decal.mPos.z;
    // a splat's texture fades towards its sides; a destroyed unit burns the ground more than it digs
    made.radius = std::clamp(across * (death ? 0.38f : 0.42f), 0.2f, 12.0f);
    made.pit = death ? 0.2f : 1.0f;
    made.burn = death ? 0.8f : 0.2f;
    made.madeAt = tick;
    made.freshAt = tick;
    made.goneAt = tick + stays;
    for (std::size_t i = 0U; i < mRecords.size(); ++i) {
      Record& record = mRecords[i];
      const float dx = record.at[0] - made.at[0];
      const float dz = record.at[1] - made.at[1];
      if (dx * dx + dz * dz < 0.36f * record.radius * record.radius && made.radius < 1.5f * record.radius) {
        // a hit on a mark burns it more and keeps it, so a shelled spot doesn't pile up marks
        Crowd(i, -1.0f);
        record.burn = std::min(record.burn + 0.12f + 0.5f * made.burn * made.radius / record.radius, 1.0f);
        record.pit = std::max(record.pit, made.pit);
        record.freshAt = tick;
        record.goneAt = tick + stays;
        Crowd(i, 1.0f);
        return;
      }
    }
    if (mRecords.size() >= kMostMarks) {
      const auto oldest = std::min_element(mRecords.begin(), mRecords.end(), [](const Record& a, const Record& b) {
        return a.freshAt < b.freshAt;
      });
      Remove(static_cast<std::size_t>(oldest - mRecords.begin()));
    }
    mRecords.push_back(made);
    Crowd(mRecords.size() - 1U, 1.0f);
    mRecords.back().share = 1.0f / (1.0f + mRecords.back().crowd);
  }

  void HitMarks::Render(
    const GeomCamera3& camera,
    const STIMap& map,
    scfa::gal::GpuBuffer* const sunOnGround,
    const int x,
    const int y,
    const int width,
    const int height
  )
  {
    Tidy();
    const auto* const session = static_cast<const CWldSession*>(mSession);
    IWldTerrainRes* const terrain = REN_GetTerrainRes();
    if (
      mRecords.empty() || session == nullptr || width < 8 || height < 8 || terrain == nullptr ||
      map.mHeightField == nullptr
    ) {
      return;
    }
    CHeightField& field = *map.mHeightField;
    GroundHeights& heights = GroundHeights::Get();
    if (!heights.Upload(*mDevice, field)) {
      return;
    }
    const auto& eye = camera.inverseView.r[3];
    const float pixelsPerUnit = camera.projection.r[1].y * static_cast<float>(height) * 0.5f;
    const float tick = static_cast<float>(session->mGameTick) + MeshInstance::sCurrentInterpolant;
    const float snow = Weather::Get().SnowCover();

    // stretches of one buffer, one for each size of grid
    static std::array<std::vector<MarkInstance>, kCells.size()> sMarks;
    for (std::vector<MarkInstance>& marks : sMarks) {
      marks.clear();
    }
    // a hit nearby changes a mark's share of the soot over a second, not at once
    const float settle = std::clamp(tick - mSettledAt, 0.0f, 10.0f) * 0.1f;
    mSettledAt = tick;
    for (Record& record : mRecords) {
      const float share = 1.0f / (1.0f + record.crowd);
      record.share += std::clamp(share - record.share, -settle, settle);
      const float ground = field.GetElevation(record.at[0], record.at[1]);
      if (ground < map.GetWaterElevationAt(record.at[0], record.at[1])) {
        continue;
      }
      const float away = std::hypot(record.at[0] - eye.x, ground - eye.y, record.at[1] - eye.z);
      const float pixels = record.radius * pixelsPerUnit / std::max(away, 0.001f);
      if (pixels < kSmallestPixels) {
        continue;
      }
      moho::math::Sphere3f around{};
      around.Center = {record.at[0], ground, record.at[1]};
      around.Radius = record.radius * kReach + 1.0f;
      if (!camera.solid2.Intersects(around)) {
        continue;
      }
      const float age = std::max(tick - static_cast<float>(record.madeAt), 0.0f);
      const float calm = std::max(tick - static_cast<float>(record.freshAt), 0.0f);
      const float left = std::max(static_cast<float>(record.goneAt) - tick, 0.0f);
      MarkInstance mark{};
      mark.at[0] = record.at[0];
      mark.at[1] = record.at[1];
      mark.radius = record.radius;
      mark.pit = record.pit;
      mark.burn = record.burn;
      // in under the blast, out over the last half minute, under snow that fell since, and thin before it is too small
      mark.strength = std::min(age / 3.0f, 1.0f) * std::min(left / kFadeTicks, 1.0f) *
        std::clamp(pixels / kSmallestPixels - 1.0f, 0.0f, 1.0f) *
        (1.0f - 0.85f * snow * std::clamp((calm - 300.0f) / 600.0f, 0.0f, 1.0f));
      mark.seed = std::fmod(std::fabs(record.at[0] * 0.7548f + record.at[1] * 0.5698f), 1.0f);
      mark.share = record.share;
      const float across = 2.0f * kReach * record.radius + 1.0f;
      std::size_t grid = 0U;
      while (grid + 1U < kCells.size() && across > static_cast<float>(kCells[grid])) {
        ++grid;
      }
      sMarks[grid].push_back(mark);
    }
    static std::vector<MarkInstance> sAll;
    sAll.clear();
    for (const std::vector<MarkInstance>& marks : sMarks) {
      sAll.insert(sAll.end(), marks.begin(), marks.end());
    }
    if (sAll.empty()) {
      return;
    }
    if (mMarks == nullptr) {
      scfa::gal::GpuBufferDesc desc{};
      desc.name = "GroundHitMarks";
      desc.stride = sizeof(MarkInstance);
      desc.capacity = static_cast<std::uint32_t>(kMostMarks);
      mMarks = mDevice->CreateGpuBuffer(desc);
      if (mMarks == nullptr) {
        return;
      }
    }
    mDevice->UpdateGpuBuffer(*mMarks, 0U, static_cast<std::uint32_t>(sAll.size()), sAll.data());

    HitMarksConstants constants{};
    constants.viewProjection = camera.viewProjection;
    constants.viewRect[0] = static_cast<float>(x);
    constants.viewRect[1] = static_cast<float>(y);
    constants.viewRect[2] = static_cast<float>(width);
    constants.viewRect[3] = static_cast<float>(height);
    constants.eye[0] = eye.x;
    constants.eye[1] = eye.y;
    constants.eye[2] = eye.z;
    constants.eye[3] = pixelsPerUnit;
    constants.field[0] = static_cast<float>(heights.Across());
    constants.field[1] = static_cast<float>(heights.Down());
    constants.field[2] = static_cast<float>(heights.Stride());
    moho::math::Vector3f sun = terrain->GetSunDirection();
    sun.Normalize();
    constants.sun[0] = sun.X();
    constants.sun[1] = sun.Y();
    constants.sun[2] = sun.Z();
    constants.sun[3] = sunOnGround != nullptr ? 1.0f : 0.0f;

    constants.grid[1] = Weather::Get().SnowHeight();

    scfa::gal::GpuDrawCall draw{};
    draw.bindings.constants = &constants;
    draw.bindings.constantBytes = sizeof(constants);
    draw.bindings.readBuffers[1] = heights.Buffer();
    draw.bindings.readBuffers[2] = mMarks.get();
    draw.bindings.readBuffers[3] = sunOnGround != nullptr ? sunOnGround : heights.Buffer();
    draw.program = mProgram.get();
    std::uint32_t first = 0U;
    for (std::size_t grid = 0U; grid < kCells.size(); ++grid) {
      const auto count = static_cast<std::uint32_t>(sMarks[grid].size());
      if (count == 0U) {
        continue;
      }
      constants.field[3] = static_cast<float>(first);
      constants.grid[0] = static_cast<float>(kCells[grid]);
      draw.vertexCountPerInstance = kCells[grid] * kCells[grid] * 6U;
      draw.instanceCount = count;
      mDevice->DrawGpuProgram(draw);
      first += count;
    }
  }
} // namespace moho
