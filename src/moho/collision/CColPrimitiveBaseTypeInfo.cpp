// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/collision/CColPrimitiveBaseTypeInfo.h"

#include <typeinfo>

#include "gpg/core/utils/Global.h"
#include "moho/collision/CColPrimitiveBase.h"
#include "moho/collision/ECollisionShape.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  bool gECollisionShapeTypeInfoPreregistered = false;
} // namespace

namespace moho
{
  CColPrimitiveBaseTypeInfo::~CColPrimitiveBaseTypeInfo() = default;

  const char* CColPrimitiveBaseTypeInfo::GetName() const
  {
    return "CColPrimitiveBase";
  }

  void CColPrimitiveBaseTypeInfo::Init()
  {
    size_ = sizeof(CColPrimitiveBase);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Constructs/preregisters the startup-owned `CColPrimitiveBaseTypeInfo`
   * instance for `typeid(CColPrimitiveBase)`.
   */
  [[nodiscard]] gpg::RType* preregister_CColPrimitiveBaseTypeInfo()
  {
    static CColPrimitiveBaseTypeInfo sInstance;
    gpg::PreRegisterRType(typeid(CColPrimitiveBase), &sInstance);
    return &sInstance;
  }

  /**
   * Installs the startup-owned `CColPrimitiveBaseTypeInfo` instance.
   */
  void register_CColPrimitiveBaseTypeInfo()
  {
    (void)preregister_CColPrimitiveBaseTypeInfo();
  }

  ECollisionShapeTypeInfo::~ECollisionShapeTypeInfo() = default;

  const char* ECollisionShapeTypeInfo::GetName() const
  {
    return "ECollisionShape";
  }

  void ECollisionShapeTypeInfo::Init()
  {
    size_ = sizeof(ECollisionShape);
    gpg::RType::Init();
    AddEnums();
    Finish();
  }

  void ECollisionShapeTypeInfo::AddEnums()
  {
    mPrefix = "COLSHAPE_";
    AddEnum(StripPrefix("COLSHAPE_None"), static_cast<int>(COLSHAPE_None));
    AddEnum(StripPrefix("COLSHAPE_Box"), static_cast<int>(COLSHAPE_Box));
    AddEnum(StripPrefix("COLSHAPE_Sphere"), static_cast<int>(COLSHAPE_Sphere));
  }

  gpg::REnumType* preregister_ECollisionShapeTypeInfo()
  {
    static ECollisionShapeTypeInfo sInstance;
    if (!gECollisionShapeTypeInfoPreregistered) {
      gpg::PreRegisterRType(typeid(ECollisionShape), &sInstance);
      gECollisionShapeTypeInfoPreregistered = true;
    }

    return &sInstance;
  }

  void register_ECollisionShapeTypeInfo()
  {
    (void)preregister_ECollisionShapeTypeInfo();
  }
} // namespace moho

namespace
{
  struct CColPrimitiveBaseTypeInfoBootstrap
  {
    CColPrimitiveBaseTypeInfoBootstrap()
    {
      (void)moho::register_CColPrimitiveBaseTypeInfo();
      (void)moho::register_ECollisionShapeTypeInfo();
    }
  };

  [[maybe_unused]] CColPrimitiveBaseTypeInfoBootstrap gCColPrimitiveBaseTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CColPrimitiveBaseTypeInfo_58cbdc,
  moho::register_CColPrimitiveBaseTypeInfo
)
GPG_PREREGISTER_INIT(
  register_ECollisionShapeTypeInfo_58cbdc,
  moho::register_ECollisionShapeTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_CColPrimitiveBaseTypeInfo_58cbdc,
  moho::preregister_CColPrimitiveBaseTypeInfo
)
GPG_PREREGISTER_INIT(
  preregister_ECollisionShapeTypeInfo_58cbdc,
  moho::preregister_ECollisionShapeTypeInfo
)
