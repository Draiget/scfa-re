// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>

#include "scfa/core/containers/String.h"
#include "scfa/core/streams/MemBufferStream.h"
#include "scfa/gal/EffectMacro.hpp"
#include "legacy/containers/Vector.h"

namespace scfa::gal
{

  class EffectContext
  {
  public:
    /**
     * Initializes effect-context source/cache paths, source-buffer ownership,
     * and macro-vector lanes to empty defaults.
     */
    EffectContext();

    /**
     * Copies effect-context source/cache paths, source-buffer shared-count
     * ownership, and macro-vector lanes from another context.
     */
    EffectContext(const EffectContext& other);

    /**
     * Member-wise assignment behind a self-check: source type, cache flag, both paths, the shared source buffer and the
     * macro list. One body, called by both backends -- the D3D9 effect paths and the D3D10 effect reset/assign.
     */
    EffectContext& operator=(const EffectContext& other);

    /**
     * bool,scfa::StrArg,scfa::StrArg,scfa::MemBuffer<char> const &,std::vector<scfa::gal::EffectMacro> const &
     * Initializes effect-source/cache paths, source-buffer ownership, and effect-macro lanes for one effect-creation
     * request.
     */
    EffectContext(
      bool useCachePayload,
      scfa::StrArg sourcePath,
      scfa::StrArg cachePath,
      const scfa::MemBuffer<char>& sourceBuffer,
      const fa::vector<EffectMacro>& macros
    );

    /**
     * Releases effect-context macro/source lanes and services deleting
     * destructor thunk ownership.
     */
    virtual ~EffectContext();

    /** Adds one effect-macro key/value pair to this context's macro vector. */
    void DefineMacro(const char* name, const char* value);

    // The vptr the virtual destructor above installs occupies +0x00, so the
    // declared state starts at +0x04. The three constructors in
    // ContextInterfaces.cpp fix the rest: `mSourceType` is 0 for the default
    // context and 2 for the payload one, `mUseCache` is the byte at +0x08, the
    // two 0x1C `fa::string` lanes follow at +0x0C and +0x28, and the four words
    // at +0x44 are one `MemBuffer<char>` - `mData.px`, `mData.pi` (the lane
    // that takes `add_ref_copy()` and `release()`), `mBegin`, `mEnd`. The 0x10
    // macro vector closes the object at +0x54.
    std::uint32_t mSourceType{};         // +0x04
    bool mUseCache{};                    // +0x08
    fa::string mSourcePath;              // +0x0C
    fa::string mCachePath;               // +0x28
    scfa::MemBuffer<char> mSourceBuffer; // +0x44
    fa::vector<EffectMacro> mMacros;     // +0x54
  };

  SCFA_LAYOUT_ASSERT(offsetof(EffectContext, mSourceType) == 0x04, "EffectContext::mSourceType offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(EffectContext, mUseCache) == 0x08, "EffectContext::mUseCache offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(EffectContext, mSourcePath) == 0x0C, "EffectContext::mSourcePath offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(EffectContext, mCachePath) == 0x28, "EffectContext::mCachePath offset must be 0x28");
  SCFA_LAYOUT_ASSERT(
    offsetof(EffectContext, mSourceBuffer) == 0x44,
    "EffectContext::mSourceBuffer offset must be 0x44"
  );
  SCFA_LAYOUT_ASSERT(offsetof(EffectContext, mMacros) == 0x54, "EffectContext::mMacros offset must be 0x54");
  SCFA_LAYOUT_ASSERT(sizeof(EffectContext) == 0x64, "EffectContext size must be 0x64");
} // namespace scfa::gal
