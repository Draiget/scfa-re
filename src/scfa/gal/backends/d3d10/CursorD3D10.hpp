// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <Windows.h>

namespace scfa::gal
{
  class CursorContext;

  class CursorD3D10
  {
  public:
    /**
     * Initializes one cursor wrapper and clears retained native handle lanes.
     */
    CursorD3D10();

    /**
     * Owns the deleting-destructor path and delegates cleanup body semantics.
     */
    virtual ~CursorD3D10();

    /**
     * Restores the previous native cursor, destroys retained icon state, and
     * clears both cursor/icon handle lanes.
     */
    void Destroy();

    /**
     * Rebuilds icon/cursor state from one cursor context and applies the icon
     * as the current native cursor; returns the cursor it replaced.
     */
    HCURSOR SetCursor(const CursorContext* context);

    /**
     * Validates icon initialization and applies the retained icon as current
     * cursor; returns the cursor it replaced.
     */
    HCURSOR InitCursor();

    /** bool Validates icon initialization and drives native `ShowCursor` count loops for hide/show transitions. */
    int ShowCursor(bool show);

  public:
    HCURSOR previousCursor_ = nullptr; // +0x04 what SetCursor replaced; Destroy puts it back
    HICON cursorIcon_ = nullptr;       // +0x08 built from the cursor texture
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CursorD3D10, previousCursor_) == 0x04,
    "CursorD3D10::previousCursor_ offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CursorD3D10, cursorIcon_) == 0x08, "CursorD3D10::cursorIcon_ offset must be 0x08");
  SCFA_LAYOUT_ASSERT(sizeof(CursorD3D10) == 0x0C, "CursorD3D10 size must be 0x0C");
} // namespace scfa::gal
