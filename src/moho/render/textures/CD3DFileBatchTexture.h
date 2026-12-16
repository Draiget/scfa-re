// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include <memory>
#include "scfa/core/containers/String.h"
#include "legacy/containers/String.h"
#include "moho/render/textures/CD3DRawBatchTexture.h"

namespace moho
{
  class CD3DFileBatchTexture final : public CD3DRawBatchTexture
  {
  public:
    /**
     * boost::shared_ptr<moho::SBatchTextureData>,unsigned int,std::string const &
     *
     * Constructs one file-backed raw batch texture and stores the lookup filename.
     */
    CD3DFileBatchTexture(const DataHandle& data, std::uint32_t border, const fa::string& filename);

    /**
     * Releases owned filename storage and runs base raw-batch-texture teardown.
     */
    ~CD3DFileBatchTexture() override;

    /**
     * Returns whether this file texture is currently marked for deferred delete.
     */
    [[nodiscard]] bool CanDelete() const;

    /**
     * Marks this texture as eligible for deferred delete on close.
     */
    void MarkCanDelete();

    /**
     * Clears deferred-delete mark so this texture can be reused.
     */
    void ClearCanDelete();

    /**
     * Returns the stored filename key used by the texture cache.
     */
    [[nodiscard]] const fa::string& GetFilename() const;

    /**
     * Custom shared-pointer close callback that either defers deletion into the
     * file-texture retain queue or finalizes destruction.
     */
    static void OnClose(CD3DFileBatchTexture* texture);

  public:
    fa::string mFilename;    // +0x28
    bool mCanDelete = false; // +0x44
  };

  /**
   * Startup thunk that materializes the global file-texture lookup map storage.
   */
  void register_mTextureMap();

  /**
   * Startup thunk that materializes the global file-texture retain queue storage.
   */
  void register_sFileTextures();

  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DFileBatchTexture, mFilename) == 0x28,
    "CD3DFileBatchTexture::mFilename offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CD3DFileBatchTexture, mCanDelete) == 0x44,
    "CD3DFileBatchTexture::mCanDelete offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CD3DFileBatchTexture) == 0x48, "CD3DFileBatchTexture size must be 0x48");
} // namespace moho
