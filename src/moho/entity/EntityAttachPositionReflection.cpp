// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/entity/Entity.h"

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <new>
#include <typeinfo>

#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "gpg/core/reflection/BadRefCast.h"
#include "gpg/core/utils/Global.h"
#include "moho/entity/PositionHistory.h"
#include "moho/render/camera/VTransform.h"
#include "moho/script/CScriptObject.h"
#include "moho/sim/Sim.h"
#include "moho/task/CTask.h"
#include "gpg/core/reflection/StaticInitPhase.h"
#include "gpg/core/reflection/Reflection.h"

namespace moho
{
  class SEntAttachInfoTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters RTTI ownership for `SEntAttachInfo`.
     */
    SEntAttachInfoTypeInfo();

    /**
     * Releases reflected base/field vectors for `SEntAttachInfoTypeInfo`.
     */
    ~SEntAttachInfoTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(SEntAttachInfoTypeInfo) == 0x64, "SEntAttachInfoTypeInfo size must be 0x64");

  class PositionHistoryTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters RTTI ownership for `PositionHistory`.
     */
    PositionHistoryTypeInfo();

    /**
     * Releases reflected base/field vectors for `PositionHistoryTypeInfo`.
     */
    ~PositionHistoryTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  SCFA_LAYOUT_ASSERT(sizeof(PositionHistoryTypeInfo) == 0x64, "PositionHistoryTypeInfo size must be 0x64");

  class EntityTypeInfo final : public gpg::RType
  {
  public:
    /**
     * Constructs and preregisters RTTI ownership for `Entity`.
     */
    EntityTypeInfo();

    /**
     * Releases reflected base/field vectors for `EntityTypeInfo`.
     */
    ~EntityTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;

  private:
    static void AddBase_CScriptObjectVariant1(gpg::RType* typeInfo);
    static void AddBase_CTaskVariant1(gpg::RType* typeInfo);
  };

  SCFA_LAYOUT_ASSERT(sizeof(EntityTypeInfo) == 0x64, "EntityTypeInfo size must be 0x64");

  struct EntitySaveConstruct : gpg::SerSaveConstructHelper<Entity>
  {};

  struct EntityConstruct : gpg::SerConstructHelper<Entity>
  {};
} // namespace moho

namespace
{

  moho::EntitySaveConstruct gEntitySaveConstruct;

  moho::EntityConstruct gEntityConstruct;

  gpg::RType* gCScriptObjectType = nullptr;
  gpg::RType* gCTaskType = nullptr;

  struct ScaledDirectionLane
  {
    moho::math::Vector3f base;      // +0x00
    moho::math::Vector3f direction; // +0x0C
    float scale;             // +0x18
  };

  SCFA_LAYOUT_ASSERT(sizeof(ScaledDirectionLane) == 0x1C, "ScaledDirectionLane size must be 0x1C");
  SCFA_LAYOUT_ASSERT(
    offsetof(ScaledDirectionLane, direction) == 0x0C,
    "ScaledDirectionLane::direction offset must be 0x0C"
  );
  SCFA_LAYOUT_ASSERT(offsetof(ScaledDirectionLane, scale) == 0x18, "ScaledDirectionLane::scale offset must be 0x18");

  struct ByteLaneFlagAt18
  {
    std::uint8_t pad_00_18[0x18];
    std::uint8_t flagValue; // +0x18
  };

  SCFA_LAYOUT_ASSERT(offsetof(ByteLaneFlagAt18, flagValue) == 0x18, "ByteLaneFlagAt18::flagValue offset must be 0x18");

  struct PackedHistoryIndexWord
  {
    std::uint32_t packedWord;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(PackedHistoryIndexWord, packedWord) == 0x00,
    "PackedHistoryIndexWord::packedWord offset must be 0x00"
  );

