// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// The shaders of the merged particle draws (src/moho/particles/ParticleMerge.h), next to the ones they are written
// from: the same buckets of particles are drawn one by one and merged on a software Direct3D 11 device (WARP) and the
// two pictures compared, and the merged techniques go through the way to Direct3D 12 as far as DXC.
//
// Direct3D 11 has no texture list a shader picks from by a number that varies in a draw, so here the two functions that
// read it are a switch over a few textures; everything else is the text the game compiles.

#include <d3d11.h>
#include <d3dcompiler.h>
#include <d3d11shader.h>
#include <wrl/client.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <random>
#include <regex>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "../StockEffects.h"
#include "ParticleMergeSource.h"
#include "moho/particles/ParticleEffectPatch.h"
#include "moho/particles/ParticleMerge.h"
#include "moho/render/EffectCoverPatch.h"
#include "scfa/gal/backends/d3d11/EffectSourceD3D11.h"
#include "scfa/gal/effects/EffectRuntime.h"
#include "scfa/gal/effects/EffectText.h"

using Microsoft::WRL::ComPtr;

namespace
{
  using namespace moho::particlemerge;

  constexpr int kSize = 160;       // of the picture, in pixels
  constexpr int kTextureSize = 16; // one mip level each
  constexpr int kTextureCount = 8;
  constexpr int kInstanceFloats = 23; // of a particle, as the engine sends it

  struct Colour
  {
    float r, g, b, a;
  };

  struct TestBucket
  {
    std::string technique;
    bool drag = false;
    int texture0 = 0;
    int texture1 = 0;
    std::vector<float> particles;
  };

  void ReplaceAll(
    std::string& text,
    const std::string& from,
    const std::string& to
  )
  {
    for (std::size_t at = 0U; (at = text.find(from, at)) != std::string::npos; at += to.size()) {
      text.replace(at, from.size(), to);
    }
  }

  /** The effect with everything the engine adds to it, as `soft` says, and the merged techniques. */
  [[nodiscard]] std::string MergedSource(
    const std::string& original,
    const bool soft,
    Techniques& techniques
  )
  {
    std::string source = original;
    if (soft) {
      EXPECT_TRUE(moho::PatchParticleEffect(source).patched);
      EXPECT_TRUE(moho::effectcover::PatchParticleCover(source).patched);
    }
    EXPECT_TRUE(AddMergedParticleTechniques(source, techniques));
    return source;
  }

  /** The pass of a technique, as far as the test follows it. */
  struct Pass
  {
    std::string blend;
    std::string vertexShader; // `Name(arguments)`
    std::string pixelShader;
  };

  [[nodiscard]] Pass PassOf(
    const std::string& source,
    const std::string& technique
  )
  {
    Pass pass;
    std::smatch found;
    if (!std::regex_search(source, found, std::regex("technique\\s+" + technique + "\\s*\\{"))) {
      ADD_FAILURE() << "no technique " << technique;
      return pass;
    }
    const std::string text = source.substr(static_cast<std::size_t>(found.position()), 1000U);
    const auto first = [&](const char* const pattern) -> std::string {
      std::smatch match;
      return std::regex_search(text, match, std::regex(pattern)) ? match[1].str() : std::string();
    };
    pass.blend = first("AlphaState\\s*\\(\\s*(\\w+)");
    pass.vertexShader = first("VertexShader\\s*=\\s*compile\\s+\\w+\\s+([^;]*\\));");
    pass.pixelShader = first("PixelShader\\s*=\\s*compile\\s+\\w+\\s+([^;]*\\));");
    return pass;
  }

  /** The effect's functions without its techniques, as Direct3D 11's compiler takes them. */
  [[nodiscard]] std::string Functions(
    const std::string& source
  )
  {
    std::string text;
    std::size_t from = 0U;
    for (const auto& item : scfa::gal::effects::text::SplitItems(source)) {
      if (item.braced && item.head.starts_with("technique")) {
        text += source.substr(from, item.begin - from) + "\n";
        from = item.end;
      }
    }
    text += source.substr(from);
    text = std::regex_replace(text, std::regex(":\\s*POSITION\\s*;"), ": SV_Position;");
    text = std::regex_replace(text, std::regex(":\\s*COLOR0\\s*;"), ": SV_Target0;");
    ReplaceAll(text, "texture ScfaTextureList[48];", "Texture2D ScfaTextureList[8];\nSamplerState ScfaListSampler;");
    for (int lane = 0; lane < 2; ++lane) {
      std::string choice = "float2 dx = ddx(uv); float2 dy = ddy(uv);\n\t[forcecase] switch (index)\n\t{\n";
      for (int texture = 0; texture < kTextureCount; ++texture) {
        const std::string number = std::to_string(texture);
        choice +=
          "\tcase " + number + ": return ScfaTextureList[" + number + "].SampleGrad(ScfaListSampler, uv, dx, dy);\n";
      }
      const std::string read =
        "return ScfaTextureList[NonUniformResourceIndex(index)].Sample(scfa_smp_ParticleSampler" +
        std::to_string(lane) + ", uv);";
      EXPECT_NE(text.find(read), std::string::npos);
      ReplaceAll(text, read, choice + "\t}\n\treturn 0;");
    }
    return text;
  }

