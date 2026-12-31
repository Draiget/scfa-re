// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "moho/terrain/water/ShipWaterline.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <vector>

namespace moho::water
{
  /**
   * Tip and heading in world space. Widths are half widths measured at the waterline.
   */
  struct WetBow
  {
    float x, z, hx, hz;
    float length, fore, shoulder, beam;
    float run, slip, yaw, level;
    float mid, aft, end, contact;
    float nose = 0, gap = 0, gapFore = 0, gapShoulder = 0;
    RimProfile rim{};
    float distance = 0.f;
    /**
     * CPU only. A negative sample means no ripple was shed this frame.
     */
    BowSection mount{};
    float advance = 0.f, release = 0.f;
    float sample = -1.f;
    float visibility = 0.f;
  };

  /**
   * Sub-grid waves exist in a close view only. They consume neither displacement
   * sources nor sea simulation cells. Outside this window the regular wakes continue.
   */
  struct WaterlineGrid
  {
    static constexpr unsigned kCapacity = 255;
    static constexpr unsigned kAcross = 24;
    static constexpr float kSpan = 3.75f;
    static constexpr unsigned kVectors = 3;
    static constexpr unsigned kLists = 4;
    static constexpr unsigned kBuckets = kLists * kAcross * kAcross;
    static_assert(kCapacity < 256);
    /**
     * When all four quarter tiles fit, the shader reads just one triplet.
     * A crowded quarter keeps the full cell, with all twelve entries.
     * Store the fourth quarter as -(packed+1). This includes an
     * empty quarter and does not consume any of the 24 exact bits.
     */
    static float QuarterTag(
      float packed
    )
    {
      return -1.f - packed;
    }
    std::array<float, kBuckets> cells{};
    std::array<float, kBuckets> quarters{};
    std::array<float, kCapacity * kVectors * 4> rows{};
    unsigned used = 0;
    unsigned overflow = 0;
    float left = 0.f;
    float top = 0.f;

    /**
     * Three nonzero eight-bit indices per scalar are exact even on an API
     * that transports constants as floats. No sentinel slot in the row array.
     */
    static bool Append(
      float& bucket,
      unsigned index
    )
    {
      if (bucket >= 65536.f)
        return false;
      bucket = bucket * 256.f + static_cast<float>(index + 1);
      return true;
    }

    bool Index(
      const WetBow& b,
      unsigned index,
      float beam
    )
    {
      const float cx = b.x - 0.5f * b.length * b.hx;
      const float cz = b.z - 0.5f * b.length * b.hz;
      const float dx = std::fabs(b.hx), dz = std::fabs(b.hz);
      const float along = 0.5f * b.length + 1.5f;
      const float across = beam + 1.43f + 0.12f * b.length;
      const float rx = dx * along + dz * across, rz = dz * along + dx * across;
      const auto cell = [](float p) {
        return static_cast<unsigned>(std::clamp(p / kSpan, 0.f, static_cast<float>(kAcross - 1)));
      };
      bool inserted = false;
      const float halfCell = 0.5f * kSpan * (dx + dz);
      for (unsigned iz = cell(cz - top - rz); iz <= cell(cz - top + rz); ++iz) {
        const float z = top + (iz + 0.5f) * kSpan - cz;
        for (unsigned ix = cell(cx - left - rx); ix <= cell(cx - left + rx); ++ix) {
          const float x = left + (ix + 0.5f) * kSpan - cx;
          // Reject tiles that only touch a corner of the axis-aligned box.
          if (std::fabs(x * b.hx + z * b.hz) > along + halfCell || std::fabs(z * b.hx - x * b.hz) > across + halfCell)
            continue;
          const unsigned slot = kLists * (iz * kAcross + ix);
          unsigned list = 0;
          while (list < kLists && !Append(cells[slot + list], index))
            ++list;
          if (list == kLists) {
            ++overflow;
            continue;
          }
          inserted = true;
          auto* q = quarters.data() + slot;
          if (q[0] < 0.f)
            continue;
          for (unsigned i = 0; i < 4; ++i) {
            const float u = x + ((i & 1) ? 0.25f : -0.25f) * kSpan;
            const float v = z + ((i & 2) ? 0.25f : -0.25f) * kSpan;
            if (
              std::fabs(u * b.hx + v * b.hz) > along + 0.5f * halfCell ||
              std::fabs(v * b.hx - u * b.hz) > across + 0.5f * halfCell
            )
              continue;
            if (!Append(q[i], index)) {
              q[0] = -1.f;
              break;
            }
          }
        }
      }
      return inserted;
    }

