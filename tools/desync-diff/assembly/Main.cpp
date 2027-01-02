// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition: https://github.com/Draiget/scfa-re/issues/940
#include "adapters/input/Archive.h"
#include "adapters/report/Text.h"
#include "core/Compare.h"
#include "core/Workers.h"
#include "ports/Ports.h"
#include "platform/Process.h"

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <exception>
#include <iostream>
#include <memory>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

namespace
{
  using namespace scfa::desync;
  constexpr std::string_view kUsage =
    "usage: desync-diff [compare] A.zip B.zip [C.zip ...] [-C LINES] [--states N] [--force]\n";

  int Error(
    std::string_view message
  )
  {
    std::cerr << "error: " << message << '\n';
    return 2;
  }

  int UsageError(
    std::string_view message
  )
  {
    // Scripts consuming desync-diff errors expect the complete command synopsis. The Go binary still owns
    // rebuild and serve. Keep --help specific to the commands implemented by this executable.
    std::cerr << kUsage
              << "       desync-diff rebuild A.zip --exe HEADLESS.exe --replay FILE --init FILE [--out DIR]\n"
                 "                   [--timeout SECONDS] [--no-compare] [-- ENGINE ARGS...]\n"
                 "       desync-diff serve [--host 127.0.0.1] [--port 4319] [--prefix /dumps] [--out DIR]\n"
                 "                   [--token T] [--read-token R] [--max-mb 64]\n";
    return Error(message);
  }

  int CompareFiles(
    const Lines& paths,
    Source& source,
    const Sink& sink,
    Options options,
    bool force,
    Workers& workers
  )
  {
    std::vector<Dump> dumps(paths.size());
    Lines errors(paths.size());
    const auto read = [&](std::size_t i, Source& input, DumpRead mode = DumpRead::Full) {
      auto dump = input.Read(paths[i], mode);
      if (dump)
        dumps[i] = std::move(*dump);
      else
        errors[i] = std::move(dump.error());
    };

    // Read each side into its own buffer. A serial read can reuse the first dump's verified log.
    if (workers.Count() == 1) {
      read(0, source);
      if (errors[0].empty())
        read(1, source);
    } else {
      auto second = source.Fork();
      workers.For(2, [&](std::size_t i) {
        read(i, i == 0 ? source : *second);
      });
    }
    for (std::size_t i = 0; i < 2; ++i)
      if (!errors[i].empty())
        return Error(errors[i]);
    if (paths.size() == 2) {
      const auto report = Compare(dumps, force, &workers);
      if (const auto result = sink.Write(dumps, report, options); !result)
        return Error(result.error());
      return report.different ? 1 : 0;
    }

    // Later players may change the first pair's search window. A preview error must not mask a
    // damaged member in an earlier archive whose full contents have yet to be verified.
    for (std::size_t i = 2; i < paths.size(); ++i) {
      read(i, source, DumpRead::Metadata);
      if (!errors[i].empty()) {
        for (std::size_t j = 2; j <= i; ++j) {
          if (auto check = source.Read(paths[j]); !check)
            return Error(check.error());
        }
        return Error(errors[i]);
      }
    }

    const int start = SearchStart(dumps);
    std::vector<Pair> pairs(paths.size() - 1);
    std::vector<Sections> sections(pairs.size());
    std::vector<unsigned char> changed(pairs.size());
    std::vector<std::unique_ptr<Source>> readers;
    bool different = false;
    for (std::size_t first = 1; first < paths.size();) {
      // Bound simultaneous peer inputs by both the worker count and the previewed byte sizes.
      // One valid dump can exceed the scheduling budget. Process that peer on its own.
      constexpr std::uint64_t budget = 128u * 1024 * 1024;
      auto bytes = dumps[first].inputBytes;
      std::size_t count = 1;
      while (count < workers.Count() && first + count < paths.size() &&
             bytes + dumps[first + count].inputBytes <= budget) {
        bytes += dumps[first + count].inputBytes;
        ++count;
      }
      while (readers.size() + 1 < count)
        readers.push_back(source.Fork());
      workers.For(count, [&](std::size_t slot) {
        const auto i = first + slot;
        if (i > 1) {
          read(i, slot == 0 ? source : *readers[slot - 1]);
          if (!errors[i].empty())
            return;
        }
        auto& peer = dumps[i];
        auto pair = ComparePair(dumps.front(), peer, start, &workers);
        sections[i - 1] = sink.Render(dumps.front(), peer, pair, start, options);
        changed[i - 1] = pair.Different();
        pairs[i - 1].header = std::move(pair.header);
        peer.state = {};
        peer.logs.clear();
        peer.fields.clear();
        peer.switches.clear();
      });
      for (std::size_t j = first; j < first + count; ++j) {
        if (!errors[j].empty())
          return Error(errors[j]);
        different |= changed[j - 1] != 0;
      }
      first += count;
    }
    auto report = Group(dumps, force);
    if (!report.refused && report.hashes.error.empty() && start != report.hashes.agreed.value_or(0))
      return Error("the dumps changed during comparison");
    report.pairs = std::move(pairs);
    report.different = different;
    if (const auto result = sink.Write(dumps, report, options, sections); !result)
      return Error(result.error());
    return different ? 1 : 0;
  }

