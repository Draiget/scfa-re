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
    return std::min(200.f, 85.f + 60.f * reach);
  }

  /** Keep a few pixels of contrast at gameplay zoom without changing
   * the measured footprint, spacing or the lifetime in the history. */
  inline float DisplayScale(
    Kind kind,
    float width,
    float pixel,
    bool fractured = false
  )
  {
    if (!(width > 0 && pixel > 0 && pixel < 1.f))
      return 1.f;
    const bool foot = kind == Kind::Foot;
    // Cracks share a tile with the sole, which occupies only its centre.
    if (foot && fractured)
      return std::clamp(20.f * pixel / width, 1.f, 3.2f);
    const float pixels = foot ? 10.f : 8.f;
    const float limit = foot ? 2.4f : kind == Kind::Wheel ? 2.f : 1.75f;
    return std::clamp(pixels * pixel / width, 1.f, limit);
  }

  // Grow a straight strip in place. Never defer the last, partly covered
  // section until the unit has travelled an entire texture length.
  inline float StripLength(
    float width,
    float length
  )
  {
    return std::clamp(std::max(3.f * width, .6f * length), .55f, 2.5f);
  }

  inline bool CanExtend(
    float ax,
    float az,
    float dx,
    float dz,
    float width,
    float limit
  )
  {
    const float dot = ax * dx + az * dz;
    if (dot <= 0)
      return false;
    const float x = ax + dx, z = az + dz;
    const float span2 = x * x + z * z;
    const float cross = std::abs(ax * dz - az * dx);
    // Keep the centre of the previous end within a tenth of the groove.
    // Two samples may overshoot the target slightly. Stopping just short
    // of it would double the quad count at common cruising speeds.
    const float maximum = std::min(2.5f, limit * 1.5f);
    return ax * ax + az * az < limit * limit && span2 <= maximum * maximum && cross <= .18f * dot &&
      cross * cross <= .01f * width * width * span2;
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

  /** A support has to be small in both area and extent relative to the
   * displayed body. A long thin shoe or a hollow sole keeps its own shape. */
  inline float FractureDiameter(
    const Contact& pad,
    float span
  )
  {
    if (pad.kind != Kind::Foot || !(pad.area > 0 && span > 0 && pad.width > 0 && pad.length > 0))
      return 0;
    if (pad.area > .003f * span * span || std::max(pad.width, pad.length) > .10f * span)
      return 0;
    return .24f * span;
  }

  struct FootTile
  {
    static constexpr int side = 64;
    std::array<std::bitset<side>, side> sole{};
    std::array<std::array<std::uint8_t, side>, side> cracks{};
  };

  /** A single cached tile. Retain the footprint as its own layer so that a
   * fissure never fills the space between toes or picks up the sole's rim. */
  inline FootTile FracturedSole(
    const Contact& pad,
    float diameter
  )
  {
    constexpr int n = FootTile::side;
    FootTile tile{};
    if (!(diameter > 0 && pad.width > 0 && pad.length > 0))
      return tile;
    const float scale = std::clamp(
      .32f * diameter / std::min(pad.width, pad.length),
      1.f,
      std::max(1.f, .50f * diameter / std::max(pad.width, pad.length))
    );
    const auto texel = [&](int i, float length) {
      return std::clamp(
        static_cast<int>(n * .5f + (i + .5f - kResolution * .5f) * (n * length * scale / (diameter * kResolution))),
        1,
        n - 2
      );
    };
    for (int z = 0; z < kResolution; ++z)
      for (int x = 0; x < kResolution; ++x)
        if (pad.sole[z][x])
          tile.sole[texel(z, pad.length)].set(texel(x, pad.width));

    // A small number of uneven, tapering faults. Choose a different
    // silhouette point for each, then walk outwards from that edge.
    unsigned seed = 17u + 31u * static_cast<unsigned>(pad.bone);
    auto next = [&]() {
      seed = seed * 1664525u + 1013904223u;
      return (seed >> 16) * (1.f / 65536.f);
    };
    float angle = next() * 6.2831853f;
    for (int i = 0; i < 3; ++i) {
      angle += 1.92f + .68f * (next() - .5f);
      const float dx = std::cos(angle), dz = std::sin(angle);
      float x = 0, z = 0, edge = -1e6f;
      for (int v = 0; v < n; ++v)
        for (int u = 0; u < n; ++u) {
          if (!tile.sole[v][u])
            continue;
          const float distance = dx * u + dz * v;
          if (distance > edge) {
            edge = distance;
            x = static_cast<float>(u);
            z = static_cast<float>(v);
          }
        }
      if (edge == -1e6f)
        return tile;
      const float run = (i == 0 ? 14.f : 8.f) + next() * 6.f;
      const float bend = next() < .5f ? 1.f : -1.f;
      float along = 0;
      for (int j = 0; j < 5; ++j) {
        const float step = j == 4 ? run - along : run * (.14f + next() * .09f);
        const float turn = bend * (j % 2 ? -1.f : 1.f) * (.22f + .65f * next());
        const float a = dx - dz * turn, b = dz + dx * turn;
        const int samples = static_cast<int>(std::ceil(step * 2.f));
        for (int k = 1; k <= samples; ++k) {
          const float t = k * step / samples;
          const float u = x + a * t, v = z + b * t;
          const float remaining = 1.f - (along + t) / run;
          const float radius = .83f + .94f * remaining;
          for (int yy = static_cast<int>(v) - 1; yy <= static_cast<int>(v) + 2; ++yy)
            for (int xx = static_cast<int>(u) - 1; xx <= static_cast<int>(u) + 2; ++xx) {
              if (xx < 2 || yy < 2 || xx >= n - 2 || yy >= n - 2 || tile.sole[yy][xx] || dx * xx + dz * yy <= edge)
                continue;
              const float distance = std::sqrt((xx - u) * (xx - u) + (yy - v) * (yy - v));
              const float cover = std::clamp(radius - distance, 0.f, 1.f);
              auto& depth = tile.cracks[yy][xx];
              depth = std::max(depth, static_cast<std::uint8_t>(cover * (126.f + remaining * 119.f)));
            }
        }
        x += a * step;
        z += b * step;
        along += step;
      }
    }
    return tile;
  }

  /** Reuse a batch of world positions during a short pan. Bounds are from
   * the view that built it, never from the last view that drew it. */
  struct MarkView
  {
    using Row = std::array<float, 4>;
    std::array<float, 3> eye{};
    Row pixel{};
    std::array<Row, 6> planes{};
    static constexpr float border = .5f;

    bool operator==(const MarkView&) const = default;

    bool Covers(
      const MarkView& other,
      float smallestPixel
    ) const
    {
      if (*this == other)
        return true;
      if (!(smallestPixel > 0))
        return false;
      float move = 0;
      for (int i = 0; i < 3; ++i) {
        const float d = eye[i] - other.eye[i];
        move += d * d;
      }
      if (!(move <= border * border))
        return false;

      // For a point eye + v within draw range, bound the change of each
      // dot product by its change at the eye plus the variation over v.
      const auto change = [&](const Row& a, const Row& b) {
        float atEye = a[3] - b[3], slope = 0;
        for (int i = 0; i < 3; ++i) {
          atEye += eye[i] * (a[i] - b[i]);
          slope += std::abs(a[i] - b[i]);
        }
        return std::abs(atEye) + 201.f * slope;
      };
      // Even the 20-pixel width floor changes by at most 0.1 pixel.
      if (!(change(pixel, other.pixel) <= smallestPixel * .005f))
        return false;
      for (std::size_t i = 0; i < planes.size(); ++i)
        if (!(change(planes[i], other.planes[i]) <= border))
          return false;
      return true;
    }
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

    // Some meshes have an open bottom. Only their bevels project, making a
    // long shoe look like two tiny axles. Intersect the walls just above the
    // ground. Require a closed span in both directions so two parallel sides
    // alone cannot fill the space between a pair of treads.
    template <int N>
    void FillSection(
      std::array<std::bitset<N>, N>& grid,
      const Bounds& box,
      float top,
      std::span<const Face> faces
    )
    {
      using Rows = std::array<std::bitset<N>, N>;
      Rows across{}, along{};
      std::bitset<N> oddRows, oddCols;
      const auto cross = [](Rows& out, std::bitset<N>& odd, float x, float y, float u, float v) {
        if (y > v) {
          std::swap(y, v);
          std::swap(x, u);
        }
        const int first = static_cast<int>(std::clamp(std::ceil(y - .5f), 0.f, float(N)));
        const int end = static_cast<int>(std::clamp(std::ceil(v - .5f), 0.f, float(N)));
        for (int i = first; i < end; ++i) {
          const float col = x + (i + .5f - y) / (v - y) * (u - x);
          const int j = static_cast<int>(std::clamp(std::ceil(col - .5f), 0.f, float(N)));
          odd.flip(i);
          out[i] ^= std::bitset<N>().set() << j;
        }
      };
      for (const auto& f : faces) {
        Point pair[2];
        int n = 0;
        auto a = f.c;
        for (const auto& b : {f.a, f.b, f.c}) {
          if ((a.y < top) != (b.y < top)) {
            const float t = (top - a.y) / (b.y - a.y);
            pair[n++] = {
              (a.x + t * (b.x - a.x) - box.left) * N / box.Width(),
              0,
              (a.z + t * (b.z - a.z) - box.back) * N / box.Length()
            };
          }
          a = b;
        }
        if (n == 2) {
          cross(across, oddRows, pair[0].x, pair[0].z, pair[1].x, pair[1].z);
          cross(along, oddCols, pair[0].z, pair[0].x, pair[1].z, pair[1].x);
        }
      }
      for (int z = 0; z < N; ++z)
        for (int x = 0; x < N; ++x)
          if (!oddRows[z] && !oddCols[x] && across[z][x] && along[x][z])
            grid[z].set(x);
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
      if (!(box.Width() > 0 && box.Length() > 0))
        return;
      auto grid = Raster<n>(box, top, faces);
      unsigned covered = 0;
      std::bitset<n> used;
      for (const auto& row : grid) {
        covered += static_cast<unsigned>(row.count());
        used |= row;
      }
      // Sparse, unlabelled contacts can be just the end caps of a long
      // belt. Dense contacts and explicit wheels need no extra section.
      if (!wheels && covered < n * n * 3 / 10) {
        FillSection<n>(grid, box, top, faces);
        // Keep the existing separation between lanes unless there is
        // practically no floor to begin with (only the rim projects).
        if (covered < n * n / 16)
          for (const auto& row : grid)
            used |= row;
      }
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
        const bool spaced = runs >= 2 && rows < (last - first + 1) * .55f;
        // A row of three or more separate axles is stronger evidence
        // than a split pair of belts, even if the sidewalls flare out.
        const float aspect = spaced && runs >= 3 ? 1.55f : 1.4f;
        const bool tyre = (wheels || spaced) && rows * dz / runs < width * aspect;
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
    Motion motion = Motion::Unknown,
    const std::bitset<256>& hidden = {}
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
      if (hidden[v.mBoneIndex])
        continue;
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
      if (weapon[bone] || hidden[bone] || hidden[b.mBoneIndex] || hidden[c.mBoneIndex])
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
