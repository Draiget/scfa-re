// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/sim/SDelayedSubVizInfoReflection.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <new>
#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using DelayedSubVizVector = fa::vector<moho::SDelayedSubVizInfo>;
  using DelayedSubVizVectorType = gpg::RVectorType<moho::SDelayedSubVizInfo>;

  // -- MSVC's own compiler-generated dynamic initializer for this global; see
  // gpg::SerSaveLoadHelper<T>'s class-level comment in Reflection.h (same
  // shape already established for gpg::PrimitiveSerHelper<T,IntType>).
  moho::SDelayedSubVizInfoSerializer gSDelayedSubVizInfoSerializer;

  [[nodiscard]] DelayedSubVizVectorType* AcquireDelayedSubVizVectorType()
  {
    static DelayedSubVizVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RType* ConstructAndRegisterDelayedSubVizVectorType()
  {
    DelayedSubVizVectorType* const type = AcquireDelayedSubVizVectorType();
    gpg::PreRegisterRType(typeid(fa::vector<moho::SDelayedSubVizInfo>), type);
    return type;
  }

  gpg::ReadArchive* ReadDelayedSubVizInfoViaRTypeVariant1(
    gpg::ReadArchive* const archive,
    void* const object,
    const gpg::RRef* const ownerRef
  )
  {
    gpg::RType* const elementType = gpg::CachedLookup<moho::SDelayedSubVizInfo>(moho::SDelayedSubVizInfo::sType);
    if (archive && object && elementType) {
      archive->Read(elementType, object, ownerRef ? *ownerRef : gpg::RRef{});
    }
    return archive;
  }

  gpg::WriteArchive* WriteDelayedSubVizInfoViaRTypeVariant1(
    gpg::WriteArchive* const archive,
    const void* const object,
    const gpg::RRef* const ownerRef
  )
  {
    gpg::RType* const elementType = gpg::CachedLookup<moho::SDelayedSubVizInfo>(moho::SDelayedSubVizInfo::sType);
    if (archive && object && elementType) {
      archive->Write(elementType, object, ownerRef ? *ownerRef : gpg::RRef{});
    }
    return archive;
  }

  /**
   * Loads delayed-sub-viz vector elements from archive and replaces destination
   * storage.
   */
  void LoadSDelayedSubVizInfoVector(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const out = static_cast<DelayedSubVizVector*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(out != nullptr);
    if (!archive || !out) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    DelayedSubVizVector loaded{};
    loaded.reserve(static_cast<std::size_t>(count));
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    gpg::RType* const elementType = gpg::CachedLookup<moho::SDelayedSubVizInfo>(moho::SDelayedSubVizInfo::sType);

    for (unsigned int i = 0; i < count; ++i) {
      moho::SDelayedSubVizInfo element{};
      if (elementType) {
        (void)ReadDelayedSubVizInfoViaRTypeVariant1(archive, &element, &owner);
      } else {
        element.MemberDeserialize(archive);
      }
      loaded.push_back(element);
    }

    *out = loaded;
  }

  /**
   * Saves delayed-sub-viz vector payload to archive element-by-element.
   */
  void SaveSDelayedSubVizInfoVector(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const source = static_cast<const DelayedSubVizVector*>(objectPtr);
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(source != nullptr);
    if (!archive || !source) {
      return;
    }

    const unsigned int count = static_cast<unsigned int>(source->size());
    archive->WriteUInt(count);

    gpg::RType* const elementType = gpg::CachedLookup<moho::SDelayedSubVizInfo>(moho::SDelayedSubVizInfo::sType);
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};

    for (unsigned int i = 0; i < count; ++i) {
      const moho::SDelayedSubVizInfo& element = (*source)[static_cast<std::size_t>(i)];
      if (elementType) {
        (void)WriteDelayedSubVizInfoViaRTypeVariant1(archive, &element, &owner);
      } else {
        element.MemberSerialize(archive);
      }
    }
  }

  struct SDelayedSubVizInfoReflectionBootstrap
  {
    SDelayedSubVizInfoReflectionBootstrap()
    {
      (void)moho::preregister_SDelayedSubVizInfoTypeInfo();
      moho::register_SDelayedSubVizInfoSerializer();
      (void)moho::register_SDelayedSubVizInfoVectorTypeStartup();
    }
  };

  SDelayedSubVizInfoReflectionBootstrap gSDelayedSubVizInfoReflectionBootstrap;
} // namespace

namespace moho
{
  class SDelayedSubVizInfoTypeInfo final : public gpg::RType
  {
  public:
    [[nodiscard]] const char* GetName() const override
    {
      return "SDelayedSubVizInfo";
    }

    void Init() override
    {
      size_ = sizeof(SDelayedSubVizInfo);
      gpg::RType::Init();
      Finish();
    }
  };

