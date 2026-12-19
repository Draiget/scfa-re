// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ui/UiVecPack.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>

namespace moho
{
  namespace
  {
    template <typename T>
    std::span<const T> Table(
      const std::vector<std::uint8_t>& bytes,
      std::uint64_t offset,
      std::uint32_t count
    )
    {
      return {reinterpret_cast<const T*>(bytes.data() + offset), count};
    }

    float Dot(
      float ax,
      float ay,
      float bx,
      float by
    )
    {
      return ax * bx + ay * by;
    }
  } // namespace

  bool UiVecPack::Load(
    std::vector<std::uint8_t> bytes,
    std::string& why
  )
  {
    *this = UiVecPack{};
    if (bytes.size() < sizeof(UiVecHeader)) {
      why = "shorter than its header";
      return false;
    }
    UiVecHeader header;
    std::memcpy(&header, bytes.data(), sizeof(header));
    if (header.mMagic != kUiVecMagic || header.mVersion != kUiVecVersion) {
      why = "not a vector picture pack of version " + std::to_string(kUiVecVersion);
      return false;
    }
    // every table, in order, must fit the bytes; 64-bit sums so huge counts can't wrap
    const std::uint64_t pictures = sizeof(UiVecHeader);
    const std::uint64_t layers = pictures + std::uint64_t{header.mPictureCount} * sizeof(UiVecPicture);
    const std::uint64_t paints = layers + std::uint64_t{header.mLayerCount} * sizeof(UiVecLayer);
    const std::uint64_t segments = paints + std::uint64_t{header.mPaintCount} * sizeof(UiVecPaint);
    const std::uint64_t names = segments + std::uint64_t{header.mSegmentCount} * sizeof(UiVecSegment);
    const std::uint64_t end = names + header.mNameBytes;
    if (end > bytes.size()) {
      why = "its tables run past its end";
      return false;
    }
    if (header.mNameBytes == 0u || bytes[static_cast<std::size_t>(end - 1u)] != 0u) {
      // the names end in a NUL (padding is NULs too), so a name read up to its NUL stays inside
      if (header.mPictureCount != 0u) {
        why = "its names don't end in a NUL";
        return false;
      }
    }
    mBytes = std::move(bytes);
    mPictures = Table<UiVecPicture>(mBytes, pictures, header.mPictureCount);
    mLayers = Table<UiVecLayer>(mBytes, layers, header.mLayerCount);
    mPaints = Table<UiVecPaint>(mBytes, paints, header.mPaintCount);
    mSegments = Table<UiVecSegment>(mBytes, segments, header.mSegmentCount);
    mNames = {reinterpret_cast<const char*>(mBytes.data() + names), header.mNameBytes};

    for (const UiVecPicture& picture : mPictures) {
      if (
        picture.mNameOffset >= mNames.size() ||
        std::uint64_t{picture.mFirstLayer} + picture.mLayerCount > mLayers.size() || !(picture.mViewBox[2] > 0.0f) ||
        !(picture.mViewBox[3] > 0.0f) || !std::isfinite(picture.mViewBox[0]) || !std::isfinite(picture.mViewBox[1])
      ) {
        why = "a picture's name, layers or view box is out of range";
        *this = UiVecPack{};
        return false;
      }
    }
    for (const UiVecLayer& layer : mLayers) {
      if (
        std::uint64_t{layer.mFirstSegment} + layer.mSegmentCount > mSegments.size() || layer.mPaint >= mPaints.size() ||
        layer.mKind > static_cast<std::uint32_t>(UiVecLayerKind::Stroke) || !(layer.mHalfWidth >= 0.0f)
      ) {
        why = "a layer's segments, paint, kind or width is out of range";
        *this = UiVecPack{};
        return false;
      }
    }
    return true;
  }

  std::string_view UiVecPack::NameOf(
    const UiVecPicture& picture
  ) const
  {
    const std::string_view rest = mNames.substr(picture.mNameOffset);
    return rest.substr(0, rest.find('\0'));
  }

  const UiVecPicture* UiVecPack::Find(
    const std::string_view name
  ) const
  {
    const std::uint32_t hash = UiVecNameHash(name.data(), name.size());
    for (const UiVecPicture& picture : mPictures) {
      if (picture.mNameHash == hash && NameOf(picture) == name) {
        return &picture;
      }
    }
    return nullptr;
  }

