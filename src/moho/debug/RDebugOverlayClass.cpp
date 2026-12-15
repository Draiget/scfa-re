// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "RDebugOverlayClass.h"

#include <typeinfo>

#include "moho/debug/RDebugGrid.h"
#include "moho/debug/RDebugGridTypeInfo.h"
#include "moho/debug/RDebugNavSteering.h"
#include "moho/debug/RDebugNavSteeringTypeInfo.h"
#include "moho/debug/RDebugNavWaypoints.h"
#include "moho/debug/RDebugNavWaypointsTypeInfo.h"
#include "moho/debug/RDebugOverlay.h"
#include "moho/debug/RDebugOverlayClassTypeInfo.h"
#include "moho/debug/RDebugOverlayTypeInfo.h"
#include "moho/debug/RDebugRadar.h"
#include "moho/debug/RDebugRadarTypeInfo.h"
#include "moho/path/RDebugNavPath.h"
#include "moho/path/RDebugNavPathTypeInfo.h"
#include "moho/unit/core/RDebugWeapons.h"
#include "moho/unit/core/RDebugWeaponsTypeInfo.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{

  [[nodiscard]] moho::RDebugGridTypeInfo& GetRDebugGridTypeInfo()
  {
    static moho::RDebugGridTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::RDebugRadarTypeInfo& GetRDebugRadarTypeInfo()
  {
    static moho::RDebugRadarTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::RDebugNavPathTypeInfo& GetRDebugNavPathTypeInfo()
  {
    static moho::RDebugNavPathTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::RDebugNavWaypointsTypeInfo& GetRDebugNavWaypointsTypeInfo()
  {
    static moho::RDebugNavWaypointsTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::RDebugNavSteeringTypeInfo& GetRDebugNavSteeringTypeInfo()
  {
    static moho::RDebugNavSteeringTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::RDebugOverlayClassTypeInfo& GetRDebugOverlayClassTypeInfo()
  {
    static moho::RDebugOverlayClassTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::RDebugOverlayTypeInfo& GetRDebugOverlayTypeInfo()
  {
    static moho::RDebugOverlayTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::RDebugWeaponsTypeInfo& GetRDebugWeaponsTypeInfo()
  {
    static moho::RDebugWeaponsTypeInfo sInstance;
    return sInstance;
  }
} // namespace

namespace moho
{
  RDebugOverlayClass::RDebugOverlayClass()
    : gpg::RType()
    , mOverlayClassPad0064(0)
    , mOverlayClassLink()
    , mOverlayToken()
    , mOverlayDescription()
  {}

  gpg::RType* RDebugOverlayClass::GetClass() const
  {
    return gpg::RTypeOf<moho::RDebugOverlayClass>();
  }

  gpg::RRef RDebugOverlayClass::GetDerivedObjectRef()
  {
    return gpg::MakeSelfRef(this);
  }

  RDebugOverlayClass::~RDebugOverlayClass()
  {
    mOverlayDescription.assign_owned("");
    mOverlayToken.assign_owned("");
    fields_ = {};
    bases_ = {};
  }

  // RDebugOverlayClass::~RDebugOverlayClass above (not one of these five) is
  // the real, C++-guaranteed destructor.

  void RDebugOverlayClass::RegisterOverlayClass(
    const char* const overlayDescription,
    const char* const overlayToken
  )
  {
    mOverlayToken = overlayToken ? overlayToken : "";
    mOverlayDescription = overlayDescription ? overlayDescription : "";
    mOverlayClassLink.ListLinkBefore(&GetDbgOverlays());
  }

  /**
   * Returns the registry of debug-overlay classes (`sDBGOverlays`).
   */
  TDatList<RDebugOverlayClass, void>& GetDbgOverlays()
  {
    static TDatList<RDebugOverlayClass, void> sDBGOverlays;
    return sDBGOverlays;
  }

  /**
   * Constructs and registers the `RDebugGridTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugGridTypeInfo()
  {
    auto& typeInfo = GetRDebugGridTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugGrid), &typeInfo);
    return &typeInfo;
  }

  /**
   * Constructs and registers the `RDebugRadarTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugRadarTypeInfo()
  {
    auto& typeInfo = GetRDebugRadarTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugRadar), &typeInfo);
    return &typeInfo;
  }

  /**
   * Constructs and registers the `RDebugNavPathTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugNavPathTypeInfo()
  {
    auto& typeInfo = GetRDebugNavPathTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugNavPath), &typeInfo);
    return &typeInfo;
  }

  /**
   * Constructs and registers the `RDebugNavWaypointsTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugNavWaypointsTypeInfo()
  {
    auto& typeInfo = GetRDebugNavWaypointsTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugNavWaypoints), &typeInfo);
    return &typeInfo;
  }

  /**
   * Constructs and registers the `RDebugNavSteeringTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugNavSteeringTypeInfo()
  {
    auto& typeInfo = GetRDebugNavSteeringTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugNavSteering), &typeInfo);
    return &typeInfo;
  }

  /**
   * Constructs and registers the `RDebugOverlayClassTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugOverlayClassTypeInfo()
  {
    auto& typeInfo = GetRDebugOverlayClassTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugOverlayClass), &typeInfo);
    return &typeInfo;
  }

  /**
   * Constructs and registers the `RDebugOverlayTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugOverlayTypeInfo()
  {
    auto& typeInfo = GetRDebugOverlayTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugOverlay), &typeInfo);
    return &typeInfo;
  }

  /**
   * Constructs and registers the `RDebugWeaponsTypeInfo` reflection object.
   */
  gpg::RType* register_RDebugWeaponsTypeInfo()
  {
    auto& typeInfo = GetRDebugWeaponsTypeInfo();
    gpg::PreRegisterRType(typeid(moho::RDebugWeapons), &typeInfo);
    return &typeInfo;
  }

  /**
   * Registers `RDebugGridTypeInfo`.
   */
  void register_RDebugGridTypeInfoStartup()
  {
    (void)register_RDebugGridTypeInfo();
  }

  /**
   * Registers `RDebugRadarTypeInfo`.
   */
  void register_RDebugRadarTypeInfoStartup()
  {
    (void)register_RDebugRadarTypeInfo();
  }

  /**
   * Registers `RDebugNavPathTypeInfo`.
   */
  void register_RDebugNavPathTypeInfoStartup()
  {
    (void)register_RDebugNavPathTypeInfo();
  }

  /**
   * Registers `RDebugNavWaypointsTypeInfo`.
   */
  void register_RDebugNavWaypointsTypeInfoStartup()
  {
    (void)register_RDebugNavWaypointsTypeInfo();
  }

  /**
   * Registers `RDebugNavSteeringTypeInfo`.
   */
  void register_RDebugNavSteeringTypeInfoStartup()
  {
    (void)register_RDebugNavSteeringTypeInfo();
  }

  /**
   * Registers `RDebugOverlayClassTypeInfo`.
   */
  void register_RDebugOverlayClassTypeInfoStartup()
  {
    (void)register_RDebugOverlayClassTypeInfo();
  }

  /**
   * Registers `RDebugOverlayTypeInfo`.
   */
  void register_RDebugOverlayTypeInfoStartup()
  {
    (void)register_RDebugOverlayTypeInfo();
  }

  /**
   * Registers `RDebugWeaponsTypeInfo`.
   */
  void register_RDebugWeaponsTypeInfoStartup()
  {
    (void)register_RDebugWeaponsTypeInfo();
  }
} // namespace moho

namespace
{
  struct RDebugOverlayClassTypeInfoBootstrap
  {
    RDebugOverlayClassTypeInfoBootstrap()
    {
      (void)moho::register_RDebugGridTypeInfoStartup();
      (void)moho::register_RDebugRadarTypeInfoStartup();
      (void)moho::register_RDebugNavPathTypeInfoStartup();
      (void)moho::register_RDebugNavWaypointsTypeInfoStartup();
      (void)moho::register_RDebugNavSteeringTypeInfoStartup();
      (void)moho::register_RDebugOverlayClassTypeInfoStartup();
      (void)moho::register_RDebugOverlayTypeInfoStartup();
      (void)moho::register_RDebugWeaponsTypeInfoStartup();
    }
  };

  [[maybe_unused]] const RDebugOverlayClassTypeInfoBootstrap gRDebugOverlayClassTypeInfoBootstrap{};
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RDebugGridTypeInfoStartup_e193c2,
  moho::register_RDebugGridTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_RDebugRadarTypeInfoStartup_e193c2,
  moho::register_RDebugRadarTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_RDebugNavPathTypeInfoStartup_e193c2,
  moho::register_RDebugNavPathTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_RDebugNavWaypointsTypeInfoStartup_e193c2,
  moho::register_RDebugNavWaypointsTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_RDebugNavSteeringTypeInfoStartup_e193c2,
  moho::register_RDebugNavSteeringTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_RDebugOverlayClassTypeInfoStartup_e193c2,
  moho::register_RDebugOverlayClassTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_RDebugOverlayTypeInfoStartup_e193c2,
  moho::register_RDebugOverlayTypeInfoStartup
)
GPG_PREREGISTER_INIT(
  register_RDebugWeaponsTypeInfoStartup_e193c2,
  moho::register_RDebugWeaponsTypeInfoStartup
)

GPG_PREREGISTER_INIT(
  register_RDebugGridTypeInfo_e193c2,
  moho::register_RDebugGridTypeInfo
)
GPG_PREREGISTER_INIT(
  register_RDebugRadarTypeInfo_e193c2,
  moho::register_RDebugRadarTypeInfo
)
GPG_PREREGISTER_INIT(
  register_RDebugNavPathTypeInfo_e193c2,
  moho::register_RDebugNavPathTypeInfo
)
GPG_PREREGISTER_INIT(
  register_RDebugNavWaypointsTypeInfo_e193c2,
  moho::register_RDebugNavWaypointsTypeInfo
)
GPG_PREREGISTER_INIT(
  register_RDebugNavSteeringTypeInfo_e193c2,
  moho::register_RDebugNavSteeringTypeInfo
)
GPG_PREREGISTER_INIT(
  register_RDebugOverlayClassTypeInfo_e193c2,
  moho::register_RDebugOverlayClassTypeInfo
)
GPG_PREREGISTER_INIT(
  register_RDebugOverlayTypeInfo_e193c2,
  moho::register_RDebugOverlayTypeInfo
)
GPG_PREREGISTER_INIT(
  register_RDebugWeaponsTypeInfo_e193c2,
  moho::register_RDebugWeaponsTypeInfo
)
