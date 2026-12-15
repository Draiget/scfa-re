// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/CUnitCommandQueueReflection.h"

#include <typeinfo>

#include "moho/unit/Broadcaster.h"
#include "moho/unit/CUnitCommandQueue.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  [[nodiscard]] moho::CUnitCommandQueueTypeInfo* AcquireCUnitCommandQueueTypeInfo()
  {
    static moho::CUnitCommandQueueTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

namespace moho
{
  CUnitCommandQueueTypeInfo::CUnitCommandQueueTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitCommandQueue), this);
  }

  CUnitCommandQueueTypeInfo::~CUnitCommandQueueTypeInfo() = default;

  const char* CUnitCommandQueueTypeInfo::GetName() const
  {
    return "CUnitCommandQueue";
  }

  void CUnitCommandQueueTypeInfo::Init()
  {
    size_ = sizeof(CUnitCommandQueue);
    gpg::RType::Init();
    AddBase_Broadcaster_EUnitCommandQueueStatus(this);
    Finish();
  }

  void CUnitCommandQueueTypeInfo::AddBase_Broadcaster_EUnitCommandQueueStatus(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* baseType = register_Broadcaster_EUnitCommandQueueStatus_RType();
    if (baseType == nullptr) {
      baseType = gpg::LookupRType(typeid(Broadcaster<EUnitCommandQueueStatus>));
    }

    gpg::AddReflectedBaseType(typeInfo, baseType);
  }

  void register_CUnitCommandQueueTypeInfo()
  {
    (void)AcquireCUnitCommandQueueTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitCommandQueueTypeInfo_856820,
  moho::register_CUnitCommandQueueTypeInfo
)

namespace moho
{
  struct CUnitCommandQueueConstruct : gpg::SerConstructHelper<CUnitCommandQueue>
  {};

  struct CUnitCommandQueueSaveConstruct : gpg::SerSaveConstructHelper<CUnitCommandQueue>
  {};

  struct CUnitCommandQueueSerializer : gpg::SerSaveLoadHelper<CUnitCommandQueue>
  {};
} // namespace moho

namespace
{
  moho::CUnitCommandQueueConstruct gCUnitCommandQueueConstruct;

  moho::CUnitCommandQueueSaveConstruct gCUnitCommandQueueSaveConstruct;

  moho::CUnitCommandQueueSerializer gCUnitCommandQueueSerializer;
} // namespace
