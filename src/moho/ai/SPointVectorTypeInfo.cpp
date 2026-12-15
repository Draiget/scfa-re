// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/SPointVector.h"

#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

namespace
{
  using SPointVectorVector = fa::vector<moho::SPointVector>;
  using SPointVectorVectorType = gpg::RVectorType<moho::SPointVector>;

  [[nodiscard]] SPointVectorTypeInfo& AcquireSPointVectorTypeInfo()
  {
    static SPointVectorTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] SPointVectorVectorType& AcquireSPointVectorVectorType()
  {
    static SPointVectorVectorType sInstance;
    return sInstance;
  }

  template <typename TSerializer>
  [[nodiscard]] gpg::SerHelperBase* SerializerSelfNode(
    TSerializer& serializer
  ) noexcept
  {
    return static_cast<gpg::SerHelperBase*>(&serializer.mHelperNext);
  }

  template <typename TSerializer>
  void InitializeSerializerNode(
    TSerializer& serializer
  ) noexcept
  {
    gpg::SerHelperBase* const self = SerializerSelfNode(serializer);
    serializer.mHelperNext = self;
    serializer.mHelperPrev = self;
  }

  template <typename TSerializer>
  [[nodiscard]] gpg::SerHelperBase* UnlinkSerializerNode(
    TSerializer& serializer
  ) noexcept
  {
    if (serializer.mHelperNext != nullptr && serializer.mHelperPrev != nullptr) {
      serializer.mHelperNext->mPrev = serializer.mHelperPrev;
      serializer.mHelperPrev->mNext = serializer.mHelperNext;
    }

    gpg::SerHelperBase* const self = SerializerSelfNode(serializer);
    serializer.mHelperPrev = self;
    serializer.mHelperNext = self;
    return self;
  }

  [[nodiscard]] moho::SPointVector ZeroSPointVector() noexcept
  {
    const moho::math::Vector3f zero = moho::math::Vector3f::Zero();
    return moho::SPointVector{zero, zero};
  }
} // namespace

gpg::RType* moho::SPointVector::sType = nullptr;

/**
 * Preregisters the `SPointVector` RTTI descriptor during startup.
 */
SPointVectorTypeInfo::SPointVectorTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(SPointVector), this);
}

/**
 * Releases the `SPointVector` reflection descriptor lanes.
 */
SPointVectorTypeInfo::~SPointVectorTypeInfo() = default;

/**
 * Returns the reflected type label for `SPointVector`.
 */
const char* SPointVectorTypeInfo::GetName() const
{
  return "SPointVector";
}

/**
 * Sets reflected width and finalizes the `SPointVector` type metadata.
 */
void SPointVectorTypeInfo::Init()
{
  size_ = sizeof(SPointVector);
  gpg::RType::Init();
  Finish();
}

/**
 * Reads both `Vector3<float>` lanes for `SPointVector` from the archive.
 */
void SPointVector::MemberDeserialize(
  gpg::ReadArchive* const archive
)
{
  const gpg::RRef ownerRef{};

  gpg::RType* const vectorType = gpg::RTypeOf<moho::math::Vector3<float>>();
  GPG_ASSERT(vectorType != nullptr);
  archive->Read(vectorType, &point, ownerRef);

  archive->Read(vectorType, &vector, ownerRef);
}

/**
 * Writes both `Vector3<float>` lanes for `SPointVector` into the archive.
 */
void SPointVector::MemberSerialize(
  gpg::WriteArchive* const archive
) const
{
  const gpg::RRef ownerRef{};

  gpg::RType* const vectorType = gpg::RTypeOf<moho::math::Vector3<float>>();
  GPG_ASSERT(vectorType != nullptr);
  archive->Write(vectorType, &point, ownerRef);

  archive->Write(vectorType, &vector, ownerRef);
}

/**
 * Builds the reflected type label `vector<SPointVector>` once and returns it.
 */
const char* gpg::RVectorType<moho::SPointVector>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("vector<%s>", gpg::RTypeOf<SPointVector>()->GetName());
  return sName.c_str();
}

/**
 * Returns one base lexical string plus `size=<count>` for reflected
 * `vector<SPointVector>` payloads.
 */
fa::string gpg::RVectorType<moho::SPointVector>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

/**
 * Exposes the `RIndexed` subobject for `vector<SPointVector>`.
 */
const gpg::RIndexed* gpg::RVectorType<moho::SPointVector>::IsIndexed() const
{
  return this;
}

/**
 * Initializes reflected size/version lanes and vector serializer callbacks.
 */
void gpg::RVectorType<moho::SPointVector>::Init()
{
  size_ = sizeof(SPointVectorVector);
  version_ = 1;
  serLoadFunc_ = &gpg::RVectorType<moho::SPointVector>::SerLoad;
  serSaveFunc_ = &gpg::RVectorType<moho::SPointVector>::SerSave;
}

/**
 * Loads one `vector<SPointVector>` payload from archive and replaces
 * destination storage in one assignment.
 */
