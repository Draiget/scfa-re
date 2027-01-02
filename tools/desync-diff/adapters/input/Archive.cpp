// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "adapters/input/Archive.h"
#include "core/Workers.h"

#include <cerrno>
#include <filesystem>
#include <fstream>
#include <system_error>
#include <utility>

namespace scfa::desync
{
  Archive::Archive(
    Workers& workers
  )
    : reader_([&workers](auto verify) {
      return workers.Try(std::move(verify));
    })
  {}

  std::unique_ptr<Source> Archive::Fork() const
  {
    auto copy = std::make_unique<Archive>();
    copy->reader_ = reader_;
    return copy;
  }

  std::expected<Dump, std::string> Archive::Read(
    const std::string& path,
    DumpRead mode
  )
  {
    const auto file = std::filesystem::path(std::u8string(path.begin(), path.end()));
    std::error_code error;
    const auto length = std::filesystem::file_size(file, error);
    const std::string prefix = path + ": not a desync dump (";
    if (error) {
      const auto why = error == std::errc::no_such_file_or_directory ? "no such file or directory" : error.message();
      return std::unexpected(prefix + "open " + path + ": " + why + ")");
    }
    if (length > 64u * 1024u * 1024u) {
      return std::unexpected(prefix + "archive exceeds 64 MiB)");
    }
    std::ifstream input(file, std::ios::binary);
    if (!input) {
      return std::unexpected(prefix + "open " + path + ": " + std::generic_category().message(errno) + ")");
    }
    // Reuse a single input buffer across peers, including archives whose sizes differ by a few bytes.
    constexpr std::size_t chunk = 64 * 1024;
    const auto size = static_cast<std::size_t>(length);
    bytes_.reserve((size + chunk - 1) / chunk * chunk);
    bytes_.resize(size);
    if (!input.read(bytes_.data(), static_cast<std::streamsize>(length))) {
      return std::unexpected(prefix + "unexpected EOF)");
    }
    return reader_.Read(path, bytes_, mode);
  }
} // namespace scfa::desync
