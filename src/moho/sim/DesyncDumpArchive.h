// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once

#include "online/Zip.h"

namespace scfa::desync
{
  using Entries = online::ZipBatch::Files;
  [[nodiscard]] std::expected<Entries, std::string> ReadArchive(
    const std::string& path,
    const std::string& bytes,
    online::ZipBatch& batch,
    bool metadataOnly,
    std::uint64_t& expanded,
    const online::ZipBatch::Defer& defer
  );
} // namespace scfa::desync
