// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// The one thing netlink asks the engine for about threads: place the calling
// thread at the class the frame and the simulation take. netlink is a library
// and includes no platform code, so the engine hands the function in (a
// LinkCallbacks field, a WebRtcChannel constructor argument) as it hands in
// every other callback; handed nothing, a link places nothing. Added in our
// engine implementation (issue #959).

#include <functional>

namespace scfa::netlink
{
  using ThreadPlacer = std::function<void()>;

  // Calls `placer` once on this thread, at the first callback a library runs
  // on it. No lock; past that first call each packet pays one thread_local
  // test. A thread a library shares with other work is placed for all of it:
  // libjuice's poll thread serves every agent, libdatachannel's poll service
  // every peer connection, so the placement is made once for the process's
  // packet work, not per link. Two edges are left as they are, not patched in
  // the libraries: a callback libjuice makes synchronously inside Link::Start
  // runs on the caller, who is not placed there (Link.cpp); and a library
  // worker can send once before its first callback here, at its creator's
  // class.
  inline void PlaceThisThreadOnce(
    const ThreadPlacer& placer
  )
  {
    thread_local bool placed = false;
    if (!placed && placer) { // a link that was handed nothing leaves a shared thread to the next one
      placed = true;
      placer();
    }
  }
} // namespace scfa::netlink
