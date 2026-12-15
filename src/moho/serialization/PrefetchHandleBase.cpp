// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include <cstddef>
#include "moho/serialization/PrefetchHandleBase.h"

#include <cstdlib>
#include <map>
#include <new>
#include <string>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/utils/Global.h"
#include "legacy/containers/Vector.h"
#include "moho/resource/ResourceManager.h"
#include "moho/serialization/CPrefetchSet.h"
#include "moho/serialization/PrefetchHandleBaseTypeInfo.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace
{
  using PrefetchTypeMap = std::map<std::string, gpg::RType*, std::less<>>;
  // Added in our engine implementation: keys registered by type_info at static init, resolved at first
  // RES_FindPrefetchType.
  using PrefetchPendingMap = std::map<std::string, const std::type_info*, std::less<>>;
  [[nodiscard]] PrefetchPendingMap& GetPrefetchPendingMap()
  {
    static PrefetchPendingMap sPending;
    return sPending;
  }

  PrefetchTypeMap* gPrefetchTypeMap = nullptr;

  /**
   * Returns process-global map of textual prefetch-kind keys to reflected type
   * descriptors, constructing map storage on first use.
   */
  [[nodiscard]] PrefetchTypeMap* GetPrefetchTypeMap()
  {
    if (gPrefetchTypeMap == nullptr) {
      static PrefetchTypeMap sPrefetchTypeMap{};
      gPrefetchTypeMap = &sPrefetchTypeMap;
    }
    return gPrefetchTypeMap;
  }

#if SCFA_ARCH_X86
  SCFA_LAYOUT_ASSERT(sizeof(moho::CPrefetchSet) == 0x10, "moho::CPrefetchSet size must be 0x10");
#endif

  /**
   * Allocates one CPrefetchSet object and returns it wrapped in `gpg::RRef`.
   */
  [[nodiscard]] gpg::RRef NewPrefetchSetRef()
  {
    // fa::vector's default constructor already null-initialises all three
    // lanes.
    moho::CPrefetchSet* const object = new (std::nothrow) moho::CPrefetchSet();
    return gpg::RRef(object, gpg::RTypeOf<moho::CPrefetchSet>());
  }

  /**
   * Constructs one CPrefetchSet in caller-provided storage and returns the
   * reflected object reference.
   */
  [[nodiscard]] gpg::RRef ConstructPrefetchSetRef(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CPrefetchSet*>(objectStorage);
    if (object != nullptr) {
      // Placement-new runs fa::vector's default constructor.
      new (object) moho::CPrefetchSet();
    }
    return gpg::RRef(object, gpg::RTypeOf<moho::CPrefetchSet>());
  }

  /**
   * Destroys all `PrefetchHandleBase` elements, frees backing storage, and deletes the owning CPrefetchSet object. The
   * empty-vector assignment is VC8 `_Tidy()`: one element sweep, one deallocate, empty triple.
   */
  void DeletePrefetchSet(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CPrefetchSet*>(objectStorage);
    if (object == nullptr) {
      return;
    }

    object->mHandles = fa::vector<moho::PrefetchHandleBase>{};

    ::operator delete(object);
  }

  /**
   * Destroys all `PrefetchHandleBase` elements and frees vector backing storage
   * without deleting the owning CPrefetchSet storage.
   */
  void DestructPrefetchSet(
    void* const objectStorage
  )
  {
    auto* const object = static_cast<moho::CPrefetchSet*>(objectStorage);
    if (object == nullptr) {
      return;
    }

    object->mHandles = fa::vector<moho::PrefetchHandleBase>{};
  }

  /**
   * Assigns CPrefetchSet lifecycle callback lanes in one reflected type
   * descriptor.
   */
  gpg::RType* BindCPrefetchSetLifecycleCallbacks(
    gpg::RType* const typeInfo
  )
  {
    if (!typeInfo) {
      return nullptr;
    }

    typeInfo->newRefFunc_ = &NewPrefetchSetRef;
    typeInfo->ctorRefFunc_ = &ConstructPrefetchSetRef;
    typeInfo->deleteFunc_ = &DeletePrefetchSet;
    typeInfo->dtrFunc_ = &DestructPrefetchSet;
    return typeInfo;
  }

  class CPrefetchSetTypeInfo final : public gpg::RType
  {
  public:
    ~CPrefetchSetTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    /**
     * Initializes reflected CPrefetchSet runtime metadata and wires object
     * lifecycle callback lanes.
     */
    void Init() override
    {
      size_ = static_cast<int>(sizeof(moho::CPrefetchSet));
      gpg::RType::Init();
      (void)BindCPrefetchSetLifecycleCallbacks(this);
      Finish();
    }
  };

  CPrefetchSetTypeInfo::~CPrefetchSetTypeInfo()
  {
    bases_.clear();
    fields_.clear();
  }

  const char* CPrefetchSetTypeInfo::GetName() const
  {
    return "CPrefetchSet";
  }

  CPrefetchSetTypeInfo gPrefetchSetTypeInfo{};

  /**
   * Constructs and preregisters reflected type-info object for CPrefetchSet.
   */
  [[nodiscard]] gpg::RType* EnsurePrefetchSetTypeRegistered()
  {
    static const bool kRegistered = []() {
      gpg::PreRegisterRType(typeid(moho::CPrefetchSet), &gPrefetchSetTypeInfo);
      moho::CPrefetchSet::sType = &gPrefetchSetTypeInfo;
      return true;
    }();
    (void)kRegistered;
    return &gPrefetchSetTypeInfo;
  }

  struct PrefetchSetTypeRegistration
  {
    PrefetchSetTypeRegistration()
    {
      (void)EnsurePrefetchSetTypeRegistered();
    }
  };

  PrefetchSetTypeRegistration gPrefetchSetTypeRegistration{};

  [[nodiscard]] moho::PrefetchHandleBaseTypeInfo* AcquirePrefetchHandleBaseTypeInfo()
  {
    static moho::PrefetchHandleBaseTypeInfo sInstance;
    return &sInstance;
  }

  void EnsurePrefetchHandleBaseRegistered()
  {
    static const bool kRegistered = []() {
      moho::register_PrefetchHandleBaseTypeInfo();
      return true;
    }();

    (void)kRegistered;
  }
} // namespace

