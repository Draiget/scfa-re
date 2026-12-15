// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/CUnitCommandTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/script/CScriptObject.h"
#include "moho/unit/Broadcaster.h"
#include "moho/unit/CUnitCommand.h"
#include "moho/unit/ECommandEvent.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitCommandTypeInfo;

  [[nodiscard]] TypeInfo& GetCUnitCommandTypeInfo() noexcept
  {
    static TypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  gpg::RType* CUnitCommand::sType = nullptr;
  gpg::RType* CUnitCommand::sPointerType = nullptr;

  gpg::RType* CUnitCommand::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(CUnitCommand));
    }
    return sType;
  }

  /**
   * Returns the cached reflection descriptor for this `CUnitCommand`
   * instance (vtable slot 0).
   */
  gpg::RType* CUnitCommand::GetClass() const
  {
    return StaticGetClass();
  }

  namespace
  {
    /**
     * Constructs the static `RPointerType<CUnitCommand>` descriptor on first use and pre-registers it under the
     * `CUnitCommand*` type-info key so subsequent `LookupRType` queries from the lazy `GetPointerType` lane resolve to.
     */
    void PreregisterCUnitCommandPointerType()
    {
      static gpg::RPointerType<moho::CUnitCommand> sDescriptor;
      gpg::PreRegisterRType(typeid(moho::CUnitCommand*), &sDescriptor);
    }
  } // namespace

  /**
   * On first call, constructs and pre-registers the static `RPointerType<CUnitCommand>` descriptor. After that, lazily
   * caches the `LookupRType(typeid(CUnitCommand*))` result in `sPointerType` and returns it.
   */
  gpg::RType* CUnitCommand::GetPointerType()
  {
    static const bool sOnceInit = []() {
      PreregisterCUnitCommandPointerType();
      return true;
    }();
    (void)sOnceInit;

    gpg::RType* cached = sPointerType;
    if (!cached) {
      cached = gpg::LookupRType(typeid(CUnitCommand*));
      sPointerType = cached;
    }

    return cached;
  }

  CUnitCommandTypeInfo::CUnitCommandTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitCommand), this);
  }

  /**
   * Clears reflected base/field vector lanes for one `CUnitCommandTypeInfo`
   * instance while preserving outer storage ownership.
   */
  void DestroyCUnitCommandTypeInfoBody(
    CUnitCommandTypeInfo* const typeInfo
  ) noexcept
  {
    gpg::ClearTypeLists(typeInfo);
  }

  CUnitCommandTypeInfo::~CUnitCommandTypeInfo()
  {
    DestroyCUnitCommandTypeInfoBody(this);
  }

  const char* CUnitCommandTypeInfo::GetName() const
  {
    return "CUnitCommand";
  }

  void CUnitCommandTypeInfo::ApplyLegacyBaseVersionLane(
    gpg::RType* const typeInfo
  )
  {
    AddBase_CScriptObject(typeInfo);
    AddBase_Broadcaster_ECommandEvent(typeInfo);
    typeInfo->version_ = 2;
  }

  void CUnitCommandTypeInfo::Init()
  {
    size_ = sizeof(CUnitCommand);
    gpg::RType::Init();
    ApplyLegacyBaseVersionLane(this);
    Finish();
  }

  void CUnitCommandTypeInfo::AddBase_CScriptObject(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBaseViaSlot<CScriptObject>(typeInfo);
  }

  void CUnitCommandTypeInfo::AddBase_Broadcaster_ECommandEvent(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = register_Broadcaster_ECommandEvent_RType();
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(Broadcaster<ECommandEvent>));
    }

    if (!baseType) {
      return;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType, gpg::BaseSubobjectOffset<CUnitCommand, Broadcaster<ECommandEvent>>());
  }

  void register_CUnitCommandTypeInfo()
  {
    (void)GetCUnitCommandTypeInfo();
  }
} // namespace moho

namespace
{
  struct CUnitCommandTypeInfoBootstrap
  {
    CUnitCommandTypeInfoBootstrap()
    {
      (void)moho::register_CUnitCommandTypeInfo();
    }
  };

  CUnitCommandTypeInfoBootstrap gCUnitCommandTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCommandTypeInfo_67e437,
  moho::register_CUnitCommandTypeInfo
)

GPG_PREREGISTER_INIT(
  PreregisterCUnitCommandPointerType_67e437,
  moho::PreregisterCUnitCommandPointerType
)
