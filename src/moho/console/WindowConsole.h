// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation (issue #1503): the window's side of EConOwner::Window. A command that another
// thread calls waits here until the main thread begins a frame.

namespace moho
{
  /**
   * While one lives the commands of the window belong to the thread that made it, the main one. It ends after the
   * program's windows, so what still waits then is for nothing that exists.
   */
  class CWindowConsoleOpen
  {
  public:
    CWindowConsoleOpen();
    ~CWindowConsoleOpen();
    CWindowConsoleOpen(const CWindowConsoleOpen&) = delete;
    CWindowConsoleOpen& operator=(const CWindowConsoleOpen&) = delete;
  };

  /**
   * Runs what waits, in the order it came. For the main thread, between two frames.
   */
  void WINCON_RunWaiting();
} // namespace moho
