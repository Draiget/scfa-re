// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/rule/sample/SampleModule.h"

#include "core/model/declaration-text/DeclarationText.h"

#include <algorithm>
#include <ranges>
#include <utility>

namespace architecture_guard
{
  namespace
  {
    Declaration DeclarationIn(
      const std::string_view folder,
      std::string_view text
    )
    {
      std::vector<DeclarationLine> lines;
      for (int line = 1; !text.empty(); ++line) {
        const auto end = std::min(text.find('\n'), text.size());
        if (const auto said = WithoutComment(text.substr(0, end)); !said.empty()) {
          lines.push_back({said, line});
        }
        text.remove_prefix(std::min(end + 1, text.size()));
      }
      return DeclarationFrom(std::string(folder) + "/" + std::string(kDeclarationFile), lines);
    }
  } // namespace

  SampleModule::SampleModule(
    const std::string_view declaration
  )
    : declaration_(DeclarationIn("sample", declaration))
  {}

  SampleModule&& SampleModule::Add(
    const std::string_view path,
    const bool link,
    const bool read
  ) &&
  {
    const auto& file = std::move(*this).Outside("sample/" + std::string(path)).around_.back();
    files_.push_back({file.path, file.id, link, read, path.ends_with(".h")});
    return std::move(*this);
  }

  SampleModule&& SampleModule::Outside(
    const std::string_view path
  ) &&
  {
    around_.push_back({std::string(path), FileId{static_cast<std::uint32_t>(around_.size())}});
    return std::move(*this);
  }

  SampleModule&& SampleModule::OtherModule(
    const std::string_view folder,
    const std::string_view declaration
  ) &&
  {
    others_.push_back(DeclarationIn(folder, declaration));
    return std::move(*this).Outside(others_.back().file);
  }

  SampleModule&& SampleModule::OutsideLink(
    const std::string_view path,
    const std::string_view target
  ) &&
  {
    links_.push_back({std::string(path), std::string(target)});
    return std::move(*this);
  }

  SampleModule&& SampleModule::File(
    const std::string_view path
  ) &&
  {
    return std::move(*this).Add(path, false, true);
  }

  SampleModule&& SampleModule::UnreadFile(
    const std::string_view path
  ) &&
  {
    return std::move(*this).Add(path, false, false);
  }

  SampleModule&& SampleModule::Link(
    const std::string_view path
  ) &&
  {
    return std::move(*this).Add(path, true, true);
  }

  Finding SampleModule::Refused(
    const int line,
    const std::string_view refusal,
    const std::string_view subject,
    const std::string_view object
  )
  {
    return RefusedIn(kDeclarationFile, line, refusal, subject, object);
  }

  Finding SampleModule::RefusedIn(
    const std::string_view path,
    const int line,
    const std::string_view refusal,
    const std::string_view subject,
    const std::string_view object
  )
  {
    return RefusedOutside("sample/" + std::string(path), line, refusal, subject, object);
  }

  Finding SampleModule::RefusedOutside(
    const std::string_view path,
    const int line,
    const std::string_view refusal,
    const std::string_view subject,
    const std::string_view object
  )
  {
    return {std::string(path), line, {}, std::string(refusal), std::string(subject), std::string(object)};
  }

  ModuleEvidence SampleModule::Evidence(
    const std::span<const Word> words
  ) const
  {
    std::vector<std::string> names{std::from_range, around_ | std::views::transform(&ProjectFile::path)};
    names.append_range(links_ | std::views::transform(&ProjectLink::path));
    std::vector<const Declaration*> modules;
    for (const auto& other : others_) {
      modules.push_back(&other);
    }
    return EvidenceOf(
      declaration_, words, names_, facts_, files_, Project(std::move(names), around_, links_, names_, facts_), modules
    );
  }
} // namespace architecture_guard
