// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/ai/CAiReconDBImplTypeInfo.h"
#include "gpg/core/reflection/Reflection.h"

#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "moho/ai/CAiReconDBImpl.h"
#include "moho/ai/IAiReconDB.h"
#include "moho/ai/IAiReconDBTypeInfo.h"
#include "moho/sim/ReconBlip.h"
#include "gpg/core/reflection/StaticInitPhase.h"

using namespace moho;

namespace
{
  void DeserializeReconBlipPointerVector(gpg::ReadArchive* archive, void* objectPtr, int, gpg::RRef* ownerRef);

  void SerializeReconBlipPointerVector(gpg::WriteArchive* archive, void* objectPtr, int, gpg::RRef* ownerRef);

  void DeserializeReconBlipMapStorage(gpg::ReadArchive* archive, void* objectPtr, int, gpg::RRef* ownerRef);

  void SerializeReconBlipMapStorage(gpg::WriteArchive* archive, void* objectPtr, int, gpg::RRef* ownerRef);

  class ReconBlipPointerVectorType final : public gpg::RType, public gpg::RIndexed
  {
  public:
    ~ReconBlipPointerVectorType() override = default;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    [[nodiscard]] const gpg::RIndexed* IsIndexed() const override;

    void Init() override;

    gpg::RRef SubscriptIndex(void* obj, int ind) const override;

    size_t GetCount(void* obj) const override;

    void SetCount(void* obj, int count) const override;
  };
  SCFA_LAYOUT_ASSERT(sizeof(ReconBlipPointerVectorType) == 0x68, "ReconBlipPointerVectorType size must be 0x68");

  class ReconBlipMapType final : public gpg::RType
  {
  public:
    ~ReconBlipMapType() override = default;

    [[nodiscard]] const char* GetName() const override;

    [[nodiscard]] fa::string GetLexical(const gpg::RRef& ref) const override;

    void Init() override;
  };
  SCFA_LAYOUT_ASSERT(sizeof(ReconBlipMapType) == 0x64, "ReconBlipMapType size must be 0x64");

  gpg::RType* gReconBlipType = nullptr;
  gpg::RType* gReconBlipPtrType = nullptr;
  gpg::RType* gSReconKeyType = nullptr;

  [[nodiscard]] CAiReconDBImplTypeInfo* AcquireCAiReconDBImplTypeInfo()
  {
    static CAiReconDBImplTypeInfo sInstance;
    return &sInstance;
  }

