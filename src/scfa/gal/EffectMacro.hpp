// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include "legacy/containers/String.h"

namespace scfa::gal
{
  class EffectMacro
  {
  public:
    EffectMacro() = default;

    /**
     * Copy-constructs one effect-macro entry by assigning both key/value
     * text lanes from source.
     */
    EffectMacro(const EffectMacro& other);

    /**
     * Constructs one effect-macro entry from raw C-string key/value pairs.
     */
    EffectMacro(const char* keyText, const char* valueText);

    /**
     * Owns the scalar-deleting destructor thunk for effect macro entries.
     */
    virtual ~EffectMacro();

  public:
    fa::string keyText_;   // +0x04
    fa::string valueText_; // +0x20
  };

  SCFA_LAYOUT_ASSERT(offsetof(EffectMacro, keyText_) == 0x04, "EffectMacro::keyText_ offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(EffectMacro, valueText_) == 0x20, "EffectMacro::valueText_ offset must be 0x20");
  SCFA_LAYOUT_ASSERT(sizeof(EffectMacro) == 0x3C, "EffectMacro size must be 0x3C");
} // namespace scfa::gal
