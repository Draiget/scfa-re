// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/unit/CUnitCommandWeakPtrReflection.h"

#include <new>
#include <stdexcept>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "legacy/containers/Vector.h"
#include "moho/unit/Broadcaster.h"
#include "moho/unit/CUnitCommand.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using WeakPtrType = moho::RWeakPtrType<moho::CUnitCommand>;
  using WeakPtrVector = fa::vector<moho::WeakPtr<moho::CUnitCommand>>;
  using WeakPtrVectorType = gpg::RVectorType<moho::WeakPtr<moho::CUnitCommand>>;

  [[nodiscard]] WeakPtrType* AcquireWeakPtrType()
  {
    static WeakPtrType sInstance;
    return &sInstance;
  }

  [[nodiscard]] WeakPtrVectorType* AcquireWeakPtrVectorType()
  {
    static WeakPtrVectorType sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RType* CachedCUnitCommandType()
  {
    gpg::RType* cached = moho::CUnitCommand::sType;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::CUnitCommand));
      moho::CUnitCommand::sType = cached;
    }
    return cached;
  }

  [[nodiscard]] gpg::RType* CachedWeakPtrCUnitCommandType()
  {
    static gpg::RType* cached = nullptr;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::WeakPtr<moho::CUnitCommand>));
      if (!cached) {
        cached = moho::register_WeakPtr_CUnitCommand_Type_00();
      }
    }
    return cached;
  }

  [[nodiscard]] gpg::RRef MakeCUnitCommandRef(
    moho::CUnitCommand* command
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = CachedCUnitCommandType();
    if (!command) {
      return out;
    }

    gpg::RType* dynamicType = CachedCUnitCommandType();
    try {
      dynamicType = gpg::LookupRType(typeid(*command));
    } catch (...) {
      dynamicType = CachedCUnitCommandType();
    }

    std::int32_t baseOffset = 0;
    const bool isDerived = dynamicType != nullptr && CachedCUnitCommandType() != nullptr &&
      dynamicType->IsDerivedFrom(CachedCUnitCommandType(), &baseOffset);

    out.mObj = isDerived ? gpg::CompleteObject(command, baseOffset) : static_cast<void*>(command);
    out.mType = dynamicType ? dynamicType : CachedCUnitCommandType();
    return out;
  }

  [[nodiscard]] gpg::RRef MakeWeakPtrCUnitCommandRef(
    moho::WeakPtr<moho::CUnitCommand>* value
  )
  {
    gpg::RRef out{};
    out.mObj = value;
    out.mType = CachedWeakPtrCUnitCommandType();
    return out;
  }

  [[nodiscard]] moho::CUnitCommand* ReadPointerCUnitCommand(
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

    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, CachedCUnitCommandType());
    if (upcast.mObj) {
      return static_cast<moho::CUnitCommand*>(upcast.mObj);
    }

    const char* const expected = CachedCUnitCommandType() ? CachedCUnitCommandType()->GetName() : "CUnitCommand";
    const char* const actual = source.GetTypeName();
    const fa::string msg = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "CUnitCommand",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(msg.c_str());
  }

  void LoadWeakPtrCUnitCommandVector(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<WeakPtrVector*>(objectPtr);
    if (!archive || !storage) {
      return;
    }

    unsigned int count = 0;
    archive->ReadUInt(&count);

    // `clear()`: each weak node's destructor unlinks it from its owner chain.
    storage->clear();

    const std::size_t targetCount = static_cast<std::size_t>(count);
    if (targetCount > 0u) {
      storage->reserve(targetCount);
      storage->insert(storage->end(), targetCount, moho::WeakPtr<moho::CUnitCommand>{});
    }

    gpg::RType* const weakType = CachedWeakPtrCUnitCommandType();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Read(weakType, &(*storage)[i], owner);
    }
  }

  void SaveWeakPtrCUnitCommandVector(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const storage = static_cast<const WeakPtrVector*>(objectPtr);
    if (!archive || !storage) {
      return;
    }

    const unsigned int count = static_cast<unsigned int>(storage->size());
    archive->WriteUInt(count);

    gpg::RType* const weakType = CachedWeakPtrCUnitCommandType();
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    for (unsigned int i = 0; i < count; ++i) {
      archive->Write(weakType, &(*storage)[i], owner);
    }
  }
} // namespace

