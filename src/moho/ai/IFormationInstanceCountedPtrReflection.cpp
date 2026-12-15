// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/reflection/Reflection.h"
#include "moho/ai/IFormationInstanceCountedPtrReflection.h"

#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/String.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/SerializationError.h"
#include "gpg/core/utils/Global.h"
#include "moho/ai/EFormationdStatusTypeInfo.h"
#include "moho/unit/Broadcaster.h"
#include "gpg/core/reflection/StaticInitPhase.h"

namespace
{
  using CountedPtrType = moho::RCountedPtrType<moho::IFormationInstance>;
  constexpr std::uint32_t kTypeCacheInitMask = 0x1u;
  constexpr std::int32_t kIsDerivedAssertLine = 458;
  constexpr const char* kIsDerivedAssertExpr = "isDer";
  constexpr const char* kReflectionHeaderPath = "c:\\work\\rts\\main\\code\\src\\libs\\gpgcore/reflection/reflection.h";

  struct RTypeCacheEntry
  {
    const std::type_info* mTypeInfo;
    gpg::RType* mType;
  };

  struct IFormationInstanceTypeCache
  {
    std::uint32_t mGuard;
    RTypeCacheEntry mEntries[3];
  };

  thread_local IFormationInstanceTypeCache gIFormationInstanceTypeCache{};

  using FormationStatusBroadcaster = moho::Broadcaster<moho::EFormationdStatus>;

  void EnsureIFormationInstanceTypeCacheInitialized(
    IFormationInstanceTypeCache& cache
  )
  {
    if ((cache.mGuard & kTypeCacheInitMask) != 0u) {
      return;
    }

    cache.mGuard |= kTypeCacheInitMask;
    for (RTypeCacheEntry& entry : cache.mEntries) {
      entry.mTypeInfo = nullptr;
      entry.mType = nullptr;
    }
  }

  [[nodiscard]] bool TypeInfosMatch(
    const std::type_info* const lhs,
    const std::type_info* const rhs
  )
  {
    return lhs == rhs || (lhs != nullptr && rhs != nullptr && (*lhs == *rhs));
  }

  [[nodiscard]] moho::IFormationInstance* const* AsSlot(
    void* obj
  ) noexcept
  {
    return static_cast<moho::IFormationInstance**>(obj);
  }

  [[nodiscard]] gpg::RRef MakeIFormationInstanceRef(
    moho::IFormationInstance* value
  )
  {
    gpg::RRef out{};
    gpg::RRef_IFormationInstance(&out, value);
    return out;
  }

  [[nodiscard]] moho::IFormationInstance* ReadPointerWeakIFormationInstance(
    gpg::ReadArchive* archive,
    const gpg::RRef& ownerRef
  )
  {
    // An instance only commands refer to has no owner, and left unowned
    // `ReadArchive::EndSection` would delete it.
    moho::IFormationInstance* instance = nullptr;
    (void)archive->ReadPointerWeak_IFormationInstance(&instance, &ownerRef);
    return instance;
  }

  [[nodiscard]] CountedPtrType& GetCountedPtrType() noexcept
  {
    static CountedPtrType sInstance;
    return sInstance;
  }
} // namespace

