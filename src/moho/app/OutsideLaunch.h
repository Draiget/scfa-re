// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. No license is granted; see LEGAL.md.
#pragma once

// Engine addition: the startup check of how the game was started, run by WinMain and the Linux client's main before
// anything else reads the command line.
//
// The game normally starts from its own shortcut and runs its lobby itself (the in-game launcher). Another program
// may still start it to run the lobby (`/gpgnet <address>`, the FAF client's way), on three conditions:
//
// - the game plays over its own network (`/nativenet`, docs/LAUNCHER_NATIVE_NETWORK.md), never through another
//   program's network adapter;
// - the copy is an official release: release.json and release.json.sig lie next to the exe (scfa-re-setup and the
//   updater put them there), the signature checks against the release key compiled in (ReleaseSigning.h), and
//   release.json lists a game file with the SHA-256 this exe has (by content: a launcher may name it otherwise);
// - the launcher isn't one this engine refuses (UpdateRules.h, IsRefusedLauncher), which is refused whatever it asks.
//
// Test builds for the multiplayer test rigs (build.ps1 -Name, SCFA_EXTERNAL_LAUNCH_LINK) skip the first two.

#include <optional>
#include <string>

namespace moho
{
  /**
   * Checks how the game was started and tells CFG_GetArgOption whether the command line's `/gpgnet` may be used.
   * Returns the message for the player when the game must not start, after writing it to the log.
   */
  [[nodiscard]] std::optional<std::string> APP_CheckOutsideLaunch();
} // namespace moho
