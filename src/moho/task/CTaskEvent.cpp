// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "CTaskEvent.h"

#include <cstddef>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "CTaskThread.h"
#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

using namespace moho;

gpg::RType* CTaskEvent::sType = nullptr;

namespace
{

  [[nodiscard]] gpg::RType* InitializeSTaskEventLinkageTypeInfoStorage()
  {
    static moho::STaskEventLinkageTypeInfo sInstance;
    return &sInstance;
  }

  [[nodiscard]] gpg::RType* InitializeCTaskEventTypeInfoStorage()
  {
    static moho::CTaskEventTypeInfo sInstance;
    return &sInstance;
  }

  /**
   * Upcasts a reflected object lane to `STaskEventLinkage` when compatible.
   */
  [[nodiscard]] STaskEventLinkage* UpcastSTaskEventLinkage(
    const gpg::RRef& source
  )
  {
    const gpg::RRef upcast = gpg::REF_UpcastPtr(source, gpg::RTypeOf<STaskEventLinkage>());
    return static_cast<STaskEventLinkage*>(upcast.mObj);
  }

  /**
   * Builds reflected object reference for `STaskEventLinkage` and preserves
   * most-derived complete-object pointer semantics.
   */
  gpg::RRef MakeSTaskEventLinkageRef(
    STaskEventLinkage* linkage
  )
  {
    gpg::RRef out{};
    out.mObj = nullptr;
    out.mType = gpg::RTypeOf<STaskEventLinkage>();
    if (!linkage) {
      return out;
    }

    gpg::RType* dynamicType = gpg::RTypeOf<STaskEventLinkage>();
    try {
      dynamicType = gpg::LookupRType(typeid(*linkage));
    } catch (...) {
      dynamicType = gpg::RTypeOf<STaskEventLinkage>();
    }

    std::int32_t baseOffset = 0;
    const bool derived = dynamicType->IsDerivedFrom(gpg::RTypeOf<STaskEventLinkage>(), &baseOffset);
    GPG_ASSERT(derived);
    if (!derived) {
      out.mObj = linkage;
      out.mType = dynamicType;
      return out;
    }

    out.mObj = gpg::CompleteObject(linkage, baseOffset);
    out.mType = dynamicType;
    return out;
  }

  /**
   * Reads one tracked pointer lane and upcasts it to `STaskEventLinkage`
   * without changing ownership state.
   */
  [[nodiscard]] STaskEventLinkage* ReadPointerSTaskEventLinkage(
    gpg::ReadArchive* archive,
    const gpg::RRef& ownerRef
  )
  {
    const gpg::TrackedPointerInfo tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;
    if (STaskEventLinkage* const linkage = UpcastSTaskEventLinkage(source)) {
      return linkage;
    }

    const char* const expected = gpg::RTypeOf<STaskEventLinkage>()->GetName();
    const char* const actual = source.GetTypeName();
    const fa::string msg = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "STaskEventLinkage",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(msg.c_str());
  }

  /**
   * Reads one pointer lane, enforces owned-pointer transition
   * (`Unowned -> Owned`), and upcasts to `STaskEventLinkage`.
   */
  STaskEventLinkage* ReadOwnedSTaskEventLinkagePointer(
    gpg::ReadArchive* archive,
    const gpg::RRef& ownerRef
  )
  {
    gpg::TrackedPointerInfo& tracked = gpg::ReadRawPointer(archive, ownerRef);
    if (!tracked.object) {
      return nullptr;
    }

    if (tracked.state != gpg::TrackedPointerState::Unowned) {
      throw gpg::SerializationError("Ownership conflict while loading archive");
    }

    gpg::RRef source{};
    source.mObj = tracked.object;
    source.mType = tracked.type;
    if (STaskEventLinkage* const linkage = UpcastSTaskEventLinkage(source)) {
      tracked.state = gpg::TrackedPointerState::Owned;
      return linkage;
    }

    const char* const expected = gpg::RTypeOf<STaskEventLinkage>()->GetName();
    const char* const actual = source.GetTypeName();
    const fa::string msg = gpg::STR_Printf(
      "Error detected in archive: expected a pointer to an object of type \"%s\" but got an object of type \"%s\" "
      "instead",
      expected ? expected : "STaskEventLinkage",
      actual ? actual : "null"
    );
    throw gpg::SerializationError(msg.c_str());
  }

