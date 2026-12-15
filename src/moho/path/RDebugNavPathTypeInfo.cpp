// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/path/RDebugNavPathTypeInfo.h"

#include <new>
#include <typeinfo>

#include "moho/path/RDebugNavPath.h"
#include "moho/render/RDebugOverlay.h"

namespace
{
  [[nodiscard]] gpg::RRef MakeTypedRef(
    moho::RDebugNavPath* const object
  )
  {
    gpg::RRef out{};
    out.mObj = object;
    out.mType = moho::RDebugNavPath::sType ? moho::RDebugNavPath::sType : gpg::LookupRType(typeid(moho::RDebugNavPath));
    if (moho::RDebugNavPath::sType == nullptr) {
      moho::RDebugNavPath::sType = out.mType;
    }
    return out;
  }

  /**
   * Registers one debug-overlay descriptor pair for navigator-path rendering.
   */
  void RegisterRDebugNavPathOverlayClass(
    moho::RDebugOverlayClass* const typeInfo
  )
  {
    typeInfo->RegisterOverlayClass("Display the navigator paths", "NavPath");
  }
} // namespace

namespace moho
{
  RDebugNavPathTypeInfo::~RDebugNavPathTypeInfo() = default;

  const char* RDebugNavPathTypeInfo::GetName() const
  {
    return "RDebugNavPath";
  }

  void RDebugNavPathTypeInfo::Init()
  {
    size_ = sizeof(RDebugNavPath);
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &RDebugNavPathTypeInfo::NewRef,
      &RDebugNavPathTypeInfo::CtrRef,
      &RDebugNavPathTypeInfo::Delete,
      &RDebugNavPathTypeInfo::Destruct
    );
    AddBase_RDebugOverlay(this);
    gpg::RType::Init();
    RegisterRDebugNavPathOverlayClass(this);
    Finish();
  }

  gpg::RRef RDebugNavPathTypeInfo::NewRef()
  {
    RDebugNavPath* const object = new (std::nothrow) RDebugNavPath();
    return MakeTypedRef(object);
  }

  gpg::RRef RDebugNavPathTypeInfo::CtrRef(
    void* const objectStorage
  )
  {
    auto* const object = gpg::ConstructInStorage<RDebugNavPath>(objectStorage);
    return MakeTypedRef(object);
  }

  void RDebugNavPathTypeInfo::Delete(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<RDebugNavPath*>(objectStorage);
    delete object;
  }

  void RDebugNavPathTypeInfo::Destruct(
    void* const objectStorage
  )
  {
    gpg::DestructInStorage<RDebugNavPath>(objectStorage);
  }

  void RDebugNavPathTypeInfo::AddBase_RDebugOverlay(
    gpg::RType* const typeInfo
  )
  {
    gpg::AddReflectedBase<moho::RDebugOverlay>(typeInfo);
  }
} // namespace moho
