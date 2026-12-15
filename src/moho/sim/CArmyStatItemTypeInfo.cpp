// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/CArmyStatItemTypeInfo.h"

#include <cstdint>
#include <new>
#include <typeinfo>

#include "moho/misc/StatItem.h"
#include "moho/sim/CArmyStats.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  moho::CArmyStatItemTypeInfo gCArmyStatItemTypeInfo;

  [[nodiscard]] gpg::RRef MakeCArmyStatItemRef(
    moho::CArmyStatItem* const object
  )
  {
    gpg::RRef out{};
    out.mObj = object;
    out.mType = moho::CArmyStatItem::StaticGetClass();
    return out;
  }
} // namespace

namespace moho
{
  CArmyStatItemTypeInfo::CArmyStatItemTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CArmyStatItem), this);
  }

  /**
   * Forces CArmyStatItem RTTI preregistration bootstrap and mirrors CRT
   * startup registration shape.
   */
  void register_CArmyStatItemTypeInfo()
  {
    (void)gCArmyStatItemTypeInfo;
  }

  CArmyStatItemTypeInfo::~CArmyStatItemTypeInfo() = default;

  const char* CArmyStatItemTypeInfo::GetName() const
  {
    return "CArmyStatItem";
  }

  void CArmyStatItemTypeInfo::Init()
  {
    size_ = sizeof(CArmyStatItem);
    (void)AssignLifecycleCallbacks(this);
    gpg::RType::Init();
    AddBase_StatItem(this);
    Finish();
  }

  gpg::RType* CArmyStatItemTypeInfo::AssignLifecycleCallbacks(
    gpg::RType* const typeInfo
  )
  {
    typeInfo->newRefFunc_ = &CArmyStatItemTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &CArmyStatItemTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &CArmyStatItemTypeInfo::Delete;
    typeInfo->dtrFunc_ = &CArmyStatItemTypeInfo::Destruct;
    return typeInfo;
  }

  gpg::RRef CArmyStatItemTypeInfo::NewRef()
  {
    CArmyStatItem* const object = new (std::nothrow) CArmyStatItem("Root");
    return MakeCArmyStatItemRef(object);
  }

  gpg::RRef CArmyStatItemTypeInfo::CtrRef(
    void* const objectPtr
  )
  {
    auto* const object = static_cast<CArmyStatItem*>(objectPtr);
    if (object) {
      new (object) CArmyStatItem("Root");
    }
    return MakeCArmyStatItemRef(object);
  }

  void CArmyStatItemTypeInfo::Delete(
    void* const objectPtr
  )
  {
    auto* const object = static_cast<CArmyStatItem*>(objectPtr);
    delete object;
  }

  void CArmyStatItemTypeInfo::Destruct(
    void* const objectPtr
  )
  {
    auto* const object = static_cast<CArmyStatItem*>(objectPtr);
    if (!object) {
      return;
    }

    object->~CArmyStatItem();
  }

  void CArmyStatItemTypeInfo::AddBase_StatItem(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<StatItem>(typeInfo);
  }
} // namespace moho

namespace gpg
{
  /**
   * Builds one typed reflection reference for `moho::CArmyStatItem*`,
   * preserving dynamic-derived ownership and base-offset adjustment.
   */
  gpg::RRef* RRef_CArmyStatItem(
    gpg::RRef* const outRef,
    moho::CArmyStatItem* const value
  )
  {
    if (!outRef) {
      return nullptr;
    }

    gpg::RType* const baseType = moho::CArmyStatItem::StaticGetClass();
    outRef->mType = baseType;
    outRef->mObj = value;
    if (!value) {
      return outRef;
    }

    gpg::RType* dynamicType = baseType;
    try {
      dynamicType = gpg::LookupRType(typeid(*value));
    } catch (...) {
      dynamicType = baseType;
    }

    if (!dynamicType || dynamicType == baseType) {
      return outRef;
    }

    std::int32_t baseOffset = 0;
    if (!dynamicType->IsDerivedFrom(baseType, &baseOffset)) {
      outRef->mType = dynamicType;
      outRef->mObj = value;
      return outRef;
    }

    outRef->mType = dynamicType;
    outRef->mObj = gpg::CompleteObject(value, baseOffset);
    return outRef;
  }

} // namespace gpg

namespace
{
  struct CArmyStatItemTypeInfoBootstrap
  {
    CArmyStatItemTypeInfoBootstrap()
    {
      moho::register_CArmyStatItemTypeInfo();
    }
  };

  CArmyStatItemTypeInfoBootstrap gCArmyStatItemTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CArmyStatItemTypeInfo_657ad0,
  moho::register_CArmyStatItemTypeInfo
)
