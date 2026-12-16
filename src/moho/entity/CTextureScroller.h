// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>
#include <cstdint>

#include "scfa/core/reflection/Reflection.h"
#include "moho/ui/EScrollTypeTypeInfo.h"
#include "moho/math/Vector2.h"

namespace scfa
{
  class ReadArchive;
  class WriteArchive;
} // namespace scfa

namespace moho
{
  class Entity;

  /**
   * Runtime scroll-configuration payload stored by `CTextureScroller`.
   */
  struct SScroller
  {
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    static scfa::RType* sType;

    /**
     * Seeds one scroller payload with mode `None`, zero timing/scroll lanes, and unit scale factors for both UV
     * channels.
     */
    SScroller() noexcept;

    EScrollType mType;      // +0x00
    float mFloat04;         // +0x04
    float mFloat08;         // +0x08
    float mFloat0C;         // +0x0C
    float mFloat10;         // +0x10
    moho::math::Vector2f mScroll1; // +0x14
    moho::math::Vector2f mScroll2; // +0x1C
    float mFloat24;         // +0x24
    float mFloat28;         // +0x28
  };

  class CTextureScroller
  {
  public:
    static scfa::RType* sType;

    /**
     * Returns cached reflected type metadata for `CTextureScroller`,
     * resolving it through RTTI lookup on first use.
     */
    [[nodiscard]] static scfa::RType* StaticGetClass();

    /**
     * Binds one owning entity pointer and seeds one default "none" scroller
     * payload with zero direction/speed lanes.
     */
    explicit CTextureScroller(Entity* owner);

    /**
     * Copies one scroller payload in (`rep movsd`, 0x0B dwords into this+0x04), then applies the mode's reset: `None`
     * snaps the owning entity's scroll lanes together (i.e. `Entity::StopScroll`).
     */
    void SetScroller(const SScroller& scroller) noexcept;

    /**
     * Advances one texture-scroll lane according to configured mode:
     * ping-pong stepping, manual UV drift, or motion-derived UV projection.
     */
    void Tick();

    /**
     * Deserializes owner entity pointer, scroller configuration payload, then
     * reads direction/speed lanes.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes owner entity pointer, scroller configuration payload, then
     * emits direction/speed lanes.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

  public:
    Entity* mEntity;      // +0x00
    SScroller mScroller;  // +0x04
    std::uint8_t mDir[2]; // +0x30
    std::uint8_t mPad32[2];
    std::int32_t mSpeed[2]; // +0x34
  };

  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mType) == 0x00, "SScroller::mType offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mFloat04) == 0x04, "SScroller::mFloat04 offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mFloat08) == 0x08, "SScroller::mFloat08 offset must be 0x08");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mFloat0C) == 0x0C, "SScroller::mFloat0C offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mFloat10) == 0x10, "SScroller::mFloat10 offset must be 0x10");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mScroll1) == 0x14, "SScroller::mScroll1 offset must be 0x14");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mScroll2) == 0x1C, "SScroller::mScroll2 offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mFloat24) == 0x24, "SScroller::mFloat24 offset must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(SScroller, mFloat28) == 0x28, "SScroller::mFloat28 offset must be 0x28");
  SCFA_LAYOUT_ASSERT(sizeof(SScroller) == 0x2C, "SScroller size must be 0x2C");

  SCFA_LAYOUT_ASSERT(offsetof(CTextureScroller, mEntity) == 0x00, "CTextureScroller::mEntity offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(CTextureScroller, mScroller) == 0x04, "CTextureScroller::mScroller offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(CTextureScroller, mDir) == 0x30, "CTextureScroller::mDir offset must be 0x30");
  SCFA_LAYOUT_ASSERT(offsetof(CTextureScroller, mSpeed) == 0x34, "CTextureScroller::mSpeed offset must be 0x34");
  SCFA_LAYOUT_ASSERT(sizeof(CTextureScroller) == 0x3C, "CTextureScroller size must be 0x3C");

  /**
   * Owns reflected metadata for `CTextureScroller`. Standalone data payload
   * (no reflected base -- `Init` never calls `AddBase`).
   */
  class CTextureScrollerTypeInfo final : public scfa::RType
  {
  public:
    /**
     * Preregisters the `CTextureScroller` RTTI descriptor during startup.
     */
    CTextureScrollerTypeInfo();

    /**
     * Defaulted in source: the compiler-generated `~RType()` reproduces this
     * behavior.
     */
    ~CTextureScrollerTypeInfo() override = default;

    [[nodiscard]] const char* GetName() const override;

    /** Sets `size_ = sizeof(CTextureScroller)`. */
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(CTextureScrollerTypeInfo) == 0x64, "CTextureScrollerTypeInfo size must be 0x64");

  /**
   * Constructs the startup-owned `CTextureScrollerTypeInfo` singleton and
   * installs process-exit cleanup.
   */
  void register_CTextureScrollerTypeInfo();
} // namespace moho