  float UiVecQuadDistance(
    const float p[6],
    const float x,
    const float y
  )
  {
    // the nearest point of B(t) = (1-t)^2 A + 2t(1-t) B + t^2 C: a cubic in t, solved in closed form
    const float ax = p[2] - p[0], ay = p[3] - p[1];
    const float bx = p[0] - 2.0f * p[2] + p[4], by = p[1] - 2.0f * p[3] + p[5];
    const float cx = ax * 2.0f, cy = ay * 2.0f;
    const float dx = p[0] - x, dy = p[1] - y;
    const float bb = Dot(bx, by, bx, by);
    auto at = [&](float t) {
      t = std::clamp(t, 0.0f, 1.0f);
      const float qx = dx + (cx + bx * t) * t;
      const float qy = dy + (cy + by * t) * t;
      return std::sqrt(Dot(qx, qy, qx, qy));
    };
    const float lx = p[4] - p[0], ly = p[5] - p[1];
    const float ll = Dot(lx, ly, lx, ly);
    // straight, or bent by under 1 % of its length (a stored line's rounded middle): the cubic below is ill-conditioned
    // there, so the chord, at most 0.25 % of the length off the curve
    if (bb <= 1e-4f * ll || bb < 1e-12f) {
      const float t = ll > 0.0f ? Dot(x - p[0], y - p[1], lx, ly) / ll : 0.0f;
      const float tc = std::clamp(t, 0.0f, 1.0f);
      const float qx = p[0] + lx * tc - x, qy = p[1] + ly * tc - y;
      return std::sqrt(Dot(qx, qy, qx, qy));
    }
    const float kk = 1.0f / bb;
    const float kx = kk * Dot(ax, ay, bx, by);
    const float ky = kk * (2.0f * Dot(ax, ay, ax, ay) + Dot(dx, dy, bx, by)) / 3.0f;
    const float kz = kk * Dot(dx, dy, ax, ay);
    const float pp = ky - kx * kx;
    const float q = kx * (2.0f * kx * kx - 3.0f * ky) + kz;
    const float h = q * q + 4.0f * pp * pp * pp;
    if (h >= 0.0f) {
      const float hs = std::sqrt(h);
      const float ux = (hs - q) / 2.0f, uy = (-hs - q) / 2.0f;
      const float t = std::cbrt(ux) + std::cbrt(uy) - kx;
      return at(t);
    }
    const float z = std::sqrt(-pp);
    const float v = std::acos(std::clamp(q / (pp * z * 2.0f), -1.0f, 1.0f)) / 3.0f;
    const float m = std::cos(v), n = std::sin(v) * 1.732050808f;
    return std::min(at((m + m) * z - kx), at((-n - m) * z - kx));
  }

  int UiVecQuadWinding(
    const float p[6],
    const float x,
    const float y
  )
  {
    // y(t) = y: a t^2 + b t + c = 0; a root in [0, 1) right of x counts +1 going down, -1 going up
    const float a = p[1] - 2.0f * p[3] + p[5];
    const float b = 2.0f * (p[3] - p[1]);
    const float c = p[1] - y;
    float roots[2];
    int count = 0;
    if (std::fabs(a) < 1e-9f) {
      if (std::fabs(b) > 1e-12f) {
        roots[count++] = -c / b;
      }
    } else {
      const float disc = b * b - 4.0f * a * c;
      if (disc >= 0.0f) {
        // the stable form: no difference of two near-equal numbers when a is tiny (a stored line's rounded middle)
        const float q = -0.5f * (b + (b < 0.0f ? -std::sqrt(disc) : std::sqrt(disc)));
        if (q != 0.0f) {
          roots[count++] = q / a;
          roots[count++] = c / q;
        } else {
          roots[count++] = 0.0f;
        }
      }
    }
    int winding = 0;
    for (int i = 0; i < count; ++i) {
      float t = roots[i];
      const float slope0 = 2.0f * a * t + b;
      if (slope0 != 0.0f) {
        t -= ((a * t + b) * t + c) / slope0; // one Newton step
      }
      if (t < 0.0f || t >= 1.0f) {
        continue;
      }
      const float u = 1.0f - t;
      const float rx = u * u * p[0] + 2.0f * u * t * p[2] + t * t * p[4];
      const float slope = 2.0f * a * t + b; // dy/dt
      if (rx > x && slope != 0.0f) {
        winding += slope > 0.0f ? 1 : -1;
      }
    }
    return winding;
  }

