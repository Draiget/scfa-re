// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

/**
 * MSVC8's `std::remove` and `std::remove_if`: a pass that finds the first match, then a pass that shifts what follows.
 * Nothing in front of the first match is assigned to itself.
 */

#include <cstddef>

namespace fa
{
  /**
   * Shifts every element of `(first, last)` that does not equal `value` down over the hole at `first`, and returns the
   * new logical end.
   */
  template <class ForwardIt, class T>
  ForwardIt remove_shift(
    ForwardIt hole,
    ForwardIt first,
    ForwardIt last,
    const T& value
  )
  {
    for (; first != last; ++first) {
      if (!(*first == value)) {
        *hole = *first;
        ++hole;
      }
    }
    return hole;
  }

  /** Shifts the elements that do not equal `value` to the front, in order, and returns the new logical end. */
  template <class ForwardIt, class T>
  ForwardIt remove(
    ForwardIt first,
    ForwardIt last,
    const T& value
  )
  {
    for (; first != last; ++first) {
      if (*first == value) {
        break;
      }
    }

    if (first == last) {
      return first;
    }

    ForwardIt next = first;
    ++next;
    return remove_shift(first, next, last, value);
  }

  /**
   * Shifts every element of `(first, last)` that fails `pred` down over the
   * hole at `first`, and returns the new logical end.
   */
  template <class ForwardIt, class Pred>
  ForwardIt remove_if_shift(
    ForwardIt hole,
    ForwardIt first,
    ForwardIt last,
    Pred pred
  )
  {
    for (; first != last; ++first) {
      if (!pred(*first)) {
        *hole = *first;
        ++hole;
      }
    }
    return hole;
  }

  /**
   * The predicate form: same two-pass shape as `remove` above.
   */
  template <class ForwardIt, class Pred>
  ForwardIt remove_if(
    ForwardIt first,
    ForwardIt last,
    Pred pred
  )
  {
    for (; first != last; ++first) {
      if (pred(*first)) {
        break;
      }
    }

    if (first == last) {
      return first;
    }

    ForwardIt next = first;
    ++next;
    return remove_if_shift(first, next, last, pred);
  }
} // namespace fa
