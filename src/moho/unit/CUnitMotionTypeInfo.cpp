// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/CUnitMotionTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/unit/CUnitMotion.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using TypeInfo = moho::CUnitMotionTypeInfo;

  [[nodiscard]] TypeInfo& GetCUnitMotionTypeInfo() noexcept
  {
    static TypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  gpg::RType* CUnitMotion::sType = nullptr;

  gpg::RType* CUnitMotion::StaticGetClass()
  {
    if (!sType) {
      sType = gpg::LookupRType(typeid(CUnitMotion));
    }
    return sType;
  }

  CUnitMotionTypeInfo::CUnitMotionTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(CUnitMotion), this);
  }

  CUnitMotionTypeInfo::~CUnitMotionTypeInfo() = default;

  const char* CUnitMotionTypeInfo::GetName() const
  {
    return "CUnitMotion";
  }

  void CUnitMotionTypeInfo::Init()
  {
    size_ = sizeof(CUnitMotion);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Forces CUnitMotionTypeInfo startup construction and registers process-exit
   * cleanup.
   */
  void register_CUnitMotionTypeInfo()
  {
    (void)GetCUnitMotionTypeInfo();
  }
} // namespace moho

namespace
{
  struct CUnitMotionTypeInfoBootstrap
  {
    CUnitMotionTypeInfoBootstrap()
    {
      (void)moho::register_CUnitMotionTypeInfo();
    }
  };

  [[maybe_unused]] CUnitMotionTypeInfoBootstrap gCUnitMotionTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CUnitMotionTypeInfo_72f79c,
  moho::register_CUnitMotionTypeInfo
)
