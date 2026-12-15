// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/SOffsetInfoTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiFormationInstance.h"
#include "gpg/core/reflection/StaticInitPhase.h"

// SOffsetInfo registration runs from the earliest C++ initializer segment (binary
// __xc_a) so the descriptor is preregistered before default-segment bootstrap
// objects query SOffsetInfo RTTI during static initialization.
namespace
{
  [[nodiscard]] moho::SOffsetInfoTypeInfo* AcquireSOffsetInfoTypeInfo()
  {
    static moho::SOffsetInfoTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

namespace moho
{
  /**
   * Preregisters `SOffsetInfo` RTTI so lookup resolves to this type helper.
   */
  SOffsetInfoTypeInfo::SOffsetInfoTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SOffsetInfo), this);
  }

  SOffsetInfoTypeInfo::~SOffsetInfoTypeInfo() = default;

  /**
   * Returns the reflection type name literal for SOffsetInfo.
   */
  const char* SOffsetInfoTypeInfo::GetName() const
  {
    return "SOffsetInfo";
  }

  /**
   * Writes `size_` for SOffsetInfo, then performs base-init/finalization.
   */
  void SOffsetInfoTypeInfo::Init()
  {
    size_ = sizeof(SOffsetInfo);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Registers the `SOffsetInfo` type-info object and installs process-exit cleanup.
   */
  void register_SOffsetInfoTypeInfo()
  {
    (void)AcquireSOffsetInfoTypeInfo();
  }
} // namespace moho

namespace
{
  struct SOffsetInfoTypeInfoRegistration
  {
    SOffsetInfoTypeInfoRegistration()
    {
      (void)moho::register_SOffsetInfoTypeInfo();
    }
  };

  [[maybe_unused]] SOffsetInfoTypeInfoRegistration gSOffsetInfoTypeInfoRegistration;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SOffsetInfoTypeInfo_99627c,
  moho::register_SOffsetInfoTypeInfo
)
