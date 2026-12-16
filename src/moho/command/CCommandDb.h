// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>
#include <functional>

#include "legacy/containers/Map.h"
#include "legacy/containers/Vector.h"
#include "moho/command/CmdDefs.h"
#include "moho/sim/IdPool.h"
#include "moho/unit/CUnitCommand.h"

namespace scfa
{
  class ReadArchive;
  class RRef;
  class SerConstructResult;
  class SerSaveConstructArgsResult;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class Sim;
}

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{

  class CCommandDB
  {
  public:
    /** Initializes one command DB with its owning Sim and container/id-pool lanes. */
    explicit CCommandDB(Sim* sim);

    /**
     * Validates destruction preconditions for command ownership, emits a fatal diagnostic dump when commands remain,
     * and releases command-db runtime map/id-pool storage lanes.
     */
    ~CCommandDB();

    Sim* sim; // +0x0000
    /**
     * Command id -> owned command lookup.
     */
    // Original insert/find compare packed command ids as unsigned values.
    // Script ids have the high bit set and follow player ids when commands
    // publish events or retire.
    using CommandMap = fa::map<CmdId, CUnitCommand*, std::less<std::uint32_t>>;
    CommandMap commands;                     // +0x0004
    IdPool pool;                             // +0x0010
    fa::vector<CmdId> pendingReleasedCmdIds; // +0x0CC0

    /**
     * Reads the owning `Sim` and builds a new `CCommandDB` for an archive load and hands it back unowned; its members
     * are loaded over it afterwards. Inlined into `SerConstructHelper<CCommandDB>::Construct`.
     */
    static void MemberConstruct(
      scfa::ReadArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerConstructResult& result
    );

    /**
     * Saves `sim` unowned for `MemberConstruct` to read back. Inlined into
     * `SerSaveConstructHelper<CCommandDB>::SaveConstructArgs`.
     */
    void MemberSaveConstructArgs(
      scfa::WriteArchive& archive,
      int version,
      const scfa::RRef& ownerRef,
      scfa::SerSaveConstructArgsResult& result
    );

    /**
     * Reads owned `CUnitCommand` pointer lanes from archive, assigns command ids
     * from the id-pool, and inserts each command into the command map.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Resolves a command id for `issueData`, constructs one `CUnitCommand`,
     * inserts it into the command database map, and returns the new command.
     */
    [[nodiscard]] CUnitCommand* AddIssueData(SSTICommandIssueData issueData);

    /**
     * Serializes each command-db entry as an owned tracked `CUnitCommand`
     * pointer and emits the terminating null pointer lane.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Publishes per-command sync event deltas into `syncData`, swaps pending released command-id lanes into the
     * outgoing packet, then advances id-pool recycle state for the next beat.
     */
    void PublishSyncData(SSyncData* syncData, bool forceRefresh);

    /**
     * Retires one command id: drops its entry from `commands`, returns a sim-sourced low id to the recycle ring's tail
     * bucket.
     */
    void RemoveCmd(CmdId cmdId);
  };

  SCFA_LAYOUT_ASSERT(offsetof(CCommandDB, sim) == 0x0000, "CCommandDB::sim offset must be 0x0000");
  SCFA_LAYOUT_ASSERT(offsetof(CCommandDB, commands) == 0x0004, "CCommandDB::commands offset must be 0x0004");
  SCFA_LAYOUT_ASSERT(offsetof(CCommandDB, pool) == 0x0010, "CCommandDB::pool offset must be 0x0010");
  SCFA_LAYOUT_ASSERT(
    offsetof(CCommandDB, pendingReleasedCmdIds) == 0x0CC0,
    "CCommandDB::pendingReleasedCmdIds offset must be 0x0CC0"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CCommandDB) == 0xCD0, "CCommandDB size must be 0xCD0");
} // namespace moho
