// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "legacy/containers/Map.h"
#include "legacy/containers/Vector.h"
#include "moho/command/CmdDefs.h"
#include "moho/sim/IdPool.h"

namespace moho
{
  struct SSTICommandConstantData;
  struct UserCommandIssueHelper;

  /**
   * The session-wide command manager, reached through
   * `CWldSession::mCommandManager` (+0x3FC).
   *
   * Everything below the map is the command-id pool: `IdPool` is exactly
   * 0xCB0 bytes and the source byte the recycler stamps ids with sits right
   * after it, which is how the issue path reaches them.
   */
  struct CommandManager
  {
    /**
     * Stands up an empty manager for one command source: a fresh id pool, the
     * source byte ids get stamped with, and an empty command map.
     */
    explicit CommandManager(std::uint32_t sourceId);

    /// Recycling pool the manager draws command ids from.
    IdPool mIdPool; // +0x0000
    /// Command-source byte; ids whose source matches are recycled locally.
    std::uint8_t mSourceId; // +0x0CB0
    std::uint8_t pad_0CB1_0CB4[0x03];

    /// Live commands by id. Entries are owned by the manager.
    fa::map<CmdId, UserCommandIssueHelper*> mCommands; // +0x0CB4
  };

  SCFA_LAYOUT_ASSERT(offsetof(CommandManager, mSourceId) == 0x0CB0, "CommandManager::mSourceId offset must be 0x0CB0");
  SCFA_LAYOUT_ASSERT(offsetof(CommandManager, mCommands) == 0x0CB4, "CommandManager::mCommands offset must be 0x0CB4");
  SCFA_LAYOUT_ASSERT(sizeof(CommandManager) == 0x0CC0, "CommandManager size must be 0x0CC0");

  /**
   * Returns the live helper for one command id, constructing and inserting one when the manager does not have it yet
   * and marking a reused helper's variable data dirty.
   */
  [[nodiscard]] UserCommandIssueHelper* FindOrCreateCommandIssueHelper(
    CommandManager& commandManager,
    const SSTICommandConstantData& constantData,
    std::uint8_t deleteWhenDue,
    std::int32_t dueSeqNo
  );

  /**
   * Deletes the command-issue helper for each supplied id and recycles the ids
   * that belong to this manager's source byte.
   */
  void DeleteCommandIssueHelpers(CommandManager& commandManager, const fa::vector<CmdId>& commandIds) noexcept;

  /**
   * Advances every command-issue helper to `beat`, then ticks the manager's
   * id-pool recycle history.
   */
  void AdvanceCommandIssueHelpersToBeat(CommandManager& commandManager, std::int32_t beat) noexcept;
} // namespace moho
