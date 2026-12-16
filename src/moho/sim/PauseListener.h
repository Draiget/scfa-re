// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once
#include <cstddef>

#include "scfa/core/utils/NonCopyable.h"
#include "ISessionListener.h"
#include "moho/misc/Listener.h"

namespace moho
{
  /**
   * Pause-state event payload delivered to `Listener<SPauseEvent>::OnEvent`.
   */
  struct SPauseEvent
  {
    bool mPaused;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SPauseEvent) == 0x01, "SPauseEvent size must be 0x01");

  /**
   * PauseListener
   *
   * Layout evidence (HierarchyAttribs MI):
   * - `DListItem<Listener<SPauseEvent>>` mdisp=8, the listener's node, with
   *   the `boost::noncopyable` RTTI lists at the same offset.
   *
   * The session attach hook subscribes this listener to the session's pause
   * broadcaster at `session + 0x08`; the selection listeners use the one at
   * `session + 0x00`.
   */
  class PauseListener : public ISessionListener, public Listener<SPauseEvent>
  {
  public:
    /**
     * Subscribes this listener to `session->mPauseBroadcaster` (+0x08).
     */
    void AttachToSessionListenerLane(CWldSession* session) override;

    /**
     * Unlinks this listener node from its current session-listener lane.
     */
    void DetachFromSessionListenerLane(CWldSession* session) override;

    /**
     * Imports `/lua/ui/game/gamemain.lua` from `sWldSession->mState`, resolves
     * its `OnUserPause` function, and invokes it with the pause flag.
     */
    void OnEvent(SPauseEvent event) override;
  };
} // namespace moho
