// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdio>
#include <stdexcept>

#include <memory>
#include "scfa/core/containers/String.h"
#include "lua/LuaObject.h"
#include "legacy/containers/String.h"
#include "moho/misc/ISaveRequest.h"

namespace scfa
{
  class WriteArchive;
}

namespace moho
{
  /**
   * Closes `FILE*` handles owned by save-request shared pointers.
   */
  struct SFileStarCloser
  {
    static void operator()(std::FILE* file) noexcept;
  };

  /**
   * Exception payload used by legacy save/load codepaths.
   */
  class SaveLoadError : public std::runtime_error
  {
  public:
    /**
     * Builds the formatted runtime-error message and stores the raw save/load
     * message fragment for later reporting.
     */
    explicit SaveLoadError(const char* message);

    /**
     * Copies base exception payload and duplicated save/load message fragment.
     */
    SaveLoadError(const SaveLoadError& other);

    /**
     * Releases saved message storage then tears down `std::runtime_error`
     * and `std::exception` lanes.
     */
    ~SaveLoadError() noexcept override;

    [[nodiscard]] const fa::string& GetRawMessage() const noexcept;

  private:
    fa::string mRawMessage;
  };

  /**
   * Concrete save-game request object consumed by sim dispatch/save loop.
   *
   * Base: `ISaveRequest`
   * Size: 0x5C
   */
  class CSaveGameRequestImpl final : public ISaveRequest
  {
  public:
    /**
     * Returns the write archive that receives serialized sim data.
     */
    scfa::WriteArchive* GetArchive() override;

    /**
     * Finalizes save output, writes fixed file header payload, and dispatches
     * completion callback state.
     */
    void Save(const SSaveGameDispatchData& data) override;

    /**
     * Initializes one save request object, opens `<savePath>.NEW`, writes the
     * placeholder file header block, and serializes `SSavedGameHeader`.
     */
    CSaveGameRequestImpl(scfa::StrArg savePath, scfa::StrArg sessionName, const LuaPlus::LuaObject& completionCallback);

    /**
     * Releases active write archive, shared file handle, and callback/string fields.
     */
    ~CSaveGameRequestImpl();

  private:
    fa::string mSavePath;                   // +0x04
    fa::string mSessionName;                // +0x20
    LuaPlus::LuaObject mCompletionCallback; // +0x3C
    std::shared_ptr<std::FILE> mFile;       // +0x50
    scfa::WriteArchive* mArchive = nullptr; // +0x58
  };

  SCFA_LAYOUT_ASSERT(sizeof(std::shared_ptr<std::FILE>) == 0x8, "shared_ptr<FILE> size must be 0x8");
  SCFA_LAYOUT_ASSERT(sizeof(CSaveGameRequestImpl) == 0x5C, "CSaveGameRequestImpl size must be 0x5C");
} // namespace moho