  class Gpu
  {
  public:
    Gpu()
    {
      D3D_FEATURE_LEVEL level{};
      mGood = SUCCEEDED(D3D11CreateDevice(
        nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0U, nullptr, 0U, D3D11_SDK_VERSION, &mDevice, &level, &mContext
      ));
      if (!mGood) {
        return;
      }
      std::mt19937 random(7U);
      for (auto& view : mTextures) {
        std::vector<std::uint8_t> texels(kTextureSize * kTextureSize * 4U);
        for (std::uint8_t& texel : texels) {
          texel = static_cast<std::uint8_t>(random());
        }
        view = MakeTexture(DXGI_FORMAT_R8G8B8A8_UNORM, texels.data(), kTextureSize * 4U);
      }
      const std::vector<float> depth(kTextureSize * kTextureSize, 0.963F); // 21 from the camera, amid the particles
      mDepth = MakeTexture(DXGI_FORMAT_R32_FLOAT, depth.data(), kTextureSize * 4U);
      D3D11_SAMPLER_DESC sampler{};
      sampler.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
      sampler.AddressU = sampler.AddressV = sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
      sampler.MaxLOD = D3D11_FLOAT32_MAX;
      mDevice->CreateSamplerState(&sampler, &mSampler);

      D3D11_TEXTURE2D_DESC desc{};
      desc.Width = desc.Height = kSize;
      desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1U;
      desc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
      desc.BindFlags = D3D11_BIND_RENDER_TARGET;
      mDevice->CreateTexture2D(&desc, nullptr, &mTarget);
      mDevice->CreateRenderTargetView(mTarget.Get(), nullptr, &mTargetView);
      desc.BindFlags = 0U;
      desc.Usage = D3D11_USAGE_STAGING;
      desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
      mDevice->CreateTexture2D(&desc, nullptr, &mStaging);
    }

    [[nodiscard]] bool Good() const
    {
      return mGood;
    }

    std::map<std::string, std::vector<float>> constants; // by the variable's name

    void Clear()
    {
      constexpr float kGround[4] = {0.3F, 0.4F, 0.25F, 0.5F};
      mContext->ClearRenderTargetView(mTargetView.Get(), kGround);
    }