  /**
   * Adds the reflected `VTransform` field named `PendingCoords` at offset `0x150`.
   */
  gpg::RField* AddPendingCoordsField(
    gpg::RType* const owner
  )
  {
    GPG_ASSERT(owner != nullptr);
    if (owner == nullptr) {
      return nullptr;
    }

    GPG_ASSERT(!owner->initFinished_);
    gpg::RField field{};
    field.mName = "PendingCoords";
    field.mType = gpg::RTypeOf<moho::VTransform>();
    field.mOffset = offsetof(moho::Entity, mPendingTransform);
    owner->fields_.push_back(field);
    return &owner->fields_.back();
  }

  [[nodiscard]] moho::SEntAttachInfoTypeInfo& AcquireSEntAttachInfoTypeInfo()
  {
    static moho::SEntAttachInfoTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::PositionHistoryTypeInfo& AcquirePositionHistoryTypeInfo()
  {
    static moho::PositionHistoryTypeInfo sInstance;
    return sInstance;
  }

  [[nodiscard]] moho::EntityTypeInfo& AcquireEntityTypeInfo()
  {
    static moho::EntityTypeInfo sInstance;
    return sInstance;
  }

  /**
   * Preserves one legacy no-op callback lane installed by PositionHistory RTTI init.
   */
  void PositionHistoryTypeInfoNoOpCallback(
    void* /*self*/
  )
  {}

  /**
   * Default-constructs one `PositionHistory` in caller-owned storage and
   * returns typed reflection reference lanes for that storage.
   */
  [[nodiscard]] gpg::RRef ConstructPositionHistoryRefInPlace(
    void* const objectStorage
  )
  {
    auto* const history = objectStorage ? new (objectStorage) moho::PositionHistory : nullptr;

    gpg::RRef out{};
    out = gpg::MakeRRef<moho::PositionHistory>(history);
    return out;
  }

  // Dispatches to the reflection layer's own `PositionHistory` upcast rather
  // than repeating the lookup-and-throw.
  [[nodiscard]] moho::PositionHistory* UpcastPositionHistoryOrThrow(
    const gpg::RRef& source
  )
  {
    return source.TryUpcastPositionHistory();
  }

  /**
   * Heap-allocates and default-constructs one `PositionHistory` (identity samples, cursor 0) and returns a typed
   * `gpg::RRef` payload. Installed as `newRefFunc_` on `PositionHistoryTypeInfo`.
   */
  [[nodiscard]] gpg::RRef NewPositionHistoryRef()
  {
    moho::PositionHistory* const history = new (std::nothrow) moho::PositionHistory;

    gpg::RRef out{};
    out = gpg::MakeRRef<moho::PositionHistory>(history);
    return out;
  }

  /**
   * Heap-allocates one `PositionHistory`, copies each `VTransform` lane and the `mCurrent` cursor from the source-RRef
   * payload, and returns a typed reflection reference. Installed as `cpyRefFunc_` on `PositionHistoryTypeInfo`.
   */
  [[nodiscard]] gpg::RRef CopyPositionHistoryRef(
    gpg::RRef* const sourceRef
  )
  {
    GPG_ASSERT(sourceRef != nullptr);
    if (sourceRef == nullptr) {
      gpg::RRef out{};
      out = gpg::MakeRRef<moho::PositionHistory>(nullptr);
      return out;
    }

    const moho::PositionHistory* const sourceHistory = UpcastPositionHistoryOrThrow(*sourceRef);
    // PositionHistory(const PositionHistory&) copy ctor invoked here and by
    // ConstructPositionHistoryRefFromSource below.
    auto* const copiedHistory = new (std::nothrow) moho::PositionHistory(*sourceHistory);

    gpg::RRef out{};
    out = gpg::MakeRRef<moho::PositionHistory>(copiedHistory);
    return out;
  }

  /**
   * Copy-constructs one `PositionHistory` over caller-provided storage from the upcast source payload and returns a
   * typed `gpg::RRef` to the storage. Installed as `movRefFunc_` on `PositionHistoryTypeInfo`.
   */
  [[nodiscard]] gpg::RRef ConstructPositionHistoryRefFromSource(
    void* const objectStorage,
    gpg::RRef* const sourceRef
  )
  {
    moho::PositionHistory* history = nullptr;
    if (objectStorage != nullptr) {
      history = new (objectStorage) moho::PositionHistory(*UpcastPositionHistoryOrThrow(*sourceRef));
    }

    gpg::RRef out{};
    out = gpg::MakeRRef<moho::PositionHistory>(history);
    return out;
  }

  void DeletePositionHistoryStorage(
    void* const objectStorage
  )
  {
    ::operator delete(objectStorage);
  }

} // namespace

namespace moho
{
  void SEntAttachInfo::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};

