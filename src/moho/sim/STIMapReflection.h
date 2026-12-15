// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class STIMap;

  /**
   * Constructs/preregisters RTTI metadata for `STIMap`.
   */
  [[nodiscard]] gpg::RType* preregister_STIMapTypeInfo();
} // namespace moho

namespace gpg
{
  /**
   * Builds one typed reflection reference for a `STIMap*` pointer.
   */
  gpg::RRef* RRef_STIMap(gpg::RRef* outRef, moho::STIMap* value);

  /**
   * Reads one tracked-pointer lane, upcasts it to `STIMap`, and raises
   * `SerializationError` on mismatched pointee type.
   */
  [[nodiscard]] moho::STIMap* ReadPointerSTIMap(gpg::ReadArchive* archive, const gpg::RRef& ownerRef);

  /**
   * Writes one `STIMap*` as an unowned tracked-pointer lane owned by
   * `ownerRef`.
   */
  gpg::WriteArchive*
  WriteUnownedPointerSTIMap(moho::STIMap* value, gpg::WriteArchive* archive, const gpg::RRef& ownerRef);

} // namespace gpg
