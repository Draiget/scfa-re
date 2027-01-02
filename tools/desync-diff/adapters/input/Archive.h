// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#pragma once
#include "ports/Ports.h"
#include "moho/sim/DesyncDumpReader.h"

namespace scfa::desync
{
  struct Archive final : Source
  {
    Archive() = default;
    explicit Archive(Workers& workers);
    std::unique_ptr<Source> Fork() const override;
    std::expected<Dump, std::string> Read(const std::string& path, DumpRead mode = DumpRead::Full) override;

  private:
    DumpReader reader_;
    std::string bytes_;
  };
} // namespace scfa::desync
