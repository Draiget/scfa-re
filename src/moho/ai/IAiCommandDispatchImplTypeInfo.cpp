// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/IAiCommandDispatchImplTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/IAiCommandDispatch.h"
#include "moho/ai/IAiCommandDispatchImpl.h"
#include "moho/misc/Listener.h"
#include "moho/task/CCommandTask.h"
#include "moho/unit/EUnitCommandQueueStatus.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] IAiCommandDispatchImplTypeInfo* AcquireIAiCommandDispatchImplTypeInfo()
  {
    static IAiCommandDispatchImplTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Constructs the startup-owned `IAiCommandDispatchImplTypeInfo` object and
   * preregisters RTTI for `IAiCommandDispatchImpl`.
   */
  [[nodiscard]] gpg::RType* construct_IAiCommandDispatchImplTypeInfo()
  {
    IAiCommandDispatchImplTypeInfo* const typeInfo = AcquireIAiCommandDispatchImplTypeInfo();
    gpg::PreRegisterRType(typeid(IAiCommandDispatchImpl), typeInfo);
    return typeInfo;
  }

} // namespace

IAiCommandDispatchImplTypeInfo::~IAiCommandDispatchImplTypeInfo() = default;

const char* IAiCommandDispatchImplTypeInfo::GetName() const
{
  return "IAiCommandDispatchImpl";
}

namespace
{
  /**
   * Registers `moho::CCommandTask` as a reflected base of `typeInfo` at
   * subobject offset 0x00.
   */
  void AddBase_CCommandTask(
    gpg::RType* const typeInfo
  )
  {
    AddBaseIfPresent(typeInfo, gpg::RTypeOf<CCommandTask>(), 0x00);
  }

  /**
   * Registers `moho::IAiCommandDispatch` as a reflected base of `typeInfo` at
   * subobject offset 0x30.
   */
  void AddBase_IAiCommandDispatch(
    gpg::RType* const typeInfo
  )
  {
    AddBaseIfPresent(
      typeInfo,
      gpg::RTypeOf<IAiCommandDispatch>(),
      gpg::BaseSubobjectOffset<IAiCommandDispatchImpl, IAiCommandDispatch>()
    );
  }

  /**
   * Registers `moho::Listener<EUnitCommandQueueStatus>` as a reflected base of
   * `typeInfo` at subobject offset 0x34.
   */
  void AddBase_Listener_EUnitCommandQueueStatus(
    gpg::RType* const typeInfo
  )
  {
    AddBaseIfPresent(
      typeInfo,
      gpg::RTypeOf<Listener<EUnitCommandQueueStatus>>(),
      gpg::BaseSubobjectOffset<IAiCommandDispatchImpl, Listener<EUnitCommandQueueStatus>>()
    );
  }

} // namespace

void IAiCommandDispatchImplTypeInfo::Init()
{
  size_ = sizeof(IAiCommandDispatchImpl);
  gpg::RType::Init();

  AddBase_CCommandTask(this);
  AddBase_IAiCommandDispatch(this);
  AddBase_Listener_EUnitCommandQueueStatus(this);

  Finish();
}

/**
 * Constructs/preregisters startup RTTI storage for `IAiCommandDispatchImpl`.
 */
void moho::register_IAiCommandDispatchImplTypeInfo()
{
  (void)construct_IAiCommandDispatchImplTypeInfo();
}

namespace
{
  struct IAiCommandDispatchImplTypeInfoBootstrap
  {
    IAiCommandDispatchImplTypeInfoBootstrap()
    {
      moho::register_IAiCommandDispatchImplTypeInfo();
    }
  };

  [[maybe_unused]] IAiCommandDispatchImplTypeInfoBootstrap gIAiCommandDispatchImplTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_IAiCommandDispatchImplTypeInfo_aaf8a9,
  moho::register_IAiCommandDispatchImplTypeInfo
)

GPG_PREREGISTER_INIT(
  construct_IAiCommandDispatchImplTypeInfo_aaf8a9,
  construct_IAiCommandDispatchImplTypeInfo
)