namespace gpg
{
  /**
   * Builds a reflected reference for `IFormationInstance*` and normalizes the
   * object pointer to the runtime-derived base lane.
   */
  RRef* RRef_IFormationInstance(
    RRef* const out,
    moho::IFormationInstance* const value
  )
  {
    GPG_ASSERT(out != nullptr);

    gpg::RType* baseType = moho::IFormationInstance::sType;
    if (!baseType) {
      baseType = gpg::LookupRType(typeid(moho::IFormationInstance));
      moho::IFormationInstance::sType = baseType;
    }

    if (!value || typeid(*value) == typeid(moho::IFormationInstance)) {
      out->mType = baseType;
      out->mObj = value;
      return out;
    }

    const std::type_info* const dynamicTypeInfo = &typeid(*value);
    EnsureIFormationInstanceTypeCacheInitialized(gIFormationInstanceTypeCache);

    std::size_t cacheIndex = 0;
    while (cacheIndex < 3) {
      const RTypeCacheEntry& entry = gIFormationInstanceTypeCache.mEntries[cacheIndex];
      if (TypeInfosMatch(entry.mTypeInfo, dynamicTypeInfo)) {
        break;
      }
      ++cacheIndex;
    }

    gpg::RType* dynamicType = nullptr;
    if (cacheIndex < 3) {
      dynamicType = gIFormationInstanceTypeCache.mEntries[cacheIndex].mType;
    } else {
      dynamicType = gpg::LookupRType(*dynamicTypeInfo);
      cacheIndex = 2;
    }

    if (cacheIndex != 0) {
      for (std::size_t i = cacheIndex; i > 0; --i) {
        gIFormationInstanceTypeCache.mEntries[i] = gIFormationInstanceTypeCache.mEntries[i - 1];
      }

      gIFormationInstanceTypeCache.mEntries[0].mTypeInfo = dynamicTypeInfo;
      gIFormationInstanceTypeCache.mEntries[0].mType = dynamicType;
    }

    if (!dynamicType) {
      dynamicType = baseType;
    }

    std::int32_t baseOffset = 0;
    if (!dynamicType->IsDerivedFrom(baseType, &baseOffset)) {
      gpg::HandleAssertFailure(kIsDerivedAssertExpr, kIsDerivedAssertLine, kReflectionHeaderPath);
    }

    out->mType = dynamicType;
    out->mObj = gpg::CompleteObject(value, baseOffset);
    return out;
  }
} // namespace gpg

namespace moho
{
  /**
   * Nothing of its own.
   */
  IFormationInstance::IFormationInstance() = default;

  /**
   * Unlinks the `Broadcaster<EFormationdStatus>` base from its listener ring. The unlink itself is the `Broadcaster`
   * base's `~TDatListItem`; the body is empty.
   */
  IFormationInstance::~IFormationInstance() = default;

  namespace
  {
    /**
     * Constructs the static `RPointerType<IFormationInstance>` descriptor on first use and pre-registers it under the
     * `IFormationInstance*` type-info key so subsequent `LookupRType` queries from the lazy `GetPointerType` lane.
     */
    void PreregisterIFormationInstancePointerType()
    {
      static gpg::RPointerType<moho::IFormationInstance> sDescriptor;
      gpg::PreRegisterRType(typeid(moho::IFormationInstance*), &sDescriptor);
    }
  } // namespace

  /**
   * On first call, constructs and pre-registers the static `RPointerType<IFormationInstance>` descriptor. After that,
   * lazily caches the `LookupRType(typeid(IFormationInstance*))` result in `sPointerType` and returns it.
   */
  gpg::RType* IFormationInstance::GetPointerType()
  {
    static const bool sOnceInit = []() {
      PreregisterIFormationInstancePointerType();
      return true;
    }();
    (void)sOnceInit;

    gpg::RType* cached = sPointerType;
    if (!cached) {
      cached = gpg::LookupRType(typeid(moho::IFormationInstance*));
      sPointerType = cached;
    }

    return cached;
  }

  /**
   * Loads reflected `Broadcaster<EFormationdStatus>` payload from archive into
   * this instance's broadcaster base subobject.
   */
  void IFormationInstance::MemberDeserialize(
    IFormationInstance* const object,
    gpg::ReadArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef ownerRef{};
    archive->Read(
      gpg::RTypeOf<FormationStatusBroadcaster>(), static_cast<FormationStatusBroadcaster*>(object), ownerRef
    );
  }

  /**
   * Saves reflected `Broadcaster<EFormationdStatus>` payload from this instance's broadcaster base subobject into
   * archive. Same base upcast as `MemberDeserialize`.
   */
  void IFormationInstance::MemberSerialize(
    const IFormationInstance* const object,
    gpg::WriteArchive* const archive
  )
  {
    if (archive == nullptr) {
      return;
    }

    const gpg::RRef ownerRef{};
    archive->Write(
      gpg::RTypeOf<FormationStatusBroadcaster>(), static_cast<const FormationStatusBroadcaster*>(object), ownerRef
    );
  }

  /**
   * Constructs the descriptor and preregisters it for `CountedPtr<IFormationInstance>`
   * RTTI lookup.
   */
  RCountedPtrType<moho::IFormationInstance>::RCountedPtrType()
    : gpg::RType()
    , gpg::RIndexed()
  {
    gpg::PreRegisterRType(typeid(moho::CountedPtr<moho::IFormationInstance>), this);
  }

