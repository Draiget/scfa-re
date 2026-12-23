// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// HLSL for HitMarks, after GroundPatchShader.h's helpers: a crater with its thrown-up rim and the soot round it, laid
// on the ground. Everything comes from the mark's place, size and seed, so it never moves.

namespace moho
{
  inline constexpr char kHitMarksShaderSource[] = R"hlsl(
cbuffer HitMarksConstants : register(b0)
{
    row_major float4x4 ViewProjection; // world to clip
    float4 ViewRect; // origin and size of the view, in target pixels
    float4 Eye;      // camera position, then pixels per world unit at distance 1
    float4 Field;    // the heightfield copy's samples across and down, world units between them, the first mark drawn
    float4 Sun;      // towards the sun; 1 when SunOnGround is there
    float4 Grid;     // cells along a mark's side, how high lying snow stands over the ground
};

struct Mark
{
    float2 at;      // its middle
    float radius;   // of the crater, to the crest of its rim
    float pit;      // how deep the crater is, 0..1
    float burn;     // how much and how far the ground is burnt, 0..1
    float strength; // how much of the mark shows
    float seed;     // 0..1
    float share;    // of the soot at its place: less where other marks blacken the same ground
};

StructuredBuffer<Mark> Marks : register(t2);

#define MARK_REACH 2.4

struct MarkVertex
{
    float4 position : SV_Position;
    float2 local : TEXCOORD0;                // from the mark's middle, in its radii
    nointerpolation float4 mark : TEXCOORD1; // pit, burn, strength, seed
    nointerpolation float2 size : TEXCOORD2; // radius, share
};

// A grid laid on the heightfield's own samples, so it follows the ground as the terrain does, a hair towards the eye.
MarkVertex MarkVS(uint vertex : SV_VertexID, uint instance : SV_InstanceID)
{
    static const uint2 kCorner[6] = {uint2(0, 0), uint2(1, 0), uint2(0, 1), uint2(0, 1), uint2(1, 0), uint2(1, 1)};
    const Mark mark = Marks[(uint)Field.w + instance];
    MarkVertex result;
    result.position = float4(0.0, 0.0, -2.0, 1.0);
    result.local = 0.0;
    result.mark = float4(mark.pit, mark.burn, mark.strength, mark.seed);
    result.size = float2(mark.radius, mark.share);
    const uint side = (uint)Grid.x;
    const uint quad = vertex / 6;
    const float reach = mark.radius * MARK_REACH;
    const float size = max(1.0, ceil((2.0 * reach + 1.0) / (float)side));
    const float2 cell = floor(mark.at - reach) + float2(quad % side, quad / side) * size;
    if (any(cell > mark.at + reach)) {
        return result;
    }
    const float2 xz = cell + float2(kCorner[vertex % 6]) * size;
    float3 world = float3(xz.x, FieldHeightAt(xz, Field) + Grid.y, xz.y);
    const float3 toEye = Eye.xyz - world;
    const float away = length(toEye);
    world += toEye / max(away, 0.001) * (0.025 + 0.002 * away);
    result.position = mul(float4(world, 1.0), ViewProjection);
    result.local = (xz - mark.at) / mark.radius;
    return result;
}

// Noise with its slope: value, then the change along x and y.
float3 NoiseSlope(float2 p, float seed)
{
    const float2 i = floor(p);
    const float2 f = p - i;
    const float2 u = f * f * (3.0 - 2.0 * f);
    const float a = Hash(float3(i, seed));
    const float b = Hash(float3(i + float2(1, 0), seed)) - a;
    const float c = Hash(float3(i + float2(0, 1), seed)) - a;
    const float d = Hash(float3(i + float2(1, 1), seed)) - a - b - c;
    return float3(a + b * u.x + c * u.y + d * u.x * u.y, 6.0 * f * (1.0 - f) * (float2(b, c) + d * u.yx));
}

// The crater in its own radii: a bowl, the crest of the rim at 1, earth thrown out past it.
float3 CraterFactor(float2 local, float away, float2 outwards, float pit, float seed, float sun)
{
    const float wobble = 0.86 + 0.28 * Noise(outwards * 1.7 + 9.0, seed * 47.0);
    const float round = away * wobble;
    const float down = saturate((1.0 - round) / 0.75);
    const float crest = round - 1.02;
    const float steep = 2.4 * down * (1.0 - down) - 5.72 * crest * exp(-crest * crest * 26.0);
    const float3 coarse = NoiseSlope(local * 3.1 + 21.0, seed * 83.0);
    const float3 fine =
        NoiseSlope(float2(local.x * 5.1 + local.y * 4.3, local.y * 5.1 - local.x * 4.3) + 40.0, seed * 31.0);
    const float2 clodSlope = 1.92 * coarse.yz + 0.38 * (fine.y * float2(5.1, 4.3) + fine.z * float2(-4.3, 5.1));
    const float2 slope = outwards * steep * wobble + clodSlope * 0.09 * smoothstep(1.9, 0.9, round);
    const float clods = 0.62 * coarse.x + 0.38 * fine.x;

    // against flat ground, part of whose light comes from the sky
    const float3 normal = normalize(float3(-1.3 * slope.x, 1.0, -1.3 * slope.y));
    const float lit = 0.4 + 0.6 * saturate(dot(normal, Sun.xyz)) / max(Sun.y, 0.25);
    const float shade = lerp(1.0, clamp(lit, 0.4, 1.4), pit * (0.25 + 0.75 * sun));
    // the bowl is fresh, damp earth and sees less sky; the thrown-out earth is paler than what grows round it
    const float bowl = smoothstep(1.0, 0.35, away) * pit;
    const float thrown = smoothstep(0.75, 1.0, away) * smoothstep(1.55, 1.05, away + (clods - 0.5) * 0.7) * pit;
    return shade * lerp(1.0, float3(0.52, 0.48, 0.44), bowl) * lerp(1.0, float3(1.18, 1.12, 1.02), thrown);
}

// Soot: ragged tongues outwards, spots past them; more hits at a spot blacken more of it.
float3 SootFactor(float2 world, float away, float2 outwards, float burn, float share, float seed)
{
    const float tongues =
        0.6 * Noise(outwards * 2.4 + 5.0, seed * 61.0) + 0.4 * Noise(outwards * 5.3 + 11.0, seed * 19.0);
    const float reach = 0.11 + 1.35 * burn + 0.6 * tongues;
    [branch]
    if (away > reach + 1.1) {
        return 1.0;
    }
    const float ragged = Cloud(world * 1.6 + 13.0, seed * 53.0);
    const float burnt =
        smoothstep(reach + 0.35, reach - 0.45, away + (ragged - 0.5) * 1.5) * saturate(0.35 + 1.1 * burn);
    const float3 soot = float3(0.43, 0.395, 0.37) + 0.16 * smoothstep(0.55, 0.8, Noise(world * 2.4 + 71.0, seed * 43.0));
    return pow(lerp(1.0, soot, burnt), share);
}

// Half of what the lit ground under the mark is multiplied with (GpuBlend::MultiplyDouble).
float4 MarkPS(MarkVertex input) : SV_Target
{
    const float away = length(input.local);
    clip(MARK_REACH - away);
    const float2 outwards = input.local / max(away, 0.05);
    float3 factor = SootFactor(input.local * input.size.x, away, outwards, input.mark.y, input.size.y, input.mark.w);
    [branch]
    if (away < 2.0) {
        const float sun = SunAt(int2(input.position.xy), ViewRect, Sun.w);
        factor *= CraterFactor(input.local, away, outwards, input.mark.x, input.mark.w, sun);
    }
    const float edge = smoothstep(MARK_REACH, MARK_REACH - 0.5, away);
    return float4(0.5 * lerp(1.0, factor, edge * input.mark.z), 1.0);
}
)hlsl";
} // namespace moho