namespace moho
{
  void EnsurePrefetchSetTypeRegistration()
  {
    (void)EnsurePrefetchSetTypeRegistered();
  }

  /**
   * Materializes prefetch-handle type-info startup registration; the
   * `PrefetchHandleBaseTypeInfo` constructor performs the preregistration.
   */
  void register_PrefetchHandleBaseTypeInfo()
  {
    (void)AcquirePrefetchHandleBaseTypeInfo();
  }

  /**
   * `ResourceManager::PrefetchResource` on the singleton.
   */
  PrefetchHandleBase RES_PrefetchResource(
    const gpg::StrArg resourcePath,
    const gpg::RType* const type
  )
  {
    return RES_GetResourceManager()->PrefetchResource(resourcePath, type);
  }

  /**
   * Registers one textual prefetch kind key to the reflected type used for
   * prefetch payload creation.
   */
  void RES_RegisterPrefetchType(
    const gpg::StrArg key,
    gpg::RType* const type
  )
  {
    if (key == nullptr || key[0] == '\0' || type == nullptr) {
      return;
    }

    PrefetchTypeMap* const typeMap = GetPrefetchTypeMap();
    if (typeMap == nullptr) {
      return;
    }

    (*typeMap)[std::string(key)] = type;
  }

  void RES_RegisterPrefetchType(
    const gpg::StrArg key,
    const std::type_info& type
  )
  {
    if (key == nullptr || key[0] == '\0') {
      return;
    }
    GetPrefetchPendingMap()[std::string(key)] = &type;
  }

  gpg::RType* RES_FindPrefetchType(
    const gpg::StrArg key
  )
  {
    if (key == nullptr || key[0] == '\0') {
      return nullptr;
    }

    PrefetchTypeMap* const typeMap = GetPrefetchTypeMap();
    if (!typeMap) {
      return nullptr;
    }

    const auto it = typeMap->find(std::string(key));
    if (it == typeMap->end()) {
      PrefetchPendingMap& pending = GetPrefetchPendingMap();
      const auto wanted = pending.find(std::string(key));
      if (wanted == pending.end()) {
        return nullptr;
      }
      gpg::RType* const type = gpg::LookupRType(*wanted->second);
      (*typeMap)[std::string(key)] = type;
      pending.erase(wanted);
      return type;
    }

    return it->second;
  }

  gpg::RType* PrefetchHandleBase::sType = nullptr;

  gpg::RType* PrefetchHandleBase::StaticGetClass()
  {
    EnsurePrefetchHandleBaseRegistered();
    if (!sType) {
      sType = gpg::LookupRType(typeid(PrefetchHandleBase));
    }
    return sType;
  }

  void PrefetchHandleBase::MemberDeserialize(
    gpg::ReadArchive* archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    fa::string resourcePath{};
    archive->ReadString(&resourcePath);

    const gpg::TypeHandle typeHandle = archive->ReadTypeHandle();

    *this = RES_PrefetchResource(resourcePath.c_str(), typeHandle.type);
  }

  void PrefetchHandleBase::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    archive->WriteString(&mPtr->mRecord->mId.name);
    archive->WriteRefCounts(mPtr->mRecord->mType);
  }

  const fa::string& PrefetchHandleBase::GetName() const
  {
    GPG_ASSERT(mPtr.get() != nullptr && mPtr->mRecord != nullptr);
    return mPtr->mRecord->mId.name;
  }

} // namespace moho

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_PrefetchHandleBaseTypeInfo_dee002,
  moho::register_PrefetchHandleBaseTypeInfo
)

GPG_PREREGISTER_INIT(
  EnsurePrefetchSetTypeRegistered_dee002,
  EnsurePrefetchSetTypeRegistered
)

namespace moho
{
  struct PrefetchHandleBaseSerializer : gpg::SerSaveLoadHelper<PrefetchHandleBase>
  {};
} // namespace moho

namespace
{
  moho::PrefetchHandleBaseSerializer gPrefetchHandleBaseSerializer;
} // namespace
