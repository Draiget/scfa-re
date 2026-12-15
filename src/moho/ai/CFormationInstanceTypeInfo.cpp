// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CFormationInstanceTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiFormationInstance.h"
#include "moho/ai/IFormationInstance.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  /**
   * Registers `IFormationInstance` as one reflected base lane for
   * `CFormationInstance` at offset `+0x00`.
   */
  void AddIFormationInstanceBaseToCFormationInstanceType(
    gpg::RType* const typeInfo
  )
  {
    if (!IFormationInstance::sType) {
      IFormationInstance::sType = gpg::LookupRType(typeid(IFormationInstance));
    }

    typeInfo->AddBase(gpg::RField{IFormationInstance::sType->GetName(), IFormationInstance::sType, 0});
  }

  [[nodiscard]] CFormationInstanceTypeInfo& CFormationInstanceTypeInfoSingleton()
  {
    static CFormationInstanceTypeInfo sInstance;
    return sInstance;
  }
} // namespace

CFormationInstanceTypeInfo::CFormationInstanceTypeInfo()
{
  gpg::PreRegisterRType(typeid(CFormationInstance), this);
}

const char* CFormationInstanceTypeInfo::GetName() const
{
  return "CFormationInstance";
}

void CFormationInstanceTypeInfo::Init()
{
  size_ = sizeof(CFormationInstance);
  gpg::RType::Init();
  AddIFormationInstanceBaseToCFormationInstanceType(this);
  Finish();
}

void moho::register_CFormationInstanceTypeInfo()
{
  (void)CFormationInstanceTypeInfoSingleton();
}

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CFormationInstanceTypeInfo_4a1f9d,
  moho::register_CFormationInstanceTypeInfo
)
