// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/debug/RDebugNavWaypointsTypeInfo.h"

#include "moho/debug/RDebugNavWaypoints.h"
#include "moho/debug/RDebugOverlayReflectionHelpers.h"

namespace
{
  /**
   * Registers one debug-overlay descriptor pair for navigator-waypoint
   * rendering.
   */
  void RegisterRDebugNavWaypointsOverlayClass(
    moho::RDebugOverlayClass* const typeInfo
  )
  {
    typeInfo->RegisterOverlayClass("Display the navigator waypoints", "NavWaypoints");
  }
} // namespace

namespace moho
{
  RDebugNavWaypointsTypeInfo::~RDebugNavWaypointsTypeInfo() = default;

  const char* RDebugNavWaypointsTypeInfo::GetName() const
  {
    return "RDebugNavWaypoints";
  }

  void RDebugNavWaypointsTypeInfo::Init()
  {
    size_ = sizeof(RDebugNavWaypoints);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &RDebugNavWaypointsTypeInfo::NewRef,
      &RDebugNavWaypointsTypeInfo::CtrRef,
      &RDebugNavWaypointsTypeInfo::Delete,
      &RDebugNavWaypointsTypeInfo::Destruct
    );
    AddBase_RDebugOverlay(this);
    gpg::RType::Init();
    RegisterRDebugNavWaypointsOverlayClass(this);
    Finish();
  }

  gpg::RRef RDebugNavWaypointsTypeInfo::NewRef()
  {
    return debug_reflection::NewRef<RDebugNavWaypoints>(RDebugNavWaypoints::sType);
  }

  gpg::RRef RDebugNavWaypointsTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    return debug_reflection::CtrRef<RDebugNavWaypoints>(objectStorage, RDebugNavWaypoints::sType);
  }

  void RDebugNavWaypointsTypeInfo::Delete(
    void* const objectStorage
  )
  {
    debug_reflection::Delete<RDebugNavWaypoints>(objectStorage);
  }

  void RDebugNavWaypointsTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    debug_reflection::Destruct<RDebugNavWaypoints>(objectStorage);
  }

  void RDebugNavWaypointsTypeInfo::AddBase_RDebugOverlay(
    gpg::RType* const typeInfo
  )
  {
    debug_reflection::AddBaseRDebugOverlay(typeInfo);
  }
} // namespace moho
