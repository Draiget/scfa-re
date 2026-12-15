// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/path/NavPathTypeInfo.h"

#include <cstdlib>
#include <typeinfo>

#include "moho/ai/IAiNavigator.h"
#include "gpg/core/reflection/StaticInitPhase.h"

// NavPath registration is emitted into the earliest C++ initializer segment
// (binary __xc_a) so the descriptor is preregistered before default-segment
// bootstrap objects query NavPath RTTI during static initialization.
namespace moho
{
  /**
   * Constructs the descriptor and preregisters it for `SNavPath` RTTI lookup.
   */
  NavPathTypeInfo::NavPathTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SNavPath), this);
  }

  NavPathTypeInfo::~NavPathTypeInfo() = default;

  const char* NavPathTypeInfo::GetName() const
  {
    return "NavPath";
  }

  /**
   * Sets NavPath size metadata and finalizes reflection setup.
   */
  void NavPathTypeInfo::Init()
  {
    size_ = sizeof(SNavPath);
    gpg::RType::Init();
    Finish();
  }
} // namespace moho

namespace
{
  [[nodiscard]] moho::NavPathTypeInfo* AcquireNavPathTypeInfo()
  {
    static moho::NavPathTypeInfo sInstance;
    return &sInstance;
  }

  struct NavPathReflectionRegistration
  {
    NavPathReflectionRegistration()
    {
      moho::register_NavPathTypeInfo();
    }
  };

  NavPathReflectionRegistration gNavPathReflectionRegistration;
} // namespace

namespace moho
{
  /**
   * Constructs the startup `NavPathTypeInfo` object, which preregisters it.
   */
  void register_NavPathTypeInfo()
  {
    (void)AcquireNavPathTypeInfo();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_NavPathTypeInfo_10f919,
  moho::register_NavPathTypeInfo
)
