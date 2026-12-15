// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "gpg/core/reflection/Reflection.h"

namespace gpg
{
  struct SerHelperBase;
  class ReadArchive;
  class WriteArchive;
} // namespace gpg

namespace moho
{
  class CDecalBuffer;

  /**
   * Writes every live `CDecalHandle` in the intrusive handle list as an owned
   * tracked pointer, then a terminating null owned-pointer sentinel.
   */
  void WriteDecalHandles(const CDecalBuffer* buf, gpg::WriteArchive* ar);

} // namespace moho
