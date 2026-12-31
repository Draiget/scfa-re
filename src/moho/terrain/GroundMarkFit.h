// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <algorithm>
#include <array>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "moho/resource/SScmFile.h"

namespace moho::groundmarks
{
  enum class Kind
  {
    Track,
    Wheel,
    Foot
  };
  enum class Motion
  {
    Unknown,
    Walk,
    Roll
  };
  constexpr int kResolution = 32;
  constexpr std::size_t kContacts = 16;
  using Sole = std::array<std::bitset<kResolution>, kResolution>;

  /** Only movement textures. Weapon burns and ordinary terrain decals stay in their own passes. */
  inline bool MovementTexture(
    std::string_view path
  )
  {
    const auto slash = path.find_last_of("/\\");
    if (slash != std::string_view::npos)
      path.remove_prefix(slash + 1);
    if (path.size() > 96)
      return false;
    std::array<char, 96> buffer;
    for (std::size_t i = 0; i < path.size(); ++i)
      buffer[i] = path[i] >= 'A' && path[i] <= 'Z' ? static_cast<char>(path[i] + 'a' - 'A') : path[i];
    std::string_view name(buffer.data(), path.size());
    if (name.ends_with(".dds"))
      name.remove_suffix(4);
    if (name.ends_with("_albedo"))
      name.remove_suffix(7);
    if (name == "commanderprint" || name.ends_with("_foot") || name.ends_with("_footprint"))
      return true;
    for (std::string_view prefix : {"tank_treads", "collosus_tread_", "ythotha_tread_left_", "ythotha_tread_right_"})
      if (name.starts_with(prefix) && name.find_first_not_of("0123456789", prefix.size()) == std::string_view::npos)
        return true;
    return false;
  }

  /** A short peg can be only a few pixels across even at unit zoom.
   * Preserve the sole aspect ratio. Keep the long side within the stance
   * and leave the measured area used by Lifetime alone. */
  inline float SoleScale(
    float width,
    float length,
    float span
  )
  {
    if (!(width > 0 && length > 0 && span > 0))
      return 1.f;
    const float readable = .065f / std::min(width, length);
    const float room = .16f * span / std::max(width, length);
    return std::clamp(std::min(readable, room), 1.f, 7.f);
  }

  /** Thin tyre grooves disappear against textured ground. Only widen the
   * displayed strip. Sampling and lifetime still use the contact patch. */
  inline float LaneWidth(
    float width,
    float span
  )
  {
    if (!(width > 0 && span > 0))
      return width;
    return std::clamp(std::min(.125f, .18f * span), width, width * 4.f);
  }

  inline float ViewRange(
    float reach
  )
  {
    return std::min(200.f, 52.f + 60.f * reach);
  }

  inline float StrikeTolerance(
    float size
  )
  {
    // Small beetles barely lift their feet. A larger clearance threshold
    // misses a complete stride even when both extrema are sampled.
    return std::clamp(.09f * size - .04f, .014f, .075f);
  }

  struct Contact
  {
    Kind kind;
    int bone;
    float x, y, z, width, length, area;
    Sole sole{};
  };

  struct Layout
  {
    std::vector<Contact> contacts;
    float span = 0;
    float area = 0;
  };

  /** World units in, game ticks out. A wider stance alone does not make a heavier print. */
  inline int Lifetime(
    float span,
    float area
  )
  {
    return static_cast<int>(std::clamp(40.f + 32.f * span + 42.f * std::sqrt(area), 40.f, 600.f));
  }

  inline float Opacity(
    int age,
    int life
  )
  {
    return std::clamp(4.f * (life - age) / life, 0.f, 1.f);
  }

  inline bool Continuous(
    int elapsed,
    float distance,
    float speed
  )
  {
    return elapsed == 1 && distance <= .18f + .22f * speed;
  }

  struct Step
  {
    bool raised = false;
    bool Touch(
      float clearance,
      float tolerance
    )
    {
      if (clearance > 1.5f * tolerance)
        raised = true;
      if (!raised || clearance > tolerance)
        return false;
      raised = false;
      return true;
    }
  };

  namespace detail
  {
    struct Bounds
    {
      float left = std::numeric_limits<float>::max(), right = -left, back = left, front = -left, bottom = left;
      void Include(
        float x,
        float y,
        float z
      )
      {
        left = std::min(left, x);
        right = std::max(right, x);
        back = std::min(back, z);
        front = std::max(front, z);
        bottom = std::min(bottom, y);
      }
      float Width() const
      {
        return right - left;
      }
      float Length() const
      {
        return front - back;
      }
    };

    struct Point
    {
      float x, y, z;
    };
    struct Face
    {
      Point a, b, c;
    };

