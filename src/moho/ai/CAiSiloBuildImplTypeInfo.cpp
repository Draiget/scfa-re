// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "legacy/containers/Vector.h"
#include "gpg/core/reflection/Reflection.h"
#include "moho/ai/CAiSiloBuildImplTypeInfo.h"

#include <cstdlib>
#include <cstdint>
#include <list>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/RListType.h"
#include "moho/ai/CAiSiloBuildImpl.h"
#include "moho/ai/CAiSiloBuildImplSerializer.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  class SSiloBuildInfoTypeInfo final : public gpg::RType
  {
  public:
    ~SSiloBuildInfoTypeInfo() override;
    [[nodiscard]] const char* GetName() const override;
    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SSiloBuildInfoTypeInfo) == 0x64, "SSiloBuildInfoTypeInfo size must be 0x64");

  [[nodiscard]] SSiloBuildInfoTypeInfo* AcquireSSiloBuildInfoTypeInfo()
  {
    static SSiloBuildInfoTypeInfo sInstance;
    return &sInstance;
  }

  [[nodiscard]] CAiSiloBuildImplTypeInfo* AcquireCAiSiloBuildImplTypeInfo()
  {
    static CAiSiloBuildImplTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Constructs and preregisters static `SSiloBuildInfoTypeInfo` storage.
   */
  [[nodiscard]] gpg::RType* preregister_SSiloBuildInfoTypeInfo()
  {
    SSiloBuildInfoTypeInfo* const typeInfo = AcquireSSiloBuildInfoTypeInfo();
    gpg::PreRegisterRType(typeid(SSiloBuildInfo), typeInfo);
    return typeInfo;
  }

  /**
   * Constructs and preregisters static `CAiSiloBuildImplTypeInfo` storage.
   */
  [[nodiscard]] gpg::RType* preregister_CAiSiloBuildImplTypeInfo()
  {
    CAiSiloBuildImplTypeInfo* const typeInfo = AcquireCAiSiloBuildImplTypeInfo();
    gpg::PreRegisterRType(typeid(CAiSiloBuildImpl), typeInfo);
    return typeInfo;
  }

  /**
   * Constructs the `gpg::RListType<ESiloType>` static, which preregisters it
   * for `typeid(fa::list<ESiloType>)`, and returns it.
   */
  [[nodiscard]] gpg::RType* preregister_ESiloTypeListTypeInfo()
  {
    static gpg::RListType<ESiloType> sInstance;
    return &sInstance;
  }

} // namespace

SSiloBuildInfoTypeInfo::~SSiloBuildInfoTypeInfo() = default;

const char* SSiloBuildInfoTypeInfo::GetName() const
{
  return "SSiloBuildInfo";
}

void SSiloBuildInfoTypeInfo::Init()
{
  size_ = sizeof(SSiloBuildInfo);
  gpg::RType::Init();
  Finish();
}

CAiSiloBuildImplTypeInfo::~CAiSiloBuildImplTypeInfo() = default;

const char* CAiSiloBuildImplTypeInfo::GetName() const
{
  return "CAiSiloBuildImpl";
}

/**
 * Registers `IAiSiloBuild` as this type's reflected base at offset 0.
 */
void CAiSiloBuildImplTypeInfo::AddBase_IAiSiloBuild(
  gpg::RType* const typeInfo
)
{
  gpg::AddBaseIfPresent(typeInfo, gpg::RTypeOf<IAiSiloBuild>(), 0);
}

void CAiSiloBuildImplTypeInfo::Init()
{
  size_ = sizeof(CAiSiloBuildImpl);
  gpg::RType::Init();

  AddBase_IAiSiloBuild(this);
  Finish();
}

/**
 * Registers `SSiloBuildInfo` RTTI type-info.
 */
void moho::register_SSiloBuildInfoTypeInfo()
{
  (void)preregister_SSiloBuildInfoTypeInfo();
}

/**
 * Registers `CAiSiloBuildImpl` RTTI type-info.
 */
void moho::register_CAiSiloBuildImplTypeInfo()
{
  (void)preregister_CAiSiloBuildImplTypeInfo();
}

/**
 * Registers reflected `fa::list<ESiloType>` type-info.
 */
void moho::register_ESiloTypeListTypeInfo()
{
  (void)preregister_ESiloTypeListTypeInfo();
}

namespace
{
  struct CAiSiloBuildTypeInfoBootstrap
  {
    CAiSiloBuildTypeInfoBootstrap()
    {
      moho::register_SSiloBuildInfoTypeInfo();
      (void)moho::register_SSiloBuildInfoSerializer();
      moho::register_CAiSiloBuildImplTypeInfo();
      (void)moho::register_CAiSiloBuildImplSerializer();
      moho::register_ESiloTypeListTypeInfo();
    }
  };

  [[maybe_unused]] CAiSiloBuildTypeInfoBootstrap gCAiSiloBuildTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SSiloBuildInfoTypeInfo_cefa38,
  moho::register_SSiloBuildInfoTypeInfo
)
GPG_PREREGISTER_INIT(
  register_CAiSiloBuildImplTypeInfo_cefa38,
  moho::register_CAiSiloBuildImplTypeInfo
)
GPG_PREREGISTER_INIT(
  register_ESiloTypeListTypeInfo_cefa38,
  moho::register_ESiloTypeListTypeInfo
)

GPG_PREREGISTER_INIT(
  AcquireSSiloBuildInfoTypeInfo_cefa38,
  AcquireSSiloBuildInfoTypeInfo
)
GPG_PREREGISTER_INIT(
  AcquireCAiSiloBuildImplTypeInfo_cefa38,
  AcquireCAiSiloBuildImplTypeInfo
)
