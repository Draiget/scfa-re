// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CUnitLoadUnitsTypeInfo.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/tasks/CUnitLoadUnits.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

  struct CachedDerivedTypeEntry
  {
    const std::type_info* typeInfo;
    gpg::RType* rType;
  };

  thread_local std::array<CachedDerivedTypeEntry, 3> gDerivedTypeCache{};

  [[nodiscard]] gpg::RType* LookupCachedDerivedType(
    const std::type_info& dynamicTypeInfo
  )
  {
    for (std::size_t index = 0; index < gDerivedTypeCache.size(); ++index) {
      const CachedDerivedTypeEntry& entry = gDerivedTypeCache[index];
      if (entry.typeInfo == nullptr || entry.rType == nullptr) {
        continue;
      }

      if (entry.typeInfo == &dynamicTypeInfo || (*entry.typeInfo == dynamicTypeInfo)) {
        gpg::RType* const cachedType = entry.rType;
        for (std::size_t shift = index; shift > 0; --shift) {
          gDerivedTypeCache[shift] = gDerivedTypeCache[shift - 1];
        }
        gDerivedTypeCache[0] = CachedDerivedTypeEntry{&dynamicTypeInfo, cachedType};
        return cachedType;
      }
    }

    gpg::RType* const resolvedType = gpg::LookupRType(dynamicTypeInfo);
    for (std::size_t shift = gDerivedTypeCache.size() - 1; shift > 0; --shift) {
      gDerivedTypeCache[shift] = gDerivedTypeCache[shift - 1];
    }
    gDerivedTypeCache[0] = CachedDerivedTypeEntry{&dynamicTypeInfo, resolvedType};
    return resolvedType;
  }
} // namespace

namespace moho
{
  /**
   * Chains `gpg::RType()` and preregisters the `CUnitLoadUnits` descriptor.
   */
  CUnitLoadUnitsTypeInfo::CUnitLoadUnitsTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitLoadUnits), this);
  }

  /**
   * Constructs the static descriptor in place on first call and returns it.
   */
  gpg::RType* preregister_CUnitLoadUnitsTypeInfo()
  {
    static moho::CUnitLoadUnitsTypeInfo sInstance;
    return &sInstance;
  }

  CUnitLoadUnitsTypeInfo::~CUnitLoadUnitsTypeInfo() = default;

  const char* CUnitLoadUnitsTypeInfo::GetName() const
  {
    return "CUnitLoadUnits";
  }

  void CUnitLoadUnitsTypeInfo::Init()
  {
    size_ = sizeof(CUnitLoadUnits);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &CUnitLoadUnitsTypeInfo::NewRef,
      &CUnitLoadUnitsTypeInfo::CtrRef,
      &CUnitLoadUnitsTypeInfo::Delete,
      &CUnitLoadUnitsTypeInfo::Destruct
    );
    gpg::RType::Init();
    AddBase_CCommandTask(this);
    Finish();
  }

  void __stdcall CUnitLoadUnitsTypeInfo::AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::CCommandTask>(typeInfo);
  }

  gpg::RRef CUnitLoadUnitsTypeInfo::NewRef()
  {
    auto* const task = new (std::nothrow) CUnitLoadUnits();
    gpg::RRef out{};
    (void)gpg::RRef_CUnitLoadUnits(&out, task);
    return out;
  }

  gpg::RRef CUnitLoadUnitsTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const task = gpg::ConstructInStorage<CUnitLoadUnits>(objectStorage);

    gpg::RRef out{};
    (void)gpg::RRef_CUnitLoadUnits(&out, task);
    return out;
  }

  void CUnitLoadUnitsTypeInfo::Delete(
    void* const objectStorage
  )
  {
    delete static_cast<CUnitLoadUnits*>(objectStorage);
  }

  void CUnitLoadUnitsTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    static_cast<CUnitLoadUnits*>(objectStorage)->~CUnitLoadUnits();
  }
} // namespace moho

namespace gpg
{
  gpg::RRef* RRef_CUnitLoadUnits(
    gpg::RRef* const outRef,
    moho::CUnitLoadUnits* const value
  )
  {
    if (!outRef) {
      return nullptr;
    }

    gpg::RType* const staticType = gpg::RTypeOf<moho::CUnitLoadUnits>();
    outRef->mType = staticType;
    outRef->mObj = value;

    if (value == nullptr) {
      return outRef;
    }

    const std::type_info& dynamicTypeInfo = typeid(*value);
    if (dynamicTypeInfo == typeid(moho::CUnitLoadUnits)) {
      return outRef;
    }

    gpg::RType* const dynamicType = LookupCachedDerivedType(dynamicTypeInfo);
    std::int32_t baseOffset = 0;
    const bool isDerived = dynamicType != nullptr && dynamicType->IsDerivedFrom(staticType, &baseOffset);
    GPG_ASSERT(isDerived);

    outRef->mType = dynamicType;
    outRef->mObj = gpg::CompleteObject(value, baseOffset);
    return outRef;
  }

} // namespace gpg

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_CUnitLoadUnitsTypeInfo_624e90,
  moho::preregister_CUnitLoadUnitsTypeInfo
)