    archive->Read(gpg::RTypeOf<moho::WeakPtr<moho::Entity>>(), &mAttachTargetWeak, nullOwner);
    archive->ReadInt(&mParentBoneIndex);
    archive->ReadInt(&mChildBoneIndex);

    // Binary stores this 0x1C region through `VTransform` RTTI lanes.
    archive->Read(gpg::RTypeOf<moho::VTransform>(), &mRelativeTransform, nullOwner);
  }

  void SEntAttachInfo::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};

    archive->Write(gpg::RTypeOf<moho::WeakPtr<moho::Entity>>(), &mAttachTargetWeak, nullOwner);
    archive->WriteInt(mParentBoneIndex);
    archive->WriteInt(mChildBoneIndex);

    // Binary stores this 0x1C region through `VTransform` RTTI lanes.
    archive->Write(gpg::RTypeOf<moho::VTransform>(), &mRelativeTransform, nullOwner);
  }

  void PositionHistory::MemberDeserialize(
    gpg::ReadArchive* const archive
  )
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    gpg::RType* const transformType = gpg::RTypeOf<moho::VTransform>();

    for (VTransform& sample : samples) {
      archive->Read(transformType, &sample, nullOwner);
    }
    archive->ReadInt(&cursor);
  }

  void PositionHistory::MemberSerialize(
    gpg::WriteArchive* const archive
  ) const
  {
    GPG_ASSERT(archive != nullptr);
    if (!archive) {
      return;
    }

    const gpg::RRef nullOwner{};
    gpg::RType* const transformType = gpg::RTypeOf<moho::VTransform>();

    for (const VTransform& sample : samples) {
      archive->Write(transformType, &sample, nullOwner);
    }
    archive->WriteInt(cursor);
  }

  SEntAttachInfoTypeInfo::SEntAttachInfoTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(SEntAttachInfo), this);
  }

  SEntAttachInfoTypeInfo::~SEntAttachInfoTypeInfo()
  {
    fields_ = {};
    bases_ = {};
  }

  const char* SEntAttachInfoTypeInfo::GetName() const
  {
    return "SEntAttachInfo";
  }

  void SEntAttachInfoTypeInfo::Init()
  {
    size_ = sizeof(SEntAttachInfo);
    gpg::RType::Init();
    Finish();
  }

  PositionHistoryTypeInfo::PositionHistoryTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(PositionHistory), this);
  }

  /**
   * Clears reflected field/base vector lanes and restores base `RObject`
   * teardown state for one `PositionHistoryTypeInfo` instance.
   */
  void DestroyPositionHistoryTypeInfoBody(
    PositionHistoryTypeInfo* const typeInfo
  ) noexcept
  {
    gpg::ClearTypeLists(typeInfo);
  }

  PositionHistoryTypeInfo::~PositionHistoryTypeInfo()
  {
    DestroyPositionHistoryTypeInfoBody(this);
  }

  const char* PositionHistoryTypeInfo::GetName() const
  {
    return "PositionHistory";
  }

  void PositionHistoryTypeInfo::Init()
  {
    size_ = sizeof(PositionHistory);
    gpg::RType::Init();
    (void)gpg::BindRTypeLifecycleCallbacks(
      this,
      &NewPositionHistoryRef,
      &ConstructPositionHistoryRefInPlace,
      &DeletePositionHistoryStorage,
      &PositionHistoryTypeInfoNoOpCallback
    );
    cpyRefFunc_ = &CopyPositionHistoryRef;
    movRefFunc_ = &ConstructPositionHistoryRefFromSource;
    Finish();
  }

  EntityTypeInfo::EntityTypeInfo()
    : gpg::RType()
  {
    gpg::PreRegisterRType(typeid(Entity), this);
  }

  EntityTypeInfo::~EntityTypeInfo()
  {
    fields_ = {};
    bases_ = {};
  }

  const char* EntityTypeInfo::GetName() const
  {
    return "Entity";
  }

  void EntityTypeInfo::AddBase_CScriptObjectVariant1(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* const baseType = gpg::CachedLookup<CScriptObject>(gCScriptObjectType);
    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(baseType != nullptr);
    if (!typeInfo || !baseType) {
      return;
    }

    typeInfo->AddBase(gpg::RField{baseType->GetName(), baseType, 0});
  }

  void EntityTypeInfo::AddBase_CTaskVariant1(
    gpg::RType* const typeInfo
  )
  {
    gpg::RType* const baseType = gpg::CachedLookup<CTask>(gCTaskType);
    GPG_ASSERT(typeInfo != nullptr);
    GPG_ASSERT(baseType != nullptr);
    if (!typeInfo || !baseType) {
      return;
    }

    typeInfo->AddBase(gpg::RField{baseType->GetName(), baseType, gpg::BaseSubobjectOffset<Entity, CTask>()});
  }

  void EntityTypeInfo::Init()
  {
    size_ = sizeof(Entity);
    AddBase_CScriptObjectVariant1(this);
    gpg::RType::Init();
    AddBase_CTaskVariant1(this);
    (void)AddPendingCoordsField(this);
    Finish();
  }

  /**
   * Constructs global `SEntAttachInfoTypeInfo` and registers exit cleanup.
   */
  void register_SEntAttachInfoTypeInfo()
  {
    (void)AcquireSEntAttachInfoTypeInfo();
  }

  /**
   * Constructs global `PositionHistoryTypeInfo` and registers exit cleanup.
   */
  void register_PositionHistoryTypeInfo()
  {
    (void)AcquirePositionHistoryTypeInfo();
  }

  /**
   * Constructs global `EntityTypeInfo` and registers exit cleanup.
   */
  void register_EntityTypeInfo()
  {
    (void)AcquireEntityTypeInfo();
  }
} // namespace moho