  float UiVecLayerDistance(
    const UiVecPack& pack,
    const UiVecPicture& picture,
    const UiVecLayer& layer,
    const float x,
    const float y,
    const float strokeScale
  )
  {
    float nearest = std::numeric_limits<float>::max();
    int winding = 0;
    // the winding ray runs a hair below the point, so it never passes exactly through a vertex (counted twice or not
    // at all); the shader does the same
    const float rayY = y + picture.mViewBox[3] * 1e-5f;
    const std::span<const UiVecSegment> segments = pack.Segments().subspan(layer.mFirstSegment, layer.mSegmentCount);
    for (const UiVecSegment& segment : segments) {
      float p[6];
      for (int i = 0; i < 6; ++i) {
        p[i] = UiVecDecode(segment, picture.mViewBox, i / 2, i % 2);
      }
      nearest = std::min(nearest, UiVecQuadDistance(p, x, y));
      winding += UiVecQuadWinding(p, x, rayY);
    }
    switch (static_cast<UiVecLayerKind>(layer.mKind)) {
    case UiVecLayerKind::Stroke:
      return nearest - layer.mHalfWidth * strokeScale;
    case UiVecLayerKind::FillEvenOdd:
      return (winding & 1) != 0 ? -nearest : nearest;
    case UiVecLayerKind::FillNonZero:
    default:
      return winding != 0 ? -nearest : nearest;
    }
  }

  namespace
  {
    // the render thread's: loaded and read there
    std::shared_ptr<const UiVecPack> sVecPack;
    std::uint32_t sVecPackGeneration = 0u;
  } // namespace

  std::shared_ptr<const UiVecPack> UI_GetVecPack()
  {
    return sVecPack;
  }

  std::uint32_t UI_VecPackGeneration()
  {
    return sVecPackGeneration;
  }

  void UI_SetVecPack(
    std::shared_ptr<const UiVecPack> pack
  )
  {
    sVecPack = std::move(pack);
    ++sVecPackGeneration;
  }

