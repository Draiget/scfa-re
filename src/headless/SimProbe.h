// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <string>

// Added in our engine implementation (issue #779): the sim-speed probe inside the game. It plays the probe replay
// (data/scfa/maps/scfa_probe, the workload tools/simspeed/mkprobe.py writes for headless) on a thread of its own, with
// no world session and no window, the way headless plays a replay, while the menu or the lobby keeps running. It
// loads the map with a session loader of its own, which shares process-wide load state with the game's loader, so the
// two never load at once: it doesn't start while a session or a map load of the game's runs, and a game that starts
// or a map the lobby prefetches stops it first (`gStopBackgroundSim`), as does the app's shutdown.
//
// The result is this PC's curve: the mean dispatch time of the regular beats at each unit step and a line through the
// collections' times over the Lua heap. It goes to the log (`simprobe:` lines), to the curve file when one is named
// (the format tools/simspeed/probe.py writes, which predict.py reads), and to the `SimProbeScore` preference. The steps
// are measured as probe.py measures them; the collections differ, as the game has no collection log: each collection's
// time is its beat less the step's mean regular beat, and its heap the last load sample's Lua heap.

namespace scfa::headless
{
  /**
   * Starts the probe on its own thread; false when one runs already, or a game's session or map load is under way.
   * `curvePath`: where to write the curve, or "".
   */
  bool PROBE_Start(const std::string& curvePath);

  /** Asks a running probe to stop at its next beat and waits until its thread has ended. */
  void PROBE_StopAndWait();

  /** Whether a probe runs now. */
  [[nodiscard]] bool PROBE_Running();
} // namespace scfa::headless
