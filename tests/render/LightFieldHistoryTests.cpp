// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Host tests of LightFieldHistory.h's HLSL on a software Direct3D 11 device (WARP): 4096 cells, each of whose four
// random rays a frame is blocked or not, as in the light field.

#define NOMINMAX
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "moho/render/lights/LightFieldHistory.h"

using Microsoft::WRL::ComPtr;

namespace
{
  constexpr std::uint32_t kCells = 4096U;

  // FRAMES of a cell whose rays get through with the chance OPEN; from frame TURNS on it has OPEN_THEN, and its light
  // goes to LIGHT_THEN within RAMP frames. SETTLING frames from there on average over MOST_SETTLING frames.
  constexpr char kRun[] = R"HLSL(
RWStructuredBuffer<float2> Out : register(u0); // the visibility after the last frame, and after the one before it

float Rand(uint cell, uint frame, uint ray)
{
    uint v = (cell * 2654435761u) ^ (frame * 40503u + ray * 7919u);
    v = v * 747796405u + 2891336453u;
    v = ((v >> ((v >> 28u) + 4u)) ^ v) * 277803737u;
    return (float)(((v >> 22u) ^ v) & 0xFFFFFFu) / 16777216.0;
}

[numthreads(64, 1, 1)]
void Main(uint3 id : SV_DispatchThreadID)
{
    uint kept = 0u;
    float last = 0.0;
    [loop] for (uint frame = 0u; frame < FRAMES; ++frame)
    {
        last = FieldKeptVisibility(kept);
        bool turned = frame >= TURNS;
        float found = 0.0;
        [loop] for (uint ray = 0u; ray < 4u; ++ray)
        {
            found += Rand(id.x, frame, ray) < (turned ? OPEN_THEN : OPEN) ? 0.25 : 0.0;
        }
        float light = pow(LIGHT_THEN, saturate(((float)frame - TURNS + 1.0) / RAMP));
        bool settling = frame >= TURNS && frame < TURNS + SETTLING;
        kept = KeepFieldVisibility(kept, frame != 0u, found, light, settling ? MOST_SETTLING : MOST);
    }
    Out[id.x] = float2(FieldKeptVisibility(kept), last);
}
)HLSL";

  struct Run
  {
    int frames = 1;
    float open = 0.5f;
    float most = moho::lights::kFieldFramesStill;
    int turns = 100000;
    float lightThen = 1.0f;
    float openThen = 0.5f;
    int ramp = 1;
    int settling = 0;
  };

  struct Result
  {
    float mean = 0.0f;
    float spread = 0.0f; // standard deviation between the cells
    float step = 0.0f;   // the most a cell changed in the last frame
  };

  [[nodiscard]] Result Play(
    const Run& run
  )
  {
    static ComPtr<ID3D11Device> device;
    static ComPtr<ID3D11DeviceContext> context;
    if (device == nullptr) {
      const D3D_FEATURE_LEVEL level = D3D_FEATURE_LEVEL_11_0;
      EXPECT_TRUE(SUCCEEDED(D3D11CreateDevice(
        nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0U, &level, 1U, D3D11_SDK_VERSION, &device, nullptr, &context
      )));
      if (device == nullptr) {
        return {};
      }
    }
    const auto define = [](const char* const name, const auto value) {
      return std::string("#define ") + name + " " + std::to_string(value) + "\n";
    };
    const std::string source = define("FRAMES", run.frames) + define("OPEN", run.open) + define("MOST", run.most) +
      define("TURNS", run.turns) + define("LIGHT_THEN", run.lightThen) + define("OPEN_THEN", run.openThen) +
      define("RAMP", run.ramp) + define("SETTLING", run.settling) +
      define("MOST_SETTLING", moho::lights::kFieldFramesMoving) + moho::lights::kFieldHistorySource + kRun;
    ComPtr<ID3DBlob> code;
    ComPtr<ID3DBlob> errors;
    const HRESULT compiled =
      D3DCompile(source.data(), source.size(), nullptr, nullptr, nullptr, "Main", "cs_5_0", 0U, 0U, &code, &errors);
    EXPECT_TRUE(SUCCEEDED(compiled)) << (errors ? static_cast<const char*>(errors->GetBufferPointer()) : "");
    ComPtr<ID3D11ComputeShader> shader;
    if (
      FAILED(compiled) ||
      FAILED(device->CreateComputeShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &shader))
    ) {
      return {};
    }
    D3D11_BUFFER_DESC desc{};
    desc.ByteWidth = kCells * 8U;
    desc.BindFlags = D3D11_BIND_UNORDERED_ACCESS;
    desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    desc.StructureByteStride = 8U;
    ComPtr<ID3D11Buffer> buffer;
    ComPtr<ID3D11Buffer> read;
    ComPtr<ID3D11UnorderedAccessView> view;
    EXPECT_TRUE(SUCCEEDED(device->CreateBuffer(&desc, nullptr, &buffer)));
    EXPECT_TRUE(SUCCEEDED(device->CreateUnorderedAccessView(buffer.Get(), nullptr, &view)));
    desc.BindFlags = 0U;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    EXPECT_TRUE(SUCCEEDED(device->CreateBuffer(&desc, nullptr, &read)));
    ID3D11UnorderedAccessView* const views[] = {view.Get()};
    context->CSSetShader(shader.Get(), nullptr, 0U);
    context->CSSetUnorderedAccessViews(0U, 1U, views, nullptr);
    context->Dispatch(kCells / 64U, 1U, 1U);
    context->CopyResource(read.Get(), buffer.Get());
    D3D11_MAPPED_SUBRESOURCE mapped{};
    if (FAILED(context->Map(read.Get(), 0U, D3D11_MAP_READ, 0U, &mapped))) {
      ADD_FAILURE() << "the result can't be read";
      return {};
    }
    std::vector<float> values(kCells * 2U);
    std::memcpy(values.data(), mapped.pData, values.size() * sizeof(float));
    context->Unmap(read.Get(), 0U);
    Result result;
    double sum = 0.0;
    double squares = 0.0;
    for (std::uint32_t cell = 0U; cell < kCells; ++cell) {
      const float vis = values[cell * 2U];
      sum += vis;
      squares += static_cast<double>(vis) * vis;
      result.step = std::max(result.step, std::fabs(vis - values[cell * 2U + 1U]));
    }
    const double mean = sum / kCells;
    result.mean = static_cast<float>(mean);
    result.spread = static_cast<float>(std::sqrt(std::max(squares / kCells - mean * mean, 0.0)));
    return result;
  }

  TEST(
    LightFieldHistory,
    AStillSceneComesToRest
  )
  {
    // the old fixed quarter of each new frame left a spread of 0.095 and steps of up to 0.12 for ever
    const Result rest = Play({.frames = 300});
    EXPECT_NEAR(rest.mean, 0.5f, 0.01f);
    EXPECT_LT(rest.spread, 0.02f);
    EXPECT_LT(rest.step, 0.003f);
  }

  TEST(
    LightFieldHistory,
    MovingUnitsLeaveLessNoiseThanBefore
  )
  {
    const Result moving = Play({.frames = 300, .most = moho::lights::kFieldFramesMoving});
    EXPECT_NEAR(moving.mean, 0.5f, 0.01f);
    EXPECT_LT(moving.spread, 0.05f);
    EXPECT_LT(moving.step, 0.04f);
  }

  TEST(
    LightFieldHistory,
    AFlashIsNotLate
  )
  {
    // light eight times as strong from elsewhere, all of it blocked: the first frame of it counts alone
    const Result flash = Play({.frames = 201, .open = 1.0f, .turns = 200, .lightThen = 8.0f, .openThen = 0.0f});
    EXPECT_LT(flash.mean, 0.01f);
    // light that is half as strong again: most of the way within eight frames
    const Result grown = Play({.frames = 208, .open = 1.0f, .turns = 200, .lightThen = 1.5f, .openThen = 0.0f});
    EXPECT_LT(grown.mean, 0.35f);
  }

  TEST(
    LightFieldHistory,
    AUnitWalkingInStillLightCastsItsShadowSoon
  )
  {
    const Result shaded =
      Play({.frames = 230, .open = 1.0f, .most = moho::lights::kFieldFramesMoving, .turns = 200, .openThen = 0.0f});
    EXPECT_LT(shaded.mean, 0.2f);
  }

  TEST(
    LightFieldHistory,
    TheShadowOfAUnitThatDiedLeavesWithIt
  )
  {
    // one frame differs, the scene is still from then on: the short average has to outlast the old shadow
    const Result gone = Play({
      .frames = 200 + moho::lights::kFieldFramesSettling,
      .open = 0.0f,
      .turns = 200,
      .openThen = 1.0f,
      .settling = moho::lights::kFieldFramesSettling,
    });
    EXPECT_GT(gone.mean, 0.93f);
  }

  TEST(
    LightFieldHistory,
    LightThatGrowsSlowlyBringsItsOwnShadow
  )
  {
    for (const int ramp : {30, 60, 120, 240}) {
      const Result grown =
        Play({.frames = 200 + ramp, .open = 1.0f, .turns = 200, .lightThen = 8.0f, .openThen = 0.0f, .ramp = ramp});
      EXPECT_LT(grown.mean, 0.05f) << "over " << ramp << " frames";
    }
  }

  TEST(
    LightFieldHistory,
    ACellThatWasDarkStartsWithTheFirstLight
  )
  {
    const Result lit = Play({.frames = 1, .open = 0.0f});
    EXPECT_FLOAT_EQ(lit.mean, 0.0f);
  }
} // namespace
