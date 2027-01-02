// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "moho/sim/DesyncDumpArchive.h"

#include <algorithm>
#include <optional>
#include <span>
#include <array>
#include <charconv>
#include <limits>
#include <string_view>

#include "zlib.h"

namespace scfa::desync
{
  namespace
  {
    // Both the uploaded tar and the saved ZIP must fit in memory, even with hostile size fields.
    constexpr std::size_t kExpanded = 128u * 1024 * 1024;
    constexpr std::size_t kBlock = 512;

    // The caller supplies the final destination. Account for every byte, including skipped members and padding.
    std::expected<void, std::string> Inflate(
      z_stream& stream,
      std::span<char> destination
    )
    {
      if (destination.size() > kExpanded - stream.total_out)
        return std::unexpected("archive unpacks to more than 128 MiB");
      if (destination.empty())
        return {};
      stream.next_out = reinterpret_cast<Bytef*>(destination.data());
      stream.avail_out = static_cast<uInt>(destination.size());
      while (stream.avail_out) {
        const int status = inflate(&stream, Z_NO_FLUSH);
        if (status == Z_STREAM_END && !stream.avail_out)
          return {};
        if (status == Z_BUF_ERROR || status == Z_STREAM_END)
          return std::unexpected("unexpected EOF");
        if (status != Z_OK)
          return std::unexpected("gzip: invalid data");
      }
      return {};
    }

    std::optional<std::size_t> Octal(
      std::string_view word
    )
    {
      const auto first = word.find_first_not_of(" ");
      if (first == word.npos)
        return {};
      word.remove_prefix(first);
      const auto last = word.find_first_of(std::string_view(" \0", 2));
      if (last != word.npos)
        word = word.substr(0, last);
      std::size_t value = 0;
      const auto [ptr, ec] = std::from_chars(word.data(), word.data() + word.size(), value, 8);
      if (ec != std::errc{} || ptr != word.data() + word.size())
        return {};
      return value;
    }

    bool Metadata(
      std::string_view name
    )
    {
      return name == "header.json" || name == "hashes.csv";
    }

    // CTarGzOut writes regular ustar members, with the checksum field counted as spaces.
    std::expected<Entries, std::string> TarMembers(
      const std::string& data,
      bool metadataOnly,
      std::uint64_t& expanded
    )
    {
      if (data.size() > std::numeric_limits<uInt>::max())
        return std::unexpected("archive too large");
      z_stream stream{};
      if (inflateInit2(&stream, MAX_WBITS + 16) != Z_OK)
        return std::unexpected("cannot start gzip reader");
      struct End
      {
        z_stream& stream;
        ~End()
        {
          inflateEnd(&stream);
        }
      } end{stream};
      stream.next_in = reinterpret_cast<Bytef*>(const_cast<char*>(data.data()));
      stream.avail_in = static_cast<uInt>(data.size());
      Entries result;
      std::array<char, 32768> buffer;
      for (;;) {
        if (auto read = Inflate(stream, std::span(buffer).first(kBlock)); !read)
          return std::unexpected(read.error());
        const std::string_view header(buffer.data(), kBlock);
        if (header.find_first_not_of('\0') == header.npos)
          break;
        const auto size = Octal(header.substr(124, 12));
        std::size_t sum = 0;
        for (std::size_t i = 0; i < header.size(); ++i) {
          sum += i >= 148 && i < 156 ? 32u : static_cast<unsigned char>(header[i]);
        }
        if (!size || Octal(header.substr(148, 8)) != sum)
          return std::unexpected("archive/tar: invalid tar header");
        if (*size > kExpanded - stream.total_out)
          return std::unexpected("archive unpacks to more than 128 MiB");
        std::size_t skip = (*size + kBlock - 1) / kBlock * kBlock;
        const auto field = header.substr(0, 100);
        const auto member = field.substr(0, field.find('\0'));
        if ((header[156] == '0' || header[156] == '\0') && (!metadataOnly || Metadata(member))) {
          std::string bytes(*size, '\0');
          if (auto read = Inflate(stream, bytes); !read)
            return std::unexpected(read.error());
          result[std::string(member)] = std::make_shared<const SharedBytes>(std::move(bytes));
          skip -= *size;
        }
        while (skip) {
          const auto count = std::min(skip, buffer.size());
          if (auto read = Inflate(stream, std::span(buffer).first(count)); !read)
            return std::unexpected(read.error());
          skip -= count;
        }
      }
      // The tar end marker can precede the gzip trailer. Finish the stream to verify its length and CRC.
      for (;;) {
        stream.next_out = reinterpret_cast<Bytef*>(buffer.data());
        stream.avail_out = static_cast<uInt>(buffer.size());
        const int status = inflate(&stream, Z_NO_FLUSH);
        if (stream.total_out > kExpanded)
          return std::unexpected("archive unpacks to more than 128 MiB");
        if (status == Z_STREAM_END) {
          expanded = stream.total_out;
          return result;
        }
        if (status != Z_OK)
          return std::unexpected(status == Z_BUF_ERROR ? "unexpected EOF" : "gzip: invalid data");
      }
    }
  } // namespace

  std::expected<Entries, std::string> ReadArchive(
    const std::string& path,
    const std::string& bytes,
    online::ZipBatch& batch,
    bool metadataOnly,
    std::uint64_t& expanded,
    const online::ZipBatch::Defer& defer
  )
  {
    auto name = path;
    for (auto& ch : name) {
      if (ch >= 'A' && ch <= 'Z')
        ch = static_cast<char>(ch - 'A' + 'a');
    }
    if (name.ends_with(".tar.gz") || name.ends_with(".tgz")) {
      return TarMembers(bytes, metadataOnly, expanded);
    }
    auto entries = batch.Read(bytes, kExpanded, defer, metadataOnly ? Metadata : nullptr, &expanded);
    if (!entries) {
      if (entries.error() == "not a zip archive")
        return std::unexpected("zip: not a valid zip file");
      if (entries.error().ends_with(" is damaged (its checksum differs)"))
        return std::unexpected("zip: checksum error");
    }
    return entries;
  }
} // namespace scfa::desync
