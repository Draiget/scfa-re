// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation (ren_GroundSunOnce).
//
// With filtered shadows the sun term of a ground point costs up to 24 reads of the shadow map, and every layer drawn
// over the ground worked it out again for the same point: each decal, each splat and the dynamic lights' second pass.
// It depends on the point alone. One pass of the ground's triangles now stores it in the alpha of the
// picture of the ground's normals (which nothing read), ahead of the ground's colour, and the terrain effect's lookup
// takes it from there while `Reuse` is on (ShadowEffectPatch.cpp: TScfaGroundSun, ScfaGroundSun). The stored term is
// the lookup's own result at the pixel's ground point, in 8 bits.

namespace moho
{
  class Shadow;
} // namespace moho

namespace moho::groundsun
{
  /** `ren_GroundSunOnce`: 1 (the default) stores the ground's sun term once a frame, 0 looks it up per layer. */
  extern bool ren_GroundSunOnce;

  /** Whether this frame's ground can store its sun term: the patched terrain effect, a valid parallel light. */
  [[nodiscard]] bool Wanted(const Shadow& shadow);

  /** The pass drew: the picture of the ground's normals holds the term of `shadow`'s light in its alpha. */
  void Stored(const Shadow& shadow);

  /** The picture of the ground's normals was drawn again or the view changed: nothing is stored. */
  void Drop();

  /** Whether the term is stored, for a pass that is drawn only then. */
  [[nodiscard]] bool IsStored();

  /** The terrain effect's lookups take the stored term (`on`, and only while one is stored) or work it out. */
  void Reuse(bool on);
} // namespace moho::groundsun