  /**
   * Loads one weak pointer lane targeting `STaskEventLinkage` and binds this
   * weak-link node to the decoded owner object.
   */
  void LoadWeakPtrSTaskEventLinkage(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int /*version*/,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<WeakPtr<STaskEventLinkage>*>(objectPtr);
    GPG_ASSERT(weak != nullptr);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    weak->ResetFromObject(ReadPointerSTaskEventLinkage(archive, owner));
  }

  /**
   * Saves one weak pointer lane targeting `STaskEventLinkage` as an unowned
   * tracked pointer entry.
   */
  void SaveWeakPtrSTaskEventLinkage(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int /*version*/,
    gpg::RRef* ownerRef
  )
  {
    auto* const weak = static_cast<WeakPtr<STaskEventLinkage>*>(objectPtr);
    GPG_ASSERT(weak != nullptr);

    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    const gpg::RRef objectRef = MakeSTaskEventLinkageRef(weak ? weak->GetObjectPtr() : nullptr);
    gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Unowned, owner);
  }

  RWeakPtrType<STaskEventLinkage> gRWeakPtrTypeSTaskEventLinkage{};

  /**
   * Materializes the global weak-pointer reflection type for
   * `WeakPtr<STaskEventLinkage>`.
   */
  void RegisterWeakTaskEventLinkagePointerTypeBootstrap()
  {
    (void)gRWeakPtrTypeSTaskEventLinkage;
  }

} // namespace

gpg::RType* WeakPtr_STaskEventLinkage::sType = nullptr;

STaskEventLinkageTypeInfo::STaskEventLinkageTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(STaskEventLinkage), this);
}

STaskEventLinkageTypeInfo::~STaskEventLinkageTypeInfo() = default;

const char* STaskEventLinkageTypeInfo::GetName() const
{
  return "STaskEventLinkage";
}

void STaskEventLinkageTypeInfo::Init()
{
  size_ = sizeof(STaskEventLinkage);
  newRefFunc_ = &STaskEventLinkageTypeInfo::NewRef;
  ctorRefFunc_ = &STaskEventLinkageTypeInfo::CtrRef;
  deleteFunc_ = &STaskEventLinkageTypeInfo::Delete;
  dtrFunc_ = &STaskEventLinkageTypeInfo::Destruct;
  gpg::RType::Init();
  Finish();
}

gpg::RRef STaskEventLinkageTypeInfo::NewRef()
{
  auto* const linkage = new (std::nothrow) STaskEventLinkage();
  return MakeSTaskEventLinkageRef(linkage);
}

gpg::RRef STaskEventLinkageTypeInfo::CtrRef(
  void* const objectStorage
)
{
  auto* const linkage = static_cast<STaskEventLinkage*>(objectStorage);
  if (linkage) {
    new (linkage) STaskEventLinkage();
  }
  return MakeSTaskEventLinkageRef(linkage);
}

void STaskEventLinkageTypeInfo::Delete(
  void* const objectStorage
)
{
  auto* const linkage = static_cast<STaskEventLinkage*>(objectStorage);
  if (!linkage) {
    return;
  }

  linkage->~STaskEventLinkage();
  ::operator delete(linkage);
}

void STaskEventLinkageTypeInfo::Destruct(
  void* const objectStorage
)
{
  auto* const linkage = static_cast<STaskEventLinkage*>(objectStorage);
  if (!linkage) {
    return;
  }

  linkage->~STaskEventLinkage();
}

/**
 * Runs the `gpg::RType` base construction, then pre-registers itself as the
 * reflected type for `WeakPtr<STaskEventLinkage>`.
 */