    /** One instanced draw of quads; `textures` are the bucket's two, or the list. */
    void Draw(
      const std::string& source,
      const Pass& pass,
      const std::vector<float>& instances,
      const std::vector<int>& textures
    )
    {
      const std::string vertexSource = WithEntry(source, pass.vertexShader);
      const ComPtr<ID3DBlob> vertex = Compile(vertexSource, EntryOf(pass.vertexShader), "vs_5_0");
      const ComPtr<ID3DBlob> pixel = Compile(source, EntryOf(pass.pixelShader), "ps_5_0");
      if (vertex == nullptr || pixel == nullptr || instances.empty()) {
        return;
      }
      mContext->ClearState();
      ComPtr<ID3D11VertexShader> vertexShader;
      ComPtr<ID3D11PixelShader> pixelShader;
      mDevice->CreateVertexShader(vertex->GetBufferPointer(), vertex->GetBufferSize(), nullptr, &vertexShader);
      mDevice->CreatePixelShader(pixel->GetBufferPointer(), pixel->GetBufferSize(), nullptr, &pixelShader);
      mContext->VSSetShader(vertexShader.Get(), nullptr, 0U);
      mContext->PSSetShader(pixelShader.Get(), nullptr, 0U);
      Bind(*vertex.Get(), true, textures);
      Bind(*pixel.Get(), false, textures);

      constexpr D3D11_INPUT_ELEMENT_DESC kLayout[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"POSITION", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1},
        {"TEXCOORD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 24, D3D11_INPUT_PER_INSTANCE_DATA, 1},
        {"TEXCOORD", 2, DXGI_FORMAT_R32G32B32_FLOAT, 1, 40, D3D11_INPUT_PER_INSTANCE_DATA, 1},
        {"TEXCOORD", 3, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 52, D3D11_INPUT_PER_INSTANCE_DATA, 1},
        {"TEXCOORD", 4, DXGI_FORMAT_R32G32B32_FLOAT, 1, 68, D3D11_INPUT_PER_INSTANCE_DATA, 1},
        {"TEXCOORD", 5, DXGI_FORMAT_R32G32B32_FLOAT, 1, 80, D3D11_INPUT_PER_INSTANCE_DATA, 1},
      };
      ComPtr<ID3D11InputLayout> layout;
      ASSERT_TRUE(SUCCEEDED(mDevice->CreateInputLayout(
        kLayout, static_cast<UINT>(std::size(kLayout)), vertex->GetBufferPointer(), vertex->GetBufferSize(), &layout
      )));
      constexpr float kCorners[] = {-1, -1, 1, -1, -1, 1, 1, 1};
      const ComPtr<ID3D11Buffer> corners = MakeBuffer(kCorners, sizeof(kCorners), D3D11_BIND_VERTEX_BUFFER);
      const ComPtr<ID3D11Buffer> data =
        MakeBuffer(instances.data(), instances.size() * sizeof(float), D3D11_BIND_VERTEX_BUFFER);
      ID3D11Buffer* const buffers[] = {corners.Get(), data.Get()};
      constexpr UINT kStrides[] = {2U * sizeof(float), kInstanceFloats * sizeof(float)};
      constexpr UINT kOffsets[] = {0U, 0U};
      mContext->IASetInputLayout(layout.Get());
      mContext->IASetVertexBuffers(0U, 2U, buffers, kStrides, kOffsets);
      mContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

      const ComPtr<ID3D11BlendState> blend = MakeBlend(pass.blend);
      mContext->OMSetBlendState(blend.Get(), nullptr, 0xFFFFFFFFU);
      D3D11_RASTERIZER_DESC raster{};
      raster.FillMode = D3D11_FILL_SOLID;
      raster.CullMode = D3D11_CULL_NONE;
      raster.DepthClipEnable = TRUE;
      ComPtr<ID3D11RasterizerState> rasterizer;
      mDevice->CreateRasterizerState(&raster, &rasterizer);
      mContext->RSSetState(rasterizer.Get());
      const D3D11_VIEWPORT viewport{0.0F, 0.0F, kSize, kSize, 0.0F, 1.0F};
      mContext->RSSetViewports(1U, &viewport);
      mContext->OMSetRenderTargets(1U, mTargetView.GetAddressOf(), nullptr);
      mContext->DrawInstanced(4U, static_cast<UINT>(instances.size() / kInstanceFloats), 0U, 0U);
      mContext->ClearState();
    }

    [[nodiscard]] std::vector<Colour> Picture()
    {
      mContext->CopyResource(mStaging.Get(), mTarget.Get());
      D3D11_MAPPED_SUBRESOURCE mapped{};
      std::vector<Colour> picture;
      if (SUCCEEDED(mContext->Map(mStaging.Get(), 0U, D3D11_MAP_READ, 0U, &mapped))) {
        for (int y = 0; y < kSize; ++y) {
          const auto* const row = reinterpret_cast<const Colour*>(
            static_cast<const std::uint8_t*>(mapped.pData) + static_cast<std::size_t>(y) * mapped.RowPitch
          );
          picture.insert(picture.end(), row, row + kSize);
        }
        mContext->Unmap(mStaging.Get(), 0U);
      }
      return picture;
    }

  private:
    [[nodiscard]] static std::string EntryOf(
      const std::string& call
    )
    {
      const std::string name = call.substr(0U, call.find('('));
      std::string entry = name;
      for (const char c : call.substr(name.size())) {
        entry += c == 't' ? "_1" : (c == 'f' ? "_0" : ""); // of true and false
      }
      return entry;
    }

