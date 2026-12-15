// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

// Which of two places a member is declared at (added in our engine implementation).
//
// A 64-bit build can't have that layout anyway, so there the members every tick reads sit together, on
// few cache lines, and the rest behind them.
//
// Members whose construction or destruction does something (handles, containers, strings) keep their
// order among themselves, so what a constructor or a destructor does, and in which order, stays the same.
//
// Write the `;` after the macro, not in it: SCFA_PACKED_PLACE(bool mFlag);
#include "PlatformDefines.h"

#if SCFA_ARCH_64BIT
#define SCFA_RETAIL_PLACE(...)
#define SCFA_PACKED_PLACE(...) __VA_ARGS__
#else
#define SCFA_RETAIL_PLACE(...) __VA_ARGS__
#define SCFA_PACKED_PLACE(...)
#endif
