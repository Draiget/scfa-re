// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdint>
#include <span>

namespace moho
{
  struct SSyncData;
}

namespace scfa::headless
{
  /**
   * Engine addition (plan N4, WP16.1): a digest of what the sim published in one beat, independent of
   * `sim_ChecksumPeriod` and never touching the sim's checksum context: creations, every entity and unit update,
   * deletions, every army's economy, and the Lua `Sync` table (read whole, then the stream is rewound for whoever
   * decodes it next; digested by DigestSyncValue). Desync reports are left out (they depend on the checksum period by
   * design). 64-bit FNV-1a, field by field. headless `--state-digests` and the server's `--state-digests` write it, so
   * a server's game and its replay played back elsewhere compare beat by beat.
   */
  [[nodiscard]] std::uint64_t DigestPublishedState(const moho::SSyncData& packet);

  /**
   * Engine addition: a digest of one Lua value as `LuaObject::ToByteStream` encodes it, equal for equal values in any
   * two processes. An address `tostring` printed into a string (`table: 0000000080B565B8`, `function: 0x55d4...`,
   * `userdata: Unit at 21399C08 = ...`) counts as the same address whatever its digits, as compare.py's
   * `without_addresses` counts it; FAF's chat lines of resource and unit transfers carry one (issue #637). A table's
   * entries count in any order: Lua writes them in hash order, and a key holding an address is ordered by its digits.
   * Bytes that are not one well-formed value, and any bytes after the value, are digested as they are.
   */
  [[nodiscard]] std::uint64_t DigestSyncValue(std::span<const std::uint8_t> bytes);
} // namespace scfa::headless
