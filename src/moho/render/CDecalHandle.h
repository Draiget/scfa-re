// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include "moho/core/TypePool.h"
#include "platform/FieldOrder.h"
#include <cstddef>
#include <cstdint>

#include "moho/lua/CScrLuaBinderFwd.h"
#include "moho/lua/CScrLuaObjectFactory.h"
#include "moho/render/CDecalTypes.h"
#include "moho/script/CScriptObject.h"

namespace moho
{
  class CDecalHandle : public CScriptObject, public InstanceCounter<CDecalHandle>
  {
  public:
    SCFA_TYPE_POOLED(
      CDecalHandle
    ) // Added in our engine implementation (sim_TypePools): its own dense pool

    static scfa::RType* sType;
    static scfa::RType* sPointerType;

    /**
     * Returns cached reflection descriptor for `CDecalHandle`.
     */
    [[nodiscard]]
    static scfa::RType* StaticGetClass();

    /**
     * Lazily resolves and caches reflected RTTI for `CDecalHandle*`.
     */
    [[nodiscard]] static scfa::RType* GetPointerType();

    /**
     * Initializes CScriptObject base state, resets intrusive-list links, and
     * zeroes runtime decal-visibility bookkeeping.
     */
    CDecalHandle();

    /**
     * Binds one script-visible decal-handle object, copies decal payload, and
     * seeds per-handle visibility/runtime tick lanes.
     */
    CDecalHandle(LuaPlus::LuaState* state, std::uint32_t objectId, const SDecalInfo& info, std::uint32_t createdAtTick);

    /**
     * Deserializes base script-object lanes, decal payload, army visibility,
     * and creation tick from the archive.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Serializes base script-object lanes, decal payload, army visibility, and
     * creation tick into the archive.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    [[nodiscard]]
    scfa::RType* GetClass() const override;

    scfa::RRef GetDerivedObjectRef() override;

    ~CDecalHandle() override;

    [[nodiscard]]
    static CDecalHandle* FromListNode(CDecalHandleListNode* node) noexcept;

    [[nodiscard]]
    static const CDecalHandle* FromListNode(const CDecalHandleListNode* node) noexcept;
#if SCFA_ARCH_64BIT
    [[nodiscard]] static CDecalHandle* FromActiveNode(CDecalActiveNode* node) noexcept;
#endif

  public:
    SCFA_PACKED_PLACE(CDecalHandleListNode mListNode); // +0x34
    SCFA_PACKED_PLACE(SDecalInfo mInfo);               // +0x3C
    /// Added in our engine implementation (sim_DecalSettledSkip): linked into `CDecalBuffer::mActiveHead` while
    /// the decal's visibility can still change; next to the flags the walk reads, so a visit reads one cache line.
    SCFA_PACKED_PLACE(CDecalActiveNode mActiveNode);
    SCFA_PACKED_PLACE(std::uint32_t mArmyVisibilityFlags); // +0xCC
    SCFA_PACKED_PLACE(std::uint8_t mVisibleInFocus);       // +0xD0
    SCFA_PACKED_PLACE(std::uint8_t mPadD1[0x03]);
    SCFA_PACKED_PLACE(std::uint32_t mCreatedAtTick);       // +0xD4
    SCFA_RETAIL_PLACE(CDecalHandleListNode mListNode);     // +0x34
    SCFA_RETAIL_PLACE(SDecalInfo mInfo);                   // +0x3C
    SCFA_RETAIL_PLACE(std::uint32_t mArmyVisibilityFlags); // +0xCC
    SCFA_RETAIL_PLACE(std::uint8_t mVisibleInFocus);       // +0xD0
    SCFA_RETAIL_PLACE(std::uint8_t mPadD1[0x03]);
    SCFA_RETAIL_PLACE(std::uint32_t mCreatedAtTick); // +0xD4
  };

  template <>
  class CScrLuaMetatableFactory<CDecalHandle> final : public CScrLuaObjectFactory
  {
  public:
    static CScrLuaMetatableFactory& Instance();

  protected:
    LuaPlus::LuaObject Create(LuaPlus::LuaState* state) override;

  private:
    CScrLuaMetatableFactory();
    static CScrLuaMetatableFactory sInstance;
  };

  SCFA_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<CDecalHandle>) == 0x08,
    "CScrLuaMetatableFactory<CDecalHandle> size must be 0x08"
  );

  /**
   * Returns cached `CDecalHandle` metatable object from Lua object-factory
   * storage.
   */
  LuaPlus::LuaObject* func_CreateCDecalHandleObject(LuaPlus::LuaObject* object, LuaPlus::LuaState* state);

  using CDecalHandleDestroy_LuaFuncDef = ::moho::CScrLuaBinder;

  SCFA_LAYOUT_ASSERT(offsetof(CDecalHandle, mListNode) == 0x34, "CDecalHandle::mListNode offset must be 0x34");
  SCFA_LAYOUT_ASSERT(offsetof(CDecalHandle, mInfo) == 0x3C, "CDecalHandle::mInfo offset must be 0x3C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalHandle, mArmyVisibilityFlags) == 0xCC,
    "CDecalHandle::mArmyVisibilityFlags offset must be 0xCC"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalHandle, mVisibleInFocus) == 0xD0,
    "CDecalHandle::mVisibleInFocus offset must be 0xD0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CDecalHandle, mCreatedAtTick) == 0xD4,
    "CDecalHandle::mCreatedAtTick offset must be 0xD4"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CDecalHandle) == 0xD8, "CDecalHandle size must be 0xD8");
} // namespace moho