  [[nodiscard]] ReconBlipPointerVectorType* AcquireReconBlipPtrVectorType()
  {
    static ReconBlipPointerVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard]] ReconBlipMapType* AcquireReconBlipMapType()
  {
    static ReconBlipMapType sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RType* CachedReconBlipType()
  {
    if (!gReconBlipType) {
      gReconBlipType = ReconBlip::sType ? ReconBlip::sType : gpg::LookupRType(typeid(ReconBlip));
      ReconBlip::sType = gReconBlipType;
    }
    return gReconBlipType;
  }

  [[nodiscard]] gpg::RType* CachedReconBlipPointerType()
  {
    if (!gReconBlipPtrType) {
      gReconBlipPtrType = gpg::LookupRType(typeid(ReconBlip*));
    }
    return gReconBlipPtrType;
  }

  [[nodiscard]] gpg::RType* CachedSReconKeyType()
  {
    if (!gSReconKeyType) {
      gSReconKeyType = SReconKey::sType ? SReconKey::sType : gpg::LookupRType(typeid(SReconKey));
      SReconKey::sType = gSReconKeyType;
    }
    return gSReconKeyType;
  }

  [[nodiscard]] gpg::RRef MakeReconBlipObjectRef(
    ReconBlip* object
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = CachedReconBlipType();
    if (!object) {
      return out;
    }

    gpg::RType* dynamicType = out.mType;
    try {
      dynamicType = gpg::LookupRType(typeid(*object));
    } catch (...) {
      dynamicType = out.mType;
    }

    std::int32_t baseOffset = 0;
    const bool derived =
      dynamicType != nullptr && out.mType != nullptr && dynamicType->IsDerivedFrom(out.mType, &baseOffset);
    out.mObj = derived ? gpg::CompleteObject(object, baseOffset) : static_cast<void*>(object);
    out.mType = dynamicType ? dynamicType : out.mType;
    return out;
  }

  [[nodiscard]] gpg::RRef MakeReconBlipPointerSlotRef(
    ReconBlip** slot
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

  [[nodiscard]] ReconBlip* DecodeTrackedReconBlipPointer(
    const gpg::TrackedPointerInfo& tracked
  )
  {
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RType* const expected = CachedReconBlipType();
    if (!expected) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;
    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, expected);
    return static_cast<ReconBlip*>(upcast.mObj);
  }

  class DeleteWithFlagSlot0
  {
  public:
    virtual void* DeleteWithFlag(int deleteFlag) = 0;

  protected:
    ~DeleteWithFlagSlot0() = default;
  };

  /**
   * Invokes slot-0 delete-with-flag semantics with flag `1` when the runtime
   * object pointer is non-null.
   */
  void DeleteAiReconDbObject(
    void* const object
  )
  {
    auto* const runtime = static_cast<DeleteWithFlagSlot0*>(object);
    if (!runtime) {
      return;
    }

    (void)runtime->DeleteWithFlag(1);
  }

  /**
   * Invokes slot-0 delete-with-flag semantics with flag `0` (non-deleting
   * destructor path).
   */
  void DestroyAiReconDbObject(
    void* const object
  )
  {
    (void)static_cast<DeleteWithFlagSlot0*>(object)->DeleteWithFlag(0);
  }

  /**
   * Allocates one `CAiReconDBImpl`, runs constructor defaults, and returns the
   * typed reflection reference payload used by `CAiReconDBImplTypeInfo::Init`.
   */
  [[nodiscard]] gpg::RRef CreateAiReconDbRefOwned()
  {
    return gpg::MakeTypedRef(new CAiReconDBImpl(nullptr, false), gpg::RTypeOf<CAiReconDBImpl>());
  }

  /**
   * Runs one in-place `CAiReconDBImpl` default construction lane and wraps the
   * resulting storage pointer as one reflected `RRef_CAiReconDBImpl` payload.
   */
  [[nodiscard]] gpg::RRef ConstructAiReconDbRefInPlace(
    void* objectStorage
  )
  {
    auto* const recon = static_cast<CAiReconDBImpl*>(objectStorage);
    CAiReconDBImpl* constructed = nullptr;
    if (recon != nullptr) {
      constructed = new (recon) CAiReconDBImpl();
    }

    gpg::RRef out{};
    out = gpg::MakeRRef<moho::CAiReconDBImpl>(constructed);
    return out;
  }

  /**
   * Lazily resolves `IAiReconDB::sType`, builds a zero-offset `gpg::RField`,
   * and registers `IAiReconDB` as a base of `typeInfo`.
   */
  void AddIAiReconDBBase(
    gpg::RType* typeInfo
  )
  {
    gpg::AddReflectedBase<IAiReconDB>(typeInfo);
  }

  const char* ReconBlipPointerVectorType::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("vector<%s>", ReconBlip::GetPointerType()->GetName());
    return sName.c_str();
  }

  fa::string ReconBlipPointerVectorType::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* ReconBlipPointerVectorType::IsIndexed() const
  {
    return this;
  }

  void ReconBlipPointerVectorType::Init()
  {
    size_ = sizeof(fa::vector<ReconBlip*>);
    version_ = 1;
    serLoadFunc_ = &DeserializeReconBlipPointerVector;
    serSaveFunc_ = &SerializeReconBlipPointerVector;
  }

  gpg::RRef ReconBlipPointerVectorType::SubscriptIndex(
    void* const obj,
    const int ind
  ) const
  {
    auto* const storage = static_cast<fa::vector<ReconBlip*>*>(obj);
    if (!storage || ind < 0 || static_cast<size_t>(ind) >= storage->size()) {
      return MakeReconBlipPointerSlotRef(nullptr);
    }

    return MakeReconBlipPointerSlotRef(storage->data() + ind);
  }

  size_t ReconBlipPointerVectorType::GetCount(
    void* const obj
  ) const
  {
    const auto* const storage = static_cast<const fa::vector<ReconBlip*>*>(obj);
    return storage ? storage->size() : 0u;
  }

  void ReconBlipPointerVectorType::SetCount(
    void* const obj,
    const int count
  ) const
  {
    auto* const storage = static_cast<fa::vector<ReconBlip*>*>(obj);
    GPG_ASSERT(storage != nullptr);
    GPG_ASSERT(count >= 0);
    if (!storage || count < 0) {
      return;
    }

    storage->resize(static_cast<size_t>(count), nullptr);
  }

  const char* ReconBlipMapType::GetName() const
  {
    static const fa::string sName =
      gpg::STR_Printf("multimap<%s,%s>", CachedSReconKeyType()->GetName(), ReconBlip::GetPointerType()->GetName());
    return sName.c_str();
  }

  fa::string ReconBlipMapType::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    const auto* const storage = static_cast<const ReconBlipMap*>(ref.mObj);
    const std::uint32_t count = storage ? static_cast<std::uint32_t>(storage->size()) : 0u;
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(count));
  }

  void ReconBlipMapType::Init()
  {
    size_ = sizeof(ReconBlipMap);
    version_ = 1;
    serLoadFunc_ = &DeserializeReconBlipMapStorage;
    serSaveFunc_ = &SerializeReconBlipMapStorage;
  }

  /**
   * Reads the archived element count, reserves exactly that many slots on a fresh local vector, decodes and appends
   * each tracked pointer in turn, then move-assigns the finished vector into the destination.
   */
  void DeserializeReconBlipPointerVector(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    auto* const storage = static_cast<fa::vector<ReconBlip*>*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};

    fa::vector<ReconBlip*> newBlips;
    newBlips.reserve(static_cast<size_t>(count));
    for (unsigned int i = 0; i < count; ++i) {
      const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, owner);
      newBlips.push_back(DecodeTrackedReconBlipPointer(tracked));
    }

    *storage = std::move(newBlips);
  }

  void SerializeReconBlipPointerVector(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    const auto* const storage = static_cast<const fa::vector<ReconBlip*>*>(objectPtr);

    const unsigned int count = static_cast<unsigned int>(storage->size());
    archive->WriteUInt(count);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      const gpg::RRef objectRef = MakeReconBlipObjectRef((*storage)[i]);
      gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, owner);
    }
  }

  void DeserializeReconBlipMapStorage(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    auto* const storage = static_cast<ReconBlipMap*>(objectPtr);

    unsigned int count = 0;
    archive->ReadUInt(&count);
    storage->clear();

    gpg::RType* const keyType = CachedSReconKeyType();
    GPG_ASSERT(keyType != nullptr);
    if (!keyType) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      SReconKey key{};
      archive->Read(keyType, &key, owner);

      const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, owner);
      (void)storage->insert({key, DecodeTrackedReconBlipPointer(tracked)});

      key.sourceEntity.UnlinkFromOwnerChain();
    }
  }

  void SerializeReconBlipMapStorage(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    const int,
    gpg::RRef* const ownerRef
  )
  {
    if (!archive || objectPtr == 0) {
      return;
    }

    const auto* const storage = static_cast<const ReconBlipMap*>(objectPtr);

    const unsigned int count = storage ? static_cast<unsigned int>(storage->size()) : 0u;
    archive->WriteUInt(count);

    if (!storage || count == 0u) {
      return;
    }

    gpg::RType* const keyType = CachedSReconKeyType();
    GPG_ASSERT(keyType != nullptr);
    if (!keyType) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (const auto& entry : *storage) {
      archive->Write(keyType, &entry.first, owner);
      gpg::WriteRawPointer(archive, MakeReconBlipObjectRef(entry.second), gpg::TrackedPointerState::Unowned, owner);
    }
  }

  struct AiReconDBTypeInfoBootstrap
  {
    AiReconDBTypeInfoBootstrap()
    {
      moho::register_IAiReconDBTypeInfo();
      moho::register_CAiReconDBImplTypeInfo();
      (void)moho::register_RVectorType_ReconBlipPtr();
      (void)moho::register_RMultiMapType_SReconKey_ReconBlipPtr();
    }
  };

  [[maybe_unused]] AiReconDBTypeInfoBootstrap gAiReconDBTypeInfoBootstrap;
} // namespace

