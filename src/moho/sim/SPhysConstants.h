// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/math/Vector3.h"

namespace gpg
{
  class RType;
  class ReadArchive;
  class WriteArchive;
} // namespace gpg

namespace moho
{
  struct SPhysConstants
  {
    /**
     * Initializes gravity constants to `(0.0f, -4.9f, 0.0f)`.
     */
    SPhysConstants() noexcept;

    /**
     * Loads the reflected `mGravity` vector.
     */
    void MemberDeserialize(gpg::ReadArchive* archive);

    /**
     * Saves the reflected `mGravity` vector.
     */
    void MemberSerialize(gpg::WriteArchive* archive) const;

    static gpg::RType* sType;

    moho::math::Vector3f mGravity;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SPhysConstants) == 0x0C, "SPhysConstants size must be 0x0C");
} // namespace moho