    /** Intersect the three edges with a shallow band above the resting surface. */
    inline Bounds Patch(
      std::span<const Face> faces,
      float top
    )
    {
      Bounds patch;
      for (const auto& f : faces) {
        auto a = f.c;
        for (const auto& b : {f.a, f.b, f.c}) {
          if (b.y <= top)
            patch.Include(b.x, b.y, b.z);
          if ((a.y < top && b.y > top) || (a.y > top && b.y < top)) {
            const float t = (top - a.y) / (b.y - a.y);
            patch.Include(a.x + t * (b.x - a.x), top, a.z + t * (b.z - a.z));
          }
          a = b;
        }
      }
      return patch;
    }

    /** Sample only triangles within reach of the ground. Concavities, separate toes
     * and holes in a sole survive the projection. This runs once per mesh. */
    template <int N>
    std::array<std::bitset<N>, N> Raster(
      const Bounds& box,
      float top,
      std::span<const Face> faces
    )
    {
      std::array<std::bitset<N>, N> grid{};
      const float dx = box.Width() / N, dz = box.Length() / N;
      for (const auto& [a, b, c] : faces) {
        const float ux = b.x - a.x, uz = b.z - a.z, vx = c.x - a.x, vz = c.z - a.z;
        const float det = ux * vz - vx * uz;
        if (std::abs(det) < 1e-12f)
          continue;
        const auto cell = [](float value) {
          return static_cast<int>(std::clamp(value, 0.f, float(N - 1)));
        };
        const int x0 = cell((std::min({a.x, b.x, c.x}) - box.left) / dx);
        const int x1 = cell((std::max({a.x, b.x, c.x}) - box.left) / dx);
        const int z0 = cell((std::min({a.z, b.z, c.z}) - box.back) / dz);
        const int z1 = cell((std::max({a.z, b.z, c.z}) - box.back) / dz);
        for (int row = z0; row <= z1; ++row) {
          const float z = box.back + (row + .5f) * dz - a.z;
          for (int col = x0; col <= x1; ++col) {
            const float x = box.left + (col + .5f) * dx - a.x;
            const float s = (x * vz - z * vx) / det, t = (ux * z - uz * x) / det;
            if (s >= 0 && t >= 0 && s + t <= 1 && a.y + s * (b.y - a.y) + t * (c.y - a.y) <= top)
              grid[row].set(col);
          }
        }
      }
      return grid;
    }

    inline void Rolling(
      Layout& out,
      std::span<const Face> faces,
      const Bounds& box,
      float top,
      bool wheels
    )
    {
      constexpr int n = 96;
      const auto grid = Raster<n>(box, top, faces);
      std::bitset<n> used;
      for (const auto& row : grid)
        used |= row;
      const float dx = box.Width() / n, dz = box.Length() / n;
      for (int col = 0; col < n && out.contacts.size() < kContacts;) {
        if (!used[col]) {
          ++col;
          continue;
        }
        const int start = col;
        std::bitset<n> lane;
        while (col < n && used[col])
          lane.set(col++);
        int runs = 0, first = n, last = 0, rows = 0;
        bool touching = false;
        std::size_t pixels = 0;
        for (int j = 0; j < n; ++j) {
          const auto bits = grid[j] & lane;
          if (bits.any()) {
            ++rows;
            pixels += bits.count();
            if (!touching)
              ++runs;
            first = std::min(first, j);
            last = j;
          }
          touching = bits.any();
        }
        const float width = (col - start) * dx;
        if (width < out.span * .008f || !rows)
          continue;
        // Axles following one another roll over the same path. Measure the
        // individual patches, not the empty wheelbase between them.
        // Some tanks call their tread assemblies "Wheel". Their long flat
        // contact patches distinguish them from short, separated wheel hubs.
        const bool tyre = (wheels || (runs >= 2 && rows < n * .55f)) && rows * dz / runs < width * 1.4f;
        const float length = rows * dz / (tyre ? runs : 1);
        out.contacts.push_back(
          {tyre ? Kind::Wheel : Kind::Track,
           -1,
           box.left + (start + col) * .5f * dx,
           box.bottom,
           box.back + (first + last + 1) * .5f * dz,
           width,
           length,
           static_cast<float>(pixels) * dx * dz}
        );
      }
    }

    inline Kind Gear(
      std::string_view name
    )
    {
      std::string lower(name);
      for (char& c : lower)
        if (c >= 'A' && c <= 'Z')
          c = static_cast<char>(c + 'a' - 'A');
      for (auto part : {"foot", "leg", "ankle", "paw", "toe", "knee", "hoof", "shin"})
        if (lower.contains(part))
          return Kind::Foot;
      for (auto part : {"wheel", "tyre", "tire", "axle", "axal"})
        if (lower.contains(part))
          return Kind::Wheel;
      return Kind::Track;
    }
  } // namespace detail