RWeakPtrType<STaskEventLinkage>::RWeakPtrType()
  : gpg::RType()
  , gpg::RIndexed()
{
  // `WeakPtr_STaskEventLinkage` is only the holder of its statics, so registering that left
  // the weak pointer without a type and failed every save of a task waiting on an event.
  gpg::PreRegisterRType(typeid(WeakPtr<STaskEventLinkage>), this);
}

RWeakPtrType<STaskEventLinkage>::~RWeakPtrType() = default;

const char* RWeakPtrType<STaskEventLinkage>::GetName() const
{
  static const fa::string sName = gpg::STR_Printf("WeakPtr<%s>", gpg::RTypeOf<STaskEventLinkage>()->GetName());
  return sName.c_str();
}

fa::string RWeakPtrType<STaskEventLinkage>::GetLexical(
  const gpg::RRef& ref
) const
{
  auto* const weak = static_cast<const WeakPtr<STaskEventLinkage>*>(ref.mObj);
  if (!weak || !weak->HasValue()) {
    return fa::string("NULL");
  }

  const gpg::RRef linkageRef = MakeSTaskEventLinkageRef(weak->GetObjectPtr());
  if (!linkageRef.mObj) {
    return fa::string("NULL");
  }

  const fa::string inner = linkageRef.GetLexical();
  return gpg::STR_Printf("[%s]", inner.c_str());
}

const gpg::RIndexed* RWeakPtrType<STaskEventLinkage>::IsIndexed() const
{
  return this;
}

const gpg::RIndexed* RWeakPtrType<STaskEventLinkage>::IsPointer() const
{
  return this;
}

void RWeakPtrType<STaskEventLinkage>::Init()
{
  SCFA_LAYOUT_ASSERT(
    sizeof(moho::WeakPtr<moho::STaskEventLinkage>) == 0x08,
    "moho::WeakPtr<moho::STaskEventLinkage> is 0x08 bytes on x86"
  );
  size_ = sizeof(moho::WeakPtr<moho::STaskEventLinkage>);
  version_ = 1;
  serLoadFunc_ = &LoadWeakPtrSTaskEventLinkage;
  serSaveFunc_ = &SaveWeakPtrSTaskEventLinkage;
}

gpg::RRef RWeakPtrType<STaskEventLinkage>::SubscriptIndex(
  void* const obj,
  const int ind
) const
{
  GPG_ASSERT(ind == 0);
  if (ind != 0) {
    return MakeSTaskEventLinkageRef(nullptr);
  }

  auto* const weak = static_cast<WeakPtr<STaskEventLinkage>*>(obj);
  if (!weak) {
    return MakeSTaskEventLinkageRef(nullptr);
  }

  return MakeSTaskEventLinkageRef(weak->GetObjectPtr());
}

size_t RWeakPtrType<STaskEventLinkage>::GetCount(
  void* const obj
) const
{
  auto* const weak = static_cast<WeakPtr<STaskEventLinkage>*>(obj);
  if (!weak) {
    return 0u;
  }
  return weak->HasValue() ? 1u : 0u;
}

CTaskEvent::CTaskEvent()
  : mTriggered(false)
  , mAlignmentPad05{}
  , mWaitLinks()
{}

/**
 * Unbinds weak references from both directions and unlinks this node from the
 * parent event wait-list.
 */
STaskEventLinkage::~STaskEventLinkage()
{
  mThreadRef.ResetFromObject(nullptr);
  // The `WeakObject` base then drops the weak references, and the
  // `TDatListItem` base unlinks from the wait list.
}

/**
 * Resolves/caches reflected RTTI metadata for `WeakPtr<STaskEventLinkage>`.
 */
gpg::RType* WeakPtr_STaskEventLinkage::ResolveType()
{
  gpg::RType* type = sType;
  if (!type) {
    type = gpg::LookupRType(typeid(WeakPtr<STaskEventLinkage>));
    sType = type;
  }

  return type;
}

