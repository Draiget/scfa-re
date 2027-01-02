// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once

#include "moho/sim/DesyncDumpData.h"
#include "online/Zip.h"

#include <expected>
#include <string>

namespace scfa::desync
{
  /**
   * Reads the two archives produced by DesyncDump.cpp without extracting anything to disk.
   * The file name chooses the container, as in the receiver.
   */
  class DumpReader
  {
  public:
    DumpReader() = default;
    explicit DumpReader(
      const online::ZipBatch::Schedule& schedule
    )
      : batch_(schedule)
    {}
    [[nodiscard]] std::expected<Dump, std::string>
    Read(const std::string& path, const std::string& bytes, DumpRead mode = DumpRead::Full);

  private:
    online::ZipBatch batch_;
  };

  [[nodiscard]] inline std::expected<Dump, std::string> ReadDump(
    const std::string& path,
    const std::string& bytes
  )
  {
    return DumpReader().Read(path, bytes);
  }
} // namespace scfa::desync
