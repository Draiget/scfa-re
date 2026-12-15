// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/CDecalHandle.h"

#include <Windows.h>

#include <string>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "moho/misc/InstanceCounter.h"
#include "moho/misc/StatItem.h"
#include "moho/misc/Stats.h"

namespace moho
{
  namespace
  {
  } // namespace

  gpg::RType* CDecalHandle::sType = nullptr;
  gpg::RType* CDecalHandle::sPointerType = nullptr;
  CScrLuaMetatableFactory<CDecalHandle> CScrLuaMetatableFactory<CDecalHandle>::sInstance{};

  CScrLuaMetatableFactory<CDecalHandle>::CScrLuaMetatableFactory()
    : CScrLuaObjectFactory(CScrLuaObjectFactory::AllocateFactoryObjectIndex())
  {}

  CScrLuaMetatableFactory<CDecalHandle>& CScrLuaMetatableFactory<CDecalHandle>::Instance()
  {
    return sInstance;
  }

  LuaPlus::LuaObject CScrLuaMetatableFactory<CDecalHandle>::Create(
    LuaPlus::LuaState* const state
  )
  {
    return SCR_CreateSimpleMetatable(state);
  }

  gpg::RType* CDecalHandle::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(CDecalHandle));
    }
    return sType;
  }

  /**
   * Lazily resolves and caches the reflected pointer type for `CDecalHandle*` by driving the startup registrar
   * `preregister_CDecalHandlePointerTypeStartup`.
   */
  gpg::RType* CDecalHandle::GetPointerType()
  {
    (void)StaticGetClass();

    gpg::RType* cached = sPointerType;
    if (!cached) {
      cached = gpg::preregister_CDecalHandlePointerTypeStartup();
      if (!cached) {
        cached = gpg::LookupRType(typeid(CDecalHandle*));
      }
      sPointerType = cached;
    }

    return cached;
  }

  CDecalHandle::CDecalHandle()
    : mListNode()
    , mInfo()
    , mArmyVisibilityFlags(0)
    , mVisibleInFocus(0)
    , mPadD1{0, 0, 0}
    , mCreatedAtTick(0)
  {}

  CDecalHandle::CDecalHandle(
    LuaPlus::LuaState* const state,
    const std::uint32_t objectId,
    const SDecalInfo& info,
    const std::uint32_t createdAtTick
  )
    : CScriptObject()
    , mListNode()
    , mInfo(info)
    , mArmyVisibilityFlags(0)
    , mVisibleInFocus(0)
    , mPadD1{0, 0, 0}
    , mCreatedAtTick(createdAtTick)
  {
    LuaPlus::LuaObject arg3{};
    LuaPlus::LuaObject arg2{};
    LuaPlus::LuaObject arg1{};
    LuaPlus::LuaObject scriptFactory{};
    (void)func_CreateCDecalHandleObject(&scriptFactory, state);
    CreateLuaObject(scriptFactory, arg1, arg2, arg3);

    mInfo.mObj = objectId;
  }

  /**
   * Loads CScriptObject base lanes, then decal payload and decal visibility
   * tick fields from one archive stream.
   */
  void CDecalHandle::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    const gpg::RRef baseOwnerRef{};
    archive->Read(gpg::RTypeOf<CScriptObject>(), static_cast<CScriptObject*>(this), baseOwnerRef);

    const gpg::RRef decalOwnerRef{};
    archive->Read(gpg::RTypeOf<SDecalInfo>(), &mInfo, decalOwnerRef);

    archive->ReadUInt(&mArmyVisibilityFlags);

    int createdAtTick = 0;
    archive->ReadInt(&createdAtTick);
    mCreatedAtTick = static_cast<std::uint32_t>(createdAtTick);
  }

  /**
   * Saves CScriptObject base lanes, then serializes decal payload and decal
   * visibility/tick fields into one archive stream.
   */
  void CDecalHandle::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    const gpg::RRef baseOwnerRef{};
    archive->Write(gpg::RTypeOf<CScriptObject>(), static_cast<const CScriptObject*>(this), baseOwnerRef);

    const gpg::RRef decalOwnerRef{};
    archive->Write(gpg::RTypeOf<SDecalInfo>(), &mInfo, decalOwnerRef);

    archive->WriteUInt(mArmyVisibilityFlags);
    archive->WriteInt(static_cast<int>(mCreatedAtTick));
  }

  gpg::RType* CDecalHandle::GetClass() const
  {
    return StaticGetClass();
  }

  gpg::RRef CDecalHandle::GetDerivedObjectRef()
  {
    return gpg::MakeSelfRef(this);
  }

  CDecalHandle::~CDecalHandle() = default;

  CDecalHandle* CDecalHandle::FromListNode(
    CDecalHandleListNode* const node
  ) noexcept
  {
    return CDecalHandleList::owner_from_member<CDecalHandle, CDecalHandleListNode, &CDecalHandle::mListNode>(node);
  }

  const CDecalHandle* CDecalHandle::FromListNode(
    const CDecalHandleListNode* const node
  ) noexcept
  {
    return CDecalHandleList::owner_from_member<CDecalHandle, CDecalHandleListNode, &CDecalHandle::mListNode>(node);
  }

#if SCFA_ARCH_64BIT
  CDecalHandle* CDecalHandle::FromActiveNode(
    CDecalActiveNode* const node
  ) noexcept
  {
    return CDecalActiveNode::owner_from_member_node<CDecalHandle, &CDecalHandle::mActiveNode>(node);
  }
#endif
} // namespace moho
