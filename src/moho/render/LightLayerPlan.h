// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <cstdint>

// Added in our engine implementation (`ren_LightLayer`): which call of a view draws the light layer (LightLayer.h).
// Ambient light, the lamps and bounce light are drawn by three calls in that order with nothing drawn between them, so
// the last of them that runs can put the light of all three on the frame. Header only:
// tests/render/LightLayerPlanTests.cpp.
namespace moho
{
  /** The light that goes into the layer when the call that makes it comes. */
  struct LightLayerTerms
  {
    bool ambient = false; // traced ambient light
    bool lamps = false;
    bool bounce = false;
  };

  /** The call that draws the layer: none when a term is alone and draws itself. */
  enum class LightLayerOwner : std::uint8_t
  {
    None,
    Lamps,
    Bounce,
  };

  /** The last call of the terms, when there are at least two. */
  [[nodiscard]] constexpr LightLayerOwner LightLayerOwnerOf(
    const LightLayerTerms& terms
  ) noexcept
  {
    if (terms.bounce) {
      return (terms.ambient || terms.lamps) ? LightLayerOwner::Bounce : LightLayerOwner::None;
    }
    return (terms.ambient && terms.lamps) ? LightLayerOwner::Lamps : LightLayerOwner::None;
  }

  /**
   * What waits for a later call of the view. The bounce call has conditions of its own the layer can't ask, so light
   * waits for it only once it has come, and never again after a call that was counted on stayed out.
   */
  class LightLayerPass
  {
  public:
    /** Ambient light starts a view. False when the last view's light still waits: its call stayed out. */
    bool StartAmbient() noexcept
    {
      return Restart();
    }

    /** The lamps are asked for a view, after its ambient light when that is on. False as StartAmbient. */
    bool StartLamps() noexcept
    {
      const bool kept = !mLampsAsked || Restart();
      mLampsAsked = true;
      return kept;
    }

    /** Ambient light waits for `owner`'s call. */
    void HoldAmbient(
      const LightLayerOwner owner
    ) noexcept
    {
      mOwner = owner;
      mAmbient = owner != LightLayerOwner::None;
    }

    /** The lamps wait for the bounce call. */
    void HoldLamps() noexcept
    {
      mOwner = LightLayerOwner::Bounce;
    }

    /** The bounce call came. True when light waits for it. */
    bool BounceCame() noexcept
    {
      mBounceSeen = true;
      return mOwner == LightLayerOwner::Bounce;
    }

    /** The bounce call comes next. True when it puts lamps over a copy of the frame; else it only blends onto it. */
    [[nodiscard]] bool BounceNeedsFrameCopy(
      const bool lampsInView
    ) const noexcept
    {
      return mOwner == LightLayerOwner::Bounce && lampsInView;
    }

    /** The view's light is on the frame. */
    void Finish() noexcept
    {
      mOwner = LightLayerOwner::None;
      mAmbient = false;
      mLampsAsked = false;
    }

    [[nodiscard]] LightLayerOwner Owner() const noexcept
    {
      return mOwner;
    }

    [[nodiscard]] bool HoldsAmbient() const noexcept
    {
      return mAmbient;
    }

    [[nodiscard]] bool CountsOnBounce() const noexcept
    {
      return mBounceSeen && !mBounceMissed;
    }

  private:
    bool Restart() noexcept
    {
      const bool missed = mOwner == LightLayerOwner::Bounce;
      mBounceMissed = mBounceMissed || missed;
      Finish();
      return !missed;
    }

    LightLayerOwner mOwner = LightLayerOwner::None;
    bool mAmbient = false;
    bool mLampsAsked = false;
    bool mBounceSeen = false;
    bool mBounceMissed = false;
  };
} // namespace moho