    /** Adds the entry point of a vertex shader called with arguments, as an effect file's `compile` makes it. */
    [[nodiscard]] static std::string WithEntry(
      const std::string& source,
      const std::string& call
    )
    {
      const std::string entry = EntryOf(call);
      const std::size_t open = call.find('(');
      const std::string arguments = call.substr(open + 1U, call.rfind(')') - open - 1U);
      if (arguments.empty()) {
        return source;
      }
      return source + "\nWORLD_OUTPUT " + entry +
        "(float2 a : POSITION0, float4 b : POSITION1, float2 c : TEXCOORD0, float4 d : TEXCOORD1, "
        "float3 e : TEXCOORD2, float4 f : TEXCOORD3, float3 g : TEXCOORD4, float3 h : TEXCOORD5)\n{\n\treturn " +
        call.substr(0U, open) + "(a, b, c, d, e, f, g, h, " + arguments + ");\n}\n";
    }

    [[nodiscard]] ComPtr<ID3DBlob> Compile(
      const std::string& source,
      const std::string& entry,
      const char* const profile
    )
    {
      ComPtr<ID3DBlob>& code = mCompiled[entry + "|" + source];
      if (code == nullptr) {
        ComPtr<ID3DBlob> errors;
        if (
          FAILED(D3DCompile(
            source.data(),
            source.size(),
            "particle",
            nullptr,
            nullptr,
            entry.c_str(),
            profile,
            D3DCOMPILE_ENABLE_BACKWARDS_COMPATIBILITY,
            0U,
            &code,
            &errors
          ))
        ) {
          ADD_FAILURE() << entry << ": " << (errors ? static_cast<const char*>(errors->GetBufferPointer()) : "?");
        }
      }
      return code;
    }

    [[nodiscard]] ComPtr<ID3D11Buffer> MakeBuffer(
      const void* const data,
      const std::size_t bytes,
      const UINT bind
    )
    {
      D3D11_BUFFER_DESC desc{};
      desc.ByteWidth = static_cast<UINT>(bytes);
      desc.BindFlags = bind;
      const D3D11_SUBRESOURCE_DATA initial{data, 0U, 0U};
      ComPtr<ID3D11Buffer> buffer;
      mDevice->CreateBuffer(&desc, &initial, &buffer);
      return buffer;
    }

    [[nodiscard]] ComPtr<ID3D11ShaderResourceView> MakeTexture(
      const DXGI_FORMAT format,
      const void* const data,
      const UINT pitch
    )
    {
      D3D11_TEXTURE2D_DESC desc{};
      desc.Width = desc.Height = kTextureSize;
      desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1U;
      desc.Format = format;
      desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
      const D3D11_SUBRESOURCE_DATA initial{data, pitch, 0U};
      ComPtr<ID3D11Texture2D> texture;
      ComPtr<ID3D11ShaderResourceView> view;
      mDevice->CreateTexture2D(&desc, &initial, &texture);
      mDevice->CreateShaderResourceView(texture.Get(), nullptr, &view);
      return view;
    }

    [[nodiscard]] ComPtr<ID3D11BlendState> MakeBlend(
      const std::string& name
    )
    {
      struct Known
      {
        const char* name;
        D3D11_BLEND source;
        D3D11_BLEND destination;
        UINT8 mask;
      };
      constexpr Known kKnown[] = {
        {"AlphaBlend_SrcAlpha_InvSrcAlpha_Write_RGB", D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_INV_SRC_ALPHA, 7U},
        {"AlphaBlend_Zero_InvSrcColor", D3D11_BLEND_ZERO, D3D11_BLEND_INV_SRC_COLOR, 15U},
        {"AlphaBlend_InvDestColor_InvSrcColor", D3D11_BLEND_INV_DEST_COLOR, D3D11_BLEND_INV_SRC_COLOR, 15U},
        {"AlphaBlend_SrcAlpha_One", D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_ONE, 15U},
        {"AlphaBlend_SrcAlpha_One_Write_RGB", D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_ONE, 7U},
        {"AlphaBlend_One_InvSrcAlpha_Write_RGB", D3D11_BLEND_ONE, D3D11_BLEND_INV_SRC_ALPHA, 7U},
      };
      const Known* const known = std::find_if(std::begin(kKnown), std::end(kKnown), [&](const Known& one) {
        return name == one.name;
      });
      ComPtr<ID3D11BlendState> state;
      if (known == std::end(kKnown)) {
        ADD_FAILURE() << "blend " << name << " not known";
        return state;
      }
      D3D11_BLEND_DESC desc{};
      D3D11_RENDER_TARGET_BLEND_DESC& target = desc.RenderTarget[0];
      target.BlendEnable = TRUE;
      target.SrcBlend = known->source;
      target.DestBlend = known->destination;
      target.BlendOp = target.BlendOpAlpha = D3D11_BLEND_OP_ADD;
      target.SrcBlendAlpha = D3D11_BLEND_ONE;
      target.DestBlendAlpha = D3D11_BLEND_ONE;
      target.RenderTargetWriteMask = known->mask;
      mDevice->CreateBlendState(&desc, &state);
      return state;
    }

