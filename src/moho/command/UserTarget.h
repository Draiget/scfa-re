// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/misc/WeakPtr.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class UserEntity;

  enum class UserTargetType : std::int32_t
  {
    None = 0,
    Entity = 1,
    Position = 2,
  };

  /**
   * `moho::UserTarget`: the UI-side command target. The sim-side network form is
   * `SSTITarget`, which carries an entity id instead of a live weak reference
   * (`ConvertUserCommandTargetToSSTITarget`).
   */
  struct UserTarget
  {
    UserTarget() = default;

    /**
     * An entity target: stores `UserTargetType::Entity` and links `targetEntity` onto `entity`'s weak chain (empty for
     * a null entity). Its one caller is `ProcessCommandDrag`'s cached-target arm.
     */
    explicit UserTarget(UserEntity* entity) noexcept;

    UserTargetType targetType{UserTargetType::None}; // +0x00
    WeakPtr<UserEntity> targetEntity;                // +0x04
    moho::math::Vector3<float> position;             // +0x0C
  };

  SCFA_LAYOUT_ASSERT(offsetof(UserTarget, targetEntity) == 0x04, "UserTarget::targetEntity offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(UserTarget, position) == 0x0C, "UserTarget::position offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(sizeof(UserTarget) == 0x18, "UserTarget size must be 0x18");
} // namespace moho
