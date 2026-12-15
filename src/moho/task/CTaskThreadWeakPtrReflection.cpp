// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/task/CTaskThreadWeakPtrReflection.h"

#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "moho/task/CTaskThread.h"

namespace
{

  [[nodiscard]] gpg::RRef MakeCTaskThreadRef(
    moho::CTaskThread* thread
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = gpg::RTypeOf<moho::CTaskThread>();
    if (!thread) {
      return out;
    }

    gpg::RType* dynamicType = gpg::RTypeOf<moho::CTaskThread>();
    try {
      dynamicType = gpg::LookupRType(typeid(*thread));
    } catch (...) {
      dynamicType = gpg::RTypeOf<moho::CTaskThread>();
    }

    std::int32_t baseOffset = 0;
    const bool isDerived = dynamicType->IsDerivedFrom(gpg::RTypeOf<moho::CTaskThread>(), &baseOffset);
    GPG_ASSERT(isDerived);
    if (!isDerived) {
      out.mObj = thread;
      out.mType = dynamicType;
      return out;
    }

    out.mObj = gpg::CompleteObject(thread, baseOffset);
    out.mType = dynamicType;
    return out;
  }

  [[nodiscard]] moho::CTaskThread* ReadPointerCTaskThread(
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
    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<moho::CTaskThread>());
    if (upcast.mObj) {
      return static_cast<moho::CTaskThread*>(upcast.mObj);
    }

    const char* const expected = gpg::RTypeOf<moho::CTaskThread>()->GetName();
    const char* const actual = source.GetTypeName();
    const fa::string msg = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "CTaskThread",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(msg.c_str());
  }

  [[nodiscard]] moho::RWeakPtrType<moho::CTaskThread>& WeakPtrCTaskThreadType()
  {
    static moho::RWeakPtrType<moho::CTaskThread> sInstance;
    return sInstance;
  }
} // namespace

/**
 * Rebinds one `WeakPtr<CTaskThread>` node to the intrusive owner chain of the
 * provided thread object.
 */
moho::WeakPtr<moho::CTaskThread>* moho::RelinkWeakPtrCTaskThread(
  moho::WeakPtr<moho::CTaskThread>* const weak,
  moho::CTaskThread* const thread
)
{
  if (!weak) {
    return nullptr;
  }

  weak->ResetFromObject(thread);
  return weak;
}

moho::RWeakPtrType<moho::CTaskThread>::RWeakPtrType()
  : gpg::RType()
  , gpg::RIndexed()
{
  gpg::PreRegisterRType(typeid(moho::WeakPtr<moho::CTaskThread>), this);
}

moho::RWeakPtrType<moho::CTaskThread>::~RWeakPtrType() = default;

const char* moho::RWeakPtrType<moho::CTaskThread>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("WeakPtr<%s>", gpg::RTypeOf<moho::CTaskThread>()->GetName());
  return sName.c_str();
}

void moho::RWeakPtrType<moho::CTaskThread>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(moho::WeakPtr<moho::CTaskThread>) == 0x08, "moho::WeakPtr<moho::CTaskThread> is 0x08 bytes on x86"
  );
  size_ = sizeof(moho::WeakPtr<moho::CTaskThread>);
  version_ = 1;
  serLoadFunc_ = &moho::WeakPtr_CTaskThread::Deserialize;
  serSaveFunc_ = &moho::WeakPtr_CTaskThread::Serialize;
}

fa::string moho::RWeakPtrType<moho::CTaskThread>::GetLexical(
  const gpg::RRef& ref
) const
{
  auto* const weak = static_cast<const moho::WeakPtr<moho::CTaskThread>*>(ref.mObj);
  if (!weak || !weak->HasValue()) {
    return fa::string("NULL");
  }

  const gpg::RRef pointee = MakeCTaskThreadRef(weak->GetObjectPtr());
  if (!pointee.mObj) {
    return fa::string("NULL");
  }

  const fa::string inner = pointee.GetLexical();
  return gpg::STR_Printf("[%s]", inner.c_str());
}

const gpg::RIndexed* moho::RWeakPtrType<moho::CTaskThread>::IsIndexed() const
{
  return this;
}

const gpg::RIndexed* moho::RWeakPtrType<moho::CTaskThread>::IsPointer() const
{
  return this;
}

size_t moho::RWeakPtrType<moho::CTaskThread>::GetCount(
  void* obj
) const
{
  auto* const weak = static_cast<moho::WeakPtr<moho::CTaskThread>*>(obj);
  if (!weak) {
    return 0u;
  }
  return weak->HasValue() ? 1u : 0u;
}

gpg::RRef moho::RWeakPtrType<moho::CTaskThread>::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  GPG_ASSERT(ind == 0);
  if (ind != 0) {
    return MakeCTaskThreadRef(nullptr);
  }

  auto* const weak = static_cast<moho::WeakPtr<moho::CTaskThread>*>(obj);
  if (!weak) {
    return MakeCTaskThreadRef(nullptr);
  }

  return MakeCTaskThreadRef(weak->GetObjectPtr());
}

void moho::WeakPtr_CTaskThread::Deserialize(
  gpg::ReadArchive* const archive,
  void* const objectPtr,
  int /*version*/,
  gpg::RRef* ownerRef
)
{
  auto* const weak = static_cast<moho::WeakPtr<moho::CTaskThread>*>(objectPtr);
  GPG_ASSERT(weak != nullptr);

  const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
  (void)RelinkWeakPtrCTaskThread(weak, ReadPointerCTaskThread(archive, owner));
}

void moho::WeakPtr_CTaskThread::Serialize(
  gpg::WriteArchive* const archive,
  void* const objectPtr,
  int /*version*/,
  gpg::RRef* ownerRef
)
{
  auto* const weak = static_cast<moho::WeakPtr<moho::CTaskThread>*>(objectPtr);
  GPG_ASSERT(weak != nullptr);

  const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
  const gpg::RRef objectRef = MakeCTaskThreadRef(weak ? weak->GetObjectPtr() : nullptr);
  gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, owner);
}

namespace moho
{
  /**
   * Materializes the startup `RWeakPtrType<CTaskThread>` object.
   */
  void register_RWeakPtrType_CTaskThread()
  {
    (void)WeakPtrCTaskThreadType();
  }
} // namespace moho

namespace
{
  struct WeakPtrCTaskThreadReflectionBootstrap
  {
    WeakPtrCTaskThreadReflectionBootstrap()
    {
      moho::register_RWeakPtrType_CTaskThread();
    }
  };

  [[maybe_unused]] WeakPtrCTaskThreadReflectionBootstrap gWeakPtrCTaskThreadReflectionBootstrap;
} // namespace
