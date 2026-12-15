// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/core/UnitFastVectorReflection.h"

#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/FastVector.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "moho/entity/Entity.h"
#include "moho/sim/ReconBlip.h"
#include "moho/unit/core/Unit.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using WeakPtrEntityFastVectorType = gpg::RFastVectorType<moho::WeakPtr<moho::Entity>>;
  using ReconBlipPtrFastVectorType = gpg::RFastVectorType<moho::ReconBlip*>;

  [[nodiscard]] WeakPtrEntityFastVectorType* AcquireWeakPtrEntityFastVectorType()
  {
    static WeakPtrEntityFastVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard]] ReconBlipPtrFastVectorType* AcquireReconBlipPtrFastVectorType()
  {
    static ReconBlipPtrFastVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RType* CachedReconBlipType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = moho::ReconBlip::sType;
      if (!cached) {
        cached = gpg::LookupRType(typeid(moho::ReconBlip));
        moho::ReconBlip::sType = cached;
      }
    }
    return cached;
  }

  [[nodiscard]] gpg::RType* CachedReconBlipPointerType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::ReconBlip*));
    }
    return cached;
  }

  [[nodiscard]] gpg::RRef MakeWeakPtrEntityRef(
    moho::WeakPtr<moho::Entity>* value
  )
  {
    gpg::RRef out{};
    out.mObj = value;
    out.mType = gpg::RTypeOf<moho::WeakPtr<moho::Entity>>();
    return out;
  }

  [[nodiscard]] gpg::RRef MakeReconBlipObjectRef(
    moho::ReconBlip* blip
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = CachedReconBlipType();
    if (!blip) {
      return out;
    }

    gpg::RType* dynamicType = CachedReconBlipType();
    try {
      dynamicType = gpg::LookupRType(typeid(*blip));
    } catch (...) {
      dynamicType = CachedReconBlipType();
    }

    std::int32_t baseOffset = 0;
    const bool isDerived = dynamicType != nullptr && CachedReconBlipType() != nullptr &&
      dynamicType->IsDerivedFrom(CachedReconBlipType(), &baseOffset);

    out.mObj = isDerived ? gpg::CompleteObject(blip, baseOffset) : static_cast<void*>(blip);
    out.mType = dynamicType ? dynamicType : CachedReconBlipType();
    return out;
  }

  [[nodiscard]] gpg::RRef MakeReconBlipPointerSlotRef(
    moho::ReconBlip** slot
  )
  {
    if (gpg::RType* const pointerType = CachedReconBlipPointerType(); pointerType != nullptr) {
      gpg::RRef out{};
      out.mObj = slot;
      out.mType = pointerType;
      return out;
    }

    return MakeReconBlipObjectRef(slot ? *slot : nullptr);
  }

  [[nodiscard]] moho::ReconBlip* ReadPointerReconBlip(
    gpg::ReadArchive* archive,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;

    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, CachedReconBlipType());
    if (upcast.mObj) {
      return static_cast<moho::ReconBlip*>(upcast.mObj);
    }

    const char* const expected = CachedReconBlipType() ? CachedReconBlipType()->GetName() : "ReconBlip";
    const char* const actual = source.GetTypeName();
    const fa::string message = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "ReconBlip",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(message.c_str());
  }

  /**
   * Deserializes `fastvector<WeakPtr<Entity>>` count/lane payloads.
   */
  void LoadFastVectorWeakPtrEntity(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef* const ownerRef
  )
  {
    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::WeakPtr<moho::Entity>>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);
    vec.resize(count, moho::WeakPtr<moho::Entity>{});
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(gpg::RTypeOf<moho::WeakPtr<moho::Entity>>(), &vec[i], *ownerRef);
    }
  }

  /**
   * Serializes `fastvector<WeakPtr<Entity>>` count/lane payloads.
   */
  void SaveFastVectorWeakPtrEntity(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef* const ownerRef
  )
  {
    const auto& vec = *static_cast<const gpg::fastvector<moho::WeakPtr<moho::Entity>>*>(objectPtr);

    const unsigned int count = static_cast<unsigned int>(vec.size());
    archive->WriteUInt(count);
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(gpg::RTypeOf<moho::WeakPtr<moho::Entity>>(), &vec[i], *ownerRef);
    }
  }

  /**
   * Deserializes `fastvector<ReconBlip*>` count and tracked-pointer lanes.
   */
  void LoadFastVectorReconBlipPointer(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::ReconBlip*>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);

    moho::ReconBlip* fill = nullptr;
    vec.resize(count, fill);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      vec[i] = ReadPointerReconBlip(archive, owner);
    }
  }

  /**
   * Serializes `fastvector<ReconBlip*>` count and tracked-pointer lanes.
   */
  void SaveFastVectorReconBlipPointer(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    const auto& vec = *static_cast<const gpg::fastvector<moho::ReconBlip*>*>(objectPtr);

    const unsigned int count = static_cast<unsigned int>(vec.size());
    archive->WriteUInt(count);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      const gpg::RRef objectRef = MakeReconBlipObjectRef(vec[i]);
      gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, owner);
    }
  }

  struct UnitFastVectorReflectionBootstrap
  {
    UnitFastVectorReflectionBootstrap()
    {
      (void)moho::register_FastVectorWeakPtrEntityType();
      (void)moho::register_FastVectorReconBlipPtrType();
    }
  };

  UnitFastVectorReflectionBootstrap gUnitFastVectorReflectionBootstrap;
} // namespace

