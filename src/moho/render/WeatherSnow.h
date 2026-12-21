// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

// Added in our engine implementation.
//
// Snow on the ground for `ren_Weather` (Weather.h), appended to FAF's terrain.fx on every renderer: `TWeatherSnow`
// draws on the terrain mesh after the ground and its decals, so it covers the whole map at every zoom. The snow is lit
// like the ground (the map's sun, ambience, shadow fill and shadow map, the ground's own normal map), with a cold sky
// in the shade and a soft top so sunlit snow keeps its relief. It lies where the ground faces up; as the amount falls
// it melts off slopes and sunlit ground first and stays longest in hollows and shade, along a line a slow drift moves.
#include <string_view>

namespace moho
{
  /**
   * What `kWeatherSnowSource` takes from terrain.fx. A backend compiles the whole effect as one program, so a name the
   * file no longer has would break every ground shader, not only the snow: the pass is appended only when all are
   * there.
   */
  inline constexpr std::string_view kWeatherSnowNeeds[] = {
    "struct VS_OUTPUT",
    "mTexWT",
    "mTexSS",
    "mShadow",
    "VS_OUTPUT TerrainVS(",
    "float4 SampleScreen(",
    "float ComputeShadow(",
    "NormalSampler",
    "ShadowsEnabled",
    "WaterElevation",
    "SunDirection",
    "SunColor",
    "SunAmbience",
    "LightingMultiplier",
    "ShadowFillColor",
    "CameraPosition",
  };

  /** The effect's text has every name the snow pass uses. */
  [[nodiscard]] inline bool WeatherSnowFits(
    const std::string_view effect
  )
  {
    for (const std::string_view need : kWeatherSnowNeeds) {
      if (effect.find(need) == std::string_view::npos) {
        return false;
      }
    }
    return true;
  }

