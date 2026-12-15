// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/resource/RScmResourceTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/resource/RScmResource.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::RScmResourceTypeInfo;

  [[nodiscard]] TypeInfo& AcquireRScmResourceTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  struct RScmResourceTypeInfoBootstrap
  {
    RScmResourceTypeInfoBootstrap()
    {
      moho::register_RScmResourceTypeInfo();
    }
  };

  RScmResourceTypeInfoBootstrap gRScmResourceTypeInfoBootstrap;
} // namespace

namespace moho
{
  RScmResourceTypeInfo::RScmResourceTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(RScmResource), this);
  }

  RScmResourceTypeInfo::~RScmResourceTypeInfo() = default;

  const char* RScmResourceTypeInfo::GetName() const
  {
    return "RScmResource";
  }

  /**
   * Initializes reflection metadata for `RScmResource`
   * (`binary object size = 0x4C`) and finalizes indices.
   */
  void RScmResourceTypeInfo::Init()
  {
    SCFA_LAYOUT_ASSERT(sizeof(moho::RScmResource) == 0x4C, "moho::RScmResource is 0x4C bytes on x86");
    size_ = sizeof(moho::RScmResource);
    gpg::RType::Init();
    Finish();
  }

  void register_RScmResourceTypeInfo()
  {
    (void)AcquireRScmResourceTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RScmResourceTypeInfo_2222b3,
  moho::register_RScmResourceTypeInfo
)
