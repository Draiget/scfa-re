// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "CD3DDynamicTextureSheet.h"

#include "gpg/core/streams/BinaryReader.h"
#include "gpg/core/streams/Stream.h"
#include "gpg/core/utils/Global.h"
#include "gpg/gal/D3D9Utils.h"
#include "gpg/gal/Error.hpp"
// The Direct3D 9 backend is Windows-only (the Linux client, issue #255).
#if SCFA_PLATFORM_WINDOWS
#include "gpg/gal/backends/d3d9/DeviceD3D9.hpp"
#include "gpg/gal/backends/d3d9/TextureD3D9.hpp"
#endif
#include "moho/render/d3d/CD3DDevice.h"

namespace moho
{
  namespace
  {
    constexpr std::uint32_t kTextureSourceArchive = 1u;
    constexpr std::uint32_t kTextureSourceDevice = 2u;
    constexpr std::uint32_t kTextureUsageStatic = 1u;
    constexpr std::uint32_t kTextureUsageDynamic = 2u;
    constexpr std::uint32_t kDefaultMipmapLevels = 1u;
  } // namespace

  /**
   * CD3DDevice *,bool,std::uint32_t,std::uint32_t,std::uint32_t,bool Initializes list links, binds optional
   * owner-device lane, and seeds texture context fields used by the archive/device texture creation path.
   */
  CD3DDynamicTextureSheet::CD3DDynamicTextureSheet(
    CD3DDevice* const device,
    const bool archiveTextureMode,
    const std::uint32_t width,
    const std::uint32_t height,
    const std::uint32_t format,
    const bool dynamicUsage
  )
    : mLink()
    , mDevice(device)
    , mTexture()
    , mContext()
    , mArchiveTextureMode(archiveTextureMode)
    , mPad6D{}
  {
    mContext.source_ = kTextureSourceDevice;
    mContext.width_ = width;
    mContext.height_ = height;
    mContext.format_ = format;
    mContext.mipmapLevels_ = archiveTextureMode ? 0u : kDefaultMipmapLevels;
    mContext.usage_ = dynamicUsage ? kTextureUsageDynamic : kTextureUsageStatic;
  }

  /**
   * Releases retained texture/context ownership and unlinks this sheet from
   * its intrusive list.
   */
  CD3DDynamicTextureSheet::~CD3DDynamicTextureSheet()
  {
    mTexture.reset();
  }

  /**
   * Copies retained texture width/height into caller output.
   */
  moho::math::Vector3f* CD3DDynamicTextureSheet::GetDimensions(
    moho::math::Vector3f* const outDimensions
  )
  {
    if (outDimensions == nullptr) {
      return nullptr;
    }

    const gpg::gal::TextureContext* context = &mContext;
    if (auto* const texture = mTexture.get(); texture != nullptr) {
      context = texture->GetContext();
    }

    outDimensions->x = static_cast<float>(context->width_);
    outDimensions->y = static_cast<float>(context->height_);
    outDimensions->z = 0.0f;
    return outDimensions;
  }

  /**
   * Writes zeroed original-dimensions payload into caller output lane.
   */
  moho::math::Vector2i* CD3DDynamicTextureSheet::GetOriginalDimensions(
    moho::math::Vector2i* const outDimensions
  )
  {
    if (outDimensions == nullptr) {
      return nullptr;
    }

    outDimensions->x = 0;
    outDimensions->y = 0;
    return outDimensions;
  }

  /**
   * Returns retained texture byte-size metadata from wrapped texture context.
   */
  int CD3DDynamicTextureSheet::GetTextureSizeInBytes()
  {
    if (auto* const texture = mTexture.get(); texture != nullptr) {
      return static_cast<int>(texture->GetContext()->reserved0x50_);
    }
    return 0;
  }

  /**
   * boost::shared_ptr<gpg::gal::TextureD3D9> &
   *
   * Copies retained texture ownership into caller storage.
   */
  CD3DDynamicTextureSheet::TextureHandle& CD3DDynamicTextureSheet::GetTexture(
    TextureHandle& outTexture
  )
  {
    outTexture = mTexture;
    return outTexture;
  }

