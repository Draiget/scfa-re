// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "moho/misc/WeakPtr.h"
#include "moho/render/camera/VTransform.h"

namespace scfa
{
  class RType;
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class Entity;

  /**
   * Address owner: Entity::mAttachInfo at +0x18C
   *
   * Stores current parent-attach linkage and local attach transform.
   *
   * - first 8 bytes are `WeakPtr<Entity>` intrusive link state.
   * - owner slot stores encoded pointer to owner's weak-link head slot.
   * - second dword links this node into owner weak-chain.
   *
   * +0x10 is one `VTransform`: the serializer moves it through `VTransform`'s
   * RType.
   */
  struct SEntAttachInfo
  {
    inline static scfa::RType* sType = nullptr;

    WeakPtr<Entity> mAttachTargetWeak; // +0x00

    std::int32_t mParentBoneIndex; // +0x08
    std::int32_t mChildBoneIndex;  // +0x0C
    VTransform mRelativeTransform; // +0x10

    /**
     * Detached: no target, both bones -1, identity relative transform. Inlined
     * wherever an attach info is embedded.
     */
    SEntAttachInfo() noexcept
      : mParentBoneIndex(-1)
      , mChildBoneIndex(-1)
    {}

    /**
     * Links to `parent`'s weak chain (`parent ? parent + 4 : 0`, push-front), stores both bone indices and copies
     * `relativeTransform`.
     */
    SEntAttachInfo(
      Entity* parent,
      std::int32_t childBoneIndex,
      std::int32_t parentBoneIndex,
      const VTransform& relativeTransform
    ) noexcept;

    [[nodiscard]] WeakPtr<Entity>& TargetWeakLink() noexcept
    {
      return mAttachTargetWeak;
    }

    [[nodiscard]] const WeakPtr<Entity>& TargetWeakLink() const noexcept
    {
      return mAttachTargetWeak;
    }

    [[nodiscard]] bool HasAttachTarget() const noexcept
    {
      return TargetWeakLink().HasValue();
    }

    // Defined in Entity.h, where `Entity` is complete: decoding the weak link
    // is the downcast from the entity's `WeakObject`.
    [[nodiscard]] Entity* GetAttachTargetEntity() const noexcept;

    /**
     * Deserializes weak-parent linkage, bone indices, and relative attach transform payload.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes weak-parent linkage, bone indices, and relative attach transform payload.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SEntAttachInfo) == 0x2C, "SEntAttachInfo size must be 0x2C");
  SCFA_LAYOUT_ASSERT(
    offsetof(SEntAttachInfo, mAttachTargetWeak) == 0x00,
    "SEntAttachInfo::mAttachTargetWeak offset must be 0x00"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SEntAttachInfo, mParentBoneIndex) == 0x08,
    "SEntAttachInfo::mParentBoneIndex offset must be 0x08"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SEntAttachInfo, mChildBoneIndex) == 0x0C,
    "SEntAttachInfo::mChildBoneIndex offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(SEntAttachInfo, mRelativeTransform) == 0x10,
    "SEntAttachInfo::mRelativeTransform offset must be 0x10"
  );
} // namespace moho
