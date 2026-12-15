// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/render/camera/CameraImplTypeInfo.h"

#include <typeinfo>

#include "moho/render/camera/CameraImpl.h"
#include "moho/script/CScriptEvent.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{

  /**
   * Registers `CScriptEvent` as one reflected `CameraImpl` base lane at
   * offset `+0x0C`.
   */
  void AddCScriptEventBaseToCameraImplType(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<CScriptEvent>(typeInfo, gpg::BaseSubobjectOffset<CameraImpl, CScriptEvent>());
  }

  [[nodiscard]] CameraImplTypeInfo& AcquireCameraImplTypeInfo()
  {
    static CameraImplTypeInfo sInstance;
    return sInstance;
  }

  struct CameraImplTypeInfoBootstrap
  {
    CameraImplTypeInfoBootstrap()
    {
      moho::register_CameraImplTypeInfoStartup();
    }
  };
  CameraImplTypeInfoBootstrap gCameraImplTypeInfoBootstrap;
} // namespace

CameraImplTypeInfo::CameraImplTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CameraImpl), this);
}

CameraImplTypeInfo::~CameraImplTypeInfo() = default;

const char* CameraImplTypeInfo::GetName() const
{
  return "CameraImpl";
}

void CameraImplTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(moho::CameraImpl) == 0x858, "moho::CameraImpl is 0x858 bytes on x86");
  size_ = sizeof(moho::CameraImpl);
  AddCScriptEventBaseToCameraImplType(this);
  gpg::RType::Init();
  Finish();
}

void moho::register_CameraImplTypeInfoStartup()
{
  (void)AcquireCameraImplTypeInfo();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CameraImplTypeInfoStartup_035071,
  moho::register_CameraImplTypeInfoStartup
)