    void Add(
      const WetBow& b,
      float coverage
    )
    {
      // Three bytes per section word, and two signed 12-bit steering values.
      // All four integers are exact as floats. The grid still uses three vectors per ship.
      const float beam = std::max({b.beam, b.nose, b.mid, b.aft, b.end, 0.01f});
      if (!Index(b, used, beam))
        return;
      const auto section = [beam](float a, float b, float c) {
        const auto byte = [beam](float v) {
          return std::floor(std::clamp(v / beam, 0.f, 1.f) * 255.f + 0.5f);
        };
        return byte(a) + 256.f * byte(b) + 65536.f * byte(c);
      };
      float fore, aft, channel;
      if (b.rim[0] || b.rim[1]) {
        // Reuse the three section words. Two low 24-bit fields and a
        // tagged pair of high bytes fit exactly, including a zero pair.
        fore = static_cast<float>(b.rim[0] & 0xffffffu);
        aft = static_cast<float>(b.rim[1] & 0xffffffu);
        channel = -1.f - static_cast<float>((b.rim[0] >> 24) | ((b.rim[1] >> 24) << 8));
      } else {
        fore = section(b.fore, b.shoulder, b.nose);
        aft = section(b.mid, b.aft, b.end);
        channel = section(b.gap, b.gapFore, b.gapShoulder);
      }
      const auto steer = [](float v) {
        return std::floor(std::clamp(v * 1024.f + 2048.f, 0.f, 4095.f) + 0.5f);
      };
      const float turn = steer(b.slip) + 4096.f * steer(b.yaw);
      // The radius follows from length. Pass the distance travelled in
      // place of beam so changing speed never jumps the wave phase.
      const float width = channel < 0.f ? b.distance : beam;
      const float data[] = {
        b.x, b.z, b.hx * coverage, b.hz * coverage, b.length, fore, aft, width, b.run, turn, channel, b.level
      };
      static_assert(sizeof(data) == 4 * kVectors * sizeof(float));
      std::copy_n(data, 4 * kVectors, rows.data() + 4 * kVectors * used);
      ++used;
    }

    void Build(
      std::vector<WetBow>& boats,
      float x,
      float z
    )
    {
      // Anchor the grid to the world. A pan replaces only the edge tiles.
      left = (std::round(x / kSpan) - kAcross * 0.5f) * kSpan;
      top = (std::round(z / kSpan) - kAcross * 0.5f) * kSpan;
      const auto distance = [x, z](const WetBow& b) {
        const float dx = b.x - x - b.hx * (0.25f * b.length);
        const float dz = b.z - z - b.hz * (0.25f * b.length);
        return dx * dx + dz * dz;
      };
      const auto nearer = [&](const WetBow& a, const WetBow& b) {
        return distance(a) < distance(b);
      };
      const auto count = std::min<std::size_t>(kCapacity, boats.size());
      std::partial_sort(
        boats.begin(), boats.begin() + std::min<std::size_t>(kCapacity + 1, boats.size()), boats.end(), nearer
      );
      float limit = 41.f * 41.f;
      if (boats.size() > count)
        limit = std::min(limit, distance(boats[count]));
      for (std::size_t i = 0; i < count; ++i) {
        auto& boat = boats[i];
        const float a = std::clamp((limit - distance(boat)) / std::max(0.32f * limit, 1.f), 0.f, 1.f);
        const float cover = boat.contact * a * a * (3.f - 2.f * a);
        const auto before = used;
        if (cover > 0.002f)
          Add(boat, cover);
        boat.visibility = (used > before) ? cover : 0.f;
      }
      for (unsigned slot = 0; slot < kBuckets; slot += kLists) {
        if (cells[slot] == 0.f || quarters[slot] < 0.f)
          continue;
        std::copy_n(quarters.data() + slot, kLists, cells.data() + slot);
        cells[slot + 3] = QuarterTag(cells[slot + 3]);
      }
    }
  };
} // namespace moho::water