void gpg::RVectorType<moho::SPointVector>::SerLoad(
  gpg::ReadArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const
)
{
  auto* const storage = static_cast<SPointVectorVector*>(objectPtr);
  GPG_ASSERT(archive != nullptr);
  GPG_ASSERT(storage != nullptr);
  if (!archive || !storage) {
    return;
  }

  unsigned int count = 0;
  archive->ReadUInt(&count);

  SPointVectorVector loaded{};
  loaded.reserve(static_cast<std::size_t>(count));

  gpg::RType* const elementType = gpg::RTypeOf<SPointVector>();
  const gpg::RRef ownerRef{};
  for (unsigned int i = 0; i < count; ++i) {
    moho::SPointVector value = ZeroSPointVector();
    if (elementType) {
      archive->Read(elementType, &value, ownerRef);
    } else {
      value.MemberDeserialize(archive);
    }
    loaded.push_back(value);
  }

  *storage = loaded;
}

/**
 * Saves one `vector<SPointVector>` payload to archive element-by-element.
 */
void gpg::RVectorType<moho::SPointVector>::SerSave(
  gpg::WriteArchive* const archive,
  void* const objectPtr,
  const int,
  gpg::RRef* const ownerRef
)
{
  const auto* const storage = static_cast<const SPointVectorVector*>(objectPtr);
  GPG_ASSERT(archive != nullptr);
  GPG_ASSERT(storage != nullptr);
  if (!archive || !storage) {
    return;
  }

  const unsigned int count = static_cast<unsigned int>(storage->size());
  archive->WriteUInt(count);
  if (count == 0u) {
    return;
  }

  gpg::RType* const elementType = gpg::RTypeOf<SPointVector>();
  const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
  for (unsigned int i = 0; i < count; ++i) {
    const moho::SPointVector& value = (*storage)[static_cast<std::size_t>(i)];
    if (elementType) {
      archive->Write(elementType, &value, owner);
    } else {
      value.MemberSerialize(archive);
    }
  }
}

/**
 * Builds one reflected element reference at index `ind`.
 */
gpg::RRef gpg::RVectorType<moho::SPointVector>::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::SPointVector>(nullptr);

  auto* const storage = static_cast<SPointVectorVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(ind >= 0);
  GPG_ASSERT(storage != nullptr && static_cast<std::size_t>(ind) < storage->size());
  if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
    return out;
  }

  out = gpg::MakeRRef<moho::SPointVector>(&(*storage)[static_cast<std::size_t>(ind)]);
  return out;
}

/**
 * Returns element count for one reflected `vector<SPointVector>` payload.
 */
size_t gpg::RVectorType<moho::SPointVector>::GetCount(
  void* const obj
) const
{
  const auto* const storage = static_cast<const SPointVectorVector*>(obj);
  return storage ? storage->size() : 0u;
}

/**
 * Resizes one reflected `vector<SPointVector>` payload using zero
 * `SPointVector` fill on growth lanes.
 */
void gpg::RVectorType<moho::SPointVector>::SetCount(
  void* const obj,
  const int count
) const
{
  auto* const storage = static_cast<SPointVectorVector*>(obj);
  GPG_ASSERT(storage != nullptr);
  GPG_ASSERT(count >= 0);
  if (!storage || count < 0) {
    return;
  }

  storage->resize(static_cast<std::size_t>(count), ZeroSPointVector());
}

/**
 * Constructs the startup-owned `SPointVectorTypeInfo` descriptor.
 */
void moho::register_SPointVectorTypeInfo()
{
  (void)AcquireSPointVectorTypeInfo();
}

/**
 * Constructs/preregisters RTTI for `fa::vector<moho::SPointVector>`.
 */
gpg::RType* moho::register_SPointVectorVectorType()
{
  auto* const type = &AcquireSPointVectorVectorType();
  gpg::PreRegisterRType(typeid(fa::vector<moho::SPointVector>), type);
  return type;
}

/**
 * Registers `vector<SPointVector>` reflection.
 */
void moho::register_SPointVectorVectorTypeStartup()
{
  (void)register_SPointVectorVectorType();
}

namespace
{
  // `SPointVectorSerializer` is now a genuine namespace-scope global
  // (declared above), so its constructor already runs unconditionally at
  // static-init time; this bootstrap no longer needs to force it.
  struct SPointVectorTypeInfoBootstrap
  {
    SPointVectorTypeInfoBootstrap()
    {
      (void)moho::register_SPointVectorTypeInfo();
    }
  };

  struct SPointVectorVectorTypeBootstrap
  {
    SPointVectorVectorTypeBootstrap()
    {
      moho::register_SPointVectorVectorTypeStartup();
    }
  };

  [[maybe_unused]] SPointVectorTypeInfoBootstrap gSPointVectorTypeInfoBootstrap;
  [[maybe_unused]] SPointVectorVectorTypeBootstrap gSPointVectorVectorTypeBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SPointVectorTypeInfo_169786,
  moho::register_SPointVectorTypeInfo
)

GPG_PREREGISTER_INIT(
  register_SPointVectorVectorType_169786,
  moho::register_SPointVectorVectorType
)

namespace moho
{
  struct SPointVectorSerializer : gpg::SerSaveLoadHelper<SPointVector>
  {};
} // namespace moho

namespace
{
  moho::SPointVectorSerializer gSPointVectorSerializer;
} // namespace
