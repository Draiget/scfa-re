// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/FastVector.h"
#include "legacy/containers/Deque.h"
#include "moho/command/CmdDefs.h"
#include "moho/misc/WeakPtr.h"

namespace moho
{
  class UserUnit;
  struct UserCommandIssueHelper;

  /**
   * What one pending queue edit does when the queue replays it over the
   * acknowledged links (`RebuildAndGetUserUnitManagerQueue`): the switch on the
   * entry's +0x04.
   */
  enum class EUserQueueEdit : std::int32_t
  {
    Add = 0,    // UserUnitManagerAdd
    Reset = 1,  // ResetUserUnitManagerState
    Remove = 2, // RecordUnitManagerCommandHelperRemoval
  };

  /**
   * One edit the UI made to a unit's command queue ahead of the sim. Until the
   * sim's sequence reaches `mCommandId` (`AdvanceUserCommandManagerBySeq`) the
   * edit is replayed over the acknowledged links, which is what puts a command
   * in the queue the moment it is issued.
   */
  struct UserManagerHelperEntry
  {
    UserManagerHelperEntry(
      const CmdId commandId,
      const EUserQueueEdit edit,
      UserCommandIssueHelper* const helper,
      const CmdId index
    ) noexcept
      : mCommandId(commandId)
      , mEdit(edit)
      , mHelper(helper)
      , mIndex(index)
    {}

    CmdId mCommandId;                // +0x00 the command this edit belongs to
    EUserQueueEdit mEdit;            // +0x04
    UserCommandIssueHelper* mHelper; // +0x08 the command added or removed; null for Reset
    CmdId mIndex;                    // +0x0C Add: the issue data's `mIndex`; a 0xFF source byte appends mHelper
  };
  SCFA_LAYOUT_ASSERT(sizeof(UserManagerHelperEntry) == 0x10, "UserManagerHelperEntry size must be 0x10");
  SCFA_LAYOUT_ASSERT(
    offsetof(UserManagerHelperEntry, mEdit) == 0x04,
    "UserManagerHelperEntry::mEdit offset must be 0x04"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserManagerHelperEntry, mHelper) == 0x08,
    "UserManagerHelperEntry::mHelper offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserManagerHelperEntry, mIndex) == 0x0C,
    "UserManagerHelperEntry::mIndex offset must be 0x0C"
  );

  /**
   * The per-unit command queue hanging off `UserUnit::mManager` and
   * `UserUnit::mFactoryManager` (0x3C8 / 0x3CC).
   *
   * There is no vtable: the first word is the owning unit, not a vptr.
   *
   * Each link is a weak reference to the command's issue helper, so a command
   * the session retires leaves a null link behind rather than a dangling
   * pointer. `primaryLinks` holds what the sim acknowledged; while edits are
   * pending, `resolvedLinks` is that run with the edits replayed over it.
   *
   * The destructor is the implicit one: `resolvedLinks`, the edit ring, then
   * `primaryLinks`, each run's links unlinked and its heap block freed.
   */
  class UserCommandQueue
  {
  public:
    /**
     * Stores the owner and lets the members arm themselves: both link runs on their inline pairs, the edit ring empty,
     * the resolved run clean. The words at +0x04 and +0x3C are not written.
     */
    explicit UserCommandQueue(UserUnit* owner);

    UserUnit* ownerUnit;                                                 // +0x00
    std::uint32_t mUnknown04;                                            // +0x04
    scfa::fastvector_n<WeakPtr<UserCommandIssueHelper>, 2> primaryLinks; // +0x08
    fa::deque<UserManagerHelperEntry> issueQueue;                        // +0x28
    std::uint32_t mUnknown3C;                                            // +0x3C
    scfa::fastvector_n<WeakPtr<UserCommandIssueHelper>, 2> resolvedLinks; // +0x40
    std::uint8_t resolvedLinksDirty;                                     // +0x60
    std::uint8_t pad_0061_0068[0x07];
  };
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandQueue, primaryLinks) == 0x08,
    "UserCommandQueue::primaryLinks offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandQueue, issueQueue) == 0x28,
    "UserCommandQueue::issueQueue offset must be 0x28"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandQueue, resolvedLinks) == 0x40,
    "UserCommandQueue::resolvedLinks offset must be 0x40"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(UserCommandQueue, resolvedLinksDirty) == 0x60,
    "UserCommandQueue::resolvedLinksDirty offset must be 0x60"
  );
  SCFA_LAYOUT_ASSERT(sizeof(UserCommandQueue) == 0x68, "UserCommandQueue size must be 0x68");
} // namespace moho