namespace gpg
{
  RFastVectorType<moho::WeakPtr<moho::Entity>>::~RFastVectorType() = default;

  const char* RFastVectorType<moho::WeakPtr<moho::Entity>>::GetName() const
  {
    static const fa::string sName =
      gpg::STR_Printf("fastvector<%s>", gpg::RTypeOf<moho::WeakPtr<moho::Entity>>()->GetName());
    return sName.c_str();
  }

  fa::string RFastVectorType<moho::WeakPtr<moho::Entity>>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* RFastVectorType<moho::WeakPtr<moho::Entity>>::IsIndexed() const
  {
    return this;
  }

  void RFastVectorType<moho::WeakPtr<moho::Entity>>::Init()
  {
    SCFA_LAYOUT_ASSERT(
      sizeof(gpg::core::FastVectorInline<moho::WeakPtr<moho::Entity>>) == 0x10,
      "gpg::core::FastVectorInline<moho::WeakPtr<moho::Entity>> is 0x10 bytes on x86"
    );
    size_ = sizeof(gpg::core::FastVectorInline<moho::WeakPtr<moho::Entity>>);
    version_ = 1;
    serLoadFunc_ = &LoadFastVectorWeakPtrEntity;
    serSaveFunc_ = &SaveFastVectorWeakPtrEntity;
  }

  gpg::RRef RFastVectorType<moho::WeakPtr<moho::Entity>>::SubscriptIndex(
    void* obj,
    const int ind
  ) const
  {
    if (!obj) {
      return MakeWeakPtrEntityRef(nullptr);
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::WeakPtr<moho::Entity>>*>(obj);
    GPG_ASSERT(ind >= 0);
    GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));
    if (ind < 0 || static_cast<std::size_t>(ind) >= GetCount(obj) || vec.Data() == nullptr) {
      return MakeWeakPtrEntityRef(nullptr);
    }

