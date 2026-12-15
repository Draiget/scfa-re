// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "legacy/containers/Vector.h"
#include "moho/ai/CAiPathFinderTypeInfo.h"

#include <cstdint>
#include <cstdlib>
#include <list>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/RListType.h"
#include "moho/ai/CAiPathFinder.h"
#include "moho/misc/Stats.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  [[nodiscard]] CAiPathFinderTypeInfo* AcquireCAiPathFinderTypeInfo()
  {
    static CAiPathFinderTypeInfo sInstance;
    return &sInstance;
  }

  void AddBaseByTypeInfo(
    gpg::RType* typeInfo,
    const std::type_info& baseTypeInfo,
    const std::int32_t baseOffset
  )
  {
    gpg::RType* baseType = nullptr;
    try {
      baseType = gpg::LookupRType(baseTypeInfo);
    } catch (...) {
      baseType = nullptr;
    }

    if (!baseType) {
      return;
    }

    gpg::AddReflectedBaseType(typeInfo, baseType, baseOffset);
  }

  /**
   * Binds allocation/construction/destruction callback lanes for one
   * `CAiPathFinderTypeInfo` descriptor.
   */
  [[nodiscard]] CAiPathFinderTypeInfo* BindCAiPathFinderTypeInfoCallbacks(
    CAiPathFinderTypeInfo* const typeInfo
  ) noexcept
  {
    if (!typeInfo) {
      return nullptr;
    }

    typeInfo->newRefFunc_ = &CAiPathFinderTypeInfo::NewRef;
    typeInfo->ctorRefFunc_ = &CAiPathFinderTypeInfo::CtrRef;
    typeInfo->deleteFunc_ = &CAiPathFinderTypeInfo::Delete;
    typeInfo->dtrFunc_ = &CAiPathFinderTypeInfo::Destruct;
    return typeInfo;
  }

  /**
   * Constructs and preregisters startup RTTI descriptor for `CAiPathFinder`.
   */
  [[nodiscard]] gpg::RType* preregister_CAiPathFinderTypeInfo()
  {
    CAiPathFinderTypeInfo* const typeInfo = AcquireCAiPathFinderTypeInfo();
    gpg::PreRegisterRType(typeid(CAiPathFinder), typeInfo);
    return typeInfo;
  }

  /**
   * Constructs the `gpg::RListType<gpg::Rect2i>` static, which preregisters
   * it for `typeid(fa::list<gpg::Rect2i>)`, and returns it.
   */
  [[nodiscard]] gpg::RType* preregister_Rect2iListTypeInfo()
  {
    static gpg::RListType<gpg::Rect2i> sInstance;
    return &sInstance;
  }

} // namespace

CAiPathFinderTypeInfo::~CAiPathFinderTypeInfo() = default;

/**
 * Returns the reflected `CAiPathFinder` type name.
 */
const char* CAiPathFinderTypeInfo::GetName() const
{
  return "CAiPathFinder";
}

/**
 * Allocates and constructs one `CAiPathFinder` object for reflection use,
 * then returns its typed reflection reference.
 */
gpg::RRef CAiPathFinderTypeInfo::NewRef()
{
  auto* const pathFinder = new (std::nothrow) CAiPathFinder();
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::CAiPathFinder>(pathFinder);
  return out;
}

/**
 * Deletes one heap-owned `CAiPathFinder` object.
 */
void CAiPathFinderTypeInfo::Delete(
  void* const objectStorage
)
{
  GPG_NONVIRTUAL_DESTROY(delete static_cast<CAiPathFinder*>(objectStorage));
}

/**
 * Placement-constructs one `CAiPathFinder` object in caller-provided storage,
 * then returns its typed reflection reference.
 */
gpg::RRef CAiPathFinderTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const pathFinder = gpg::ConstructInStorage<CAiPathFinder>(objectStorage);

  gpg::RRef out{};
  out = gpg::MakeRRef<moho::CAiPathFinder>(pathFinder);
  return out;
}

/**
 * Runs in-place destructor for one `CAiPathFinder` object without freeing
 * storage.
 */
void CAiPathFinderTypeInfo::Destruct(
  void* const objectStorage
)
{
  gpg::DestructInStorage<CAiPathFinder>(objectStorage);
}

/**
 * Registers `IPathTraveler` as a reflected base at offset 0.
 */
void CAiPathFinderTypeInfo::AddBase_IPathTraveler(
  gpg::RType* const typeInfo
)
{
  AddBaseByTypeInfo(typeInfo, typeid(IPathTraveler), 0x00);
}

/**
 * Registers the NavPath broadcaster as a reflected base at offset 0x0C - the
 * path finder's second base, after IPathTraveler at 0.
 */
void CAiPathFinderTypeInfo::Addbase_Broadcaster_NavPath(
  gpg::RType* const typeInfo
)
{
  AddBaseByTypeInfo(
    typeInfo,
    typeid(Broadcaster<const SNavPath&>),
    gpg::BaseSubobjectOffset<CAiPathFinder, Broadcaster<const SNavPath&>>()
  );
}

void CAiPathFinderTypeInfo::Init()
{
  size_ = sizeof(CAiPathFinder);
  (void)BindCAiPathFinderTypeInfoCallbacks(this);

  gpg::RType::Init();

  AddBase_IPathTraveler(this);
  Addbase_Broadcaster_NavPath(this);

  Finish();
}

/**
 * Constructs/preregisters startup RTTI descriptor for `CAiPathFinder`.
 */
void moho::register_CAiPathFinderTypeInfo()
{
  (void)preregister_CAiPathFinderTypeInfo();
}

/**
 * Constructs/preregisters reflected `std::list<gpg::Rect2<int>>` type-info.
 */
void moho::register_Rect2iListTypeInfo()
{
  (void)preregister_Rect2iListTypeInfo();
}

namespace
{
  struct CAiPathFinderTypeInfoBootstrap
  {
    CAiPathFinderTypeInfoBootstrap()
    {
      moho::register_CAiPathFinderTypeInfo();
      moho::register_Rect2iListTypeInfo();
    }
  };

  [[maybe_unused]] CAiPathFinderTypeInfoBootstrap gCAiPathFinderTypeInfoBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiPathFinderTypeInfo_ef9477,
  moho::register_CAiPathFinderTypeInfo
)
GPG_PREREGISTER_INIT(
  register_Rect2iListTypeInfo_ef9477,
  moho::register_Rect2iListTypeInfo
)

GPG_PREREGISTER_INIT(
  AcquireCAiPathFinderTypeInfo_ef9477,
  AcquireCAiPathFinderTypeInfo
)
