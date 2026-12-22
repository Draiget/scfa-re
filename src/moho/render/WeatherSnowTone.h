// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

// Added in our engine implementation: the snow colour both snow passes write (the ground's TWeatherSnow and the units'
// layer in the weather surface pass), as HLSL text each shader source includes.

// When the HDR pass's curve follows (`packedCurve`: the curve x 1000, the exposure x 100, the roll-off's knee; 0 when
// no curve follows), the light that comes out of it as colour `c`: the curve squeezed sunlit snow, near white, to half
// its relief or less.
#define SCFA_WEATHER_SNOW_DISPLAY_HLSL                                                                                 \
  R"hlsl(
float3 WeatherSnowDisplay(float3 c, float packedCurve)
{
    // One return at the end: Direct3D 9's effect compiler refuses a return inside an if.
    float3 result = c;
    if (packedCurve > 0.5) {
        float curve = floor(packedCurve / 1000.0);
        float exposure = floor(fmod(packedCurve, 1000.0)) / 100.0;
        float knee = frac(packedCurve);
        float3 target = pow(saturate(c), 2.2);
        float3 linearLight = target;
        if (curve > 1.5) {
            // The roll-off: unchanged below the knee, then knee + span (1 - e^(-over / span)).
            float span = 1.0 - knee;
            float3 over = max(min(target, knee + span * 0.98) - knee, 0.0);
            linearLight = min(target, knee) - span * log(1.0 - over / span);
        } else {
            // The film curve, x (2.51 x + 0.03) / (x (2.43 x + 0.59) + 0.14) of 1.1 x the light, solved for x.
            float3 t = min(target, 0.98);
            float3 a = 2.51 - 2.43 * t;
            float3 b = 0.03 - 0.59 * t;
            linearLight = (-b + sqrt(b * b + 0.56 * a * t)) / (2.0 * a) / 1.1;
        }
        result = pow(max(linearLight / exposure, 0.0), 1.0 / 2.2);
    }
    return result;
}
)hlsl"
