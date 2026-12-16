// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/containers/String.h"

namespace moho
{
  class IWinApp
  {
  public:
    /**
     * Initializes app identity strings used by startup/logging flows.
     */
    IWinApp(scfa::StrArg shortNameArg, scfa::StrArg longNameArg);

    /**
     * Releases owned string buffers and resets base app identity state.
     */
    virtual ~IWinApp();

    /**
     * std::basic_string<char,...>&, bool
     *
     * Default command-line help text provider.
     */
    virtual bool AppGetHelpText(fa::string& outHelpText, bool shortMode);

    /**
     * Performs shared app service bootstrap before concrete app init.
     */
    virtual bool AppInitCommonServices();

    /**
     * Concrete app startup phase.
     */
    virtual bool Init() = 0;

    /**
     * Concrete app main-frame phase.
     */
    virtual void Main() = 0;

    /**
     * Concrete app shutdown phase.
     */
    virtual void Destroy() = 0;

    /**
     * Low-level keyboard-hook gating probe (default false).
     */
    virtual bool AppDoSuppressWindowsKeys() const;

    /**
     * Returns the cached process exit code lane stored in `exitValue`.
     */
    [[nodiscard]] std::int32_t GetExitValue() const;

  public:
    // +0x04
    fa::string shortName;
    // +0x20
    fa::string longName;
    // +0x3C
    std::int32_t exitValue;
  };

  SCFA_LAYOUT_ASSERT(offsetof(IWinApp, shortName) == 0x04, "IWinApp::shortName offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(IWinApp, longName) == 0x20, "IWinApp::longName offset must be 0x20");
  SCFA_LAYOUT_ASSERT(offsetof(IWinApp, exitValue) == 0x3C, "IWinApp::exitValue offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(sizeof(IWinApp) == 0x40, "IWinApp size must be 0x40");
} // namespace moho