  /**
   * Constructs/preregisters reflection metadata for `SDelayedSubVizInfo`.
   */
  gpg::RType* preregister_SDelayedSubVizInfoTypeInfo()
  {
    static SDelayedSubVizInfoTypeInfo typeInfo;
    gpg::PreRegisterRType(typeid(SDelayedSubVizInfo), &typeInfo);
    return &typeInfo;
  }

  gpg::RType* SDelayedSubVizInfo::sType = nullptr;

  gpg::RType* SDelayedSubVizInfo::StaticGetClass()
  {
    return gpg::CachedLookup<moho::SDelayedSubVizInfo>(moho::SDelayedSubVizInfo::sType);
  }

  void SDelayedSubVizInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3<float>>();
    gpg::RRef ownerRef{};
    archive->Read(vector3Type, &mLastPos, ownerRef);
    archive->ReadFloat(&mRadius);
    archive->ReadInt(&mTicksTilUpdate);
  }

  void SDelayedSubVizInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    gpg::RType* const vector3Type = gpg::RTypeOf<moho::math::Vector3<float>>();
    gpg::RRef ownerRef{};
    archive->Write(vector3Type, &mLastPos, ownerRef);
    archive->WriteFloat(mRadius);
    archive->WriteInt(mTicksTilUpdate);
  }

  /**
   * Forces this translation unit's global `SDelayedSubVizInfoSerializer` instance to link into the reflection bootstrap
   * sequence.
   */
  void register_SDelayedSubVizInfoSerializer()
  {
    (void)gSDelayedSubVizInfoSerializer;
  }

  gpg::RType* register_SDelayedSubVizInfoVectorType()
  {
    return ConstructAndRegisterDelayedSubVizVectorType();
  }

  void register_SDelayedSubVizInfoVectorTypeStartup()
  {
    (void)register_SDelayedSubVizInfoVectorType();
  }
} // namespace moho

gpg::RRef* gpg::RRef_SDelayedSubVizInfo(
  gpg::RRef* const outRef,
  moho::SDelayedSubVizInfo* const value
)
{
  if (!outRef) {
    return nullptr;
  }

  outRef->mObj = value;
  outRef->mType = moho::SDelayedSubVizInfo::StaticGetClass();
  return outRef;
}

/**
 * Builds `vector<SDelayedSubVizInfo>` once and returns it.
 */
const char* gpg::RVectorType<moho::SDelayedSubVizInfo>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("vector<%s>", moho::SDelayedSubVizInfo::StaticGetClass()->GetName());
  return sName.c_str();
}

fa::string gpg::RVectorType<moho::SDelayedSubVizInfo>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RVectorType<moho::SDelayedSubVizInfo>::IsIndexed() const
{
  return this;
}

void gpg::RVectorType<moho::SDelayedSubVizInfo>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(fa::vector<moho::SDelayedSubVizInfo>) == 0x10, "fa::vector<moho::SDelayedSubVizInfo> is 0x10 bytes on x86"
  );
  size_ = sizeof(fa::vector<moho::SDelayedSubVizInfo>);
  version_ = 1;
  serLoadFunc_ = &LoadSDelayedSubVizInfoVector;
  serSaveFunc_ = &SaveSDelayedSubVizInfoVector;
}

gpg::RRef gpg::RVectorType<moho::SDelayedSubVizInfo>::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  auto* const storage = static_cast<DelayedSubVizVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(storage != nullptr && static_cast<std::size_t>(ind) < storage->size());

  gpg::RRef out{};
  gpg::RRef_SDelayedSubVizInfo(&out, nullptr);
  if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
    return out;
  }

  gpg::RRef_SDelayedSubVizInfo(&out, &(*storage)[static_cast<std::size_t>(ind)]);
  return out;
}

size_t gpg::RVectorType<moho::SDelayedSubVizInfo>::GetCount(
  void* const obj
) const
{
  if (!obj) {
    return 0u;
  }

  return (*static_cast<const DelayedSubVizVector*>(obj)).size();
}

void gpg::RVectorType<moho::SDelayedSubVizInfo>::SetCount(
  void* const obj,
  const int count
) const
{
  auto* const storage = static_cast<DelayedSubVizVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(count >= 0);
  if (!storage || count < 0) {
    return;
  }

  const moho::SDelayedSubVizInfo zeroFill{};
  storage->resize(static_cast<std::size_t>(count), zeroFill);
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  preregister_SDelayedSubVizInfoTypeInfo_b03a7d,
  moho::preregister_SDelayedSubVizInfoTypeInfo
)
GPG_PREREGISTER_INIT(
  register_SDelayedSubVizInfoVectorType_b03a7d,
  moho::register_SDelayedSubVizInfoVectorType
)

GPG_PREREGISTER_INIT(
  ConstructAndRegisterDelayedSubVizVectorType_b03a7d,
  ConstructAndRegisterDelayedSubVizVectorType
)