  // The pack as a StructuredBuffer<uint> (UiVecPacks, t2), read field by field; the same arithmetic as above.
  const char kUiVecHlsl[] = R"hlsl(
StructuredBuffer<uint> UiVecPacks : register(t2);

float UiVecQuadDistanceHlsl(float2 p0, float2 p1, float2 p2, float2 pos)
{
    float2 a = p1 - p0;
    float2 b = p0 - 2.0 * p1 + p2;
    float2 c = a * 2.0;
    float2 d = p0 - pos;
    float bb = dot(b, b);
    float2 l = p2 - p0;
    if (bb <= 1e-4 * dot(l, l) || bb < 1e-12)
    {
        float t = saturate(dot(pos - p0, l) / max(dot(l, l), 1e-12));
        return length(p0 + l * t - pos);
    }
    float kk = 1.0 / bb;
    float kx = kk * dot(a, b);
    float ky = kk * (2.0 * dot(a, a) + dot(d, b)) / 3.0;
    float kz = kk * dot(d, a);
    float p = ky - kx * kx;
    float q = kx * (2.0 * kx * kx - 3.0 * ky) + kz;
    float h = q * q + 4.0 * p * p * p;
    if (h >= 0.0)
    {
        float hs = sqrt(h);
        float2 x = (float2(hs, -hs) - q) / 2.0;
        float2 uv = sign(x) * pow(abs(x), 1.0 / 3.0);
        float t = saturate(uv.x + uv.y - kx);
        float2 r = d + (c + b * t) * t;
        return length(r);
    }
    float z = sqrt(-p);
    float v = acos(clamp(q / (p * z * 2.0), -1.0, 1.0)) / 3.0;
    float m = cos(v);
    float n = sin(v) * 1.732050808;
    float t0 = saturate((m + m) * z - kx);
    float t1 = saturate((-n - m) * z - kx);
    float2 r0 = d + (c + b * t0) * t0;
    float2 r1 = d + (c + b * t1) * t1;
    return sqrt(min(dot(r0, r0), dot(r1, r1)));
}

int UiVecQuadWindingHlsl(float2 p0, float2 p1, float2 p2, float2 pos)
{
    float a = p0.y - 2.0 * p1.y + p2.y;
    float b = 2.0 * (p1.y - p0.y);
    float c = p0.y - pos.y;
    float roots[2] = { -1.0, -1.0 };
    if (abs(a) < 1e-9)
    {
        if (abs(b) > 1e-12) { roots[0] = -c / b; }
    }
    else
    {
        float disc = b * b - 4.0 * a * c;
        if (disc >= 0.0)
        {
            float q = -0.5 * (b + (b < 0.0 ? -sqrt(disc) : sqrt(disc)));
            roots[0] = q != 0.0 ? q / a : 0.0;
            roots[1] = q != 0.0 ? c / q : -1.0;
        }
    }
    int winding = 0;
    [unroll] for (int i = 0; i < 2; ++i)
    {
        float t = roots[i];
        float slope0 = 2.0 * a * t + b;
        t -= slope0 != 0.0 ? ((a * t + b) * t + c) / slope0 : 0.0;
        if (t >= 0.0 && t < 1.0)
        {
            float u = 1.0 - t;
            float rx = u * u * p0.x + 2.0 * u * t * p1.x + t * t * p2.x;
            float slope = 2.0 * a * t + b;
            if (rx > pos.x && slope != 0.0) { winding += slope > 0.0 ? 1 : -1; }
        }
    }
    return winding;
}

float2 UiVecPoint(uint packed, float4 viewBox)
{
    float2 q = float2(packed & 65535u, packed >> 16) / 65535.0;
    return viewBox.xy - viewBox.zw * 0.5 + q * viewBox.zw * 2.0;
}

float4 UiVecArgb(uint c)
{
    return float4((c >> 16) & 255u, (c >> 8) & 255u, c & 255u, c >> 24) / 255.0;
}

// Straight-alpha RGBA of `picture` at `pos` (picture units), `aa` picture units per pixel; `current` is the draw's
// colour, whose RGB a currentColor paint takes (its alpha the caller applies); strokes are `strokeScale` times as wide.
float4 UiVecShade(uint picture, float2 pos, float aa, float4 current, float strokeScale)
{
    uint pictures = 8u;
    uint layers = pictures + UiVecPacks[2] * 8u;
    uint paints = layers + UiVecPacks[3] * 12u;
    uint segments = paints + UiVecPacks[4] * 8u;
    uint at = pictures + picture * 8u;
    float4 viewBox = float4(asfloat(UiVecPacks[at + 2u]), asfloat(UiVecPacks[at + 3u]), asfloat(UiVecPacks[at + 4u]),
                            asfloat(UiVecPacks[at + 5u]));
    uint firstLayer = UiVecPacks[at + 6u];
    uint layerCount = UiVecPacks[at + 7u];
    float rayY = pos.y + viewBox.w * 1e-5;
    float4 result = float4(0.0, 0.0, 0.0, 0.0);
    for (uint li = 0u; li < layerCount; ++li)
    {
        uint l = layers + (firstLayer + li) * 12u;
        float4 bounds = float4(asfloat(UiVecPacks[l + 8u]), asfloat(UiVecPacks[l + 9u]), asfloat(UiVecPacks[l + 10u]),
                               asfloat(UiVecPacks[l + 11u]));
        if (pos.x < bounds.x - aa || pos.y < bounds.y - aa || pos.x > bounds.z + aa || pos.y > bounds.w + aa)
        {
            continue;
        }
        uint first = UiVecPacks[l + 0u];
        uint count = UiVecPacks[l + 1u];
        uint kind = UiVecPacks[l + 2u];
        float nearest = 1e30;
        int winding = 0;
        for (uint si = 0u; si < count; ++si)
        {
            uint s = segments + (first + si) * 3u;
            float2 p0 = UiVecPoint(UiVecPacks[s + 0u], viewBox);
            float2 p1 = UiVecPoint(UiVecPacks[s + 1u], viewBox);
            float2 p2 = UiVecPoint(UiVecPacks[s + 2u], viewBox);
            nearest = min(nearest, UiVecQuadDistanceHlsl(p0, p1, p2, pos));
            if (kind != 2u) { winding += UiVecQuadWindingHlsl(p0, p1, p2, float2(pos.x, rayY)); }
        }
        float dist = kind == 2u ? nearest - asfloat(UiVecPacks[l + 4u]) * strokeScale
                   : ((kind == 1u ? (winding & 1) != 0 : winding != 0) ? -nearest : nearest);
        float coverage = saturate(0.5 - dist / aa);
        uint pa = paints + UiVecPacks[l + 3u] * 8u;
        uint paintKind = UiVecPacks[pa + 0u];
        float4 paint = UiVecArgb(UiVecPacks[pa + 1u]);
        if (paintKind == 1u)
        {
            float2 from = float2(asfloat(UiVecPacks[pa + 4u]), asfloat(UiVecPacks[pa + 5u]));
            float2 to = float2(asfloat(UiVecPacks[pa + 6u]), asfloat(UiVecPacks[pa + 7u]));
            float2 dir = to - from;
            float t = saturate(dot(pos - from, dir) / max(dot(dir, dir), 1e-12));
            paint = lerp(paint, UiVecArgb(UiVecPacks[pa + 2u]), t);
        }
        else if (paintKind == 2u)
        {
            paint = float4(current.rgb, paint.a); // the draw's alpha is the caller's, once for every paint
        }
        paint.a *= asfloat(UiVecPacks[pa + 3u]) * coverage;
        // this layer over what the earlier ones drew
        float outA = paint.a + result.a * (1.0 - paint.a);
        result.rgb = outA > 0.0 ? (paint.rgb * paint.a + result.rgb * result.a * (1.0 - paint.a)) / outA : result.rgb;
        result.a = outA;
    }
    return result;
}
)hlsl";
} // namespace moho
