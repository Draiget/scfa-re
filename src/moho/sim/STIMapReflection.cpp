// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/STIMapReflection.h"

#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/SerializationError.h"
#include "moho/sim/STIMap.h"

#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  class STIMapTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override
    {
      return "STIMap";
    }

    void Init() override
    {
      size_ = sizeof(moho::STIMap);
      gpg::RType::Init();
      Finish();
    }
  };

  [[nodiscard]] gpg::RType* CachedSTIMapTypeVariant1()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::STIMap));
      if (!cached) {
        cached = moho::preregister_STIMapTypeInfo();
      }
    }
    return cached;
  }

  [[nodiscard]] gpg::RType* CachedSTIMapTypeVariant2()
  {
    return CachedSTIMapTypeVariant1();
  }

} // namespace

namespace moho
{
  /**
   * Constructs/preregisters RTTI metadata for `STIMap`.
   */
  gpg::RType* preregister_STIMapTypeInfo()
  {
    static STIMapTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(STIMap), &typeInfo);
    return &typeInfo;
  }
} // namespace moho

namespace gpg
{
  gpg::RRef* RRef_STIMap(
    gpg::RRef* const outRef,
    moho::STIMap* const value
  )
  {
    if (!outRef) {
      return nullptr;
    }

    outRef->mObj = value;
    outRef->mType = CachedSTIMapTypeVariant2();
    return outRef;
  }

  moho::STIMap* ReadPointerSTIMap(
    gpg::ReadArchive* const archive,
    const gpg::RRef& ownerRef
  )
  {
    if (!archive) {
      return nullptr;
    }

    const gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;
    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, CachedSTIMapTypeVariant1());
    if (upcast.mObj) {
      return static_cast<moho::STIMap*>(upcast.mObj);
    }

    const gpg::RType* const expectedType = CachedSTIMapTypeVariant1();
    const char* const expectedName = expectedType ? expectedType->GetName() : "STIMap";
    const char* const actualName = source.GetTypeName();

    const fa::string message = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expectedName ? expectedName : "STIMap",
      actualName ? actualName : "null"
    );
    throw gpg::SerializationError(message.c_str());
  }

  gpg::WriteArchive* WriteUnownedPointerSTIMap(
    moho::STIMap* const value,
    gpg::WriteArchive* const archive,
    const gpg::RRef& ownerRef
  )
  {
    if (!archive) {
      return nullptr;
    }

    gpg::RRef pointerRef{};
    (void)gpg::RRef_STIMap(&pointerRef, value);
    gpg::WriteRawPointer(archive, pointerRef, gpg::TrackedPointerState::Unowned, ownerRef);
    return archive;
  }
} // namespace gpg

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_STIMapTypeInfo_f195ea,
  moho::preregister_STIMapTypeInfo
)
