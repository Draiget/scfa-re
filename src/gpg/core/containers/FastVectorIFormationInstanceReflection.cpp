// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/containers/FastVectorIFormationInstanceReflection.h"

#include <cstddef>
#include <cstdint>
#include <typeinfo>

#include "gpg/core/containers/String.h"
#include "gpg/core/utils/Global.h"
#include "moho/ai/IFormationInstanceCountedPtrReflection.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  /**
   * Reads the serialized lane count for one reflected `fastvector<moho::IFormationInstance*>`, resizes storage with a
   * null-pointer fill.
   */
  void LoadFastVectorIFormationInstance(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(objectPtr != 0);
    if (!archive || objectPtr == 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::IFormationInstance*>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);

    vec.resize(count);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->ReadPointer(&vec[i], &owner);
    }
  }

  /**
   * Writes one reflected `fastvector<moho::IFormationInstance*>` payload as an archive count followed by per-lane
   * `unowned` tracked-pointer writes built from `gpg::RRef_IFormationInstance`.
   */
  void SaveFastVectorIFormationInstance(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef*
  )
  {
    GPG_ASSERT(archive != nullptr);
    GPG_ASSERT(objectPtr != 0);
    if (!archive || objectPtr == 0) {
      return;
    }

    const auto& vec = *static_cast<const gpg::fastvector<moho::IFormationInstance*>*>(objectPtr);

    const unsigned int count = static_cast<unsigned int>(vec.size());
    archive->WriteUInt(count);

    for (unsigned int i = 0; i < count; ++i) {
      gpg::RRef ref{};
      gpg::RRef_IFormationInstance(&ref, vec[i]);
      gpg::WriteRawPointer(archive, ref, gpg::TrackedPointerState::Unowned, gpg::RRef{});
    }
  }

  [[nodiscard]] gpg::RFastVectorType<moho::IFormationInstance*>* AcquireFastVectorIFormationInstancePtrType()
  {
    static gpg::RFastVectorType<moho::IFormationInstance*> sInstance;
    return &sInstance;
  }

  struct FastVectorIFormationInstanceReflectionBootstrap
  {
    FastVectorIFormationInstanceReflectionBootstrap()
    {
      gpg::register_RFastVectorType_IFormationInstance();
    }
  };

  [[maybe_unused]] FastVectorIFormationInstanceReflectionBootstrap gFastVectorIFormationInstanceReflectionBootstrap;
} // namespace

/**
 * Constructs the `fastvector<moho::IFormationInstance*>` reflection descriptor.
 */
void gpg::register_RFastVectorType_IFormationInstance()
{
  (void)AcquireFastVectorIFormationInstancePtrType();
}

gpg::RFastVectorType<moho::IFormationInstance*>::RFastVectorType()
  : gpg::RType()
  , gpg::RIndexed()
{
  gpg::PreRegisterRType(typeid(gpg::fastvector<moho::IFormationInstance*>), this);
}

/**
 * Standard MSVC scalar-deleting-destructor glue: frees `fields_`/`bases_` heap storage, resets the vtable lane to
 * `RObject`, and conditionally frees `this`.
 */
gpg::RFastVectorType<moho::IFormationInstance*>::~RFastVectorType() = default;

/**
 * Builds `fastvector<IFormationInstance*>` once from the pointer-element
 * type's own reflected name and returns it.
 */
const char* gpg::RFastVectorType<moho::IFormationInstance*>::GetName() const
{
  static const fa::string sName =
    gpg::STR_Printf("fastvector<%s>", moho::IFormationInstance::GetPointerType()->GetName());
  return sName.c_str();
}

fa::string gpg::RFastVectorType<moho::IFormationInstance*>::GetLexical(
  const gpg::RRef& ref
) const
{
  const fa::string base = gpg::RType::GetLexical(ref);
  return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
}

const gpg::RIndexed* gpg::RFastVectorType<moho::IFormationInstance*>::IsIndexed() const
{
  return this;
}

void gpg::RFastVectorType<moho::IFormationInstance*>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(gpg::core::FastVectorInline<moho::IFormationInstance*>) == 0x10,
    "gpg::core::FastVectorInline<moho::IFormationInstance*> is 0x10 bytes on x86"
  );
  size_ = sizeof(gpg::core::FastVectorInline<moho::IFormationInstance*>);
  version_ = 1;
  serLoadFunc_ = &LoadFastVectorIFormationInstance;
  serSaveFunc_ = &SaveFastVectorIFormationInstance;
}

/**
 * Builds one reflected element reference for
 * `fastvector<moho::IFormationInstance*>[ind]`.
 */
gpg::RRef gpg::RFastVectorType<moho::IFormationInstance*>::SubscriptIndex(
  void* obj,
  const int ind
) const
{
  auto& vec = *static_cast<gpg::core::FastVectorInline<moho::IFormationInstance*>*>(obj);
  gpg::RRef out{};
  out = gpg::MakeRRef<moho::IFormationInstance*>(&vec[static_cast<std::size_t>(ind)]);
  return out;
}

size_t gpg::RFastVectorType<moho::IFormationInstance*>::GetCount(
  void* obj
) const
{
  const auto& vec = *static_cast<const gpg::fastvector<moho::IFormationInstance*>*>(obj);
  return vec.size();
}

/**
 * Resizes storage to `count` elements, null-filling any grown slots. Forwards
 * directly to `fastvector::Resize`.
 */
void gpg::RFastVectorType<moho::IFormationInstance*>::SetCount(
  void* obj,
  const int count
) const
{
  auto& vec = *static_cast<gpg::core::FastVectorInline<moho::IFormationInstance*>*>(obj);
  vec.resize(static_cast<std::size_t>(count));
}

// Phase-1 pre-registration: run this descriptor registration ahead of every
// consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_RFastVectorType_IFormationInstance_59ded0,
  gpg::register_RFastVectorType_IFormationInstance
)
