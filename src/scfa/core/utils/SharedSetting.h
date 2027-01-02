// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

// Added in our engine implementation (issue #1503): a setting that one thread changes while others read it. Each
// number behind a console command is one (moho::TConVar).

#include <atomic>
#include <type_traits>

namespace scfa
{
  /**
   * A number or a switch. A read is the one load that it is for a setting without this. It has no copy: a copy would be
   * a second setting that no command changes.
   */
  template <typename T>
  class TSharedSetting
  {
    static_assert(std::is_arithmetic_v<T> && std::atomic_ref<T>::is_always_lock_free);

  public:
    constexpr explicit TSharedSetting(
      const T value = T{}
    ) noexcept
      : mValue(value)
    {}

    TSharedSetting(const TSharedSetting&) = delete;
    TSharedSetting& operator=(const TSharedSetting&) = delete;

    T operator=(
      const T value
    ) noexcept
    {
      std::atomic_ref<T>(mValue).store(value, std::memory_order_relaxed);
      return value;
    }

    [[nodiscard]] T Get() const noexcept
    {
      return std::atomic_ref<T>(mValue).load(std::memory_order_relaxed);
    }

    [[nodiscard]] operator T() const noexcept
    {
      return Get();
    }

    /**
     * Sets it and returns what it was.
     */
    T Exchange(
      const T value
    ) noexcept
    {
      return std::atomic_ref<T>(mValue).exchange(value, std::memory_order_relaxed);
    }

    /**
     * Sets it where it still is `expected`. Otherwise false, with what it is in `expected`.
     */
    [[nodiscard]] bool SetIfStill(
      T& expected,
      const T value
    ) noexcept
    {
      return std::atomic_ref<T>(mValue).compare_exchange_strong(expected, value, std::memory_order_relaxed);
    }

    /**
     * What it says. Below 0 nobody has set it yet: then it becomes `usual()`, unless it is set while that is worked
     * out.
     */
    template <typename Usual>
    [[nodiscard]] T GetOrUsual(
      const Usual& usual
    )
    {
      T value = Get();
      if (value < 0) [[unlikely]] {
        const T first = usual();
        if (SetIfStill(value, first)) {
          value = first;
        }
      }
      return value;
    }

  private:
    alignas(std::atomic_ref<T>::required_alignment) mutable T mValue;
  };
} // namespace scfa