namespace
{
  struct EntityAttachPositionReflectionBootstrap
  {
    EntityAttachPositionReflectionBootstrap()
    {
      (void)moho::register_SEntAttachInfoTypeInfo();
      (void)moho::register_PositionHistoryTypeInfo();
      (void)moho::register_EntityTypeInfo();
    }
  };

  [[maybe_unused]] EntityAttachPositionReflectionBootstrap gEntityAttachPositionReflectionBootstrap;
} // namespace

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_SEntAttachInfoTypeInfo_b8ac72,
  moho::register_SEntAttachInfoTypeInfo
)
GPG_PREREGISTER_INIT(
  register_PositionHistoryTypeInfo_b8ac72,
  moho::register_PositionHistoryTypeInfo
)
GPG_PREREGISTER_INIT(
  register_EntityTypeInfo_b8ac72,
  moho::register_EntityTypeInfo
)

namespace moho
{
  struct PositionHistorySerializer : gpg::SerSaveLoadHelper<PositionHistory>
  {};
} // namespace moho

namespace
{
  moho::PositionHistorySerializer gPositionHistorySerializer;
} // namespace

namespace moho
{
  struct SEntAttachInfoSerializer : gpg::SerSaveLoadHelper<SEntAttachInfo>
  {};
} // namespace moho

namespace
{
  moho::SEntAttachInfoSerializer gSEntAttachInfoSerializer;
} // namespace