  /** Input positions are in model bind space. Only skin bones with actual low
   * triangles qualify, so exhaust sockets and footfall helpers add no prints. */
  template <typename Name>
  Layout Measure(
    std::span<const SScmVertex> vertices,
    std::span<const std::uint16_t> indices,
    Name name,
    Motion motion = Motion::Unknown
  )
  {
    using namespace detail;
    Layout out;
    if (
      vertices.empty() || indices.empty() || indices.size() % 3 != 0 || indices.size() > 1500000 ||
      vertices.size() > 65536
    )
      return out;
    Bounds body;
    std::array<Bounds, 256> bones{};
    for (const auto& v : vertices) {
      const auto x = v.mLocalPositionX, y = v.mLocalPositionY, z = v.mLocalPositionZ;
      if (!(std::abs(x) < 1e6f && std::abs(y) < 1e6f && std::abs(z) < 1e6f))
        return {};
      body.Include(x, y, z);
      bones[v.mBoneIndex].Include(x, y, z);
    }
    if (body.Width() < .0001f || body.Length() < .0001f)
      return {};
    out.span = std::sqrt(body.Width() * body.Length());
    const float band = .026f * std::min(body.Width(), body.Length());
    // An artillery barrel may be stowed below the hull in the bind pose.
    // Exclude it when looking for a supporting surface.
    std::bitset<256> weapon;
    body.bottom = std::numeric_limits<float>::max();
    for (int i = 0; i < 256; ++i) {
      if (bones[i].bottom == std::numeric_limits<float>::max())
        continue;
      const std::string_view part = name(i);
      if (part.contains("Turret") || part.contains("Barrel") || part.contains("turret") || part.contains("barrel"))
        weapon.set(i);
      else if (i != 0 || motion != Motion::Walk)
        body.bottom = std::min(body.bottom, bones[i].bottom);
    }
    if (body.bottom == std::numeric_limits<float>::max())
      return {};
    std::array<Kind, 256> kinds{};
    bool walking = false, wheels = false;
    for (int i = 0; i < 256; ++i) {
      if (weapon[i] || bones[i].bottom > body.bottom + band * 2)
        continue;
      kinds[i] = Gear(name(i));
      if (motion == Motion::Roll && kinds[i] == Kind::Foot)
        kinds[i] = Kind::Track;
      if (motion == Motion::Walk && i != 0 && kinds[i] == Kind::Track && bones[i].bottom <= body.bottom + band)
        kinds[i] = Kind::Foot;
      walking |= kinds[i] == Kind::Foot;
      wheels |= kinds[i] == Kind::Wheel;
    }
    if (motion == Motion::Walk && !walking)
      return {};
    std::array<std::vector<Face>, 256> groups;
    const auto point = [](const auto& v) {
      return Point{v.mLocalPositionX, v.mLocalPositionY, v.mLocalPositionZ};
    };
    for (std::size_t i = 0; i < indices.size(); i += 3) {
      if (std::max({indices[i], indices[i + 1], indices[i + 2]}) >= vertices.size())
        return {};
      const auto& a = vertices[indices[i]];
      const auto& b = vertices[indices[i + 1]];
      const auto& c = vertices[indices[i + 2]];
      const int bone = a.mBoneIndex;
      if (weapon[bone])
        continue;
      if (walking && (kinds[bone] != Kind::Foot || bone != b.mBoneIndex || bone != c.mBoneIndex))
        continue;
      if (!walking && wheels && kinds[bone] != Kind::Wheel)
        continue;
      const float top = walking ? bones[bone].bottom + band : body.bottom + 1.5f * band;
      if (std::min({a.mLocalPositionY, b.mLocalPositionY, c.mLocalPositionY}) <= top)
        groups[walking ? bone : 0].push_back({point(a), point(b), point(c)});
    }
    for (int i = 0; i < 256 && out.contacts.size() < kContacts; ++i) {
      if (groups[i].empty())
        continue;
      const float top = (walking ? bones[i] : body).bottom + band;
      const auto box = Patch(groups[i], top);
      if (box.Width() < out.span * .002f || box.Length() < out.span * .002f)
        continue;
      if (!walking) {
        Rolling(out, groups[i], box, top, wheels);
        // Some open undersides (UAL0104) end in vertical walls. They have
        // zero projected area. Try one slightly deeper cut for the tread.
        if (out.contacts.empty()) {
          const float deeper = body.bottom + 1.5f * band;
          Rolling(out, groups[i], Patch(groups[i], deeper), deeper, wheels);
        }
        break;
      }
      auto sole = Raster<kResolution>(box, top, groups[i]);
      std::size_t pixels = 0;
      for (const auto& row : sole)
        pixels += row.count();
      if (!pixels)
        continue;
      out.contacts.push_back(
        {Kind::Foot,
         i,
         (box.left + box.right) * .5f,
         box.bottom,
         (box.front + box.back) * .5f,
         box.Width(),
         box.Length(),
         box.Width() * box.Length() * static_cast<float>(pixels) / (kResolution * kResolution),
         sole}
      );
    }
    for (const auto& contact : out.contacts)
      out.area += contact.area;
    return out;
  }
} // namespace moho::groundmarks
