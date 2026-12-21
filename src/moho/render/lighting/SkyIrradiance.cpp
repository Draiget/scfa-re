// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/lighting/SkyIrradiance.h"

#include <cmath>

#include "moho/render/lights/LightTexture.h"

namespace moho::lighting
{
  namespace
  {
    // The direction a texel at face coordinates (u, v) in -1..1 looks along, by the Direct3D cube face layout.
    void FaceDirection(
      const int face,
      const float u,
      const float v,
      float (&d)[3]
    )
    {
      switch (face) {
      case 0: // +X
        d[0] = 1.0f, d[1] = -v, d[2] = -u;
        break;
      case 1: // -X
        d[0] = -1.0f, d[1] = -v, d[2] = u;
        break;
      case 2: // +Y
        d[0] = u, d[1] = 1.0f, d[2] = v;
        break;
      case 3: // -Y
        d[0] = u, d[1] = -1.0f, d[2] = -v;
        break;
      case 4: // +Z
        d[0] = u, d[1] = -v, d[2] = 1.0f;
        break;
      default: // -Z
        d[0] = -u, d[1] = -v, d[2] = -1.0f;
        break;
      }
    }
  } // namespace

  bool SkyIrradianceFromCube(
    const std::uint8_t* const data,
    const std::size_t size,
    float (&out)[3]
  )
  {
    out[0] = out[1] = out[2] = 0.0f;
    double sum[3] = {0.0, 0.0, 0.0};
    double weight = 0.0;
    for (int face = 0; face < 6; ++face) {
      lights::Rgba8Image image;
      // 16 texels a side are plenty for the mean of a half-sphere
      if (!lights::DecodeDdsCubeFace(data, size, 16, face, image) || image.width == 0 || image.height == 0) {
        return false;
      }
      for (std::uint32_t y = 0; y < image.height; ++y) {
        for (std::uint32_t x = 0; x < image.width; ++x) {
          const float u = 2.0f * (static_cast<float>(x) + 0.5f) / static_cast<float>(image.width) - 1.0f;
          const float v = 2.0f * (static_cast<float>(y) + 0.5f) / static_cast<float>(image.height) - 1.0f;
          float d[3];
          FaceDirection(face, u, v, d);
          const float length2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
          const float length = std::sqrt(length2);
          const float up = d[1] / length; // the cosine to level ground's normal
          if (up <= 0.0f) {
            continue;
          }
          const float solidAngle = 1.0f / (length2 * length); // of a texel on the unit cube, up to a constant
          const float w = up * solidAngle;
          const std::uint8_t* const texel = &image.rgba[(static_cast<std::size_t>(y) * image.width + x) * 4];
          for (int c = 0; c < 3; ++c) {
            sum[c] += w * std::pow(texel[c] / 255.0, 2.2);
          }
          weight += w;
        }
      }
    }
    if (weight <= 0.0) {
      return false;
    }
    for (int c = 0; c < 3; ++c) {
      out[c] = static_cast<float>(sum[c] / weight);
    }
    return true;
  }
} // namespace moho::lighting
