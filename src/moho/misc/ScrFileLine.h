// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "legacy/containers/String.h"

namespace moho
{
  class ScrFileLine
  {
  public:
    /**
     * Initializes one script-source line row with cleared marker state,
     * one formatted line-number text lane, and tab-expanded source text.
     */
    ScrFileLine(int lineNumberOneBased, const fa::string& sourceLineText);

    /**
     * Copies vtable, marker state, and both string lanes from the source row using the owning-copy lane so heap-backed
     * source strings are duplicated into fresh owned storage rather than adopted non-owningly.
     */
    ScrFileLine(const ScrFileLine& other);

    /**
     * Releases both line-number/source-text storage lanes.
     */
    virtual ~ScrFileLine();

  public:
    int mMarkerState;           // +0x04
    fa::string mLineNumberText; // +0x08
    fa::string mSourceText;     // +0x24
  };

  SCFA_LAYOUT_ASSERT(offsetof(ScrFileLine, mMarkerState) == 0x04, "ScrFileLine::mMarkerState offset must be 0x04");
  SCFA_LAYOUT_ASSERT(
    offsetof(ScrFileLine, mLineNumberText) == 0x08,
    "ScrFileLine::mLineNumberText offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(offsetof(ScrFileLine, mSourceText) == 0x24, "ScrFileLine::mSourceText offset must be 0x24");
  SCFA_LAYOUT_ASSERT(sizeof(ScrFileLine) == 0x40, "ScrFileLine size must be 0x40");
} // namespace moho
