// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/EUnitCommandQueueStatusTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using EUnitCommandQueueStatusTypeInfo = moho::EUnitCommandQueueStatusTypeInfo;

  [[nodiscard]] EUnitCommandQueueStatusTypeInfo& GetEUnitCommandQueueStatusTypeInfo() noexcept
  {
    static EUnitCommandQueueStatusTypeInfo sInstance;
    return sInstance;
  }

} // namespace

namespace moho
{
  /**
   * Constructs the descriptor and preregisters it for `EUnitCommandQueueStatus`
   * RTTI lookup.
   */
  EUnitCommandQueueStatusTypeInfo::EUnitCommandQueueStatusTypeInfo()
    : gpg::REnumType()
  {
    gpg::PreRegisterRType(typeid(EUnitCommandQueueStatus), this);
  }

  /**
   * The scalar-deleting wrapper is ordinary C++ `delete` semantics (`~EUnitCommandQueueStatusTypeInfo(); if (deleteFlag
   * & 1) operator delete(this);`), not modeled as a separate function.
   */
  EUnitCommandQueueStatusTypeInfo::~EUnitCommandQueueStatusTypeInfo() = default;

  const char* EUnitCommandQueueStatusTypeInfo::GetName() const
  {
    return "EUnitCommandQueueStatus";
  }

  void EUnitCommandQueueStatusTypeInfo::Init()
  {
    size_ = sizeof(EUnitCommandQueueStatus);
    gpg::RType::Init();
    Finish();
  }

  void register_EUnitCommandQueueStatusTypeInfo()
  {
    (void)GetEUnitCommandQueueStatusTypeInfo();
  }
} // namespace moho

namespace
{
  struct EUnitCommandQueueStatusTypeInfoBootstrap
  {
    EUnitCommandQueueStatusTypeInfoBootstrap()
    {
      moho::register_EUnitCommandQueueStatusTypeInfo();
    }
  };

  EUnitCommandQueueStatusTypeInfoBootstrap gEUnitCommandQueueStatusTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_EUnitCommandQueueStatusTypeInfo_05b250,
  moho::register_EUnitCommandQueueStatusTypeInfo
)