  inline constexpr char kWeatherSnowSource[] = R"FX(
// Wetness, snow, lightning flash and how much the rain dims the light, 0..1 each.
float4 WeatherGround;
// The debug view (0 off, 1 the ground's normal as colour, 2 green where it is used, red where the facet is), the wind's
// direction over the ground (x, z), 0.
float4 WeatherSnowParams;

// A hash of a lattice point, 0..1.
float WeatherHash(float2 c)
{
    float3 q = frac(c.xyx * 0.1031);
    q += dot(q, q.yzx + 33.33);
    return frac((q.x + q.y) * q.z);
}

// Smooth lattice noise, 0..1: each corner its own hash, blended with a smooth step.
float WeatherNoise(float2 p)
{
    float2 cell = floor(p);
    float2 f = p - cell;
    float2 w = f * f * (3.0 - 2.0 * f);
    float a = WeatherHash(cell);
    float b = WeatherHash(cell + float2(1, 0));
    float c = WeatherHash(cell + float2(0, 1));
    float d = WeatherHash(cell + float2(1, 1));
    return lerp(lerp(a, b, w.x), lerp(c, d, w.x), w.y);
}

// Gradient noise, about -1..1: a random slope at each lattice point, so it has no square cells to show.
float2 WeatherGradient(float2 c)
{
    float angle = WeatherHash(c) * 6.2831853;
    return float2(cos(angle), sin(angle));
}

float WeatherGradientNoise(float2 p)
{
    float2 cell = floor(p);
    float2 f = p - cell;
    float2 u = f * f * f * (f * (f * 6.0 - 15.0) + 10.0);
    float a = dot(WeatherGradient(cell), f);
    float b = dot(WeatherGradient(cell + float2(1, 0)), f - float2(1, 0));
    float c = dot(WeatherGradient(cell + float2(0, 1)), f - float2(0, 1));
    float d = dot(WeatherGradient(cell + float2(1, 1)), f - float2(1, 1));
    return lerp(lerp(a, b, u.x), lerp(c, d, u.x), u.y) * 1.4;
}

// The snow's own surface (world units over the ground): a slow swell, and near the camera (`near` 0..1) ridges the wind
// drew out along its direction, with finer ones turned a little against them.
float WeatherSnowHeight(float2 xz, float near)
{
    float2 wind = WeatherSnowParams.yz;
    float2 q = float2(dot(xz, wind), dot(xz, float2(-wind.y, wind.x)));
    float ridge = 1.0 - abs(WeatherGradientNoise(q * float2(0.12, 0.55)));
    float2 r = float2(dot(q, float2(0.96, 0.28)), dot(q, float2(-0.28, 0.96)));
    float fine = WeatherGradientNoise(r * float2(0.35, 1.4) + 7.0);
    float swell = WeatherGradientNoise(xz * 0.03 + 3.0) + 0.5 * WeatherGradientNoise(xz * 0.071 + 11.0);
    return swell * 0.7 + (ridge * ridge * 0.16 + fine * 0.035) * near;
}

// How much of the ground at p (x, height, z) with normal n lies under snow, for a snow amount (0..1); `ramp` is how
// wide the edge on a slope is, `drift` the slow drift there (0..1). Slopes lose it first; on level ground it thins in
// patches from the first moment it melts (and gathers in them as it falls), sunlit ground before shade.
float WeatherSnowCover(float3 p, float3 n, float sunlit, float amount, float ramp, out float drift, out float fringe)
{
    // Gradient noise, each octave turned against the map's grid, so melting leaves round patches and not cells.
    float2 a = float2(dot(p.xz, float2(0.8, 0.6)), dot(p.xz, float2(-0.6, 0.8)));
    float2 b = float2(dot(p.xz, float2(0.28, -0.96)), dot(p.xz, float2(0.96, 0.28)));
    drift = saturate(0.5 + 0.42 * WeatherGradientNoise(a / 26.0) + 0.22 * WeatherGradientNoise(b / 7.3 + 17.0));
    float melt = 1.0 - amount;
    float edge = lerp(1.12, 0.5, amount) + (drift - 0.5) * 0.18;
    float slopeRaw = (n.y - edge) / ramp;
    float patchRaw = (drift * 0.85 + 0.3 - melt * 1.15 - sunlit * 0.12 * melt) / 0.2;
    float above = step(WaterElevation + 0.05, p.y);
    float cover = saturate(slopeRaw) * saturate(patchRaw) * above;
    // Bare ground just outside the edge: 1 at the edge, 0 a short way out.
    fringe = saturate(1.0 + min(slopeRaw, patchRaw) * 1.5) * (1.0 - cover) * above * step(0.02, amount);
    return cover;
}

float4 WeatherSnowPS(VS_OUTPUT input) : COLOR
{
    float3 p = input.mTexWT.xzy;
    float3 facet = normalize(cross(ddy(p), ddx(p)));
    facet *= sign(facet.y);
    // The ground's normal map where the terrain renderer drew one this frame (a unit normal facing up); otherwise the
    // mesh's facet, flattened towards up and with a wider edge, so its triangles do not show.
    float3 mapped = SampleScreen(NormalSampler, input.mTexSS).xyz * 2 - 1;
    float mappedLength = dot(mapped, mapped);
    bool hasMap = mappedLength > 0.6 && mappedLength < 1.4 && mapped.y > 0.1;
    // One return only: Direct3D 9's effect compiler refuses a shader that returns early from an if.
    bool debugView = WeatherSnowParams.x > 0.5;
    // Snow lies over the ground's relief and softens it.
    float3 ground = hasMap ? normalize(lerp(normalize(mapped), float3(0, 1, 0), 0.45)) : normalize(lerp(facet, float3(0, 1, 0), 0.55));
    float shadow = (1 == ShadowsEnabled) ? ComputeShadow(input.mShadow) : 1;
    float drift;
    float fringe;
    float cover = WeatherSnowCover(p, ground, saturate(dot(SunDirection, ground)) * shadow, WeatherGround.y, hasMap ? 0.1 : 0.25, drift, fringe);
    clip(debugView ? 1.0 : max(cover, fringe) - 0.004);
    float distanceToEye = distance(p, CameraPosition);
    float near = saturate(1.0 - distanceToEye / 140.0);
    // The snow's surface as a height over the ground: its depth (so its edge stands up), the swell and wind ridges, and
    // near the camera lumps; turned into a normal from its screen-space slope, one evaluation a pixel.
    // lumps: soft swells of packed snow, 1 on a top, 0 in a hollow, 0.5 away from the camera
    float lumps = 0.5;
    float grainScale = max(length(ddx(p.xz)), length(ddy(p.xz))); // world units a pixel
    float fine = 0.0;
    if (near > 0.0) {
        float2 q = float2(dot(p.xz, float2(0.6, 0.8)), dot(p.xz, float2(-0.8, 0.6)));
        lumps = saturate(0.5 + 0.55 * (WeatherGradientNoise(q * 1.3) * 0.65 + WeatherGradientNoise(q * 3.1 + 11.0) * 0.35));
        fine = WeatherGradientNoise(q * 7.0) * saturate((0.05 - grainScale) / 0.03) * 0.004 +
               WeatherGradientNoise(q * 17.0 + 5.0) * saturate((0.015 - grainScale) / 0.01) * 0.0012;
    }
    float height = cover * 0.3 + WeatherSnowHeight(p.xz, near) + (lumps - 0.5) * 0.03 * near + fine;
    float3 dpdx = ddx(p);
    float3 dpdy = ddy(p);
    float3 r1 = cross(dpdy, ground);
    float3 r2 = cross(ground, dpdx);
    float det = dot(dpdx, r1);
    float3 slopeOfHeight = sign(det) * (ddx(height) * r1 + ddy(height) * r2);
    float3 n = normalize(abs(det) * ground - slopeOfHeight);
    float3 view = normalize(CameraPosition - p);
    // Diffuse: the map's light, wrapped a little past the shadow line as light carries inside snow, with a cold sky in
    // the shade.
    float lit = saturate((dot(SunDirection, n) + 0.25) / 1.25);
    float3 light = SunColor * lit * shadow + SunAmbience * float3(0.86, 0.93, 1.07);
    light = LightingMultiplier * light + ShadowFillColor * (1 - light);
    // Bright blue-white snow; in the hollows a touch darker and bluer, as light lost inside the snow.
    float cavity = lerp(0.94, 1.0, saturate(lumps * 1.6 - 0.1));
    float3 c = float3(0.84, 0.86, 0.9) * cavity * lerp(float3(0.97, 0.99, 1.03), 1.0, cavity) * light;
    c /= 1.0 + 0.22 * c;
    // Specular: snow measured as roughness 0.5 and an index of refraction of 1.31 (F0 0.018), the soft sheen it has
    // towards a low sun.
    float3 h = normalize(view + SunDirection);
    float nl = saturate(dot(n, SunDirection));
    float nv = max(dot(n, view), 1e-3);
    float nh = saturate(dot(n, h));
    float fresnel = 0.018 + 0.982 * pow(1.0 - saturate(dot(view, h)), 5.0);
    float a2 = 0.5 * 0.5 * 0.5 * 0.5;
    float lobe = a2 / (3.14159265 * pow(nh * nh * (a2 - 1.0) + 1.0, 2.0));
    float visibility = 0.5 / max(nl * sqrt(nv * nv * (1.0 - a2) + a2) + nv * sqrt(nl * nl * (1.0 - a2) + a2), 1e-4);
    c += SunColor * LightingMultiplier * (lobe * visibility * fresnel * nl * shadow);
    // Glitter: ice grains, each tilted its own way with a sharp lobe, flash where the sun meets the eye, brighter than
    // white so the HDR glow catches them; gone where a grain is smaller than a pixel, so far snow does not shimmer.
    float2 grainAt = p.xz * 12.0;
    float2 grainCell = floor(grainAt);
    float grain = WeatherHash(grainCell + 91.0);
    float2 tiltAngle = float2(WeatherHash(grainCell + 17.0), WeatherHash(grainCell + 53.0)) * 2.0 - 1.0;
    float3 facetNormal = normalize(n + float3(tiltAngle.x, 0, tiltAngle.y) * 0.35);
    float grainShape = saturate(1.0 - length(frac(grainAt) - 0.5) * 2.6);
    float grainPixels = max(length(ddx(grainAt)), length(ddy(grainAt)));
    float resolved = saturate((0.8 - grainPixels) / 0.4);
    float sparkle = pow(saturate(dot(facetNormal, h)), 350.0);
    c += SunColor * LightingMultiplier * (step(0.7, grain) * grainShape * sparkle * shadow * resolved * 5.0);
    // Where the drift is thin a little of the ground shows through; just outside the edge, a soft dark band where the
    // snow's depth shades the bare ground beside it.
    float coverAlpha = cover * lerp(0.85, 1.0, saturate(drift * 1.6 - 0.2));
    float alpha = coverAlpha + fringe * 0.32 * (1.0 - coverAlpha);
    float4 result = float4(c * (coverAlpha / max(alpha, 1e-4)), alpha);
    if (debugView) {
        result = float4(WeatherSnowParams.x < 1.5 ? mapped * 0.5 + 0.5 : (hasMap ? float3(0, 1, 0) : float3(1, 0, 0)), 1);
    }
    return result;
}

technique TWeatherSnow
{
    pass P0
    {
        AlphaState( AlphaBlend_SrcAlpha_InvSrcAlpha_Write_RGB )
        DepthState( Depth_Enable_LessEqual_Write_None )
        AlphaTestEnable = false;
        VertexShader = compile vs_3_0 TerrainVS(true);
        PixelShader = compile ps_3_0 WeatherSnowPS();
    }
}
)FX";
} // namespace moho
