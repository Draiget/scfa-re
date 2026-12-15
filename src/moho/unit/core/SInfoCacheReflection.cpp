// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/SInfoCacheReflection.h"

#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "moho/ai/CAiFormationInstance.h"
#include "moho/ai/IFormationInstance.h"
#include "moho/math/Vector3f.h"
#include "moho/misc/WeakPtr.h"
#include "moho/sim/SimArchiveMode.h"
#include "moho/sim/SimKeyframe.h"
#include "moho/unit/core/IUnit.h"
#include "moho/unit/core/Unit.h"
#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  gpg::RType* SInfoCache::sType = nullptr;
} // namespace moho

namespace
{
  using TypeInfo = moho::SInfoCacheTypeInfo;

  [[nodiscard]] TypeInfo& AcquireSInfoCacheTypeInfo()
  {
    static TypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] gpg::RType* CachedRType(
    const std::type_info& typeInfo
  )
  {
    return gpg::LookupRType(typeInfo);
  }

  template <class TObject>
  [[nodiscard]] gpg::RType* CachedRType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = CachedRType(typeid(TObject));
    }
    return cached;
  }

  template <class TObject>
  [[nodiscard]] gpg::RRef MakeTrackedRef(
    const TObject* const object
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = CachedRType<TObject>();
    if (!object) {
      return out;
    }

    gpg::RType* runtimeType = out.mType;
    try {
      runtimeType = gpg::LookupRType(typeid(*object));
    } catch (...) {
      runtimeType = out.mType;
    }

    if (!runtimeType || !out.mType) {
      out.mObj = const_cast<TObject*>(object);
      out.mType = runtimeType ? runtimeType : out.mType;
      return out;
    }

    std::int32_t baseOffset = 0;
    const bool derived = runtimeType->IsDerivedFrom(out.mType, &baseOffset);
    GPG_ASSERT(derived);
    if (!derived) {
      out.mObj = const_cast<TObject*>(object);
      out.mType = runtimeType;
      return out;
    }

    out.mObj = gpg::CompleteObject(object, baseOffset);
    out.mType = runtimeType;
    return out;
  }

  template <class TObject>
  [[nodiscard]] TObject* ReadTrackedPointer(
    gpg::ReadArchive* const archive,
    const gpg::RRef& ownerRef
  )
  {
    gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;

    const gpg::RType* const expectedType = CachedRType<TObject>();
    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, expectedType);
    if (upcast.mObj) {
      return static_cast<TObject*>(upcast.mObj);
    }

    const char* const expected = expectedType ? expectedType->GetName() : "null";
    const char* const actual = tracked.type ? tracked.type->GetName() : "null";
    const fa::string message = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected,
      actual
    );
    throw gpg::SerializationError(message.c_str());
  }

  template <class TObject>
  void WriteTrackedPointer(
    gpg::WriteArchive* const archive,
    const TObject* const object,
    const gpg::TrackedPointerState state,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::RRef objectRef = MakeTrackedRef(object);
    gpg::WriteRawPointer(archive, objectRef, state, ownerRef);
  }

  /**
   * Forces `SInfoCacheTypeInfo` construction.
   */
  void register_SInfoCacheTypeInfo_Impl()
  {
    (void)AcquireSInfoCacheTypeInfo();
  }

  struct SInfoCacheReflectionBootstrap
  {
    SInfoCacheReflectionBootstrap()
    {
      (void)register_SInfoCacheTypeInfo_Impl();
    }
  };

  SInfoCacheReflectionBootstrap gSInfoCacheReflectionBootstrap;
} // namespace

namespace moho
{
  SInfoCacheTypeInfo::SInfoCacheTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(moho::SInfoCache), this);
  }

  SInfoCacheTypeInfo::~SInfoCacheTypeInfo()
  {
    fields_ = fa::vector<gpg::RField>{};
    bases_ = fa::vector<gpg::RField>{};
  }

  const char* SInfoCacheTypeInfo::GetName() const
  {
    return "SInfoCache";
  }

  void SInfoCacheTypeInfo::Init()
  {
    size_ = sizeof(moho::SInfoCache);
    gpg::RType::Init();
    Finish();
  }

  /**
   * Loads the raw formation pointer, reflected weak unit pointer, and trailing
   * scalar/vector lanes for `SInfoCache`.
   */
  void SInfoCache::MemberDeserialize(
    gpg::ReadArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    // Added in our engine implementation (replay keyframes): see
    // MemberSerialize.
    if (gSimExactArchive.load(std::memory_order_relaxed)) {
      std::uint64_t saved = 0;
      archive->ReadUInt64(&saved);
      SIM_NoteKeyframeFormationPointer(reinterpret_cast<void**>(&mFormationLayer), saved);
    } else {
      mFormationLayer =
        static_cast<moho::CFormationInstance*>(ReadTrackedPointer<moho::IFormationInstance>(archive, ownerRef));
    }

    archive->Read(gpg::RTypeOf<moho::WeakPtr<moho::IUnit>>(), &mFormationLeadRef, ownerRef);
    archive->ReadInt(&mFormationPriorityOrder);
    archive->ReadBool(&mHasFormationSpeedData);
    archive->ReadFloat(&mFormationTopSpeed);
    archive->ReadFloat(&mFormationDistanceMetric);
    archive->Read(gpg::RTypeOf<moho::Vector3f>(), &mFormationHeadingHint, ownerRef);
  }

  /**
   * Saves the raw formation pointer, reflected weak unit pointer, and trailing
   * scalar/vector lanes for `SInfoCache`.
   */
  void SInfoCache::MemberSerialize(
    gpg::WriteArchive* const archive,
    const int,
    const gpg::RRef& ownerRef
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    // Added in our engine implementation (replay keyframes): this cache can name a formation that was
    // freed, whose block may be free or hold a projectile or pose array by now (SimBlockLane), so there
    // may be no formation to follow. Only the address counts: a new formation on that block compares
    // equal.
    if (gSimExactArchive.load(std::memory_order_relaxed)) {
      archive->WriteUInt64(reinterpret_cast<std::uintptr_t>(mFormationLayer));
    } else {
      WriteTrackedPointer(
        archive,
        static_cast<const moho::IFormationInstance*>(mFormationLayer),
        gpg::TrackedPointerState::Unowned,
        ownerRef
      );
    }

    archive->Write(gpg::RTypeOf<moho::WeakPtr<moho::IUnit>>(), &mFormationLeadRef, ownerRef);
    archive->WriteInt(mFormationPriorityOrder);
    archive->WriteBool(mHasFormationSpeedData);
    archive->WriteFloat(mFormationTopSpeed);
    archive->WriteFloat(mFormationDistanceMetric);
    archive->Write(gpg::RTypeOf<moho::Vector3f>(), &mFormationHeadingHint, ownerRef);
  }
} // namespace moho

namespace moho
{
  struct SInfoCacheSerializer : gpg::SerSaveLoadHelper<SInfoCache>
  {};
} // namespace moho

namespace
{
  moho::SInfoCacheSerializer gSInfoCacheSerializer;
} // namespace