/**
 * Preregisters `CAiReconDBImpl` RTTI into the reflection lookup table.
 */
CAiReconDBImplTypeInfo::CAiReconDBImplTypeInfo()
{
  gpg::PreRegisterRType(typeid(CAiReconDBImpl), this);
}

CAiReconDBImplTypeInfo::~CAiReconDBImplTypeInfo() = default;

/**
 * Returns `"CAiReconDBImpl"` for reflection name lookup.
 */
const char* CAiReconDBImplTypeInfo::GetName() const
{
  return "CAiReconDBImpl";
}

/**
 * Registers CAiReconDBImpl reflection factory callbacks, initializes base
 * RType fields, then adds `IAiReconDB` base metadata before `Finish()`.
 */
void CAiReconDBImplTypeInfo::Init()
{
  size_ = sizeof(CAiReconDBImpl);
  BindFactoryCallbacks();
  gpg::RType::Init();
  AddIAiReconDBBase(this);
  Finish();
}

/**
 * Binds the reflection allocation/construction/destruction callback lanes for
 * `CAiReconDBImpl`.
 */
void CAiReconDBImplTypeInfo::BindFactoryCallbacks() noexcept
{
  newRefFunc_ = &CreateAiReconDbRefOwned;
  ctorRefFunc_ = &ConstructAiReconDbRefInPlace;
  deleteFunc_ = &DeleteAiReconDbObject;
  dtrFunc_ = &DestroyAiReconDbObject;
}

