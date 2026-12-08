// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Vladislav Smetannikov and contributors. No license is granted; see LEGAL.md.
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
  /**
   * VFTABLE: 0x00E372F4
   * COL: 0x00E91714
   */
  class CDecalHandle : public CScriptObject, public InstanceCounter<CDecalHandle>
  {
  public:
    FAF_TYPE_POOLED(
      CDecalHandle
    ) // engine addition (sim_TypePools): its own dense pool

    static gpg::RType* sType;
    static gpg::RType* sPointerType;

    /**
     * Alias of FUN_007788B0 (non-canonical helper lane).
     *
     * What it does:
     * Returns cached reflection descriptor for `CDecalHandle`.
     */
    [[nodiscard]]
    static gpg::RType* StaticGetClass();

    /**
     * Address: 0x0077E9F0 (FUN_0077E9F0, Moho::CDecalHandle::GetPointerType)
     *
     * What it does:
     * Lazily resolves and caches reflected RTTI for `CDecalHandle*`.
     */
    [[nodiscard]] static gpg::RType* GetPointerType();

    /**
     * Address: 0x007788F0 (FUN_007788F0, Moho::CDecalHandle::CDecalHandle)
     *
     * What it does:
     * Initializes CScriptObject base state, resets intrusive-list links, and
     * zeroes runtime decal-visibility bookkeeping.
     */
    CDecalHandle();

    /**
     * Address: 0x00778980 (FUN_00778980, Moho::CDecalHandle::CDecalHandle)
     *
     * What it does:
     * Binds one script-visible decal-handle object, copies decal payload, and
     * seeds per-handle visibility/runtime tick lanes.
     */
    CDecalHandle(LuaPlus::LuaState* state, std::uint32_t objectId, const SDecalInfo& info, std::uint32_t createdAtTick);

    /**
     * Address: 0x0077F1E0 (FUN_0077F1E0, Moho::CDecalHandle::MemberDeserialize)
     *
     * What it does:
     * Deserializes base script-object lanes, decal payload, army visibility,
     * and creation tick from the archive.
     */
    void MemberDeserialize(gpg::ReadArchive* archive);

    /**
     * Address: 0x0077F280 (FUN_0077F280, Moho::CDecalHandle::MemberSerialize)
     *
     * What it does:
     * Serializes base script-object lanes, decal payload, army visibility, and
     * creation tick into the archive.
     */
    void MemberSerialize(gpg::WriteArchive* archive) const;

    /**
     * Alias of FUN_007788B0 (non-canonical helper lane).
     * Slot: 0
     */
    [[nodiscard]]
    gpg::RType* GetClass() const override;

    /**
     * Address: 0x007788D0 (FUN_007788D0, Moho::CDecalHandle::GetDerivedObjectRef)
     * Slot: 1
     */
    gpg::RRef GetDerivedObjectRef() override;

    /**
     * Address: 0x00778B40 (FUN_00778B40, Moho::CDecalHandle::dtr)
     * Address: 0x00778C10 (FUN_00778C10, Moho::CDecalHandle::~CDecalHandle body)
     * Slot: 2
     */
    ~CDecalHandle() override;

    [[nodiscard]]
    static CDecalHandle* FromListNode(CDecalHandleListNode* node) noexcept;

    [[nodiscard]]
    static const CDecalHandle* FromListNode(const CDecalHandleListNode* node) noexcept;
#if FAFRE_ARCH_64BIT
    [[nodiscard]] static CDecalHandle* FromActiveNode(CDecalActiveNode* node) noexcept;
#endif

  public:
    FAF_PACKED_PLACE(CDecalHandleListNode mListNode);     // +0x34
    FAF_PACKED_PLACE(SDecalInfo mInfo);                   // +0x3C
    /// Engine addition (sim_DecalSettledSkip): linked into `CDecalBuffer::mActiveHead` while the decal's visibility
    /// can still change; next to the flags the walk reads, so a visit reads one cache line.
    FAF_PACKED_PLACE(CDecalActiveNode mActiveNode);
    FAF_PACKED_PLACE(std::uint32_t mArmyVisibilityFlags); // +0xCC
    FAF_PACKED_PLACE(std::uint8_t mVisibleInFocus);       // +0xD0
    FAF_PACKED_PLACE(std::uint8_t mPadD1[0x03]);
    FAF_PACKED_PLACE(std::uint32_t mCreatedAtTick);       // +0xD4
    FAF_RETAIL_PLACE(CDecalHandleListNode mListNode);     // +0x34
    FAF_RETAIL_PLACE(SDecalInfo mInfo);                   // +0x3C
    FAF_RETAIL_PLACE(std::uint32_t mArmyVisibilityFlags); // +0xCC
    FAF_RETAIL_PLACE(std::uint8_t mVisibleInFocus);       // +0xD0
    FAF_RETAIL_PLACE(std::uint8_t mPadD1[0x03]);
    FAF_RETAIL_PLACE(std::uint32_t mCreatedAtTick); // +0xD4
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

  FAF_LAYOUT_ASSERT(
    sizeof(CScrLuaMetatableFactory<CDecalHandle>) == 0x08,
    "CScrLuaMetatableFactory<CDecalHandle> size must be 0x08"
  );

  /**
   * Address: 0x0077D450 (FUN_0077D450, func_CreateCDecalHandleObject)
   *
   * What it does:
   * Returns cached `CDecalHandle` metatable object from Lua object-factory
   * storage.
   */
  LuaPlus::LuaObject* func_CreateCDecalHandleObject(LuaPlus::LuaObject* object, LuaPlus::LuaState* state);

  /**
   * VFTABLE: 0x00E267D4
   * COL: 0x00E7F224
   */
  using CDecalHandleDestroy_LuaFuncDef = ::moho::CScrLuaBinder;

  FAF_LAYOUT_ASSERT(offsetof(CDecalHandle, mListNode) == 0x34, "CDecalHandle::mListNode offset must be 0x34");
  FAF_LAYOUT_ASSERT(offsetof(CDecalHandle, mInfo) == 0x3C, "CDecalHandle::mInfo offset must be 0x3C");
  FAF_LAYOUT_ASSERT(
    offsetof(CDecalHandle, mArmyVisibilityFlags) == 0xCC,
    "CDecalHandle::mArmyVisibilityFlags offset must be 0xCC"
  );
  FAF_LAYOUT_ASSERT(
    offsetof(CDecalHandle, mVisibleInFocus) == 0xD0,
    "CDecalHandle::mVisibleInFocus offset must be 0xD0"
  );
  FAF_LAYOUT_ASSERT(offsetof(CDecalHandle, mCreatedAtTick) == 0xD4, "CDecalHandle::mCreatedAtTick offset must be 0xD4");
  FAF_LAYOUT_ASSERT(sizeof(CDecalHandle) == 0xD8, "CDecalHandle size must be 0xD8");
} // namespace moho