/**
 * Loads one `WeakPtr<STaskEventLinkage>` lane through reflected type metadata.
 */
void WeakPtr_STaskEventLinkage::Read(
  gpg::ReadArchive* const archive,
  void* const object,
  const gpg::RRef& ownerRef
)
{
  archive->Read(ResolveType(), object, ownerRef);
}

/**
 * Saves one `WeakPtr<STaskEventLinkage>` lane through reflected type metadata.
 */
void WeakPtr_STaskEventLinkage::Write(
  gpg::WriteArchive* const archive,
  const void* const object,
  const gpg::RRef& ownerRef
)
{
  archive->Write(ResolveType(), object, ownerRef);
}

/**
 * Atomically rebinds an intrusive `WeakPtr<STaskEventLinkage>` slot to a new linkage. Walks the prior owner's weak
 * chain to remove `slot`, then inserts at the new owner's chain head.
 */
WeakPtr<STaskEventLinkage>* WeakPtr_STaskEventLinkage::SetObject(
  WeakPtr<STaskEventLinkage>* const slot,
  STaskEventLinkage* const linkage
) noexcept
{
  if (slot != nullptr) {
    slot->ResetFromObject(linkage);
  }
  return slot;
}

/**
 * Destroys all wait-link nodes, destroys their waiting threads when still
 * valid, then unlinks this event from its owner list.
 */
CTaskEvent::~CTaskEvent()
{
  while (mWaitLinks.mNext != &mWaitLinks) {
    auto* const link = static_cast<STaskEventLinkage*>(mWaitLinks.mNext);
    CTaskThread* const waitingThread = link->mThreadRef.GetObjectPtr();
    delete link;
    if (waitingThread != nullptr) {
      waitingThread->Destroy();
    }
  }
}

#if SCFA_ARCH_64BIT
void (*moho::gTaskEventWaitAdded)(moho::CTaskEvent* event) = nullptr;
#endif

/**
 * Stages the provided thread when needed, allocates a new wait-link node,
 * binds its thread weak-link, then appends it to this event wait-list.
 */
STaskEventLinkage* CTaskEvent::EventWait(
  CTaskThread* const thread
)
{
  if (mTriggered) {
    return nullptr;
  }

  if (!thread->mStaged) {
    thread->Stage();
  }

  auto* const linkage = new STaskEventLinkage();
  linkage->mThreadRef.ResetFromObject(thread);
  linkage->ListLinkBefore(&mWaitLinks);
#if SCFA_ARCH_64BIT
  if (gTaskEventWaitAdded != nullptr) {
    gTaskEventWaitAdded(
      this
    ); // Added in our engine implementation (sim_PoseSleep): a manipulator's steady test reads its waiters
  }
#endif
  return linkage;
}

/**
 * Applies signaled state; when set to true, drains all wait links, clears
 * pending-frame throttles, and unstages waiting threads.
 */
void CTaskEvent::EventSetSignaled(
  const bool signaled
)
{
  if (signaled) {
    while (mWaitLinks.mNext != &mWaitLinks) {
      auto* const linkage = static_cast<STaskEventLinkage*>(mWaitLinks.mNext);
      CTaskThread* const thread = linkage->mThreadRef.GetObjectPtr();

      delete linkage;

      if (thread) {
        thread->SetPendingFrames(0);
        if (thread->mStaged) {
          thread->Unstage();
        }
      }
    }
  }

  mTriggered = signaled;
}

void CTaskEvent::DeserializeWaitLinks(
  gpg::ReadArchive* const archive
)
{
  const gpg::RRef owner{};
  while (true) {
    STaskEventLinkage* const linkage = ReadOwnedSTaskEventLinkagePointer(archive, owner);
    if (!linkage) {
      return;
    }
    linkage->ListLinkBefore(&mWaitLinks);
  }
}