    /** Puts the constants, textures and samplers where the compiled shader wants them. */
    void Bind(
      ID3DBlob& code,
      const bool vertex,
      const std::vector<int>& textures
    )
    {
      ComPtr<ID3D11ShaderReflection> reflection;
      ASSERT_TRUE(SUCCEEDED(D3DReflect(code.GetBufferPointer(), code.GetBufferSize(), IID_PPV_ARGS(&reflection))));
      D3D11_SHADER_DESC shader{};
      reflection->GetDesc(&shader);
      for (UINT index = 0U; index < shader.BoundResources; ++index) {
        D3D11_SHADER_INPUT_BIND_DESC bound{};
        reflection->GetResourceBindingDesc(index, &bound);
        const std::string name = bound.Name;
        if (bound.Type == D3D_SIT_CBUFFER) {
          BindConstants(*reflection->GetConstantBufferByName(bound.Name), bound.BindPoint, vertex);
        } else if (bound.Type == D3D_SIT_SAMPLER) {
          ASSERT_FALSE(vertex);
          mContext->PSSetSamplers(bound.BindPoint, 1U, mSampler.GetAddressOf());
        } else if (bound.Type == D3D_SIT_TEXTURE) {
          ASSERT_FALSE(vertex);
          for (UINT place = 0U; place < bound.BindCount; ++place) {
            ID3D11ShaderResourceView* view = mDepth.Get();
            if (name.starts_with("ScfaTextureList")) {
              const std::size_t bracket = name.find('[');
              const std::size_t at =
                place + (bracket != std::string::npos ? std::stoul(name.substr(bracket + 1U)) : 0U);
              view = at < textures.size() ? mTextures[static_cast<std::size_t>(textures[at])].Get() : nullptr;
            } else if (name.starts_with("Particle")) {
              view = mTextures[static_cast<std::size_t>(textures[name.contains('1') ? 1U : 0U])].Get();
            } else {
              ASSERT_TRUE(name.contains("Depth")) << name;
            }
            mContext->PSSetShaderResources(bound.BindPoint + place, 1U, &view);
          }
        }
      }
    }

    void BindConstants(
      ID3D11ShaderReflectionConstantBuffer& buffer,
      const UINT slot,
      const bool vertex
    )
    {
      D3D11_SHADER_BUFFER_DESC desc{};
      buffer.GetDesc(&desc);
      std::vector<std::uint8_t> bytes(desc.Size);
      for (UINT index = 0U; index < desc.Variables; ++index) {
        D3D11_SHADER_VARIABLE_DESC variable{};
        buffer.GetVariableByIndex(index)->GetDesc(&variable);
        if (variable.DefaultValue != nullptr) {
          std::memcpy(bytes.data() + variable.StartOffset, variable.DefaultValue, variable.Size);
        }
        const auto value = constants.find(variable.Name);
        if (value != constants.end()) {
          std::memcpy(
            bytes.data() + variable.StartOffset,
            value->second.data(),
            std::min<std::size_t>(variable.Size, value->second.size() * sizeof(float))
          );
        }
      }
      const ComPtr<ID3D11Buffer> made = MakeBuffer(bytes.data(), bytes.size(), D3D11_BIND_CONSTANT_BUFFER);
      if (vertex) {
        mContext->VSSetConstantBuffers(slot, 1U, made.GetAddressOf());
      } else {
        mContext->PSSetConstantBuffers(slot, 1U, made.GetAddressOf());
      }
    }

    bool mGood = false;
    ComPtr<ID3D11Device> mDevice;
    ComPtr<ID3D11DeviceContext> mContext;
    ComPtr<ID3D11Texture2D> mTarget;
    ComPtr<ID3D11Texture2D> mStaging;
    ComPtr<ID3D11RenderTargetView> mTargetView;
    ComPtr<ID3D11SamplerState> mSampler;
    std::array<ComPtr<ID3D11ShaderResourceView>, kTextureCount> mTextures;
    ComPtr<ID3D11ShaderResourceView> mDepth;
    std::map<std::string, ComPtr<ID3DBlob>> mCompiled;
  };