    return MakeWeakPtrEntityRef(vec.Data() + ind);
  }

  size_t RFastVectorType<moho::WeakPtr<moho::Entity>>::GetCount(
    void* obj
  ) const
  {
    if (!obj) {
      return 0u;
    }

    const auto& vec = *static_cast<const gpg::fastvector<moho::WeakPtr<moho::Entity>>*>(obj);
    return vec.size();
  }

  void RFastVectorType<moho::WeakPtr<moho::Entity>>::SetCount(
    void* const obj,
    const int count
  ) const
  {
    static_cast<gpg::core::FastVectorInline<moho::WeakPtr<moho::Entity>>*>(obj)->resize(
      static_cast<std::size_t>(count), moho::WeakPtr<moho::Entity>{}
    );
  }

  RFastVectorType<moho::ReconBlip*>::~RFastVectorType() = default;

  const char* RFastVectorType<moho::ReconBlip*>::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("fastvector<%s>", moho::ReconBlip::GetPointerType()->GetName());
    return sName.c_str();
  }

  fa::string RFastVectorType<moho::ReconBlip*>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* RFastVectorType<moho::ReconBlip*>::IsIndexed() const
  {
    return this;
  }

  void RFastVectorType<moho::ReconBlip*>::Init()
  {
    SCFA_LAYOUT_ASSERT(
      sizeof(gpg::core::FastVectorInline<moho::ReconBlip*>) == 0x10,
      "gpg::core::FastVectorInline<moho::ReconBlip*> is 0x10 bytes on x86"
    );
    size_ = sizeof(gpg::core::FastVectorInline<moho::ReconBlip*>);
    version_ = 1;
    serLoadFunc_ = &LoadFastVectorReconBlipPointer;
    serSaveFunc_ = &SaveFastVectorReconBlipPointer;
  }

  gpg::RRef RFastVectorType<moho::ReconBlip*>::SubscriptIndex(
    void* obj,
    const int ind
  ) const
  {
    if (!obj) {
      return MakeReconBlipPointerSlotRef(nullptr);
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::ReconBlip*>*>(obj);
    GPG_ASSERT(ind >= 0);
    GPG_ASSERT(static_cast<std::size_t>(ind) < GetCount(obj));
    if (vec.Data() == nullptr || ind < 0 || static_cast<std::size_t>(ind) >= GetCount(obj)) {
      return MakeReconBlipPointerSlotRef(nullptr);
    }

    return MakeReconBlipPointerSlotRef(vec.Data() + ind);
  }

  size_t RFastVectorType<moho::ReconBlip*>::GetCount(
    void* obj
  ) const
  {
    if (!obj) {
      return 0u;
    }

    const auto& vec = *static_cast<const gpg::fastvector<moho::ReconBlip*>*>(obj);
    return vec.size();
  }

  void RFastVectorType<moho::ReconBlip*>::SetCount(
    void* obj,
    const int count
  ) const
  {
    GPG_ASSERT(obj != nullptr);
    GPG_ASSERT(count >= 0);
    if (!obj || count < 0) {
      return;
    }

    auto& vec = *static_cast<gpg::core::FastVectorInline<moho::ReconBlip*>*>(obj);
    moho::ReconBlip* fill = nullptr;
    vec.resize(static_cast<std::size_t>(count), fill);
  }
} // namespace gpg

namespace moho
{
  /**
   * Constructs/preregisters RTTI for `fastvector<WeakPtr<Entity>>`.
   */
  gpg::RType* register_FastVectorWeakPtrEntityType_00()
  {
    WeakPtrEntityFastVectorType* const type = AcquireWeakPtrEntityFastVectorType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<WeakPtr<Entity>>), type);
    return type;
  }

  /**
   * Registers `fastvector<WeakPtr<Entity>>` reflection.
   */
  void register_FastVectorWeakPtrEntityType()
  {
    (void)register_FastVectorWeakPtrEntityType_00();
  }

  /**
   * Constructs/preregisters RTTI for `fastvector<ReconBlip*>`.
   */
  gpg::RType* register_FastVectorReconBlipPtrType_00()
  {
    ReconBlipPtrFastVectorType* const type = AcquireReconBlipPtrFastVectorType();
    gpg::PreRegisterRType(typeid(gpg::fastvector<ReconBlip*>), type);
    return type;
  }

  /**
   * Registers `fastvector<ReconBlip*>` reflection.
   */
  void register_FastVectorReconBlipPtrType()
  {
    (void)register_FastVectorReconBlipPtrType_00();
  }
} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_FastVectorWeakPtrEntityType_00_2ebb12,
  moho::register_FastVectorWeakPtrEntityType_00
)
GPG_PREREGISTER_INIT(
  register_FastVectorReconBlipPtrType_00_2ebb12,
  moho::register_FastVectorReconBlipPtrType_00
)
