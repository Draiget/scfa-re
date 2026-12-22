// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): the routines with a sine, cosine or tangent, on the fast kernels.
// Decide.h says what they return.
#pragma once

#include "legacy/math/X87Soft.h"
#include "legacy/math/x87/common/LaneOrder.h"
#include "legacy/math/x87/fast/Decide.h"
#include "legacy/math/x87/fast/ErrorBound.h"
#include "legacy/math/x87/fast/TrigKernel.h"

#pragma clang fp contract(off)

namespace fa::x87::fast
{
  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool Sinf(
    const float x,
    float& out
  ) noexcept
  {
    double v;
    return SinOrCos(x, Trig::Sine, v) && DecideFloat(v, kSineMargin * kMarginScale, out);
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool Cosf(
    const float x,
    float& out
  ) noexcept
  {
    double v;
    return SinOrCos(x, Trig::Cosine, v) && DecideFloat(v, kSineMargin * kMarginScale, out);
  }

  /// Sinf() and Cosf() of one operand from one reduction. False when either is undecided.
  template <int kMarginScale = 1, Angles kAngles = Angles::Any>
  [[nodiscard, gnu::always_inline]] inline bool SinCosf(
    const float x,
    SineCosine& out
  ) noexcept
  {
    SineCosine64 v;
    return SinCos<kAngles>(x, v) && DecideFloat(v.sine, kSineMargin * kMarginScale, out.sine) &&
      DecideFloat(v.cosine, kSineMargin * kMarginScale, out.cosine);
  }

  template <int kMarginScale = 1, Angles kAngles = Angles::Any>
  [[nodiscard, gnu::always_inline]] inline bool Tanf(
    const float x,
    float& out
  ) noexcept
  {
    double v;
    return Tan<kAngles>(x, v) && DecideFloat(v, kTangentMargin * kMarginScale, out);
  }

  /**
   * @name Products with a sine or cosine
   *
   * A zero factor gives an exact zero, which no rounding decision accepts. Its sign is the operands': a
   * cosine keeps the bound relative to itself, so its approximation has the right one.
   */
  /// @{
  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool SinTimesCos(
    const float sinArg,
    const float cosArg,
    float& out
  ) noexcept
  {
    Double2 v;
    if (!SinCos2(Double2{sinArg, cosArg}, Trig::Sine, Trig::Cosine, v)) [[unlikely]] {
      return false;
    }
    if (DecideFloat(v[1] * v[0], kSineProductMargin * kMarginScale, out)) [[likely]] {
      return true;
    }
    out = static_cast<float>(v[1]) * sinArg;
    return sinArg == 0.0f;
  }

  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool CosTimesCos(
    const float firstArg,
    const float secondArg,
    float& out
  ) noexcept
  {
    Double2 v;
    return SinCos2(Double2{firstArg, secondArg}, Trig::Cosine, Trig::Cosine, v) &&
      DecideFloat(v[1] * v[0], kSineProductMargin * kMarginScale, out);
  }

  template <int kMarginScale = 1, Angles kAngles = Angles::Any>
  [[nodiscard, gnu::always_inline]] inline bool SinOfProductTimes(
    const float a,
    const float b,
    const float factor,
    float& out
  ) noexcept
  {
    const double product = Round24Even(static_cast<double>(a) * static_cast<double>(b));
    double sine;
    if (!SinOrCos<kAngles>(product, Trig::Sine, sine)) [[unlikely]] {
      return false;
    }
    if (DecideFloat(sine * static_cast<double>(factor), kSineTimesMargin * kMarginScale, out)) [[likely]] {
      return true;
    }
    out = static_cast<float>(product == 0.0 ? product : sine) * factor;
    return (product == 0.0 || factor == 0.0f) && Abs(factor) < __builtin_inff();
  }
  /// @}

  /// sin(angle) times the inverse sine, to 24 bits. The sine of a blend's zero end is that zero.
  template <int kMarginScale>
  [[nodiscard, gnu::always_inline]] inline bool SlerpWeight(
    const double angle,
    const double sine,
    const double inverse,
    double& weight
  ) noexcept
  {
    if (Decide24(sine * inverse, kSineTimesMargin * kMarginScale, weight)) [[likely]] {
      return true;
    }
    weight = angle * inverse;
    return angle == 0.0;
  }

  /// Writes `outLanes` only when it returns true, so the exact model can redo an aliased call.
  template <int kMarginScale = 1>
  [[nodiscard, gnu::always_inline]] inline bool SlerpSphericalBlend(
    float* const outLanes,
    const float* const q1Lanes,
    const float* const rhsLanes,
    const float angle,
    const float oneMinusT,
    const float t
  ) noexcept
  {
    const double a = angle;
    const double firstAngle = a * static_cast<double>(oneMinusT); // exact, as every product of two floats
    const double secondAngle = a * static_cast<double>(t);
    double lanes = 0.0;
    for (int lane = 0; lane < 4; ++lane) {
      lanes += Abs(static_cast<double>(q1Lanes[lane])) + Abs(static_cast<double>(rhsLanes[lane]));
    }
    double whole;
    Double2 parts;
    double inverse;
    double w1;
    double w2;
    // `lanes` bounds the operands read before the first store, not one that a store has replaced.
    if (detail::StoresAheadOfReads<4>(outLanes, q1Lanes) || detail::StoresAheadOfReads<4>(outLanes, rhsLanes))
      [[unlikely]] {
      return false;
    }
    if (!(lanes < 0x1p200 && SinOrCos(a, Trig::Sine, whole) &&
          SinCos2(Double2{Round24Even(firstAngle), Round24Even(secondAngle)}, Trig::Sine, Trig::Sine, parts) &&
          Decide24(1.0 / whole, kSineTimesMargin * kMarginScale, inverse) &&
          SlerpWeight<kMarginScale>(firstAngle, parts[0], inverse, w1) &&
          SlerpWeight<kMarginScale>(secondAngle, parts[1], inverse, w2))) {
      return false;
    }
    for (int lane = 0; lane < 4; ++lane) {
      const double q = Round24Even(static_cast<double>(q1Lanes[lane]) * w1);
      const double r = Round24Even(static_cast<double>(rhsLanes[lane]) * w2);
      outLanes[lane] = static_cast<float>(Round24Even(q + r));
    }
    return true;
  }
} // namespace fa::x87::fast
