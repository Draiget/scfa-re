// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

/**
 * VS2005 builds with `_SECURE_SCL=1`, so every shipped `std::vector`, `list`,
 * `map`, `set` and `deque` opens with a `_Container_proxy*` and every
 * `std::string` with an allocator word.
 *
 * - Standalone tools that compile engine sources without CMake
 *   (`tools/difffuzz`) get it too.
 * - 0: the game's builds, on every platform. The words are gone, and
 *   `platform/LayoutAsserts.h` makes `SCFA_LAYOUT_ASSERT` a no-op, because its
 *   numbers describe the form above.
 */
#ifndef SCFA_RETAIL_LAYOUT
#define SCFA_RETAIL_LAYOUT 1
#endif