  /** The matrices, in the columns the compiler lays them out in: a camera that looks along -z from above. */
  void SetCamera(
    Gpu& gpu
  )
  {
    using Matrix = std::array<std::array<float, 4>, 4>; // rows, for row vectors
    const auto times = [](const Matrix& a, const Matrix& b) {
      Matrix c{};
      for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
          for (int k = 0; k < 4; ++k) {
            c[row][column] += a[row][k] * b[k][column];
          }
        }
      }
      return c;
    };
    const auto columns = [](const Matrix& m) {
      std::vector<float> out;
      for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 4; ++row) {
          out.push_back(m[row][column]);
        }
      }
      return out;
    };
    const float c = std::cos(0.7F);
    const float s = std::sin(0.7F);
    const Matrix view{{{1, 0, 0, 0}, {0, c, s, 0}, {0, -s, c, 0}, {0, 0, -20, 1}}};
    const Matrix inverse{{{1, 0, 0, 0}, {0, c, -s, 0}, {0, s, c, 0}, {0, 20 * s, 20 * c, 1}}};
    const float nearest = 1.0F;
    const float farthest = 100.0F;
    const float depth = farthest / (nearest - farthest);
    const Matrix projection{{{2, 0, 0, 0}, {0, 2, 0, 0}, {0, 0, depth, -1}, {0, 0, nearest * depth, 0}}};
    gpu.constants["ViewMatrix"] = columns(view);
    gpu.constants["InverseViewMatrix"] = columns(inverse);
    gpu.constants["Projection"] = columns(projection);
    gpu.constants["WorldToProjection"] = columns(times(view, projection));
    gpu.constants["time"] = {10.0F};
    gpu.constants["SoftParams"] = {3.0F, 1.0F, 1.0F / 256.0F, 0.0F};
    gpu.constants["LRScene"] = {kSize, kSize, 1.0F / kSize, 1.0F / kSize};
    gpu.constants["FlashParams"] = {0.3F, 2.5F, 6.0F, 0.0F};
    gpu.constants["HdrCover"] = {0.6F, 0.0F, 0.0F, 0.0F};
  }

  [[nodiscard]] std::vector<float> Particles(
    std::mt19937& random,
    const int count
  )
  {
    std::uniform_real_distribution<float> unit(-1.0F, 1.0F);
    std::vector<float> values;
    for (int index = 0; index < count; ++index) {
      const float lifetime = 4.0F + 3.0F * std::fabs(unit(random));
      const float resistance = 0.3F + 0.2F * unit(random);
      values.insert(
        values.end(),
        {
          6.0F * unit(random), // position and angle
          4.0F * unit(random),
          6.0F * unit(random),
          3.0F * unit(random),
          1.2F + 0.8F * unit(random), // size, and what it gains
          0.1F * unit(random),
          0.8F * unit(random), // velocity and turning
          0.8F * unit(random),
          0.8F * unit(random),
          0.3F * unit(random),
          0.1F * unit(random), // acceleration
          0.1F * unit(random),
          0.1F * unit(random),
          8.0F + 2.0F * unit(random), // birth, some have ended by now
          lifetime,
          0.9F, // frames, and the width of one
          0.25F,
          0.5F * std::fabs(unit(random)), // texture row, ramp row, height of a row
          std::fabs(unit(random)),
          0.5F,
          resistance,
          1.0F / resistance,
          1.0F / (resistance * resistance),
        }
      );
    }
    return values;
  }

  /** Draws the buckets one by one and merged, and compares; `draws` is how many merged draws there were. */
  void ComparePictures(
    Gpu& gpu,
    const std::string& original,
    const std::vector<TestBucket>& buckets,
    const bool soft,
    std::size_t& draws
  )
  {
    Techniques techniques;
    const std::string source = MergedSource(original, soft, techniques);
    const std::string functions = Functions(source);

    gpu.Clear();
    const std::vector<Colour> ground = gpu.Picture();
    for (const TestBucket& bucket : buckets) {
      const std::int32_t drag = bucket.drag ? 1 : 0;
      gpu.constants["DragEnabled"].resize(1U);
      std::memcpy(gpu.constants["DragEnabled"].data(), &drag, sizeof(drag));
      gpu.Draw(functions, PassOf(source, bucket.technique), bucket.particles, {bucket.texture0, bucket.texture1});
    }
    const std::vector<Colour> single = gpu.Picture();

    std::vector<Candidate> candidates;
    char addresses[kTextureCount]{};
    for (const TestBucket& bucket : buckets) {
      const Variant* const variant = techniques.Find(bucket.technique);
      ASSERT_NE(variant, nullptr) << bucket.technique;
      candidates.push_back(
        Candidate{
          variant->family,
          variant->flags | (bucket.drag ? kDrag : 0U),
          &addresses[bucket.texture0],
          &addresses[bucket.texture1],
          static_cast<std::uint32_t>(bucket.particles.size() / kInstanceFloats),
          true,
        }
      );
    }
    gpu.constants["DragEnabled"] = {std::nanf("")}; // the merged shaders don't read it
    gpu.Clear();
    draws = 0U;
    Group group;
    for (std::uint32_t first = 0U; first < candidates.size(); first = group.end) {
      MakeGroup(candidates, first, group);
      std::vector<float> particles;
      for (std::uint32_t index = group.first; index < group.end; ++index) {
        particles.insert(particles.end(), buckets[index].particles.begin(), buckets[index].particles.end());
      }
      std::vector<int> textures;
      for (std::uint32_t index = 0U; index < group.textures; ++index) {
        const TestBucket& from = buckets[group.sources[index].candidate];
        textures.push_back(group.sources[index].ramp ? from.texture1 : from.texture0);
      }
      gpu.constants["ScfaMergeRuns"].assign(group.table.begin(), group.table.end());
      gpu.Draw(
        functions, PassOf(source, techniques.families[static_cast<std::size_t>(group.family)]), particles, textures
      );
      ++draws;
    }
    const std::vector<Colour> merged = gpu.Picture();

    ASSERT_EQ(single.size(), merged.size());
    ASSERT_FALSE(single.empty());
    std::size_t drawn = 0U;
    std::size_t differing = 0U;
    float largest = 0.0F;
    for (std::size_t pixel = 0U; pixel < single.size(); ++pixel) {
      const auto away = [](const Colour& a, const Colour& b) {
        const float most =
          std::max({std::fabs(a.r - b.r), std::fabs(a.g - b.g), std::fabs(a.b - b.b), std::fabs(a.a - b.a)});
        return std::isfinite(most) ? most : 1.0e9F;
      };
      drawn += away(single[pixel], ground[pixel]) > 0.02F ? 1U : 0U;
      const float difference = away(single[pixel], merged[pixel]);
      differing += difference > 0.0F ? 1U : 0U;
      largest = std::max(largest, difference);
    }
    std::printf(
      "%zu buckets, %zu merged draws: %zu of %zu pixels drawn, %zu differ, by %g at most\n",
      buckets.size(),
      draws,
      drawn,
      single.size(),
      differing,
      static_cast<double>(largest)
    );
    EXPECT_GT(drawn, single.size() / 10U);
    EXPECT_LT(largest, 1.0F / 1024.0F);
  }

  /** Buckets of every technique in `names`, those of one blend next to each other, as the engine sorts them. */
  [[nodiscard]] std::vector<TestBucket> Scene(
    const std::vector<std::string>& names,
    const int particles
  )
  {
    std::mt19937 random(11U);
    std::vector<TestBucket> buckets;
    for (const std::string& name : names) {
      for (const bool drag : {false, true}) {
        buckets.push_back(
          TestBucket{
            name,
            drag,
            static_cast<int>(random() % kTextureCount),
            static_cast<int>(random() % kTextureCount),
            Particles(random, 1 + static_cast<int>(random() % static_cast<unsigned>(particles))),
          }
        );
      }
    }
    return buckets;
  }

  [[nodiscard]] std::vector<std::string> Names(
    const std::vector<std::string>& tags,
    const std::vector<std::string>& endings
  )
  {
    std::vector<std::string> names;
    for (const std::string& ending : endings) {
      for (const std::string& tag : tags) {
        names.push_back(tag + ending);
      }
    }
    return names;
  }

  const std::vector<std::string> kOwnTags{
    "TRamp",
    "TRampAnimate",
    "TRampFlat",
    "TRampAlign",
    "TRampAnimateAlignToBone",
  };
  const std::vector<std::string> kStockTags{
    "TRamp",
    "TRampAnimate",
    "TRampAlign",
    "TRampAnimateAlign",
    "TRampAnimateAlignToBone",
    "TRampAlignToBone",
    "TRampFlat",
    "TRampAnimateFlat",
  };

  void CompareAll(
    const std::string& original,
    const std::vector<std::string>& tags
  )
  {
    Gpu gpu;
    ASSERT_TRUE(gpu.Good()) << "no WARP device";
    SetCamera(gpu);
    std::size_t draws = 0U;
    const std::vector<std::string> plain{
      "_ALPHABLEND",
      "_MODULATEINVERSE",
      "_MODULATE2XINVERSE",
      "_ADD",
      "_PREMODALPHA",
    };
    {
      SCOPED_TRACE("the file's own shaders");
      ComparePictures(gpu, original, Scene(Names(tags, plain), 6), false, draws);
      EXPECT_LT(draws, 2U * tags.size() * plain.size() / 2U);
    }
    {
      SCOPED_TRACE("soft particles");
      ComparePictures(gpu, original, Scene(Names(tags, plain), 6), true, draws);
    }
    {
      SCOPED_TRACE("over a bright frame");
      ComparePictures(
        gpu,
        original,
        Scene(Names(tags, {"_ALPHABLEND", "_MODULATE2XINVERSE_HDR", "_ADD_HDR", "_PREMODALPHA"}), 6),
        true,
        draws
      );
    }
    for (const std::string& name : Names(tags, plain)) {
      SCOPED_TRACE(name + " alone");
      ComparePictures(gpu, original, Scene({name, name, name}, 24), true, draws);
    }
  }

  /** The merged techniques of `original` on their way to Direct3D 12, up to compiled shaders. */
  void CompileMerged(
    const std::string& original,
    const bool soft
  )
  {
    Techniques techniques;
    // Every state is its own on Direct3D 12 as well; here they only have to parse.
    const std::string source = "#define AlphaState(name)\n#define DepthState(name)\n#define RasterizerState(name)\n" +
      MergedSource(original, soft, techniques);
    ComPtr<ID3DBlob> preprocessed;
    ComPtr<ID3DBlob> errors;
    ASSERT_TRUE(
      SUCCEEDED(D3DPreprocess(source.data(), source.size(), "particle.fx", nullptr, nullptr, &preprocessed, &errors))
    ) << (errors ? static_cast<const char*>(errors->GetBufferPointer()) : "?");
    const std::string_view text(
      static_cast<const char*>(preprocessed->GetBufferPointer()), preprocessed->GetBufferSize() - 1U
    );
    auto translated = scfa::gal::d3d11::TranslateEffectSource(text, true, {});
    using scfa::gal::effects::EffectProgram;
    const auto program = std::make_shared<EffectProgram>(
      "particle.fx", std::move(translated.source), scfa::gal::effects::ShaderTarget::Dxil, source
    );
    EXPECT_EQ(program->Modern().textureList, kMaxTextures);
    const auto& described = program->Description().techniques;
    std::size_t compiled = 0U;
    for (std::uint32_t index = 0U; index < described.size(); ++index) {
      const bool merged = std::find(techniques.families.begin(), techniques.families.end(), described[index].name) !=
        techniques.families.end();
      if (!merged && !described[index].name.starts_with("TRamp_")) {
        continue;
      }
      const auto& entries = program->Entries(index, 0U);
      std::uint64_t slots = 0U;
      for (const std::int32_t entry : {entries.vertex, entries.pixel}) {
        ASSERT_GE(entry, 0) << described[index].name;
        const auto& shader = program->Shader(static_cast<std::uint32_t>(entry));
        EXPECT_TRUE(shader.succeeded) << described[index].name;
        slots |= shader.textureSlots;
      }
      EXPECT_EQ((slots >> scfa::gal::effects::kTextureListSlot) != 0U, merged) << described[index].name;
      compiled += merged ? 1U : 0U;
    }
    EXPECT_EQ(compiled, techniques.families.size());
  }
} // namespace

TEST(
  ParticleMergeShaders,
  TheSamePictureAsBucketByBucket
)
{
  CompareAll(particle_merge::Source(), kOwnTags);
}

TEST(
  ParticleMergeShaders,
  TheSamePictureWithTheGamesShaders
)
{
  const std::string original = stock_effects::Read("particle.fx");
  if (original.empty()) {
    GTEST_SKIP() << stock_effects::kNoFolder;
  }
  CompareAll(original, kStockTags);
}

TEST(
  ParticleMergeShaders,
  CompileForDirect3D12
)
{
  CompileMerged(particle_merge::Source(), false);
  CompileMerged(particle_merge::Source(), true);
}

TEST(
  ParticleMergeShaders,
  TheGamesShadersCompileForDirect3D12
)
{
  const std::string original = stock_effects::Read("particle.fx");
  if (original.empty()) {
    GTEST_SKIP() << stock_effects::kNoFolder;
  }
  CompileMerged(original, false);
  CompileMerged(original, true);
}