void CTaskEvent::SerializeWaitLinks(
  gpg::WriteArchive* const archive
) const
{
  const gpg::RRef owner{};
  for (STaskEventLinkage* const node : mWaitLinks.owners()) {
    const gpg::RRef objectRef = MakeSTaskEventLinkageRef(node);
    gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Owned, owner);
  }

  const gpg::RRef nullRef = MakeSTaskEventLinkageRef(nullptr);
  gpg::WriteRawPointer(archive, nullRef, gpg::TrackedPointerState::Unowned, owner);
}

CTaskEventTypeInfo::CTaskEventTypeInfo()
  : gpg::RType()
{
  gpg::PreRegisterRType(typeid(CTaskEvent), this);
}

CTaskEventTypeInfo::~CTaskEventTypeInfo() = default;

const char* CTaskEventTypeInfo::GetName() const
{
  return "CTaskEvent";
}

void CTaskEventTypeInfo::Init()
{
  size_ = sizeof(CTaskEvent);
  gpg::RType::Init();
  Finish();
}

namespace moho
{
  /**
   * Materializes the startup `STaskEventLinkageTypeInfo` object.
   */
  void register_STaskEventLinkageTypeInfo()
  {
    (void)InitializeSTaskEventLinkageTypeInfoStorage();
  }

  /**
   * Materializes the startup `CTaskEventTypeInfo` object.
   */
  void register_CTaskEventTypeInfo()
  {
    (void)InitializeCTaskEventTypeInfoStorage();
  }
} // namespace moho

namespace
{
  struct CTaskEventReflectionBootstrap
  {
    CTaskEventReflectionBootstrap()
    {
      moho::register_STaskEventLinkageTypeInfo();
      moho::register_CTaskEventTypeInfo();
      RegisterWeakTaskEventLinkagePointerTypeBootstrap();
    }
  };

  [[maybe_unused]] CTaskEventReflectionBootstrap gCTaskEventReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_STaskEventLinkageTypeInfo_7aa7c0,
  moho::register_STaskEventLinkageTypeInfo
)
GPG_PREREGISTER_INIT(
  register_CTaskEventTypeInfo_7aa7c0,
  moho::register_CTaskEventTypeInfo
)

namespace moho
{
  /**
   * Inlined into `gpg::SerSaveLoadHelper<CTaskEvent>::Deserialize`.
   */
  void CTaskEvent::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->ReadBool(&mTriggered);
    DeserializeWaitLinks(archive);
  }

  /**
   * Inlined into `gpg::SerSaveLoadHelper<CTaskEvent>::Serialize`.
   */
  void CTaskEvent::MemberSerialize(
    gpg::WriteArchive* const archive
  )
  {
    archive->WriteBool(mTriggered);
    SerializeWaitLinks(archive);
  }
} // namespace moho

namespace moho
{
  struct CTaskEventSerializer : gpg::SerSaveLoadHelper<CTaskEvent>
  {};
} // namespace moho

namespace
{
  moho::CTaskEventSerializer gCTaskEventSerializer;
} // namespace

namespace moho
{
  /**
   * Loads the weak thread reference. Inlined into
   * `gpg::SerSaveLoadHelper<STaskEventLinkage>::Deserialize`.
   */
  void STaskEventLinkage::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    archive->Read(gpg::RTypeOf<WeakPtr<CTaskThread>>(), &mThreadRef, gpg::RRef{});
  }

  /**
   * Saves the weak thread reference. Inlined into
   * `gpg::SerSaveLoadHelper<STaskEventLinkage>::Serialize`.
   */
  void STaskEventLinkage::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->Write(gpg::RTypeOf<WeakPtr<CTaskThread>>(), &mThreadRef, gpg::RRef{});
  }
} // namespace moho

namespace moho
{
  struct STaskEventLinkageSerializer : gpg::SerSaveLoadHelper<STaskEventLinkage>
  {};
} // namespace moho

namespace
{
  moho::STaskEventLinkageSerializer gSTaskEventLinkageSerializer;
} // namespace
