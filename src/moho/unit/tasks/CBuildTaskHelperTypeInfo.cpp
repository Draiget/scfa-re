// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/tasks/CBuildTaskHelperTypeInfo.h"

#include <typeinfo>

#include "moho/unit/tasks/CBuildTaskHelper.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CBuildTaskHelperTypeInfo;

  [[nodiscard]] TypeInfo& AcquireTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  /**
   * Preregisters `CBuildTaskHelper` RTTI into the reflection lookup table.
   */
  CBuildTaskHelperTypeInfo::CBuildTaskHelperTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CBuildTaskHelper), this);
  }

  CBuildTaskHelperTypeInfo::~CBuildTaskHelperTypeInfo() = default;

  const char* CBuildTaskHelperTypeInfo::GetName() const
  {
    return "CBuildTaskHelper";
  }

  /**
   * Sets the reflected size (0x44) and finalizes metadata. No allocator callbacks — CBuildTaskHelper is not
   * independently constructable via the reflection system.
   */
  void CBuildTaskHelperTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(sizeof(moho::CBuildTaskHelper) == 0x44, "moho::CBuildTaskHelper is 0x44 bytes on x86");
    size_ = sizeof(moho::CBuildTaskHelper);
    gpg::RType::Init();
    Finish();
  }

  void register_CBuildTaskHelperTypeInfo()
  {
    (void)AcquireTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CBuildTaskHelperTypeInfo_c85ec8,
  moho::register_CBuildTaskHelperTypeInfo
)