/**
 * Constructs the `CAiReconDBImplTypeInfo` helper.
 */
void moho::register_CAiReconDBImplTypeInfo()
{
  (void)AcquireCAiReconDBImplTypeInfo();
}

/**
 * Constructs/preregisters reflection metadata for
 * `fa::vector<ReconBlip*>`.
 */
gpg::RType* moho::preregister_RVectorType_ReconBlipPtr()
{
  auto* const type = AcquireReconBlipPtrVectorType();
  gpg::PreRegisterRType(typeid(fa::vector<ReconBlip*>), type);
  return type;
}

/**
 * Registers `vector<ReconBlip*>` reflection metadata.
 */
void moho::register_RVectorType_ReconBlipPtr()
{
  (void)preregister_RVectorType_ReconBlipPtr();
}

/**
 * Constructs/preregisters reflection metadata for recon-blip map storage.
 */
gpg::RType* moho::preregister_RMultiMapType_SReconKey_ReconBlipPtr()
{
  auto* const type = AcquireReconBlipMapType();
  gpg::PreRegisterRType(typeid(ReconBlipMap), type);
  return type;
}

/**
 * Registers recon-blip map reflection metadata.
 */
void moho::register_RMultiMapType_SReconKey_ReconBlipPtr()
{
  (void)preregister_RMultiMapType_SReconKey_ReconBlipPtr();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_CAiReconDBImplTypeInfo_049ac2,
  moho::register_CAiReconDBImplTypeInfo
)

GPG_PREREGISTER_INIT(
  preregister_RVectorType_ReconBlipPtr_049ac2,
  moho::preregister_RVectorType_ReconBlipPtr
)
GPG_PREREGISTER_INIT(
  preregister_RMultiMapType_SReconKey_ReconBlipPtr_049ac2,
  moho::preregister_RMultiMapType_SReconKey_ReconBlipPtr
)