  /**
   * Locks the full texture level and returns mapped pitch + byte pointer.
   */
  bool CD3DDynamicTextureSheet::Lock(
    std::uint32_t* const outPitch,
    void** const outBits
  )
  {
    if (outPitch == nullptr || outBits == nullptr || mTexture.get() == nullptr) {
      return false;
    }

    const RECT fullRect{};

    auto* const context = mTexture->GetContext();
    const auto lockFlags = static_cast<int>(
      context->usage_ == kTextureUsageDynamic ? gpg::gal::MohoD3DLockFlags::Discard : gpg::gal::MohoD3DLockFlags::None
    );

    const gpg::gal::TextureLockRect lockRect = mTexture->Lock(0, fullRect, lockFlags);
    *outPitch = static_cast<std::uint32_t>(lockRect.pitch);
    *outBits = lockRect.bits;

    return true;
  }

  /**
   * Locks one caller-provided texture rectangle and returns pitch + byte pointer.
   */
  bool CD3DDynamicTextureSheet::LockRect(
    const RECT* const rect,
    std::uint32_t* const outPitch,
    void** const outBits
  )
  {
    if (rect == nullptr || outPitch == nullptr || outBits == nullptr || mTexture.get() == nullptr) {
      return false;
    }

    const gpg::gal::TextureLockRect lockRect = mTexture->Lock(0, *rect, 0);
    *outPitch = static_cast<std::uint32_t>(lockRect.pitch);
    *outBits = lockRect.bits;
    return true;
  }

  /**
   * Unlocks retained texture level 0. A gal error is fatal: the handler (try
   * over state 0) hands the error's file, line and text to `gpg::Die`.
   */
  bool CD3DDynamicTextureSheet::Unlock()
  {
    if (mTexture.get() == nullptr) {
      return false;
    }
    try {
      mTexture->Unlock(0);
    } catch (const gpg::gal::Error& error) {
      gpg::Die("%s(%d) %s", error.GetFile(), error.GetLine(), error.what());
    }
    return true;
  }

  /**
   * Reads raw texture bytes from archive and recreates the wrapped texture.
   */
  bool CD3DDynamicTextureSheet::ReadFromArchive(
    gpg::BinaryReader* const reader
  )
  {
    if (reader == nullptr) {
      return false;
    }

    std::uint32_t byteCount = 0;
    reader->Read(&byteCount, sizeof(byteCount));

    gpg::MemBuffer<char> textureBytes = gpg::AllocMemBuffer(byteCount);
    if (byteCount != 0) {
      reader->Read(textureBytes.data(), byteCount);
    }

    mContext.SetDataBuffer(textureBytes);
    mContext.source_ = kTextureSourceArchive;
    return CreateTexture();
  }

  /**
   * Saves retained texture bytes to stream, with optional byte-count prefix. A gal error while reading the texture back
   * is fatal: the handler (try over state 1) hands the error's file, line and text to `gpg::Die`.
   */
  bool CD3DDynamicTextureSheet::SaveToArchive(
    gpg::Stream* const stream,
    const bool writeSizeHeader
  )
  {
    if (stream == nullptr || mTexture.get() == nullptr) {
      return false;
    }

    gpg::MemBuffer<char> textureBytes{};
    try {
      mTexture->SaveToBuffer(&textureBytes);
    } catch (const gpg::gal::Error& error) {
      gpg::Die("%s(%d) %s", error.GetFile(), error.GetLine(), error.what());
    }

    const std::uint32_t byteCount = static_cast<std::uint32_t>(textureBytes.Size());
    if (writeSizeHeader) {
      stream->Write(byteCount);
    }

    if (byteCount != 0) {
      stream->Write(textureBytes.data(), byteCount);
    }

    return true;
  }

  /**
   * Recreates retained texture ownership from the current texture context through `gpg::gal::Texture::Create`. A gal
   * error is fatal: the handler (try over states 0..1) hands the error's file, line and text to `gpg::Die`.
   */
  bool CD3DDynamicTextureSheet::CreateTexture()
  {
    try {
      mTexture = gpg::gal::Texture::Create(mContext);
    } catch (const gpg::gal::Error& error) {
      gpg::Die("%s(%d) %s", error.GetFile(), error.GetLine(), error.what());
    }
    return true;
  }
} // namespace moho
