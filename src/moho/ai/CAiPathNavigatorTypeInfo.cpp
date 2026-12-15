// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiPathNavigatorTypeInfo.h"

#include <cstdlib>
#include <new>
#include <typeinfo>

#include "moho/ai/CAiPathNavigator.h"
#include "moho/misc/Listener.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{

  /**
   * They are not called BY this function either -- `CAiPathNavigatorTypeInfo::Init()` calls this full-4-field version
   * directly, and this body inlines all four `mov` stores itself rather than delegating to the two half-functions.
   */
  void BindCAiPathNavigatorTypeInfoCallbacks(
    CAiPathNavigatorTypeInfo& typeInfo
  )
  {
    typeInfo.newRefFunc_ = &CAiPathNavigatorTypeInfo::NewRef;
    typeInfo.ctorRefFunc_ = &CAiPathNavigatorTypeInfo::CtrRef;
    typeInfo.deleteFunc_ = &CAiPathNavigatorTypeInfo::Delete;
    typeInfo.dtrFunc_ = &CAiPathNavigatorTypeInfo::Destruct;
  }

  /**
   * Builds a reflected `RRef` for one `CAiPathNavigator` into caller storage.
   */
  gpg::RRef* PopulateCAiPathNavigatorRef(
    gpg::RRef* const out,
    CAiPathNavigator* const value
  )
  {
    gpg::RRef temp{};
    temp = gpg::MakeRRef<moho::CAiPathNavigator>(value);
    *out = temp;
    return out;
  }

  [[nodiscard]] CAiPathNavigatorTypeInfo* AcquireCAiPathNavigatorTypeInfo()
  {
    static CAiPathNavigatorTypeInfo sInstance;
    return &sInstance;
  }

} // namespace

/**
 * Preregisters `CAiPathNavigator` RTTI for this type-info helper.
 */
CAiPathNavigatorTypeInfo::CAiPathNavigatorTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CAiPathNavigator), this);
}

CAiPathNavigatorTypeInfo::~CAiPathNavigatorTypeInfo() = default;

const char* CAiPathNavigatorTypeInfo::GetName() const
{
  return "CAiPathNavigator";
}

void CAiPathNavigatorTypeInfo::Init()
{
  size_ = sizeof(CAiPathNavigator);
  BindCAiPathNavigatorTypeInfoCallbacks(*this);
  gpg::RType::Init();
  AddBase_Listener_NavPath(this);
  Version(1);
  Finish();
}

void __stdcall CAiPathNavigatorTypeInfo::AddBase_Listener_NavPath(
  gpg::RType* const typeInfo
)
{
  gpg::AddReflectedBase<moho::Listener<const moho::SNavPath&>>(typeInfo);
}

/**
 * Allocates one detached `CAiPathNavigator` and returns a typed reflection
 * reference for it.
 */
gpg::RRef CAiPathNavigatorTypeInfo::NewRef()
{
  auto* const navigator = new (std::nothrow) CAiPathNavigator();
  gpg::RRef out{};
  PopulateCAiPathNavigatorRef(&out, navigator);
  return out;
}

/**
 * Constructs one detached `CAiPathNavigator` in caller-provided storage and
 * returns a typed reflection reference for it.
 */
gpg::RRef CAiPathNavigatorTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const navigator = gpg::ConstructInStorage<CAiPathNavigator>(objectStorage);

  gpg::RRef out{};
  PopulateCAiPathNavigatorRef(&out, navigator);
  return out;
}

void CAiPathNavigatorTypeInfo::Delete(
  void* const objectStorage
)
{
  GPG_NONVIRTUAL_DESTROY(delete static_cast<CAiPathNavigator*>(objectStorage));
}

void CAiPathNavigatorTypeInfo::Destruct(
  void* const objectStorage
)
{
  static_cast<CAiPathNavigator*>(objectStorage)->CAiPathNavigator::~CAiPathNavigator();
}

/**
 * Forces startup construction of `CAiPathNavigatorTypeInfo` and installs
 * process-exit cleanup.
 */
void moho::register_CAiPathNavigatorTypeInfo()
{
  (void)AcquireCAiPathNavigatorTypeInfo();
}

namespace
{
  struct CAiPathNavigatorTypeInfoBootstrap
  {
    CAiPathNavigatorTypeInfoBootstrap()
    {
      moho::register_CAiPathNavigatorTypeInfo();
    }
  };

  [[maybe_unused]] CAiPathNavigatorTypeInfoBootstrap gCAiPathNavigatorTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiPathNavigatorTypeInfo_7e1f6e,
  moho::register_CAiPathNavigatorTypeInfo
)