  RCountedPtrType<moho::IFormationInstance>::~RCountedPtrType() = default;

  /**
   * Builds `CountedPtr<IFormationInstance>` once from the pointee type's name
   * and returns it.
   */
  const char* RCountedPtrType<moho::IFormationInstance>::GetName() const
  {
    static const fa::string sName =
      gpg::STR_Printf("CountedPtr<%s>", gpg::RTypeOf<moho::IFormationInstance>()->GetName());
    return sName.c_str();
  }

  fa::string RCountedPtrType<moho::IFormationInstance>::GetLexical(
    const gpg::RRef& ref
  ) const
  {
    auto* const slot = AsSlot(ref.mObj);
    if (!slot || !*slot) {
      return fa::string("NULL");
    }

    const gpg::RRef instanceRef = MakeIFormationInstanceRef(*slot);
    const fa::string inner = instanceRef.GetLexical();
    return gpg::STR_Printf("[%s]", inner.c_str());
  }

  const gpg::RIndexed* RCountedPtrType<moho::IFormationInstance>::IsIndexed() const
  {
    return static_cast<const gpg::RIndexed*>(this);
  }

  const gpg::RIndexed* RCountedPtrType<moho::IFormationInstance>::IsPointer() const
  {
    return static_cast<const gpg::RIndexed*>(this);
  }

  void RCountedPtrType<moho::IFormationInstance>::Init()
  {
    size_ = sizeof(moho::IFormationInstance*);
    version_ = 1;
    serLoadFunc_ = &SerLoad;
    serSaveFunc_ = &SerSave;
  }

  gpg::RRef RCountedPtrType<moho::IFormationInstance>::SubscriptIndex(
    void* obj,
    int ind
  ) const
  {
    (void)ind;
    auto* const slot = AsSlot(obj);
    return MakeIFormationInstanceRef(slot ? *slot : nullptr);
  }

  size_t RCountedPtrType<moho::IFormationInstance>::GetCount(
    void* obj
  ) const
  {
    auto* const slot = AsSlot(obj);
    return (slot && *slot) ? 1u : 0u;
  }

  /**
   * Reads the referenced instance, and when it differs from the one already in the slot, drops a reference on the
   * outgoing object and takes one on the incoming one.
   */
  void RCountedPtrType<moho::IFormationInstance>::SerLoad(
    gpg::ReadArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const slot = static_cast<moho::IFormationInstance**>(objectPtr);
    if (!slot) {
      return;
    }

    moho::IFormationInstance* const oldValue = *slot;
    moho::IFormationInstance* const newValue =
      ReadPointerWeakIFormationInstance(archive, ownerRef ? *ownerRef : gpg::RRef{});

    if (oldValue != newValue) {
      if (oldValue) {
        (void)oldValue->ReleaseReference();
      }

      *slot = newValue;
      if (newValue) {
        newValue->AddReference();
      }
    }
  }

  void RCountedPtrType<moho::IFormationInstance>::SerSave(
    gpg::WriteArchive* archive,
    void* objectPtr,
    int,
    gpg::RRef* ownerRef
  )
  {
    auto* const slot = static_cast<moho::IFormationInstance**>(objectPtr);
    const gpg::RRef objectRef = MakeIFormationInstanceRef(slot ? *slot : nullptr);
    const gpg::RRef owner = ownerRef ? *ownerRef : gpg::RRef{};
    gpg::WriteRawPointer(archive, objectRef, gpg::TrackedPointerState::Shared, owner);
  }

  void register_IFormationInstanceCountedPtrReflection()
  {
    (void)GetCountedPtrType();
  }
} // namespace moho

namespace
{
  struct IFormationInstanceCountedPtrReflectionBootstrap
  {
    IFormationInstanceCountedPtrReflectionBootstrap()
    {
      moho::register_IFormationInstanceCountedPtrReflection();
    }
  };

  IFormationInstanceCountedPtrReflectionBootstrap gIFormationInstanceCountedPtrReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  PreregisterIFormationInstancePointerType_096ddf,
  moho::PreregisterIFormationInstancePointerType
)
