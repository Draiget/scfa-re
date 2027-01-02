// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "core/checks/structure/outside-headers/OutsideHeaderIsDeclared.h"

#include "core/evidence/ModuleEvidence.h"
#include "core/facts/kinds/includes/IncludeFact.h"
#include "core/model/declaration/Declaration.h"
#include "core/model/names/NamePool.h"
#include "core/model/paths/Paths.h"
#include "core/rule/contract/Rule.h"
#include "core/rule/sample/SampleModule.h"

#include <algorithm>
#include <array>
#include <string>
#include <string_view>

namespace architecture_guard
{
  namespace
  {
    constexpr std::array kRefusals{
      Refusal{
        "undeclared-header",
        "`{subject}` includes `{object}` from outside the module without declaring it",
        "A library, a system or another module becomes a need of this part without anybody deciding it.",
        "Do without it, or reach it through a contract that an outer part fulfils. When the duty of this part needs "
        "it, "
        "declare `header` for it."
      },
      Refusal{
        "project-header-in-core",
        "`{subject}` lies in the core and includes `{object}`, a header of this project from outside the module",
        "The core would change with code that it does not know, and could not be built or tested without it.",
        "Let the core own a contract for what it needs, and fulfil it in an outer part. No `header` permits this one."
      }
    };
    constexpr std::array kWords{
      Word{
        "header",
        Owner::Part,
        {},
        "A header from outside the module that this part may include, as its includes write it."
      },
      Word{"header", Owner::Layer, {}, "The same for each part of the layer."}
    };

    bool IsInOrBelow(
      const std::string_view path,
      const std::string_view folder
    )
    {
      return path == folder || LiesBelow(path, folder);
    }

    /**
     * Whether `part` lies in the core: in the widest folder around the innermost layer, the first one, that leaves
     * another layer outside. The layers of one core may lie side by side in it. In a module of one layer no order
     * tells what is inside; there a step of the folder that is called `core` does.
     */
    bool IsCore(
      const Declaration& declaration,
      const Part& part
    )
    {
      const auto& layers = declaration.layers;
      if (layers.size() < 2) {
        return ("/" + part.folder + "/").contains("/core/");
      }
      const std::string_view innermost = layers.front().folder;
      for (auto end = innermost.find('/'); end != std::string_view::npos; end = innermost.find('/', end + 1)) {
        const auto folder = innermost.substr(0, end);
        const bool holdsAll = std::ranges::all_of(layers, [&](const Layer& layer) {
          return IsInOrBelow(layer.folder, folder);
        });
        if (!holdsAll) {
          return IsInOrBelow(part.folder, folder);
        }
      }
      return IsInOrBelow(part.folder, innermost);
    }

    void Judge(
      const ModuleEvidence& module,
      Verdict& verdict
    )
    {
      for (const auto& inclusion : module.inclusions) {
        if (inclusion.reach != Reach::Outside) {
          continue;
        }
        verdict.Judged();
        const auto& from = module.files[inclusion.from];
        const auto header = module.names.Spelled(inclusion.path);
        if (inclusion.inProject && IsCore(module.declaration, module.PartOf(inclusion.from))) {
          verdict.Refuse(
            "project-header-in-core", from.path, inclusion.line, module.PartOf(inclusion.from).folder, header
          );
        } else if (!Permits(module.declaration, from.part, "header", header)) {
          verdict.Refuse("undeclared-header", from.path, inclusion.line, module.PartOf(inclusion.from).folder, header);
        }
      }
    }

    std::vector<Sample> Samples()
    {
      const auto with = [](const std::string_view path) {
        return SampleModule("module m\nlayer x\npart x/a\nheader map\npart x/b\nheader set lib/L.h")
          .File("x/a/A.h")
          .File("x/b/B.h")
          .With<IncludeFact>(path, 3);
      };
      const auto refused = [&](const std::string_view path) {
        return Sample{with(path), {SampleModule::RefusedIn("x/b/B.h", 3, "undeclared-header", "x/b", path)}};
      };
      const auto inFolder = [](const std::string_view folder, const std::string_view path, const bool angled) {
        const std::string name(folder);
        return SampleModule("module m\nlayer " + name + "\npart " + name + "/a\nheader Engine.h engine.h game/Engine.h")
          .Outside("game/Engine.h")
          .File(name + "/a/A.h")
          .With<IncludeFact>(path, 3, angled);
      };
      const auto refusedInCore = [&](const std::string_view path, const bool angled) {
        return Sample{
          inFolder("core", path, angled),
          {SampleModule::RefusedIn("core/a/A.h", 3, "project-header-in-core", "core/a", path)}
        };
      };
      const auto layered = [](const std::string_view layers, const std::string_view folder) { // each with one part
        std::string declaration = "module m";
        for (std::size_t at = 0; at < layers.size();) {
          const auto end = std::min(layers.find(' ', at), layers.size());
          const std::string name(layers.substr(at, end - at));
          declaration += "\nlayer " + name + "\npart " + name + "/a\nheader game/Engine.h";
          at = end + 1;
        }
        return SampleModule(declaration)
          .Outside("game/Engine.h")
          .File(std::string(folder) + "/a/A.h")
          .With<IncludeFact>("game/Engine.h", 3);
      };
      const auto refusedIn = [&](const std::string_view layers, const std::string_view folder) {
        const std::string name(folder);
        return Sample{
          layered(layers, folder),
          {SampleModule::RefusedIn(name + "/a/A.h", 3, "project-header-in-core", name + "/a", "game/Engine.h")}
        };
      };
      const auto ofTheLibrary = [](const std::string_view permitted, const bool angled) {
        return SampleModule("module m\nlayer core\npart core/a\nheader " + std::string(permitted))
          .Outside("game/string.h")
          .File("core/a/A.h")
          .With<IncludeFact>("string.h", 3, angled);
      };
      return {
        refusedIn("calculation adapters", "calculation"),
        refusedIn("core/model core/rule adapters", "core/model"),
        refusedIn("core/model core/rule adapters", "core/rule"),
        refusedIn("src/calculation src/adapters", "src/calculation"),
        {layered("core/model core/rule adapters", "adapters")},
        {layered("core adapters/core", "adapters/core")},
        {layered("src/calculation src/adapters", "src/adapters")},
        {ofTheLibrary("string.h", true)},
        {ofTheLibrary("map", true),
         {SampleModule::RefusedIn("core/a/A.h", 3, "undeclared-header", "core/a", "string.h")}},
        {ofTheLibrary("string.h", false),
         {SampleModule::RefusedIn("core/a/A.h", 3, "project-header-in-core", "core/a", "string.h")}},
        {inFolder("adapters", "game/Engine.h", false)},
        {inFolder("core", "engine.h", true)}, // a header of the system, by the size of its letters
        refusedInCore("game/Engine.h", false),
        refusedInCore("Engine.h", true),
        {with("set")},
        {with("lib/L.h")},
        {SampleModule("module m\nlayer x\nheader map\npart x/a").File("x/a/A.h").With<IncludeFact>("map", 3)},
        {with("x/a/A.h"), {}, false},
        refused("map"),
        refused("L.h"),
        refused("../../../lib/L.h"),
        refused("/lib/L.h"),
      };
    }
  } // namespace

  Rule OutsideHeaderIsDeclared()
  {
    return {
      "outside-header-is-declared",
      "A header from outside the module is one that the part declares.",
      kRefusals,
      kWords,
      Judge,
      Samples
    };
  }
} // namespace architecture_guard