namespace moho
{
  const char* RWeakPtrType<CUnitCommand>::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("WeakPtr<%s>", CachedCUnitCommandType()->GetName());
    return sName.c_str();
  }

  void RWeakPtrType<CUnitCommand>::Init()
  {
    size_ = sizeof(WeakPtr<CUnitCommand>);
    version_ = 1;
    serLoadFunc_ = &WeakPtr_CUnitCommand::Deserialize;
    serSaveFunc_ = &WeakPtr_CUnitCommand::Serialize;
  }

  fa::string RWeakPtrType<CUnitCommand>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    auto* const weak = static_cast<const WeakPtr<CUnitCommand>*>(ref.mObj);
    if (!weak || !weak->HasValue()) {
      return fa::string("NULL");
    }

    const gpg::RRef pointeeRef = MakeCUnitCommandRef(weak->GetObjectPtr());
    if (!pointeeRef.mObj) {
      return fa::string("NULL");
    }

    const fa::string inner = pointeeRef.GetLexical();
    return gpg::STR_Printf("[%s]", inner.c_str());
  }

  const gpg::RIndexed* RWeakPtrType<CUnitCommand>::IsIndexed() const
  {
    return this;
  }

  const gpg::RIndexed* RWeakPtrType<CUnitCommand>::IsPointer() const
  {
    return this;
  }

  size_t RWeakPtrType<CUnitCommand>::GetCount(
    void* obj
  ) const
  {
    auto* const weak = static_cast<WeakPtr<CUnitCommand>*>(obj);
    return (weak && weak->HasValue()) ? 1u : 0u;
  }

  gpg::RRef RWeakPtrType<CUnitCommand>::SubscriptIndex(
    void* obj,
    int ind
  ) const
  {
    GPG_ASSERT(ind == 0);

    auto* const weak = static_cast<WeakPtr<CUnitCommand>*>(obj);
    return MakeCUnitCommandRef(weak ? weak->GetObjectPtr() : nullptr);
  }

  void WeakPtr_CUnitCommand::Deserialize(
    gpg::ReadArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<WeakPtr<CUnitCommand>*>(objectPtr);
    if (!archive || !weak) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    weak->ResetFromObject(ReadPointerCUnitCommand(archive, owner));
  }

  void WeakPtr_CUnitCommand::Serialize(
    gpg::WriteArchive* const archive,
    void* const objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<WeakPtr<CUnitCommand>*>(objectPtr);
    if (!archive || !weak) {
      return;
    }

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    const gpg::RRef objectRef = MakeCUnitCommandRef(weak->GetObjectPtr());
    gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, owner);
  }

  gpg::RType* register_WeakPtr_CUnitCommand_Type_00()
  {
    WeakPtrType* const type = AcquireWeakPtrType();
    gpg::PreRegisterRType(typeid(WeakPtr<CUnitCommand>), type);
    return type;
  }

  void register_WeakPtr_CUnitCommand_Type()
  {
    (void)register_WeakPtr_CUnitCommand_Type_00();
  }

  gpg::RType* register_WeakPtr_CUnitCommand_VectorType_00()
  {
    WeakPtrVectorType* const type = AcquireWeakPtrVectorType();
    gpg::PreRegisterRType(typeid(fa::vector<WeakPtr<CUnitCommand>>), type);
    return type;
  }

  void register_WeakPtr_CUnitCommand_VectorType()
  {
    (void)register_WeakPtr_CUnitCommand_VectorType_00();
  }
} // namespace moho

namespace gpg
{
  RVectorType<moho::WeakPtr<moho::CUnitCommand>>::~RVectorType() = default;

  const char* RVectorType<moho::WeakPtr<moho::CUnitCommand>>::GetName() const
  {
    static const fa::string sName = gpg::STR_Printf("vector<%s>", CachedWeakPtrCUnitCommandType()->GetName());
    return sName.c_str();
  }

  void RVectorType<moho::WeakPtr<moho::CUnitCommand>>::Init()
  {
    size_ = sizeof(WeakPtrVector);
    version_ = 1;
    serLoadFunc_ = &LoadWeakPtrCUnitCommandVector;
    serSaveFunc_ = &SaveWeakPtrCUnitCommandVector;
  }

  fa::string RVectorType<moho::WeakPtr<moho::CUnitCommand>>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    const fa::string base = gpg::RType::GetLexical(ref);
    return gpg::STR_Printf("%s, size=%d", base.c_str(), static_cast<int>(GetCount(ref.mObj)));
  }

  const gpg::RIndexed* RVectorType<moho::WeakPtr<moho::CUnitCommand>>::IsIndexed() const
  {
    return this;
  }

  size_t RVectorType<moho::WeakPtr<moho::CUnitCommand>>::GetCount(
    void* obj
  ) const
  {
    const auto* const storage = static_cast<const WeakPtrVector*>(obj);
    return storage ? storage->size() : 0u;
  }

  void RVectorType<moho::WeakPtr<moho::CUnitCommand>>::SetCount(
    void* obj,
    int count
  ) const
  {
    auto* const storage = static_cast<WeakPtrVector*>(obj);
    GPG_ASSERT(storage != nullptr);
    GPG_ASSERT(count >= 0);
    if (!storage || count < 0) {
      return;
    }

    // `resize(count)`: shrinking erases the tail (each weak node's destructor
    // unlinks it); growing fill-constructs value-initialised links.
    storage->resize(static_cast<std::size_t>(count));
  }

  gpg::RRef RVectorType<moho::WeakPtr<moho::CUnitCommand>>::SubscriptIndex(
    void* obj,
    int ind
  ) const
  {
    auto* const storage = static_cast<WeakPtrVector*>(obj);
    GPG_ASSERT(storage != nullptr);
    GPG_ASSERT(ind >= 0);
    GPG_ASSERT(storage != nullptr && static_cast<std::size_t>(ind) < storage->size());

    if (!storage || ind < 0 || static_cast<std::size_t>(ind) >= storage->size()) {
      return MakeWeakPtrCUnitCommandRef(nullptr);
    }

    return MakeWeakPtrCUnitCommandRef(&(*storage)[static_cast<std::size_t>(ind)]);
  }
} // namespace gpg

namespace
{
  struct CUnitCommandWeakPtrReflectionBootstrap
  {
    CUnitCommandWeakPtrReflectionBootstrap()
    {
      (void)moho::register_Broadcaster_ECommandEvent_RTypeStartup();
      (void)moho::register_WeakPtr_CUnitCommand_Type();
      (void)moho::register_WeakPtr_CUnitCommand_VectorType();
    }
  };

  CUnitCommandWeakPtrReflectionBootstrap gCUnitCommandWeakPtrReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_WeakPtr_CUnitCommand_Type_00_c8c64f,
  moho::register_WeakPtr_CUnitCommand_Type_00
)
GPG_PREREGISTER_INIT(
  register_WeakPtr_CUnitCommand_VectorType_00_c8c64f,
  moho::register_WeakPtr_CUnitCommand_VectorType_00
)
