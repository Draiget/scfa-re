// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation (issue #1503): the simulation's side of EConOwner::Simulation. A command that the
// console gives to the simulation waits here until its thread stands between two beats. Two simulations of one
// process (SimProbe.cpp beside a battle of the menu) have the same settings: the first to stand there runs it for both.

namespace moho
{
  /**
   * While one lives the commands of the simulation belong to its thread. The last one to end runs what still waits, so
   * that no command is lost with a game.
   */
  class CSimConsoleOpen
  {
  public:
    CSimConsoleOpen();
    ~CSimConsoleOpen();
    CSimConsoleOpen(const CSimConsoleOpen&) = delete;
    CSimConsoleOpen& operator=(const CSimConsoleOpen&) = delete;
  };

  /**
   * While one lives this thread runs a beat, also where that is not the simulation's own (sim_Interlocked): what a
   * script calls then takes effect at once.
   */
  class CSimConsoleBeat
  {
  public:
    CSimConsoleBeat() noexcept;
    ~CSimConsoleBeat();
    CSimConsoleBeat(const CSimConsoleBeat&) = delete;
    CSimConsoleBeat& operator=(const CSimConsoleBeat&) = delete;

  private:
    bool mBefore;
  };

  /**
   * Whether a command waits: one relaxed load.
   */
  [[nodiscard]] bool SIMCON_HasWaiting() noexcept;

  /**
   * Runs what waits, in the order it came. For the thread that runs the beats, between two of them.
   */
  void SIMCON_RunWaiting();
} // namespace moho