  int Run(
    const Lines& args,
    const Sink& sink
  )
  {
    Options options;
    unsigned threads = std::clamp(std::thread::hardware_concurrency(), 1u, 4u);
    bool force = false;
    Lines paths;
    for (std::size_t i = 0; i < args.size(); ++i) {
      const std::string_view arg = args[i];
      if (i == 0 && arg == "compare")
        continue;
      if (arg == "--")
        break;
      if (arg == "-h" || arg == "--help") {
        std::cout << kUsage << "Compare ZIP or tar.gz dumps against the first. Show 10 lines around the first\n"
                  << "difference and up to 20 state changes by default. --force allows different games.\n"
                  << "Use --threads N to limit comparison to 1..8 threads, including the caller (default up to 4).\n"
                  << "Exit 0 for a match, 1 for differences and 2 for an error.\n";
        return 0;
      }
      if (arg == "--force") {
        force = true;
        continue;
      }
      if (arg.size() < 2 || arg.front() != '-') {
        paths.emplace_back(arg);
        continue;
      }
      const bool shortForm = arg.starts_with("-C");
      const auto separator = shortForm ? 2 : arg.find('=');
      const auto name = arg.substr(0, separator);
      if (name == "--threads") {
        std::string_view value;
        if (separator < arg.size())
          value = arg.substr(separator + 1);
        else if (i + 1 < args.size())
          value = args[++i];
        if (value.empty())
          return Error("--threads expects a number from 1 to 8");
        const auto end = value.data() + value.size();
        const auto [ptr, ec] = std::from_chars(value.data(), end, threads);
        if (ec != std::errc{} || ptr != end || threads < 1 || threads > 8)
          return Error("--threads expects a number from 1 to 8");
        continue;
      }
      if (!shortForm && name != "--context" && name != "--states") {
        return UsageError("unrecognized arguments: " + std::string(arg));
      }
      const bool states = name == "--states";
      std::string_view value;
      if (separator < arg.size()) {
        value = arg.substr(separator + (shortForm ? 0 : 1));
      } else if (i + 1 < args.size()) {
        value = args[++i];
      } else {
        return UsageError(
          states ? "argument --states: expected one argument" : "argument -C/--context: expected one argument"
        );
      }
      int& limit = states ? options.states : options.context;
      const auto digits = value.starts_with('+') ? value.substr(1) : value;
      const auto end = digits.data() + digits.size();
      const auto [ptr, ec] = std::from_chars(digits.data(), end, limit);
      if (ec != std::errc{} || ptr != end || limit < 0) {
        return UsageError(
          std::string("argument ") + (states ? "--states" : "-C") + ": invalid int value: '" + std::string(value) + "'"
        );
      }
    }
    if (paths.empty())
      return UsageError("the following arguments are required: dumps");
    if (paths.size() < 2)
      return Error("compare needs two dumps or more");
    Workers workers(threads);
    Archive source(workers);
    return CompareFiles(paths, source, sink, options, force, workers);
  }
} // namespace

int main()
{
  try {
    return Run(platform::process::CurrentArgs(), scfa::desync::Text(std::cout));
  } catch (const std::exception& error) {
    return Error(error.what());
  }
}
