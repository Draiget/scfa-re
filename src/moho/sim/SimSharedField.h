// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <atomic>
#include <type_traits>

#include "platform/PlatformDefines.h"

namespace moho
{
  /**
   * Engine addition: a field the sim thread writes while a sim worker may read it. The path searches run ahead on
   * the workers (sim_ParallelPath, 64-bit) read other units' state bits and alt-footprint flags through the unit grid
   * while the army tick's navigators write their own unit's; a search's every traversability answer is asked again
   * on the sim thread before its path is taken, so a stale value never reaches the game, but a plain read and a plain
   * write at the same time are undefined. Both sides of such a field go through these relaxed atomic accesses on
   * 64-bit (the same plain moves on x64); 32-bit runs no searches ahead and keeps plain accesses.
   */
  template <class T>
  [[nodiscard]] inline T SIM_SharedRead(
    const T& field
  ) noexcept
  {
    static_assert(std::is_trivially_copyable_v<T>);
#if SCFA_ARCH_64BIT
    return std::atomic_ref<T>(const_cast<T&>(field)).load(std::memory_order_relaxed);
#else
    return field;
#endif
  }

  template <class T>
  inline void SIM_SharedWrite(
    T& field,
    const std::type_identity_t<T> value // not deduced: `field | 1ull` is unsigned long long where T is unsigned long
  ) noexcept
  {
    static_assert(std::is_trivially_copyable_v<T>);
#if SCFA_ARCH_64BIT
    std::atomic_ref<T>(field).store(value, std::memory_order_relaxed);
#else
    field = value;
#endif
  }
} // namespace moho
