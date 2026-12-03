#pragma once

// Engine addition: the updater's decisions (moho/app/LauncherUpdates.cpp) as functions of their inputs alone, so
// tests/online/UpdateRulesTests.cpp covers them without a network, a Lua state or an installed game.

#include <expected>
#include <string>
#include <string_view>
#include <utility>

#include "online/Json.h"

namespace moho
{
  /** "2026.11.016" and "2026.11.016-nightly": a build of a release itself, which installs others over it. */
  [[nodiscard]] bool IsReleaseVersion(std::string_view version);

  /** Whether release `a` came out before release `b`; a nightly comes before the release of its number. */
  [[nodiscard]] bool IsOlderRelease(std::string_view a, std::string_view b);

  /** Whether the staged release `tag` is of no use to the `running` build: both are releases, and it isn't newer. */
  [[nodiscard]] bool IsStaleStage(std::string_view tag, std::string_view running);

  /**
   * Where release files may come from: GitHub's release downloads, and the host of `testBase` (FAF_RELEASES_URL) unless
   * it is empty.
   */
  [[nodiscard]] bool AllowedReleaseUrl(std::string_view url, std::string_view testBase);

  /** release.json's entry with `field` == `value`: its file name and SHA-256 (lowercase). */
  [[nodiscard]] std::expected<std::pair<std::string, std::string>, std::string>
  ManifestFile(const faf::online::JsonNode& manifest, const std::string& field, const std::string& value);
} // namespace moho
