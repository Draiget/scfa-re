// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "gpg/core/reflection/Reflection.h"

namespace moho::resource_reflection
{
  [[nodiscard]] gpg::RType* ResolveCAniSkelType();
  [[nodiscard]] gpg::RType* ResolveCParticleTextureType();
  [[nodiscard]] gpg::RType* ResolveCSimResourcesType();
  [[nodiscard]] gpg::RType* ResolveISimResourcesType();
  [[nodiscard]] gpg::RType* ResolveIResourcesType();
  /**
   * Returns cached `RD3DTextureResource` reflected type, resolving it lazily.
   */
  [[nodiscard]] gpg::RType* ResolveRD3DTextureResourceType();
  /**
   * Returns cached `ID3DTextureSheet` reflected type, resolving it lazily.
   */
  [[nodiscard]] gpg::RType* ResolveID3DTextureSheetType();

  void AddBase(gpg::RType* ownerType, gpg::RType* baseType);

} // namespace moho::resource_reflection
